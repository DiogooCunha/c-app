CC = gcc
CFLAGS = -Iinclude -Wall -Wextra

SRC = src/main.c src/contact.c src/agenda.c
OBJ = $(SRC:.c=.o)

TEST_SRC = tests/test_contact.c src/contact.c src/agenda.c
TEST_BIN = tests/test_contact

all: app
	./app

app: $(OBJ)
	$(CC) $(OBJ) -o app

# Builds without src/main.c (Windows-only UI), so it runs on any platform
test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(TEST_SRC) include/contact.h include/agenda.h
	$(CC) $(CFLAGS) $(TEST_SRC) -o $(TEST_BIN)

.PHONY: all test clean

clean:
	rm -f $(OBJ) app $(TEST_BIN)
