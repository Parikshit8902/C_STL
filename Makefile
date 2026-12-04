# Builds and runs the C_STL test suite and compiles the examples.
#   make test                        - GCC/Clang, strict C99 warnings
#   make test CC=clang SANITIZE=1    - adds AddressSanitizer + UndefinedBehaviorSanitizer
CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -Werror -O1 -g
ifeq ($(SANITIZE),1)
CFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all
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
