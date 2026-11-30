#pragma once

#include <stddef.h>

typedef struct AivMapNode AivMapNode;

typedef struct AivMap
{
    AivMapNode** buckets;
    size_t bucketCount;
    size_t count;
} AivMap;

/**
 * @brief Initializes an empty map with bucketCount buckets
 * @return false on allocation failure
 */
bool AivMapInit(AivMap* map, size_t bucketCount);

/**
 * @brief Frees buckets, nodes and key and zeroes the struct
 */
void AivMapDeinit(AivMap* map);

/**
 * @brief Inserts key with value or updates the value if key is already present
 * @return false on allocation failure
 */
bool AivMapPut(AivMap* map, const void* key, size_t keySize, void* value);

/**
 * @brief Returns the value for key or nullptr if key is missing
 */
void* AivMapGet(const AivMap* map, const void* key, size_t keySize);

/**
 * @brief Removes key and frees its copy
 * @return false if key is missing
 */
bool AivMapRemove(AivMap* map, const void* key, size_t keySize);

/**
 * @brief Returns the number of keys
 */
size_t AivMapCount(const AivMap* map);
