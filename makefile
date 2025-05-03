.PHONY: all libpipeleak pipeleak testpipeleak lint clean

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

lint:
	make -C libpipeleak lint
	make -C pipeleak lint
	make -C testpipeleak lint

bbt-txt: libpipeleak pipeleak
	@for dir in pipeleak/tests/level*/; do \
		file=$${dir}input.txt; \
		echo "Running $$file..."; \
		echo "Validating output...\n"; \
		./pipeleak/bin/pipeleak validate -it $$file; \
		echo "\n"; \
	done

bbt-bin: libpipeleak pipeleak
		@for dir in pipeleak/tests/level*/; do \
		file=$${dir}input.bin; \
		echo "Running $$file..."; \
		echo "Validating output...\n"; \
		./pipeleak/bin/pipeleak validate -ib $$file; \
		echo "\n"; \
	done

unittest: all
	@echo "---Pruebas Unitarias---"
	cd ./testpipeleak/bin && ./testpipeleak
	@echo "\n---Fin de las pruebas---\n"