CC = gcc
FLEX = flex
BISON = bison
CFLAGS = -std=c11 -Wall -Wextra -g
BISONFLAGS = -Wall -Werror

ifeq ($(OS),Windows_NT)
EXEEXT = .exe
endif

.PHONY: all test
all: build/eduscript$(EXEEXT)

test: all
	sh tests/run_tests.sh

build/eduscript$(EXEEXT): build/eduscript.tab.c build/lex.yy.c src/student.c src/main.c src/student.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -Isrc -Ibuild $(filter %.c,$^) $(LDFLAGS) $(LDLIBS) -o $@

build/eduscript.tab.c build/eduscript.tab.h &: src/eduscript.y | build
	$(BISON) $(BISONFLAGS) -d -o build/eduscript.tab.c $<

build/lex.yy.c: src/eduscript.l build/eduscript.tab.h | build
	$(FLEX) -o $@ $<

build:
	mkdir -p build
