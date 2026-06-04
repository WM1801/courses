all: makelog2 makelog pipes printns typeclient typeserver pipes2

pipes2: pipes2.c
	gcc pipes2.c -o pipes2

makelog2: makelog2.c
	gcc makelog2.c -o makelog2	

makelog:
	gcc makelog.c -o makelog
pipes:
	gcc pipes.c -o pipes
printns:
	gcc printns.c -o printns
typeclient:
	gcc typeclient.c -o typeclient
typeserver:
	gcc typeserver.c -o typeserver
install:
	cp makelog ~/bin
	cp pipes ~/bin
	cp printns ~/bin
	cp typeclient ~/bin
	cp typeserver ~/bin
clean:
	 rm -f *.o   
	 rm -f makelog pipes printns typeclient typeserver
	 rm -f *~
