
.PHONY: all build run clean test rebuild help

BUILD_DIR := build
BINARY    := $(BUILD_DIR)/tracker_spiral
MODULE    ?=
PARAMS    ?= config/params.toml

all: build

help:
	@echo "make build          – configure + compile"
	@echo "make run            – run (MODULE=music.xm optional)"
	@echo "make test           – smoke-test binary + assets"
	@echo "make clean          – remove build dir"
	@echo "make rebuild        – clean + build"

build:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
	cmake --build $(BUILD_DIR) --parallel

rebuild: clean build

run: build
	@if [ -n "$(MODULE)" ]; then \
	  $(BINARY) $(MODULE) $(PARAMS); \
	else \
	  $(BINARY) "" $(PARAMS); \
	fi

test:
	@echo ">> Checking binary..."; \
	test -f $(BINARY) && echo "  PASS $(BINARY)" || (echo "  FAIL – run make build" && exit 1)
	@echo ">> Checking shader..."; \
	test -f $(BUILD_DIR)/shaders/tunnel_timeline.fs && echo "  PASS shader" || echo "  WARN shader not copied yet"
	@echo ">> Checking config..."; \
	test -f $(BUILD_DIR)/config/params.toml && echo "  PASS params.toml" || echo "  WARN config not copied yet"
	@echo ">> Done."

clean:
	rm -rf $(BUILD_DIR)
