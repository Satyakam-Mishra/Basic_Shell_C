CC = gcc
CFLAGS = -Wall -Wextra -std=c11

TARGET = 24110318
SRC = 24110318.c

PREFIX = $(HOME)/.local
BINDIR = $(PREFIX)/bin

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

install: $(TARGET)
	mkdir -p $(BINDIR)
	cp $(TARGET) $(BINDIR)/$(TARGET)

clean:
	rm -f $(TARGET)