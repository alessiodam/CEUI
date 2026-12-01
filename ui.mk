ifndef CEUI
CEUI := $(patsubst %/,%,$(dir $(lastword $(MAKEFILE_LIST))))
endif
UI_THEME ?= default
CFLAGS ?= -Wall -Wextra -Oz
LTOFLAGS ?= $(filter-out -I%,$(CFLAGS))

override CFLAGS += -I$(CEUI)/include -I$(CEUI)
ifeq ($(APPLICATION),YES)
override CONVBIN = $(CEUI)/tools/convbin-app $(call NATIVEPATH,$(BIN)/convbin$(EXE_SUFFIX))
endif
EXTRA_CSOURCES += $(wildcard $(CEUI)/src/*.c)
EXTRA_USERHEADERS += $(wildcard $(CEUI)/include/*.h $(CEUI)/src/*.h $(CEUI)/themes/*.h)
ifneq ($(UI_THEME),none)
EXTRA_CSOURCES += $(CEUI)/themes/$(UI_THEME).c
EXTRA_USERHEADERS += $(CEUI)/themes/default.c
endif
