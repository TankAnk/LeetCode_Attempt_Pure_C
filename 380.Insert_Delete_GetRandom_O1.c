#define MAP_CAPACITY 400009

typedef enum
{
  EMPTY,
  OCCUPIED,
  DELETED
} State;

typedef struct
{
  int val;
  size_t index; // Index of the value in the array inside struct RandomizedSet.
  State state;
} Entry;

typedef struct
{
  int *values;
  size_t size;
  size_t capacity;

  Entry *map;
} RandomizedSet;

size_t hash(int key)
{
  int idx = key % MAP_CAPACITY;

  if (idx < 0)
    idx += MAP_CAPACITY;

  return (size_t)idx;
}

RandomizedSet* randomizedSetCreate()
{
  RandomizedSet *obj = malloc(sizeof(*obj));

  obj->values = malloc(128 * sizeof(*obj->values));
  obj->size = 0;
  obj->capacity = 128;
  obj->map = calloc(MAP_CAPACITY, sizeof(*obj->map));

  srand((unsigned)time(NULL));

  return obj;
}

Entry *find(RandomizedSet *obj, int val)
{
  size_t idx = hash(val);

  for (size_t i = 0; i < MAP_CAPACITY; i++)
  {
    Entry *entry = &obj->map[idx];

    if (entry->state == EMPTY)
      return NULL;

    if (entry->state == OCCUPIED && entry->val == val)
      return entry;

    idx = (idx + 1) % MAP_CAPACITY;
  }

  return NULL;
}

bool mapInsert(RandomizedSet *obj, int val, size_t arr_idx)
{
  size_t idx = hash(val);
  // Remember the first DELETED slot encountered.
  Entry *first_deleted = NULL;

  for (size_t i = 0; i < MAP_CAPACITY; i++)
  {
    Entry *entry = &obj->map[idx];

    // If the value already existed and not deleted, update the new index.
    if (entry->state == OCCUPIED)
    {
      if (entry->val == val)
      {
        entry->index = arr_idx;
        return true;
      }
    }
    
    // If encountered a deleted slot.
    else if (entry->state == DELETED)
    {
      // Remember if this is the first deleted slot found.
      if (!first_deleted)
        first_deleted = entry;
    }
    
    // If encounter an empty slot, we can insert.
    else
    {
      // If there is a deleted slot, we can reuse.
      Entry *target = first_deleted ? first_deleted : entry;

      target->val = val;
      target->index = arr_idx;
      target->state = OCCUPIED;

      return true;
    }

    idx = (idx + 1) % MAP_CAPACITY;
  }

  // If there is no empty slot but there is a deleted slot.
  if (first_deleted)
  {
    first_deleted->val = val;
    first_deleted->index = arr_idx;
    first_deleted->state = OCCUPIED;

    return true;
  }
  
  // Cannot find any slot to insert.
  return false;
}

bool randomizedSetInsert(RandomizedSet *obj, int val)
{
  // If the 
  if (!obj || find(obj, val))
    return false;

  // Grow the dynamic array if necessary.
  if (obj->size == obj->capacity)
  {
    obj->capacity *= 2;
    obj->values = realloc(obj->values, obj->capacity * sizeof(*obj->values));
  }
  
  // Insert (value, index) pair into the hash map.
  if (!mapInsert(obj, val, obj->size))
    return false;

  obj->values[obj->size] = val;
  obj->size++;

  return true;
}

bool randomizedSetRemove(RandomizedSet *obj, int val)
{
  if (!obj)
    return false;

  Entry *entry = find(obj, val);
  if (!entry)
    return false;

  // Index of the element TO BE DELETED.
  size_t del_idx = entry->index;
  // Index of the LAST element in the array.
  size_t last_idx = obj->size - 1;

  // Remove an element by replacing it with the last one.
  // If this is not the last element already.
  if (del_idx != last_idx)
  {
    int last_val = obj->values[last_idx];
    // Overwrite the deleted slot with value of the last element.
    obj->values[del_idx] = last_val;

    // Find the new entry or (val, index) pair from the hash table.
    Entry *new = find(obj, last_val);
    // Update the index of the entry.
    new->index = del_idx;
  }

  // Mark the removed hash table entry as a tombstone.
  entry->state = DELETED;
  obj->size--;

  return true;
}

int randomizedSetGetRandom(RandomizedSet *obj)
{
  return obj->values[(size_t)rand() % obj->size];
}

void randomizedSetFree(RandomizedSet *obj)
{
  if (!obj)
    return;

  free(obj->values);
  free(obj->map);
  free(obj);
}
