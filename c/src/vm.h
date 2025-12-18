#ifndef clox_vm_h
#define clox_vm_h

#include "chunk.h"

#define STACK_MAX 256

/**
 * \brief A struct outlining the VM
 *
 * \param chunk A pointer to a list of Chunk belonging to this VM
 * \param ip The VM instruction pointer
 * \param stack The VM stack
 * \param stack_top A pointer to the top of the VM stack
 */
typedef struct {
    Chunk *chunk;
    uint8_t *ip;
    Value stack[STACK_MAX];
    Value *stack_top;
} VM;

/**
 * \brief An enumeration of possible stage outcomes
 */
typedef enum {
    INTERPRET_OK,            //!< All OK, no errors
    INTERPRET_COMPILE_ERROR, //!< Compilation error
    INTERPRET_RUNTIME_ERROR, //!< Runtime error
} InterpretResult;

/**
 * \brief A function used to initialise the VM
 */
void init_VM(void);

/**
 * \brief A function used to free the VM after use
 */
void free_VM(void);

/**
 * \brief A function used to run code and returns a result
 *
 * \param source Source code to interpret
 *
 * \return A result; one of InterpretResult
 */
InterpretResult interpret(const char* source);

/**
 * \brief A function used to add something to the VM stack
 *
 * \param value The value to add to the stack
 */
void push(Value value);

/**
 * \brief A function used to pop something from the VM stack
 *
 * \return The value currently at the top of the stack
 */
Value pop(void);

#endif
