
CC = gcc
CFLAGS = -Wall -Wextra -g
OBJ = song.o album.o playlist.o log.o main.o 
TARGET = CUnplugged
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

song.o: song.c song.h
	$(CC) $(CFLAGS) -c song.c

album.o: album.c album.h song.h
	$(CC) $(CFLAGS) -c album.c

playlist.o: playlist.c playlist.h song.h
	$(CC) $(CFLAGS) -c playlist.c

log.o: log.c log.h
	$(CC) $(CFLAGS) -c log.c

main.o: main.c log.c song.h album.h playlist.h
	$(CC) $(CFLAGS) -c main.c

clean:
	rm -f $(OBJ) $(TARGET)