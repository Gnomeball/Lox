#ifndef clox_value_h
#define clox_value_h

#include "common.h"

typedef double Value;

typedef struct {
    int capacity;
    int count;
    Value *values;
} ValueArray;

/**
 * \brief A function to initialise a ValueArray
 *
 * \param array The array to initialise
 */
void init_value_array(ValueArray *array);

/**
 * \brief A function to free up a ValueArray
 *
 * \param array The array to free the memory of
 */
void free_value_array(ValueArray *array);

/**
 * \brief A function to write to a ValueArray
 *
 * \param array The array to write the Value into
 * \param value The Value to write into the array
 */
void write_value_array(ValueArray *array, Value value);

/**
 * \brief A function to print a value
 *
 * \param value The value to print; will be printed to stdout
 */
void print_value(Value value);

#endif
