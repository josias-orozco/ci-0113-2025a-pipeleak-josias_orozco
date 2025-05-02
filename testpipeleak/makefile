.PHONY: all clean

all: bin/testpipeleak

bin/testpipeleak: build/testpipeleak.o ../libpipeleak/lib/libpipeleak.a | bin
	gcc -std=c17 -Wall -Wextra -g build/testpipeleak.o -L../libpipeleak/lib -lpipeleak -o bin/testpipeleak

build/testpipeleak.o: src/testpipeleak.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude -I../libpipeleak/include src/testpipeleak.c -o build/testpipeleak.o

test: bin/testpipeleak
	./bin/testpipeleak

lint:
	cpplint --filter=-build/include_subdir,-readability/casting,-build/header_guard src/testpipeleak.c

include ../common/makefile
