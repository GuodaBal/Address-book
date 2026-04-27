BIN = addressbook
LIBPATH = ../$(LIB)
LIBFLAGSOBJ = -L$(LIBPATH) -I$(LIBPATH)
LIBFLAGSBIN = $(LIBFLAGSOBJ) $(addprefix -l,$(LIBS)) -Wl,-rpath=$(LIB)
CFLAGS = -g -Wall
SRCS := $(wildcard *.c)
OBJECTS = $(SRCS:.c=.o)

all: $(BIN)

$(BIN): $(OBJECTS)
	$(CC) $(LIBFLAGSBIN) $^ -o $@ -l$(LIBS)

%.o: %.c
	$(CC) $(LIBFLAGSOBJ) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

.PHONY: clean all

clean:
	rm -f $(OBJECTS) $(BIN)