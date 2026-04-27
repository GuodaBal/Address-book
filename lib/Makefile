BIN = linked_list
CFLAGS = -g -Wall
SRCS := $(wildcard *.c)
OBJECTS = $(SRCS:.c=.o)

all: $(BIN).so

$(BIN).so: $(OBJECTS)
	$(CC) $^ -o lib$@ -shared -lm

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

.PHONY: clean all

clean:
	rm -f $(OBJECTS) lib$(BIN).so