#ifndef clox_memory_h
#define clox_memory_h

#include "common.h"

/**
 * \brief A macro used to increase the capacity value of an array,
 * resolves to 8 if the capacity is less than 8,
 * otherwise resolves to double the initial value
 *
 * \param capacity The previous capacity of the array
 */
#define GROW_CAPACITY(capacity) \
  ((capacity) < 8 ? 8 : (capacity) * 2)

/**
 * \brief Used to increase the size of an array
 *
 * \param type The type contained within this array, to determine the size needed to grow by
 * \param pointer A pointer to the array
 * \param old_count The previous size of the array
 * \param new_count The desired new size of the array
 */
#define GROW_ARRAY(type, pointer, old_count, new_count) \
  (type *)reallocate(pointer, sizeof(type) * (old_count), sizeof(type) * (new_count))

/**
 * \brief Used to free the contents of an array
 *
 * \param type The type contained within this array, to determine the size needed to free
 * \param pointer A pointer to the array
 * \param old_count The previous size of the array
 */
#define FREE_ARRAY(type, pointer, old_count) \
  reallocate(pointer, sizeof(type) * (old_count), 0)

/**
 * \brief A function used to reallocate the memory used by an array
 *
 * \param pointer A pointer to the current array
 * \param old_size The previous size of the array
 * \param new_size The desired new size of the array
 *
 * \return A pointer to the new array, or NULL if it either fails, or is now empty
 */
void *reallocate(void *pointer, size_t old_size, size_t new_size);

#endif
