#include <stdio.h>

#include "memory.h"
#include "value.h"

void init_value_array(ValueArray *array) {
  array->values = NULL;
  array->capacity = 0;
  array->count = 0;
}

void free_value_array(ValueArray *array) {
  // Free the array of all values
  FREE_ARRAY(Value, array->values, array->capacity);
  // And re-initialise it as empty
  init_value_array(array);
}

void write_value_array(ValueArray *array, Value value) {
  // If the array is already at capacity;
  if (array->capacity < array->count + 1) {
    // We must first increase the available space
    int oldCapacity = array->capacity;
    array->capacity = GROW_CAPACITY(oldCapacity);
    array->values = GROW_ARRAY(Value, array->values, oldCapacity, array->capacity);
  }

  // And then we can add the value
  array->values[array->count] = value;
  // And increase the count
  array->count++;
}

void print_value(Value value) {
  printf("%g", value);
}
