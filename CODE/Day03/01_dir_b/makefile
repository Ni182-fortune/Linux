add.o: add.c
	gcc -c add.c -o add.o
printf.o: printf.c
	gcc -c printf.c -o printf.o
multiply.o: multiply.c
	gcc -c multiply.c -o multiply.o
main.o: main.c
	gcc -c main.c -o main.o

OUT := main
OBJS := main.o printf.o add.o multiply.o
COM_OP := -g -Wall
CC := gcc
$(OUT):$(OBJS)
	$(CC) $^ -o $@



