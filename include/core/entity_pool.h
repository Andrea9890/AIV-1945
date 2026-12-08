#pragma once

#include "aiv/aiv_array.h"

typedef struct EntityPool {
    AivArray items;
    AivArray active;
    int activeCount;
} EntityPool;

/**
 * @brief Creates a pool of fixed-size slots (all inactive)
 * @param capacity Number of slots
 * @param elementSize Size of one element
 * @return nullptr on invalid arguments or allocation failure
 */
EntityPool* EntityPoolCreate(int capacity, size_t elementSize);

/**
 * @brief Frees the pool and all its slots
 */
void EntityPoolDestroy(EntityPool* pool);

/**
 * @brief Activates the first free slot and zeroes it
 * @return nullptr if the pool is full
 */
void* EntityPoolGet(EntityPool* pool);

/**
 * @brief Marks the slot of an element as free
 * @param element Pointer returned by EntityPoolGet
 */
void EntityPoolRelease(EntityPool* pool, void* element);

/**
 * @brief Clears the pool slots
 */
void EntityPoolClear(EntityPool* pool);

/**
 * @brief Returns the number of slots
 */
int EntityPoolCapacity(const EntityPool* pool);

/**
 * @brief Checks if the slot at index is in use
 */
bool EntityPoolIsActive(const EntityPool* pool, int index);

/**
 * @brief Returns a pointer to the slot at index
 * @return nullptr if index is out of range
 */
void* EntityPoolAt(EntityPool* pool, int index);

/**
 * @brief Returns the number of slots in use
 */
int EntityPoolActiveCount(const EntityPool* pool);
