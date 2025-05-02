.PHONY: all clean doc

all: lib/libpipeleak.a doc

build/validate.o: include/validate.h src/validate.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/validate.c -o build/validate.o

build/convert.o: include/convert.h src/convert.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/convert.c -o build/convert.o

build/common.o: include/common.h src/common.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude src/common.c -o build/common.o

lib/libpipeleak.a: build/validate.o build/convert.o build/common.o | lib
	ar rcs lib/libpipeleak.a build/validate.o build/convert.o build/common.o

lint:
	cpplint --filter=-build/include_subdir,-readability/casting,-build/header_guard \
		src/common.c src/convert.c src/validate.c include/common.h include/validate.h \
		include/convert.h

doc:
	doxygen doxyfile

build:
	mkdir -p build

bin:
	mkdir -p bin

lib:
	mkdir -p lib

clean:
	rm -rf build bin doc

