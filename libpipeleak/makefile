.PHONY: all 

all: bin/read_test

build/validate.o: include/validate.h src/validate.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/validate.c -o build/validate.o

test: bin/read_test
	./bin/read_test

bin/read_test: build/validate.o build/common.o build/read_test.o | bin
	gcc build/validate.o build/common.o build/read_test.o -o bin/read_test

build/common.o: include/common.h src/common.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/common.c -o build/common.o

build/read_test.o: include/validate.h src/main.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/main.c -o build/read_test.o

build:
	mkdir -p build

bin:
	mkdir -p bin

clean:
	rm -rf bin build