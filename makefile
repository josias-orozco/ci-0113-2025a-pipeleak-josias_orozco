.PHONY: all libpipeleak pipeleak testpipeleak clean

all: libpipeleak pipeleak testpipeleak

libpipeleak:
	make -C ./libpipeleak

pipeleak:
	make -C ./pipeleak

testpipeleak:
	make -C ./testpipeleak

clean:
	make -C libpipeleak clean
	make -C pipeleak clean
	make -C testpipeleak clean
