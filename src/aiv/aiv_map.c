#include "aiv/aiv_map.h"
#include "raylib/raylib.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct AivMapNode
{
    void* key;
    size_t keySize;
    void* value;
    AivMapNode* next;
};

static size_t Hash(const void* key, size_t keySize)
{
    const uint8_t* bytes = key;
    size_t hash = 5381;

    for (size_t i = 0; i < keySize; i++)
    {
        hash = ((hash << 5) + hash) ^ bytes[i];
    }

    return hash;
}

bool AivMapInit(AivMap* map, size_t bucketCount)
{
    map->buckets = nullptr;
    map->bucketCount = 0;
    map->count = 0;

    if (bucketCount == 0)
    {
        TraceLog(LOG_ERROR, "AIV_MAP: bucketCount must be greater than 0");
        return false;
    }

    map->buckets = calloc(bucketCount, sizeof(AivMapNode*));
    if (map->buckets == nullptr) return false;

    map->bucketCount = bucketCount;
    return true;
}

void AivMapDeinit(AivMap* map)
{
    if (map == nullptr) return;

    for (size_t i = 0; i < map->bucketCount; i++)
    {
        AivMapNode* node = map->buckets[i];

        while (node != nullptr)
        {
            AivMapNode* next = node->next;
            free(node->key);
            free(node);
            node = next;
        }
    }

    free(map->buckets);
    map->buckets = nullptr;
    map->bucketCount = 0;
    map->count = 0;
}

bool AivMapPut(AivMap* map, const void* key, size_t keySize, void* value)
{
    if (map->bucketCount == 0)
    {
        TraceLog(LOG_ERROR, "AIV_MAP: map is not initialized");
        return false;
    }

    size_t index = Hash(key, keySize) % map->bucketCount;

    AivMapNode* node = map->buckets[index];
    AivMapNode* last = nullptr;

    while (node != nullptr)
    {
        if (node->keySize == keySize && memcmp(node->key, key, keySize) == 0)
        {
            node->value = value;
            return true;
        }

        last = node;
        node = node->next;
    }

    AivMapNode* newNode = malloc(sizeof(AivMapNode));
    if (newNode == nullptr) return false;

    newNode->key = malloc(keySize);
    if (newNode->key == nullptr)
    {
        free(newNode);
        return false;
    }

    memcpy(newNode->key, key, keySize);
    newNode->keySize = keySize;
    newNode->value = value;
    newNode->next = nullptr;

    if (last == nullptr)
    {
        map->buckets[index] = newNode;
    }
    else
    {
        last->next = newNode;
    }

    map->count++;
    return true;
}

void* AivMapGet(const AivMap* map, const void* key, size_t keySize)
{
    if (map->bucketCount == 0)
    {
        TraceLog(LOG_ERROR, "AIV_MAP: map is not initialized");
        return nullptr;
    }

    size_t index = Hash(key, keySize) % map->bucketCount;
    AivMapNode* node = map->buckets[index];

    while (node != nullptr)
    {
        if (node->keySize == keySize && memcmp(node->key, key, keySize) == 0)
        {
            return node->value;
        }

        node = node->next;
    }

    return nullptr;
}

bool AivMapRemove(AivMap* map, const void* key, size_t keySize)
{
    if (map->bucketCount == 0)
    {
        TraceLog(LOG_ERROR, "AIV_MAP: map is not initialized");
        return false;
    }

    size_t index = Hash(key, keySize) % map->bucketCount;
    AivMapNode* node = map->buckets[index];
    AivMapNode* previous = nullptr;

    while (node != nullptr)
    {
        if (node->keySize == keySize && memcmp(node->key, key, keySize) == 0)
        {
            if (previous == nullptr)
            {
                map->buckets[index] = node->next;
            }
            else
            {
                previous->next = node->next;
            }

            free(node->key);
            free(node);
            map->count--;
            return true;
        }

        previous = node;
        node = node->next;
    }

    return false;
}

size_t AivMapCount(const AivMap* map)
{
    return map->count;
}
