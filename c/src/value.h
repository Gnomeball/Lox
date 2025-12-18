#ifndef clox_value_h
#define clox_value_h

#include "common.h"

typedef enum {
  VAL_BOOL,
  VAL_NIL,
  VAL_NUMBER,
} ValueType;

/**
 * \brief A structure outlining a Value
 */
typedef struct {
    ValueType type; //!<  The ValueType of this Value
    union {
        bool boolean;
        double number;
    } as; //!< What type to read this Value as
} Value;

#define IS_BOOL(value) ((value).type == VAL_BOOL)
#define IS_NIL(value) ((value).type == VAL_NIL)
#define IS_NUMBER(value) ((value).type == VAL_NUMBER)

#define AS_BOOL(value) ((value).as.boolean)
#define AS_NUMBER(value) ((value).as.number)

#define BOOL_VAL(value) ((Value){ VAL_BOOL, { .boolean = value } })
#define NIL_VAL ((Value){ VAL_NIL, { .number = 0 } })
#define NUMBER_VAL(value) ((Value){ VAL_NUMBER, { .number = value } })

/**
 * \brief An array to hold our Value type
 */
typedef struct {
    int capacity;  //!< How many constants are currently stored in this array
    int count;     //!< The current capacity of this array; this is not constant
    Value *values; //!< A pointer to a list of Value contained within this array
} ValueArray;

bool values_equal(Value a, Value b);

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
