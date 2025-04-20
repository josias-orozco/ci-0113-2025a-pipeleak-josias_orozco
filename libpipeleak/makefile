.PHONY: all 

all: build/test.o

build/test.o: include/validate.h src/validate.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/validate.c -o build/test.o

test: bin/read_test
	./bin/read_test

bin/read_test: build/test.o build/read_test.o | bin
	gcc build/test.o build/read_test.o -o bin/read_test

build/read_test.o: include/validate.h src/main.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/main.c -o build/read_test.o

build:
	mkdir -p build

bin:
	mkdir -p bin

clean:
	rm -rf bin build