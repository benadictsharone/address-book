# address.exe : main.o contact.o file.o
# 	gcc -o address.exe main.o contact.o file.o

# main.o : main.c
# 	gcc -c main.c

# file.o : file.c
# 	gcc -c file.c

# contact.o : contact.c
# 	gcc -c contact.c

# clean : 
# 	rm *.exe *.o

OBJ := $(patsubst %.c,%.o,$(wildcard *.c))
abook.exe : $(OBJ)
	gcc -o $@ $^
clean :
	rm *.exe *.o
