a.out:main.o create.o display.o search.o update.o common.o save.o
	gcc -o a.out main.o create.o display.o search.o update.o common.o save.o
main.o:main.c
	gcc -c main.c
create.o:create.c
	gcc -c create.c
display.o:display.c
	gcc -c display.c
search.o:search.c
	gcc -c search.c
update.o:update.c
	gcc -c update.c
common.o:common.c
	gcc -c common.c
save.o:save.c
	gcc -c save.c
clean:
	rm -f *.o a.out