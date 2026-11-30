#pragma once

#include <stddef.h>

typedef struct AivArray
{
    void* items;
    size_t count;
    size_t capacity;
    size_t itemSize;
} AivArray;

/**
 * @brief Initializes an empty array
 * @return false on allocation failure
 */
bool AivArrayInit(AivArray* array, size_t itemSize, size_t initialCapacity);

/**
 * @brief Frees the buffer and zeroes the struct
 */
void AivArrayDeinit(AivArray* array);

/**
 * @brief Grows the capacity to at least capacity items
 * @return false on allocation failure
 */
bool AivArrayReserve(AivArray* array, size_t capacity);

/**
 * @brief Copies item to the end, doubling the capacity when full
 * @return false on allocation failure
 */
bool AivArrayPush(AivArray* array, const void* item);

/**
 * @brief Returns a pointer to the item at index
 */
void* AivArrayAt(const AivArray* array, size_t index);

/**
 * @brief Removes the item at index and shifts the following items down
 */
void AivArrayRemoveAt(AivArray* array, size_t index);

/**
 * @brief Sets count to 0
 */
void AivArrayClear(AivArray* array);

/**
 * @brief Sorting function
 */
void AivArraySort(AivArray* array, int (*compare)(const void* a, const void* b));
