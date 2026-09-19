TARGET = bin/ynote

HEADERS = include/*.h
SRCS = src/*.c

STD = c89
INCLUDE = -I include
FLAGS = -std=$(STD) $(INCLUDE)

$(TARGET): $(SRCS) $(HEADERS)
	mkdir -p bin
	cc $(FLAGS) $(SRCS) -o $@
