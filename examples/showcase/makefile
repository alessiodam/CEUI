NAME = CEUITOUR
DESCRIPTION = "CEUI tour"
COMPRESSED = NO
ARCHIVED = NO

CFLAGS = -Wall -Wextra -Oz -DUI_SLOTS=20
EXTRA_LDFLAGS += --no-warn-execstack
EXTRA_PRE_LDFLAGS += --no-warn-execstack

UI_THEME = none
include ../../ui.mk
include $(shell cedev-config --makefile)

