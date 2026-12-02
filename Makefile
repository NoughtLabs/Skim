BUILD      ?= debug
CC         ?= cc
AR         ?= ar

rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

SRC := $(call rwildcard,src,*.c)
ifeq ($(strip $(SRC)),)
  SRC := $(wildcard *.c)
endif

OBJ        := $(patsubst %.c,build/%.o,$(SRC))
RAYLIB_SRC := raylib/src
RAYLIB_A   := $(RAYLIB_SRC)/libraylib.a
TARGET     := skim.a

CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -ffp-contract=off -Iinclude -Isrc -I$(RAYLIB_SRC)
ifeq ($(BUILD),release)
  CFLAGS += -O2
else
  CFLAGS += -O0 -g -DDEBUG
endif

.PHONY: all raylib clean distclean

all: $(TARGET)

raylib: $(RAYLIB_A)

$(RAYLIB_A):
	$(MAKE) -C $(RAYLIB_SRC) PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=STATIC

$(TARGET): $(RAYLIB_A) $(OBJ)
	$(AR) rcs $@ $(OBJ)

build/%.o: %.c $(RAYLIB_A)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf build $(TARGET)

distclean: clean
	@if [ -d "$(RAYLIB_SRC)" ]; then \
	  $(MAKE) -C "$(RAYLIB_SRC)" clean || true; \
	fi

-include $(OBJ:.o=.d)
