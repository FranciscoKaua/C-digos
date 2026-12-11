CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
TARGET = programa

OBJ = src/main.o \
      src/Matriz.o \
      src/Lista.o \
      src/bfs.o \
      src/Pesado.o \
      src/Coloracao.o

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET) -lm

src/main.o: src/main.c
	$(CC) $(CFLAGS) -c src/main.c -o src/main.o

src/Matriz.o: src/Matriz.c include/Matriz.h
	$(CC) $(CFLAGS) -c src/Matriz.c -o src/Matriz.o

src/Lista.o: src/Lista.c include/Lista.h
	$(CC) $(CFLAGS) -c src/Lista.c -o src/Lista.o

src/bfs.o: src/bfs.c include/bfs.h include/Matriz.h include/Lista.h
	$(CC) $(CFLAGS) -c src/bfs.c -o src/bfs.o

src/Pesado.o: src/Pesado.c include/Pesado.h
	$(CC) $(CFLAGS) -c src/Pesado.c -o src/Pesado.o

src/Coloracao.o: src/Coloracao.c include/Coloracao.h include/Lista.h
	$(CC) $(CFLAGS) -c src/Coloracao.c -o src/Coloracao.o

teste_coloracao: src/teste_coloracao.c src/Lista.c src/Coloracao.c
	$(CC) $(CFLAGS) src/teste_coloracao.c src/Lista.c src/Coloracao.c -o teste_coloracao

clean:
	rm -f $(OBJ) $(TARGET) teste_coloracao

.PHONY: clean teste_coloracao
