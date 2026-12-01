SRC := $(wildcard *.cc)
EXECUTABLES := $(SRC:.cc=.x)

all: $(EXECUTABLES)

%.x: %.cc
	g++ -std=c++23 -O3 -o $@ $<

clean:
	rm -f *.x

.PHONY: all clean