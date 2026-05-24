
CFLAGS = $(shell pkg-config --cflags allegro-5 allegro_main-5 allegro_primitives-5 allegro_font-5 allegro_ttf-5 allegro_image-5)
LIBS = $(shell pkg-config --libs allegro-5 allegro_main-5 allegro_primitives-5 allegro_font-5 allegro_ttf-5 allegro_image-5) -lm


my_game: main.o
	gcc -o my_game main.o $(LIBS)


main.o: main.c
	gcc $(CFLAGS) -c main.c


clean:
	rm -f main.o my_game