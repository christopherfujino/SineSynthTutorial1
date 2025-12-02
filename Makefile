.PHONY: build
build:
	make -C ./Builds/LinuxMakefile

.PHONY: clean
clean:
	make -C ./Builds/LinuxMakefile clean
