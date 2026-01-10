import os
import re
import shutil
import argparse
import hashlib
import urllib.parse
import requests

IMG_EXTS = {".png", ".jpg", ".jpeg", ".gif", ".webp", ".bmp", ".svg"}

# Grab common places Steam (and browsers) store image URLs
ATTR_URL_RE = re.compile(
    r'''(?:
        src=|href=|data-src=|data-fullsize=|data-original=|data-image-url=
    )\s*["']([^"']+)["']''',
    re.IGNORECASE | re.VERBOSE
)

SRCSET_RE = re.compile(r'''srcset\s*=\s*["']([^"']+)["']''', re.IGNORECASE)
CSS_URL_RE = re.compile(r'''url\(\s*["']?([^"')]+)["']?\s*\)''', re.IGNORECASE)

HTTP_URL_RE = re.compile(r'''https?://[^\s"'<>]+''', re.IGNORECASE)

def sha1_short(s: str) -> str:
    return hashlib.sha1(s.encode("utf-8")).hexdigest()[:10]

def ensure_dir(p: str):
    os.makedirs(p, exist_ok=True)

def is_image_path(p: str) -> bool:
    ext = os.path.splitext(p)[1].lower()
    return ext in IMG_EXTS

def guess_saved_resource_folder(html_path: str) -> str | None:
    """
    Chrome/Edge typically saves:
      guide.html
      guide_files/   (or guide_files, sometimes "guide_files")
    """
    base = os.path.splitext(os.path.basename(html_path))[0]
    parent = os.path.dirname(os.path.abspath(html_path))
    candidates = [
        os.path.join(parent, base + "_files"),
        os.path.join(parent, base + ".files"),
        os.path.join(parent, base + "_files", ""),  # same
        os.path.join(parent, base + "_files".lower()),
    ]
    # Also catch common generic folders if user renamed the html
    for name in os.listdir(parent):
        if name.lower().endswith("_files") and os.path.isdir(os.path.join(parent, name)):
            candidates.append(os.path.join(parent, name))

    for c in candidates:
        if c and os.path.isdir(c):
            return c
    return None

def copy_local_images(resource_dir: str, out_dir: str) -> int:
    copied = 0
    for root, _, files in os.walk(resource_dir):
        for fn in files:
            src = os.path.join(root, fn)
            if not is_image_path(src):
                continue
            # Keep unique filenames to avoid overwrites
            rel = os.path.relpath(src, resource_dir).replace("\\", "/")
            ext = os.path.splitext(fn)[1].lower()
            dst = os.path.join(out_dir, f"local_{sha1_short(rel)}{ext}")
            if not os.path.exists(dst):
                shutil.copy2(src, dst)
                copied += 1
    return copied

def normalize_url(u: str) -> str:
    u = u.strip()
    # Drop trailing punctuation sometimes captured
    u = u.rstrip(').,;\'"')
    return u

def parse_urls_from_html(html: str) -> list[str]:
    urls = []

    # Attribute-based URLs
    for m in ATTR_URL_RE.finditer(html):
        urls.append(m.group(1))

    # srcset URLs: "url1 1x, url2 2x"
    for m in SRCSET_RE.finditer(html):
        srcset = m.group(1)
        parts = [p.strip() for p in srcset.split(",")]
        for p in parts:
            if not p:
                continue
            url_part = p.split()[0]
            urls.append(url_part)

    # CSS url(...)
    for m in CSS_URL_RE.finditer(html):
        urls.append(m.group(1))

    # Any raw http(s) URLs in text (fallback)
    for m in HTTP_URL_RE.finditer(html):
        urls.append(m.group(0))

    # Clean + keep only likely images (or Steam image hosts)
    cleaned = []
    for u in urls:
        u = normalize_url(u)
        if not u:
            continue
        # keep if it's an image extension OR known steam image host
        lower = u.lower()
        if lower.startswith("http") and (
            any(lower.endswith(ext) for ext in IMG_EXTS) or
            "steamusercontent.com" in lower or
            "steamuserimages-a.akamaihd.net" in lower
        ):
            cleaned.append(u)

    # de-dupe
    seen = set()
    out = []
    for u in cleaned:
        if u not in seen:
            seen.add(u)
            out.append(u)
    return out

def save_remote_images(urls: list[str], out_dir: str, timeout: int = 60) -> int:
    s = requests.Session()
    s.headers.update({"User-Agent": "Mozilla/5.0"})
    downloaded = 0

    for i, url in enumerate(urls, start=1):
        try:
            parsed = urllib.parse.urlparse(url)
            ext = os.path.splitext(parsed.path)[1].lower()
            if ext not in IMG_EXTS:
                # Some Steam URLs don't end with extension; still save as .png fallback
                ext = ".png"
            dst = os.path.join(out_dir, f"remote_{i:04d}_{sha1_short(url)}{ext}")
            if os.path.exists(dst):
                continue

            r = s.get(url, timeout=timeout)
            r.raise_for_status()
            # Basic content-type sanity (don’t block if missing)
            ct = (r.headers.get("Content-Type") or "").lower()
            if ct and ("image/" not in ct) and ("octet-stream" not in ct):
                # skip obvious non-images
                continue

            with open(dst, "wb") as f:
                f.write(r.content)
            downloaded += 1
        except Exception:
            # Keep going; some URLs may require auth or be non-image
            continue

    return downloaded

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--html", required=True, help="Path to saved HTML (Ctrl+S -> Webpage, Complete)")
    ap.add_argument("--out", default="images_all", help="Output folder")
    ap.add_argument("--no-remote", action="store_true", help="Only copy local images from *_files")
    ap.add_argument("--dry-run", action="store_true", help="List what would be downloaded/copied")
    args = ap.parse_args()

    html_path = os.path.abspath(args.html)
    out_dir = os.path.abspath(args.out)
    ensure_dir(out_dir)

    if not os.path.exists(html_path):
        raise SystemExit(f"HTML not found: {html_path}")

    # 1) Copy images from the saved resource folder (best source for "all images")
    resource_dir = guess_saved_resource_folder(html_path)
    local_count = 0
    if resource_dir:
        print(f"[local] resource folder detected: {resource_dir}")
        if args.dry_run:
            # Count candidates only
            for root, _, files in os.walk(resource_dir):
                for fn in files:
                    if is_image_path(os.path.join(root, fn)):
                        local_count += 1
            print(f"[local] would copy {local_count} image file(s).")
            local_count = 0
        else:
            local_count = copy_local_images(resource_dir, out_dir)
            print(f"[local] copied {local_count} image file(s).")
    else:
        print("[local] no *_files folder detected. Did you save as 'Webpage, Complete'?")

    # 2) Parse remote URLs from HTML and download them (optional)
    with open(html_path, "r", encoding="utf-8", errors="ignore") as f:
        html = f.read()

    urls = parse_urls_from_html(html)
    print(f"[remote] found {len(urls)} candidate URL(s) in HTML.")

    if args.no_remote:
        print("[remote] skipped (per --no-remote).")
        print(f"Done. Total local copied: {local_count}")
        return

    if args.dry_run:
        for u in urls[:50]:
            print("  ", u)
        if len(urls) > 50:
            print("  ...")
        print("Dry-run done.")
        return

    remote_count = save_remote_images(urls, out_dir)
    print(f"[remote] downloaded {remote_count} image file(s).")

    print(f"Done. Output folder: {out_dir}")
    print(f"Total local copied: {local_count}, total remote downloaded: {remote_count}")

if __name__ == "__main__":
    main()
