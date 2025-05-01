.PHONY: all clean

all: bin/pipeleak

bin/pipeleak: build/main.o build/program_runner.o build/argument_analyzer.o ../libpipeleak/lib/libpipeleak.a | bin
	gcc -std=c17 -Wall -Wextra -g build/main.o build/program_runner.o build/argument_analyzer.o -L../libpipeleak/lib -lpipeleak -o bin/pipeleak

build/main.o: include/program_runner.h src/main.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude -I../libpipeleak/include src/main.c -o build/main.o

build/program_runner.o: include/program_runner.h src/program_runner.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude -I../libpipeleak/include src/program_runner.c -o build/program_runner.o

build/argument_analyzer.o: include/argument_analyzer.h src/argument_analyzer.c | build
	gcc -std=c17 -Wall -Wextra -g -c -Iinclude -I../libpipeleak/include src/argument_analyzer.c -o build/argument_analyzer.o

lint:
	cpplint --filter=-build/include_subdir,-readability/casting,-build/header_guard \
		src/argument_analyzer.c src/main.c src/program_runner.c include/argument_analyzer.h include/program_runner.h

include ../common/makefile
