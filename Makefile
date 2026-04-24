-include .env
export

BUILD_DIR ?= build
BUILD_TYPE ?= Debug
PROJECT_NAME ?= environ

CMAKE_FLAGS := -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) -DCMAKE_EXPORT_COMPILE_COMMANDS=ON

.PHONY: all build configure clean rebuild run help

all: build

clean:
	rm -rf $(BUILD_DIR)

configure:
	cmake -S . -B $(BUILD_DIR) $(CMAKE_FLAGS)

build: configure
	cmake --build $(BUILD_DIR) -j

rebuild: clean build

run: build
	./$(BUILD_DIR)/$(PROJECT_NAME) $(ARGS)

help: build
	./$(BUILD_DIR)/$(PROJECT_NAME) --help