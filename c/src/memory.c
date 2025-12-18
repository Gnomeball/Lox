#include <stdlib.h>

#include "memory.h"

void *reallocate(void *pointer, size_t old_size, size_t new_size) {
  // If we are reducing the size of this array to zero;
  if (0 == new_size) {
    // we must free the pointer, and return null
    free(pointer);
    return NULL;
  }

  // Else, reallocate a new array of the desired size
  void *result = realloc(pointer, new_size);
  // If realloc fails for whatever reason, we exit
  if (result == NULL)
    exit(1);
  // Otherwise, we can return the pointer
  return result;
}
