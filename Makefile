CC      ?= cc
AR      ?= ar
RANLIB  ?= ranlib
INSTALL ?= install

PREFIX  ?= /usr/local
LIBDIR  ?= $(PREFIX)/lib
INCDIR  ?= $(PREFIX)/include

LIBNAME := limbo

PIC ?= 0

CPPFLAGS += -Iinclude -D_POSIX_C_SOURCE=200809L
CFLAGS   ?= -O2 -g
CFLAGS   += -std=c11 -Wall -Wextra -Wpedantic -pthread
LDFLAGS  +=
LDLIBS   += -pthread

ifeq ($(PIC),1)
    CFLAGS += -fPIC
endif

SRC_DIR   := src
INC_DIR   := include
BUILD_DIR := build
DIST_DIR  := dist

LIB_SRCS := \
	$(SRC_DIR)/events.c \
	$(SRC_DIR)/mask.c \
	$(SRC_DIR)/entities.c \
	$(SRC_DIR)/entity.c \
	$(SRC_DIR)/component.c \
	$(SRC_DIR)/compotypes.c \
	$(SRC_DIR)/components.c \

LIB_OBJS := $(LIB_SRCS:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
LIB_DEPS := $(LIB_OBJS:.o=.d)

INSTALL_HDRS := \
	$(INC_DIR)/limbo/errs.h \
	$(INC_DIR)/limbo/events.h \
	$(INC_DIR)/limbo/compotype.h \
	$(INC_DIR)/limbo/mask.h \
	$(INC_DIR)/limbo/entity.h \
	$(INC_DIR)/limbo/entities.h \
	$(INC_DIR)/limbo/component.h \
	$(INC_DIR)/limbo/compotypes.h \
	$(INC_DIR)/limbo/components.h \

STATIC_LIB := $(DIST_DIR)/lib$(LIBNAME).a

.PHONY: all build clean install uninstall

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