# E-Wallet System - Makefile
# Requires: C++17 compiler, SFML 2.5+ (graphics)
# Linux: install libsfml-dev then run make
# Windows (MinGW): set SFML_DIR or SFML_INC/SFML_LIB, or use pkg-config if available

CXX     ?= g++
TARGET  = WalletGUI
SRCS    = WalletGUI.cpp WalletSystem.cpp User.cpp Transaction.cpp
OBJS    = $(SRCS:.cpp=.o)
CXXFLAGS += -std=c++17 -Wall -O2

# SFML: prefer pkg-config (Linux, or MinGW with pkg-config)
PKG_CONFIG ?= pkg-config
ifneq ($(shell $(PKG_CONFIG) --exists sfml-graphics 2>/dev/null && echo 1),)
  CXXFLAGS += $(shell $(PKG_CONFIG) --cflags sfml-graphics)
  LDFLAGS  += $(shell $(PKG_CONFIG) --libs sfml-graphics)
else
  # Fallback: set SFML_DIR to SFML install root, e.g. SFML_DIR=/usr or SFML_DIR=C:/SFML
  ifdef SFML_DIR
    CXXFLAGS += -I$(SFML_DIR)/include
    LDFLAGS  += -L$(SFML_DIR)/lib -lsfml-graphics -lsfml-window -lsfml-system
  else
    $(warning SFML not found via pkg-config. Set SFML_DIR to your SFML install path, or install libsfml-dev)
    CXXFLAGS += -I/usr/include
    LDFLAGS  += -lsfml-graphics -lsfml-window -lsfml-system
  endif
endif

# Windows: avoid console window for GUI app
ifeq ($(OS),Windows_NT)
  LDFLAGS += -mwindows
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all clean
