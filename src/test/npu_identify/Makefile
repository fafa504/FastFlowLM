# =============================================================================
# NPU identification test
# =============================================================================
#
# Host-side logic only: it reads the CPU brand string and maps it to a Ryzen AI
# codename. No NPU, XRT, Boost or engine library is involved, so unlike the
# other tests this Makefile does not include ../common.mk (which requires the
# full NPU stack) and builds anywhere a C++20 compiler is available.
#
# Usage:
#   make        - Build the test
#   make test   - Build and run it
#   make clean  - Remove all built files
#
# =============================================================================

CXX ?= g++
CXX_FLAGS := -std=c++20 -Wall -Wextra -O2 -I../../include

BUILD_DIR := ../../build/test/npu_identify
TARGET := $(BUILD_DIR)/test_npu_identify

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): test.cpp | $(BUILD_DIR)
	$(CXX) $(CXX_FLAGS) -o $@ $<

test: $(TARGET)
	cd $(BUILD_DIR) && ./test_npu_identify

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all test clean
