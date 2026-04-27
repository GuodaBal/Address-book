BIN = addressbook
SUBDIRS = lib src
export LIB = lib
export LIBS = linked_list

all: $(SUBDIRS) finish

finish:
	mv src/$(BIN) ./$(BIN)

$(SUBDIRS):
	cd $@ && $(MAKE)

.PHONY: clean all $(SUBDIRS)

clean:
	for s in $(SUBDIRS); do make -C $$s clean; done
	rm -f $(BIN)