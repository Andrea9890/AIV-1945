#include "core/entity_pool.h"
#include "aiv/aiv_array.h"
#include "raylib/raylib.h"
#include <stdlib.h>

EntityPool* EntityPoolCreate(int capacity, size_t elementSize)
{
    if (capacity <= 0 || elementSize == 0)
    {
        TraceLog(LOG_ERROR, "ENTITY_POOL: invalid capacity %d or element size %zu", capacity, elementSize);
        return nullptr;
    }

    EntityPool* pool = malloc(sizeof(EntityPool));
    if (pool == nullptr) return nullptr;

    pool->activeCount = 0;

    bool items = AivArrayInit(&pool->items, elementSize, (size_t)capacity);
    bool actives = AivArrayInit(&pool->active, sizeof(bool), (size_t)capacity);
    void* emptyElement = calloc(1, elementSize);

    if (!items || !actives || emptyElement == nullptr)
    {
        free(emptyElement);
        EntityPoolDestroy(pool);
        return nullptr;
    }

    bool inactive = false;
    for (int i = 0; i < capacity; i++)
    {
        AivArrayPush(&pool->items, emptyElement);
        AivArrayPush(&pool->active, &inactive);
    }

    free(emptyElement);
    return pool;
}

void EntityPoolDestroy(EntityPool* pool)
{
    if (pool == nullptr) return;

    AivArrayDeinit(&pool->items);
    AivArrayDeinit(&pool->active);
    free(pool);
}

void* EntityPoolGet(EntityPool* pool)
{
    if (pool->activeCount == EntityPoolCapacity(pool)) return nullptr;

    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        bool* active = AivArrayAt(&pool->active, (size_t)i);
        if (*active) continue;

        *active = true;
        pool->activeCount++;

        char* element = AivArrayAt(&pool->items, (size_t)i);
        for (size_t j = 0; j < pool->items.itemSize; j++)
        {
            element[j] = 0;
        }
        return element;
    }

    return nullptr;
}

void EntityPoolRelease(EntityPool* pool, void* element)
{
    if (element == nullptr) return;

    char* first = pool->items.items;
    char* last = first + (pool->items.count - 1) * pool->items.itemSize;
    char* slot = element;

    if (slot < first || slot > last)
    {
        TraceLog(LOG_ERROR, "ENTITY_POOL: element does not belong to the pool");
        return;
    }

    size_t offset = slot - first;
    if (offset % pool->items.itemSize != 0)
    {
        TraceLog(LOG_ERROR, "ENTITY_POOL: element is not the start of a slot");
        return;
    }

    size_t index = offset / pool->items.itemSize;
    bool* active = AivArrayAt(&pool->active, index);
    if (!*active)
    {
        TraceLog(LOG_ERROR, "ENTITY_POOL: slot %zu released twice", index);
        return;
    }

    *active = false;
    pool->activeCount--;
}

void EntityPoolClear(EntityPool* pool)
{
    if (pool == nullptr) return;

    for (int i = 0; i < EntityPoolCapacity(pool); i++)
    {
        bool* active = AivArrayAt(&pool->active, (size_t)i);
        *active = false;
    }
    pool->activeCount = 0;
}

int EntityPoolCapacity(const EntityPool* pool)
{
    return (int)pool->items.count;
}

bool EntityPoolIsActive(const EntityPool* pool, int index)
{
    if (index < 0 || index >= EntityPoolCapacity(pool)) return false;

    bool* active = AivArrayAt(&pool->active, (size_t)index);
    return *active;
}

void* EntityPoolAt(EntityPool* pool, int index)
{
    if (index < 0 || index >= EntityPoolCapacity(pool))
    {
        TraceLog(LOG_ERROR, "ENTITY_POOL: index %d out of range (capacity %d)", index, EntityPoolCapacity(pool));
        return nullptr;
    }

    return AivArrayAt(&pool->items, (size_t)index);
}

int EntityPoolActiveCount(const EntityPool* pool)
{
    return pool->activeCount;
}
