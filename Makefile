CC = gcc
MODE = release
BUILD = build/$(CC)/$(MODE)

CPPFLAGS = -Iinclude
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow \
         -Wstrict-prototypes -Wmissing-prototypes

ifeq ($(MODE),debug)
CFLAGS += -O0 -g
else ifeq ($(MODE),sanitize)
SANITIZERS = -fsanitize=address,undefined
CFLAGS += -O1 -g $(SANITIZERS) -fno-omit-frame-pointer
# The linker also needs the sanitizer runtimes.
LDFLAGS += $(SANITIZERS)
else
CFLAGS += -O2
endif

# Phony targets name actions, so a file named "test" cannot skip the tests.
.PHONY: all run test debug sanitize clean gdb

all: $(BUILD)/b64

run: $(BUILD)/b64
	./$<

test: $(BUILD)/test_base64
	./$<

# Run Make again so MODE is set before it reads the build paths.
debug:
	$(MAKE) MODE=debug all

gdb: debug
	gdb -tui ./build/$(CC)/debug/b64

sanitize:
	$(MAKE) MODE=sanitize test

clean:
	rm -rf build

# Link each entry point with the shared object. $^ lists all prerequisites.
$(BUILD)/b64: $(BUILD)/main.o $(BUILD)/base64.o
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD)/test_base64: $(BUILD)/test_base64.o $(BUILD)/base64.o
	$(CC) $(LDFLAGS) $^ -o $@

# % matches the file stem. $< is the first prerequisite and $@ is the target.
# After |, the directory must exist but its timestamp cannot trigger a rebuild.
$(BUILD)/%.o: src/%.c Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD)/test_base64.o: tests/test_base64.c Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

$(BUILD):
	mkdir -p $@

# Read generated header dependencies when present, including on later builds.
-include $(BUILD)/main.d $(BUILD)/base64.d $(BUILD)/test_base64.d
