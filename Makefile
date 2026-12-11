all : crashTech

main.o : main.c structures.h lecture.h year.h age.h crash.h
	gcc -o main.o -c main.c

lecture.o : lecture.c lecture.h structures.h
	gcc -o lecture.o -c lecture.c

year.o : year.c year.h lecture.h crash.h structures.h
	gcc -o year.o -c year.c

age.o : age.c age.h lecture.h structures.h
	gcc -o age.o -c age.c

crash.o : crash.c crash.h lecture.h structures.h
	gcc -o crash.o -c crash.c

crashTech : main.o lecture.o year.o age.o crash.o
	gcc *.o -o crashTech

clean :
	rm -f crashTech
	rm -f *.o
