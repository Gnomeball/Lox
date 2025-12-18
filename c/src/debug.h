#ifndef clox_debug_h
#define clox_debug_h

#include "chunk.h"

// #define DEBUG_PRINT_CODE
#define DEBUG_TRACE_EXECUTION

/**
 * \brief A function used to disassemble a Chunk; the Chunk will be printed to stdout
 *
 * \param chunk The Chunk to disassemble
 * \param name A label given to the Chunk when printed
 */
void disassemble_chunk(Chunk *chunk, const char *name);

/**
 * \brief A function used to disassemble a byte instruction
 *
 * \param chunk The Chunk containing this instruction
 * \param offset The offset at which the instruction is found
 *
 * \return The integer offset for the data held within the instruction
 */
int disassemble_instruction(Chunk *chunk, int offset);

#endif
