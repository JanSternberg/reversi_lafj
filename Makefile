TARGET = sysprak-client


# # TODO: Weitere C-Dateien hinzufügen, sobald die Module der anderen fertig sind.
SRC = main.c config.c

# zugehörige Objektdateien
OBJ = $(SRC:.c=.o)

# Programm erstellen
all: $(OBJ)
	gcc $(OBJ) -o $(TARGET)
	@echo "Compiling successful! Start with ./$(TARGET)"

# C-Dateien zu Objektdateien kompilieren
%.o: %.c
	gcc -Wall -Wextra -Werror -c $< -o $@



# erzeugte Dateien löschen
clean:
	rm -f $(TARGET) *.o