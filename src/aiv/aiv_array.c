#include "aiv/aiv_array.h"
#include "raylib/raylib.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

bool AivArrayInit(AivArray* array, size_t itemSize, size_t initialCapacity)
{
    array->items = nullptr;
    array->count = 0;
    array->capacity = 0;
    array->itemSize = itemSize;

    if (initialCapacity == 0) return true;

    return AivArrayReserve(array, initialCapacity);
}

void AivArrayDeinit(AivArray* array)
{
    if (array == nullptr) return;

    free(array->items);
    array->items = nullptr;
    array->count = 0;
    array->capacity = 0;
    array->itemSize = 0;
}

bool AivArrayReserve(AivArray* array, size_t capacity)
{
    if (capacity <= array->capacity) return true;

    void* newItems = realloc(array->items, capacity * array->itemSize);
    if (newItems == nullptr) return false;

    array->items = newItems;
    array->capacity = capacity;
    return true;
}

bool AivArrayPush(AivArray* array, const void* item)
{
    if (array->count == array->capacity)
    {
        size_t newCapacity = array->capacity == 0 ? 8 : array->capacity * 2;
        if (!AivArrayReserve(array, newCapacity)) return false;
    }

    uint8_t* destination = (uint8_t*)array->items + array->count * array->itemSize;
    memcpy(destination, item, array->itemSize);
    array->count++;
    return true;
}

void* AivArrayAt(const AivArray* array, size_t index)
{
    if (index >= array->count)
    {
        TraceLog(LOG_ERROR, "AIV_ARRAY: index %zu out of range (count %zu)", index, array->count);
        return nullptr;
    }

    return (uint8_t*)array->items + index * array->itemSize;
}

void AivArrayRemoveAt(AivArray* array, size_t index)
{
    if (index >= array->count)
    {
        TraceLog(LOG_ERROR, "AIV_ARRAY: cannot remove index %zu (count %zu)", index, array->count);
        return;
    }

    uint8_t* destination = (uint8_t*)array->items + index * array->itemSize;
    uint8_t* source = destination + array->itemSize;
    size_t bytesAfter = (array->count - index - 1) * array->itemSize;

    memmove(destination, source, bytesAfter);
    array->count--;
}

void AivArrayClear(AivArray* array)
{
    array->count = 0;
}

void AivArraySort(AivArray* array, int (*compare)(const void* a, const void* b))
{
    void* temp = malloc(array->itemSize);
    if (temp == nullptr)
    {
        TraceLog(LOG_ERROR, "AIV_ARRAY: cannot allocate the sort buffer, array not sorted");
        return;
    }

    uint8_t* items = array->items;

    for (size_t i = 0; i < array->count; i++)
    {
        for (size_t j = i + 1; j < array->count; j++)
        {
            void* itemI = items + i * array->itemSize;
            void* itemJ = items + j * array->itemSize;

            if (compare(itemI, itemJ) > 0)
            {
                memcpy(temp, itemI, array->itemSize);
                memcpy(itemI, itemJ, array->itemSize);
                memcpy(itemJ, temp, array->itemSize);
            }
        }
    }

    free(temp);
}
