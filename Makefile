.PHONY: all clean build

# Detect OS and set platform/extension accordingly
ifeq ($(UNAME_S),)
  UNAME_S := $(shell uname -s)
endif

ifeq ($(UNAME_S),Darwin)
  PLATFORM := macos
  DLLEXT := dylib
else
  PLATFORM := linux-amd64
  DLLEXT := so
endif

# Directories and files
SOURCE := ./mygame/app/extension.c
BUILD_DIR := mygame/native/$(PLATFORM)
TARGET := $(BUILD_DIR)/ext.$(DLLEXT)

# Compiler flags
CFLAGS := -fPIC -shared
INCLUDES := -isystem ./include -isystem ./ -I. -I./nativefiledialog-extended/src/include

all: clean build

build: $(SOURCE)
	mkdir -p $(BUILD_DIR)
	clang $(INCLUDES) $(CFLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -rf mygame/native/
