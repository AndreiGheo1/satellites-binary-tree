# GHEORGHITA Andrei - grupa 313 CA
CC=gcc

CFLAGS=-Wall -Wextra -std=c99

TARGETS=tema2

build: $(TARGETS)

tema2: tema2.c 
	$(CC) $(CFLAGS) tema2.c -o tema2

run: tema2
	./$(TARGETS)

pack:
	zip -FSr Gheorghita_Andrei_313CA_Tema2.zip README Makefile *.c *.h

clean:
	rm -f $(TARGETS)

.PHONY: pack clean