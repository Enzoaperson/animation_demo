#Thank U Lynx. I cobbled this together from your Makefile on micro_doom <3 
CC=gcc
LIBS=-lncurses
OUT=ani_demo

main: ./src/main.c
	mkdir -p ./build
	$(CC) ./src/main.c -o ./build/$(OUT) $(LIBS)
	cp ./src/*.data ./build/
love:
	@echo not war

