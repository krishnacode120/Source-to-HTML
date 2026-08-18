CC=gcc
CFLAGS=-Wall -Wextra -std=c11
TARGET=source2html
OBJS=main.o parser.o source2html.o utils.o
all: $(TARGET)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)
main.o: main.c source2html.h
	$(CC) $(CFLAGS) -c main.c
parser.o: parser.c source2html.h
	$(CC) $(CFLAGS) -c parser.c
source2html.o: source2html.c source2html.h
	$(CC) $(CFLAGS) -c source2html.c
utils.o: utils.c source2html.h
	$(CC) $(CFLAGS) -c utils.c
clean:
	rm -f $(OBJS) $(TARGET) sample.c.html
