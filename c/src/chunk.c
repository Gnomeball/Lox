#include <stdlib.h>

#include "chunk.h"
#include "memory.h"

void init_chunk(Chunk *chunk) {
  chunk->count = 0;
  chunk->capacity = 0;
  chunk->code = NULL;
  chunk->lines = NULL;
  init_value_array(&chunk->constants);
}

void free_chunk(Chunk *chunk) {
  // Free the memory within the Chunk
  FREE_ARRAY(uint8_t, chunk->code, chunk->capacity);
  // Free the internal value array
  free_value_array(&chunk->constants);
  // Free the line number array
  FREE_ARRAY(int, chunk->lines, chunk->capacity);
  // And re-initialise it as empty
  init_chunk(chunk);
}

void write_chunk(Chunk *chunk, uint8_t byte, int line) {
  // If the chunk is already at capacity;
  if (chunk->capacity < chunk->count + 1) {
    // we must increase that capacity
    int oldCapacity = chunk->capacity;
    chunk->capacity = GROW_CAPACITY(oldCapacity);
    chunk->lines = GROW_ARRAY(int, chunk->lines, oldCapacity, chunk->capacity);
    chunk->code = GROW_ARRAY(uint8_t, chunk->code, oldCapacity, chunk->capacity);
  }

  // Write the byte to the Chunk
  chunk->code[chunk->count] = byte;
  chunk->lines[chunk->count] = line;
  // And increment the count
  chunk->count++;
}

int add_constant(Chunk *chunk, Value value) {
  write_value_array(&chunk->constants, value);
  // Return the index of the constant within this chunk's ValueArray
  return chunk->constants.count - 1;
}
