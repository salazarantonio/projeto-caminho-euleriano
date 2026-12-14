CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -O2

ifeq ($(OS),Windows_NT)
EXEEXT = .exe
endif

all: euler$(EXEEXT)

euler$(EXEEXT): main.c grafo.c pilha.c grafo.h pilha.h
	$(CC) $(CFLAGS) main.c grafo.c pilha.c -o $@

testar$(EXEEXT): testes/verificar.c grafo.c pilha.c grafo.h pilha.h
	$(CC) $(CFLAGS) testes/verificar.c grafo.c pilha.c -o $@

run: euler$(EXEEXT)
	./euler$(EXEEXT) exemplos/bairro.txt

test: testar$(EXEEXT)
	./testar$(EXEEXT)

clean:
	rm -f euler$(EXEEXT) testar$(EXEEXT)

.PHONY: all run test clean
