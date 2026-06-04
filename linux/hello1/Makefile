# коментарий 
#hello example makefile 

hello: main.o libhello.a
	gcc -o hello main.o -L. -lhello

main.o: main.c
	gcc main.c -c

libhello.a : hello.o goodbye.o
	ar cr libhello.a hello.o goodbye.o

hello.o: ../library/static/hello.c
	gcc -I../library/static -c ../library/static/hello.c 

goodbye.o: ../library/static/goodbye.c
	gcc -I../library/static -c ../library/static/goodbye.c 


clean: 
	rm -f *.o *a hello