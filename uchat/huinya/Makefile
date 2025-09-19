CC = gcc
CFLAGS = -Wall -g `pkg-config --cflags gtk+-3.0` -Iinc
LDFLAGS = `pkg-config --libs gtk+-3.0` -lsqlite3

# Автоматично включає всі .c файли у папці src
SRC = $(wildcard src/*.c)
OUT = uchat

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) -o $(OUT) $(SRC) $(LDFLAGS)

clean:
	rm -f $(OUT)
