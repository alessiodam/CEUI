ROOT = ../..
HELLO = $(ROOT)/examples/hello/bin/HELLOUI
TOUR = $(ROOT)/examples/showcase/bin/CEUITOUR
THEMES = default dark classic contrast
APP_TOOLS = $(ROOT)/../vendor/app_tools/installer
APP_SPLIT = 65200
HELLO_MAX = 18000
TOUR_MAX = 50500
GALLERY_MAX = 40000

upper = $(shell echo $(1) | tr a-z A-Z)

define gallery
	$(MAKE) -C gallery UI_THEME=$(1)
	cp gallery/bin/$(1)/GALLERY.8xp bin/GALLERY_$(call upper,$(1)).8xp
	cp gallery/bin/$(1)/GALLERY.map bin/GALLERY_$(call upper,$(1)).map

endef

define app
	$(MAKE) -C $(ROOT)/examples/$(1) APPLICATION=YES BINDIR=bin/app OBJDIR=obj/app
	mkdir -p obj/$(3)
	cp -r $(APP_TOOLS)/src $(APP_TOOLS)/makefile obj/$(3)/
	$(MAKE) -C obj/$(3) NAME=$(3) APPVAR_PREFIX=$(4) EXTRA_LDFLAGS=--no-warn-execstack EXTRA_PRE_LDFLAGS=--no-warn-execstack
	cp obj/$(3)/bin/$(3).8xp bin/
	convbin --iformat 8ek --input $(ROOT)/examples/$(1)/bin/app/$(2).8ek --oformat 8xv-split --maxvarsize $(APP_SPLIT) --output bin/$(4).8xv --name $(4)

endef

define check_size
	@size=$$(wc -c < $(1)); echo "$(notdir $(1)) $$size bytes, budget $(2)"; \
	if [ $$size -gt $(2) ]; then echo "$(notdir $(1)) is over its budget of $(2) bytes"; exit 1; fi

endef

all:
	$(MAKE) -C $(ROOT)/examples/hello
	$(MAKE) -C $(ROOT)/examples/showcase
	mkdir -p bin
	cp $(HELLO).8xp $(HELLO).map $(TOUR).8xp $(TOUR).map bin/
	$(foreach theme,$(THEMES),$(call gallery,$(theme)))
	$(call app,hello,HELLOUI,HELLOINS,HELLOAP)
	$(call app,showcase,CEUITOUR,TOURINS,TOURAP)
	$(call check_size,bin/HELLOUI.8xp,$(HELLO_MAX))
	$(call check_size,bin/CEUITOUR.8xp,$(TOUR_MAX))
	$(foreach theme,$(THEMES),$(call check_size,bin/GALLERY_$(call upper,$(theme)).8xp,$(GALLERY_MAX)))

.PHONY: all
