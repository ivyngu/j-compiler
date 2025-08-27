all: jc

jc: jc.o token.o translate.o
	gcc -g -Wall -std=c11 -o jc jc.o token.o translate.o

jc.o: jc.c translate.h
	gcc -g -Wall -std=c11 -c jc.c

translate.o: translate.c translate.h
	gcc -g -Wall -std=c11 -c translate.c

token.o: token.c token.h
	gcc -g -Wall -std=c11 -c token.c

clean:
	rm *.o jc
