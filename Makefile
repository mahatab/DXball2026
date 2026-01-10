# DX-Ball 2026 Makefile for MinGW

CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra
LIBS = -lgdiplus -lwinmm -lmsimg32 -mwindows
TARGET = DXBall2026.exe

SRCDIR = src
SOURCES = $(wildcard $(SRCDIR)/*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) -o $@ $^ $(LIBS)

$(SRCDIR)/%.o: $(SRCDIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del /Q $(SRCDIR)\*.o $(TARGET)

run: $(TARGET)
	.\$(TARGET)

.PHONY: all clean run
