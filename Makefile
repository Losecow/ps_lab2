program: main.c function.c
	gcc -o program main.c function.c

clean:
	del /f program.exe *.o