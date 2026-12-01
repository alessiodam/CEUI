ROOT := ../..
CC := clang
CFLAGS := -std=c17 -Wall -Wextra -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -g
CPPFLAGS := -Ifake -I$(ROOT)/include -I$(ROOT) -I$(ROOT)/src
LIB := $(addprefix $(ROOT)/src/,core.c focus.c layout.c text.c glyphs.c) $(ROOT)/themes/default.c
TESTS := $(wildcard *.c)

run: host_test
	./host_test

host_test: $(LIB) $(TESTS) $(wildcard *.h fake/*.h fake/ti/*.h) $(ROOT)/src/internal.h $(wildcard $(ROOT)/include/*.h)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(LIB) $(TESTS)

.PHONY: run
