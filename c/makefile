CC = clang
CCFLAGS = -Wundef -Wextra -Wall -Wpedantic -MP

SRC = src
OBJ = obj
BIN = bin
DOCS = docs

PROGRAM = lox

SOURCES = $(basename $(notdir $(shell find $(SRC) -name *.c)))
OBJECTS = $(addprefix $(OBJ)/, $(addsuffix .o, $(SOURCES)))
# DEPENDS := $(OBJCTS:.o=.d)

TARGET = $(BIN)/$(PROGRAM)

# Compilation

all: directories $(PROGRAM)

$(OBJ)/%.o: $(SRC)/%.c
	${CC} ${CCFLAGS} -c $< -o $@

$(PROGRAM): $(OBJECTS)
	$(CC) ${CCFLAGS} $(OBJECTS) -o $(TARGET)

# Debug

debug: CCFLAGS += -g
debug: all

# Documentation

docs: clean-docs
	doxygen Doxyfile

# Set up

directories:
	mkdir -p $(OBJ) $(BIN)

# Clean up

clean:
	rm -rf $(OBJ) $(BIN)

clean-docs:
	rm -rf $(DOCS)

# Misc

# -include $(DEPENDS)

remake: clean all

.PHONY: clean clean-docs
