
CC = gcc
CFLAGS = -Wall -Wextra -g

OBJECTS = pictures.o pixels.o filename.o lut.o main.o
IMAGE_DIR = images

projet: $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS)


%.o: %.c %.h  #on compile les fichiers .c en .o
	$(CC) $(CFLAGS) -c $< -o $@


main.o: main.c pictures.h
	$(CC) $(CFLAGS) -c main.c -o main.o


clean: #on nettoie les fichier .o et les images crées qui sont dans le repertoire images
	rm -f *.o projet 
	rm -f $(IMAGE_DIR)/* 
