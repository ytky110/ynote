TARGET = bin/ynote

HEADERS = include/*.h
SRCS = src/*.c

STD = c89
INCLUDE = -I include
DEBUG = -g -O0
FLAGS = -std=$(STD) $(INCLUDE) $(DEBUG)

$(TARGET): $(SRCS) $(HEADERS)
	mkdir -p bin
	cc $(FLAGS) $(SRCS) -o $@

.PHONY: clean

clean:
	rm -fr bin
