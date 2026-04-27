CC = gcc
CFLAGS = -Iinclude -Wall -Wextra -O2 -fPIC
DEPFLAGS = -MMD -MP

SRC_DIR = src
BUILD_DIR = build
LIB_DIR = lib
INCLUDE_DIR = include

SRC = $(shell find $(SRC_DIR) -name "*.c")
OBJ = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

LIB_NAME = libmathlib.a
SHARED_LIB = libmathlib.so

TEST_SRC = $(wildcard tests/*.c)
TEST_BIN = test_runner

VERSION_MAJOR = 1
VERSION_MINOR = 0
VERSION_PATCH = 0

SONAME = libmathlib.so.$(VERSION_MAJOR)
FULL_SO = libmathlib.so.$(VERSION_MAJOR).$(VERSION_MINOR).$(VERSION_PATCH)

PREFIX = /usr/local

# -------------------------
# DEFAULT
# -------------------------
all: static

# -------------------------
# STATIC LIB
# -------------------------
static: $(LIB_DIR)/$(LIB_NAME)

$(LIB_DIR)/$(LIB_NAME): $(OBJ)
	mkdir -p $(LIB_DIR)
	ar rcs $@ $^

# -------------------------
# SHARED LIB
# -------------------------
shared: $(LIB_DIR)/$(FULL_SO) version-links

$(LIB_DIR)/$(FULL_SO): $(OBJ)
	mkdir -p $(LIB_DIR)
	$(CC) -shared -Wl,-soname,$(SONAME) -o $@ $^

# -------------------------
# OBJECT FILES (WITH DEP TRACKING)
# -------------------------
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

# include dependency files automatically
-include $(DEP)

# -------------------------
# TESTS
# -------------------------
test: $(OBJ) $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) $(OBJ) -o $(TEST_BIN) -lm

run: test
	./$(TEST_BIN)

# -------------------------
# INSTALL
# -------------------------
install:
	mkdir -p $(PREFIX)/include/mathlib
	cp -r $(INCLUDE_DIR)/mathlib/* $(PREFIX)/include/mathlib/

	mkdir -p $(PREFIX)/lib
	cp $(LIB_DIR)/$(FULL_SO) $(PREFIX)/lib/

	ln -sf $(FULL_SO) $(PREFIX)/lib/$(SONAME)
	ln -sf $(SONAME) $(PREFIX)/lib/libmathlib.so

	ldconfig || true

# -------------------------
# CLEAN
# -------------------------
clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR) $(TEST_BIN)

version-links:
	ln -sf $(FULL_SO) $(LIB_DIR)/$(SONAME)
	ln -sf $(SONAME) $(LIB_DIR)/libmathlib.so

uninstall:
	rm -f $(PREFIX)/lib/libmathlib.so*
	rm -rf $(PREFIX)/include/mathlib
	ldconfig || true
