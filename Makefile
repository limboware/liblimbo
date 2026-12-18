# ============================================================
#  liblimbo — Makefile (Linux, static library)
# ============================================================

CC      ?= cc
AR      ?= ar
RANLIB  ?= ranlib
INSTALL ?= install

PREFIX  ?= /usr/local
LIBDIR  ?= $(PREFIX)/lib
INCDIR  ?= $(PREFIX)/include

LIBNAME := limbo

# PIC=1 — собирать объекты с -fPIC (если liblimbo.a попадёт в .so).
PIC ?= 0

# ---- флаги компиляции --------------------------------------
CPPFLAGS += -Iinclude -D_POSIX_C_SOURCE=200809L
CFLAGS   ?= -O2 -g
CFLAGS   += -std=c11 -Wall -Wextra -Wpedantic -pthread
LDFLAGS  +=
LDLIBS   += -pthread

ifeq ($(PIC),1)
    CFLAGS += -fPIC
endif

# ---- каталоги ----------------------------------------------
SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build
DIST_DIR  := dist

# ---- список модулей ----------------------------------------
LIB_SRCS := \
	$(SRC_DIR)/events.c

LIB_OBJS := $(LIB_SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
LIB_DEPS := $(LIB_OBJS:.o=.d)

# ---- публичные заголовки -----------------------------------
INSTALL_HDRS := \
	$(INC_DIR)/limbo/errs.h \
	$(INC_DIR)/limbo/events.h

# ---- итоговый файл -----------------------------------------
STATIC_LIB := $(DIST_DIR)/lib$(LIBNAME).a

.PHONY: all build clean install uninstall

# ---- цели --------------------------------------------------

all: build

build: $(STATIC_LIB)

clean:
	rm -rf $(BUILD_DIR) $(DIST_DIR)

install: build
	$(INSTALL) -d $(DESTDIR)$(LIBDIR) $(DESTDIR)$(INCDIR)/limbo
	$(INSTALL) -m 0644 $(STATIC_LIB)   $(DESTDIR)$(LIBDIR)/
	$(INSTALL) -m 0644 $(INSTALL_HDRS) $(DESTDIR)$(INCDIR)/limbo/

uninstall:
	rm -f $(DESTDIR)$(LIBDIR)/lib$(LIBNAME).a
	rm -f $(DESTDIR)$(INCDIR)/limbo/errs.h
	rm -f $(DESTDIR)$(INCDIR)/limbo/events.h
	-rmdir $(DESTDIR)$(INCDIR)/limbo 2>/dev/null || true

# ---- служебные ---------------------------------------------

$(BUILD_DIR):
	@mkdir -p $@

$(DIST_DIR):
	@mkdir -p $@

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(LIB_DEPS)

$(STATIC_LIB): $(LIB_OBJS) | $(DIST_DIR)
	$(AR) rcs $@ $^
	$(RANLIB) $@