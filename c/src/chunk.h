#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"
#include "value.h"

/**
 * \brief Enum of all currently supported OpCodes
 */
typedef enum {
  // Values
  OP_CONSTANT, //!< Any constant numeric value
  OP_TRUE,     //!< Boolean value: true
  OP_FALSE,    //!< Boolean value: false
  OP_NIL,      //!< Null value: nil
  // Comparison Operators
  OP_EQUAL_EQUAL,   //!< ==
  OP_BANG_EQUAL,    //!< !=
  OP_GREATER,       //!< >
  OP_GREATER_EQUAL, //!< >=
  OP_LESS,          //!< <
  OP_LESS_EQUAL,    //!< <=
  // Unary Operators
  OP_NEGATE, //!< Unary negation operator; -
  OP_NOT,    //!< Unary not operator, !
  // OP_DECREMENT, //!< Unary decrement operator; --
  // OP_INCREMENT, //!< Unary increment operator; ++
  // Binary Operators
  OP_ADD,      //!< Binary addition operator; +
  OP_SUBTRACT, //!< Binary subtraction operator; -
  OP_MULTIPLY, //!< Binary multiplication operator; *
  OP_DIVIDE,   //!< Binary division operator; /
  // Keywords
  OP_RETURN, //!< Return keyword; return
} OpCode;

/**
 * \brief Structure detailing the internal state of a Chunk
 */
typedef struct {
    int count;            //!< The number of Bytes currently stored in the Chunk
    int capacity;         //!< The total capacity for Bytes in the Chunk
    uint8_t *code;        //!< A list of the Byte OpCodes in the Chunk
    int *lines;           //!< A list of the lines each Byte appears on in the Chunk
    ValueArray constants; //!< The pool of constants used in the Chunk
} Chunk;

/**
 * \brief A function used to initialise a new Chunk
 *
 * \param chunk A pointer to the Chunk to initialise
 */
void init_chunk(Chunk *chunk);

/**
 * \brief A function used to free up the memory used by a Chunk
 *
 * \param chunk The Chunk to free
 */
void free_chunk(Chunk *chunk);

/**
 * \brief A function used to write a new Byte to a Chunk
 *
 * \param chunk A pointer to the Chunk to write the Byte into
 * \param byte The Byte to write into the Chunk
 * \param line The line number this Byte exists upon, used for error reporting
 */
void write_chunk(Chunk *chunk, uint8_t byte, int line);

/**
 * \brief A function used to add a constant to the value array within a Chunk
 *
 * \param chunk The Chunk containing the ValueArray to add the constant to
 * \param value The value of the constant to add to the ValueArray
 *
 * \return The index of the constant
 */
int add_constant(Chunk *chunk, Value value);

#endif
