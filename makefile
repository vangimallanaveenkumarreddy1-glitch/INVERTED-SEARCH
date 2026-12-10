./a.out	: main.o check.o fun.o
	 gcc main.o check.o fun.o
main.o: main.c
	gcc -c main.c
check.o: check.c
	gcc -c check.c
fun.o: fun.c
	gcc -c fun.c