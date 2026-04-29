background: main.o bg.o
	gcc main.o bg.o -o background -lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf

main.o: main.c bg.h
	gcc -c main.c

game.o: bg.c bg.h
	gcc -c bg.c
