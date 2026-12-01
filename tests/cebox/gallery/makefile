NAME = GALLERY
DESCRIPTION = "CEUI gallery"
COMPRESSED = NO
ARCHIVED = NO

CFLAGS = -Wall -Wextra -Oz
EXTRA_LDFLAGS += --no-warn-execstack
EXTRA_PRE_LDFLAGS += --no-warn-execstack

UI_THEME ?= default
BINDIR = bin/$(UI_THEME)
OBJDIR = obj/$(UI_THEME)

include ../../../ui.mk
include $(shell cedev-config --makefile)
