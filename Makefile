OBJ := $(patsubst %.c, %.o, $(wildcard *.c))
Mp3 Tag Reader.exe : $(OBJ)
	gcc -o $@ $^
clean:
	rm *.exe *.o