# коментарий 
#hello example makefile 

hello: main.o libhello.so
	gcc -o hello main.o -L. -lhello -Wl,-rpath,.
#	rm -f *.o

main.o: main.c
	gcc main.c -c

libhello.so : hello.o goodbye.o
	gcc -shared -o libhello.so hello.o goodbye.o 

hello.o: ../library/static/hello.c
	gcc -I../library/static -c ../library/static/hello.c -fPIC

goodbye.o: ../library/static/goodbye.c
	gcc -I../library/static -c ../library/static/goodbye.c -fPIC


clean: 
	rm -f *.o *so hello