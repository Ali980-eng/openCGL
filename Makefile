CXX ?= g++
AR ?= ar

OPENCF_INCLUDE ?= ../openCF/include
CPPFLAGS += -Iinclude -I$(OPENCF_INCLUDE)
CXXFLAGS ?= -std=c++17 -Wall -Wextra -fpermissive

empty :=
space := $(empty) $(empty)
BUILD_DIR := build
LIB_DIR := lib
TEST_SOURCES := $(wildcard test/*.c test/*/*.c)
TEST_HEADERS := $(wildcard include/*.h include/cgen/*.h include/cgen/*/*.h include/cgen/*/*/*.h) $(wildcard $(OPENCF_INCLUDE)/cformat/*.h)

ifeq ($(OS),Windows_NT)
EXEEXT ?= .exe
SHARED_LIBRARY := $(LIB_DIR)/openCGL.dll
MKDIR_P = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
RUN_TESTS = $(subst $(space), && ,$(subst /,\,$(TEST_BINS)))
CLEAN_BUILD = if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
CLEAN_STATIC = if exist "$(subst /,\,$(STATIC_LIBRARY))" del /q "$(subst /,\,$(STATIC_LIBRARY))"
CLEAN_SHARED = if exist "$(subst /,\,$(SHARED_LIBRARY))" del /q "$(subst /,\,$(SHARED_LIBRARY))"
else
EXEEXT ?=
SHARED_LIBRARY := $(LIB_DIR)/libopenCGL.so
MKDIR_P = mkdir -p "$(1)"
RUN_TESTS = set -e; for test_bin in $(TEST_BINS); do echo "Running $$test_bin"; "$$test_bin"; done
CLEAN_BUILD = rm -rf "$(BUILD_DIR)"
CLEAN_STATIC = rm -f "$(STATIC_LIBRARY)"
CLEAN_SHARED = rm -f "$(SHARED_LIBRARY)"
endif

TEST_BINS := $(patsubst test/%.c,$(BUILD_DIR)/test/%$(EXEEXT),$(TEST_SOURCES))
LIB_OBJECT := $(BUILD_DIR)/openCGL.o
STATIC_LIBRARY := $(LIB_DIR)/libopenCGL.a

.PHONY: all test libraries static shared clean

all: test libraries

test: $(TEST_BINS)
	@$(RUN_TESTS)

libraries: static shared

static: $(STATIC_LIBRARY)

shared: $(SHARED_LIBRARY)

$(TEST_BINS): $(BUILD_DIR)/test/%$(EXEEXT): test/%.c
	$(call MKDIR_P,$(dir $@))
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@ -lm

$(TEST_BINS): $(TEST_HEADERS)

$(LIB_OBJECT): src/openCGL.cpp $(TEST_HEADERS)
	$(call MKDIR_P,$(dir $@))
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -fPIC -c $< -o $@

$(STATIC_LIBRARY): $(LIB_OBJECT)
	$(call MKDIR_P,$(LIB_DIR))
	$(AR) rcs $@ $<

$(SHARED_LIBRARY): $(LIB_OBJECT)
	$(call MKDIR_P,$(LIB_DIR))
	$(CXX) -shared -o $@ $< -lm

clean:
	$(CLEAN_BUILD)
	$(CLEAN_STATIC)
	$(CLEAN_SHARED)
