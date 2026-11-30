TARGET = sysprak-client


# alle C-Dateien
SRC = main.c

# zugehörige Objektdateien
OBJ = $(SRC:.c=.o)

# Programm erstellen
all: $(OBJ)
	gcc $(OBJ) -o $(TARGET)
	@echo "Compiling successful! Start with ./$(TARGET)"

# main.c kompilieren
main.o: main.c 
	gcc -Wall -Wextra -Werror -c main.c



# erzeugte Dateien löschen
clean:
	rm -f $(TARGET) *.o