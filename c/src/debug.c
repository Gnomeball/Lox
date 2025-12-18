#include <stdio.h>

#include "debug.h"
#include "value.h"

void disassemble_chunk(Chunk *chunk, const char *name) {
  // Print a little header for the Chunk
  printf("== %s ==\n", name);

  // And print it's contents
  for (int offset = 0; offset < chunk->count;) {
    offset = disassemble_instruction(chunk, offset);
  }
}

static int constant_instruction(const char *name, Chunk *chunk, int offset) {
  // Retrieve the location of the constant
  uint8_t constant = chunk->code[offset + 1];
  printf("%-16s %4d '", name, constant);
  print_value(chunk->constants.values[constant]);
  printf("'\n");
  return offset + 2;
}

static int simple_instruction(const char *name, int offset) {
  printf("%s\n", name);
  return offset + 1;
}

int disassemble_instruction(Chunk *chunk, int offset) {
  // Print the byte offset
  printf("%04d ", offset);

  // Print the line number
  if (offset > 0 && chunk->lines[offset] == chunk->lines[offset - 1]) {
    // If this line is the same as the previous one
    printf("   | ");
  } else {
    printf("%4d ", chunk->lines[offset]);
  }

  // Get the instruction, and call a function to print it
  uint8_t instruction = chunk->code[offset];
  switch (instruction) {
    case OP_CONSTANT:
      return constant_instruction("OP_CONSTANT", chunk, offset);
    case OP_TRUE:
      return simple_instruction("OP_TRUE", offset);
    case OP_FALSE:
      return simple_instruction("OP_FALSE", offset);
    case OP_NIL:
      return simple_instruction("OP_NIL", offset);

    case OP_EQUAL_EQUAL:
      return simple_instruction("OP_EQUAL_EQUAL", offset);
    case OP_BANG_EQUAL:
      return simple_instruction("OP_BANG_EQUAL", offset);

    case OP_GREATER:
      return simple_instruction("OP_GREATER", offset);
    case OP_GREATER_EQUAL:
      return simple_instruction("OP_GREATER_EQUAL", offset);
    case OP_LESS:
      return simple_instruction("OP_LESS", offset);
    case OP_LESS_EQUAL:
      return simple_instruction("OP_LESS_EQUAL", offset);

    case OP_NEGATE:
      return simple_instruction("OP_NEGATE", offset);
    case OP_NOT:
      return simple_instruction("OP_NOT", offset);
    case OP_ADD:
      return simple_instruction("OP_ADD", offset);
    case OP_SUBTRACT:
      return simple_instruction("OP_SUBTRACT", offset);
    case OP_MULTIPLY:
      return simple_instruction("OP_MULTIPLY", offset);
    case OP_DIVIDE:
      return simple_instruction("OP_DIVIDE", offset);
    case OP_RETURN:
      return simple_instruction("OP_RETURN", offset);
    default:
      printf("Unknown opcode %d\n", instruction);
      return offset + 1;
  }
}
