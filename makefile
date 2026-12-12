add.exe: main.o validation.o file.o contact.o
	gcc -o add.exe main.o validation.o file.o contact.o
main.o:main.c
	gcc -c main.c
validation.o:validation.c
	gcc -c validation.c
file.o:file.c
	gcc -c file.c
contact.o:contact.c
	gcc -c contact.c
clean:
	rm *.exe *.o 