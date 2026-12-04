# Builds and runs the C_STL test suite and compiles the examples.
#   make test                        - GCC/Clang, strict C99 warnings
#   make test CC=clang SANITIZE=1    - adds AddressSanitizer + UndefinedBehaviorSanitizer
CC ?= cc
WARNINGS := -Wall -Wextra -pedantic
ifeq ($(SANITIZE),1)
# Sanitizer builds exist to catch runtime bugs. With sanitizers on, GCC's -Warray-bounds
# reports false positives in the generic memcpy paths (it assumes a key could be up to
# 8 bytes for any datatype), so warnings are shown but not fatal here. The plain GCC
# and Clang builds still use -Werror.
CFLAGS ?= -std=c99 $(WARNINGS) -O1 -g
CFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all
else
CFLAGS ?= -std=c99 $(WARNINGS) -Werror -O1 -g
endif

BUILD := build
TESTS := $(patsubst tests/%.c,$(BUILD)/%,$(wildcard tests/test_*.c))
EXAMPLES := $(patsubst examples/%.c,$(BUILD)/example_%,$(wildcard examples/*.c))
HEADERS := $(wildcard cstl/*.h) tests/cstl_test.h

.PHONY: test examples clean

test: $(TESTS)
	@set -e; for t in $(TESTS); do echo "== $$t"; ./$$t; done

examples: $(EXAMPLES)

$(BUILD)/test_%: tests/test_%.c $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) -I. $< -o $@

$(BUILD)/example_%: examples/%.c $(HEADERS) | $(BUILD)
	$(CC) $(CFLAGS) -I. $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)
