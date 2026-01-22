EXEC = tema2

CC = gcc
CFLAGS = -Wall -Wextra -std=c99

SRC = main.c functions.c
OBJ = $(SRC:.c=.o)

build: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(EXEC) *.o
