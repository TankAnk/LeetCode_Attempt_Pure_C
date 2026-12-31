/*
First idea (Visual representation?)

key "foo", size 3 -> values[0]: ("bar", 1)
                     values[1]: ("bar2", 2)
                     values[2]: ("bar3", 3)

key "abc", size 2 -> values[0]: ("def", 7)
                     values[1]: ("ghi", 9)

key "tat", size 1 -> values[0]: ("dthh", 14)

1. timeMapSet(TimeMap *obj, char *key, char *value, int timestamp)

Use hash table and linear probing to find the existing key.

- If key not found:
+ Allocate a new KeyNode.
+ Allocate memory for its key and values array.
+ Add the first pair (value, timestamp).
+ Record the new node in the hash table.

- If key found:
+ Add the new pair (value, timestamp) to the next available slot.
+ If the array is full, double its capacity using realloc().

Important:
- Always append a new pair, even if the same value already exists.
- Each pair represents a separate set() operation.
- Timestamps are strictly increasing across all set() calls.
- Therefore, each key's values array is also sorted by timestamp.

2. timeMapGet(TimeMap *obj, char *key, int timestamp)

Use hash table and linear probing to find the existing key.

- If key not found: return "".
- If key found:
+ Use binary search on the values array.
+ Find the largest timestamp that is <= the input timestamp.
+ If no such timestamp exists: return "".
+ Otherwise, return the corresponding value.

Pair:
- char *val;
- int time;

KeyNode:
- char *key;
- Pair *values;
- int size;
- int capacity;

TimeMap:
- KeyNode **table;
+ Hash table for keys.
+ Each occupied slot stores a pointer to a KeyNode.
+ Empty slots contain NULL.
*/

// Next prime after 2^19.
#define TABLE_SIZE 524309
#define INITIAL_CAPACITY 8

typedef struct Pair
{
  char *val;
  int time;
} Pair;

typedef struct KeyNode
{
  char *key;
  Pair *values;
  int size;
  int capacity;
} KeyNode;

typedef struct
{
  KeyNode **table;
} TimeMap;

TimeMap *timeMapCreate()
{
  TimeMap *obj = malloc(sizeof(*obj));

  obj->table = calloc(TABLE_SIZE, sizeof(*obj->table));

  return obj;
}

static unsigned long hash(unsigned char *str)
{
  unsigned long hash = 5381;
  int c;

  while (c = *str++)
    hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

  return hash;
}

static bool find(TimeMap *obj, char *key, int *out_idx)
{
  if (!obj || !key || !obj->table)
    return false;

  int hash_idx = hash(key) % TABLE_SIZE;
  while(obj->table[hash_idx] && strcmp(obj->table[hash_idx]->key, key))
    hash_idx = (hash_idx + 1) % TABLE_SIZE;

  *out_idx = hash_idx;

  if (!obj->table[hash_idx])
    return false;

  return true;
}

void timeMapSet(TimeMap *obj, char *key, char *value, int timestamp)
{
  if (!obj || !key || !obj->table)
    return;

  int hash_idx;
  int key_len = strlen(key);
  int val_len = strlen(value);

  if (!find(obj, key, &hash_idx))
  {
    KeyNode *kn = malloc(sizeof(*kn));
    
    kn->key = malloc((key_len + 1) * sizeof(*kn->key));
    memcpy(kn->key, key, (key_len + 1) * sizeof(*kn->key));

    kn->values = malloc(INITIAL_CAPACITY * sizeof(*kn->values));
    kn->values[0].val = malloc((val_len + 1) * sizeof(*kn->values[0].val));
    memcpy(kn->values[0].val, value, (val_len + 1) * sizeof(*kn->values[0].val));

    kn->values[0].time = timestamp;

    kn->size = 1;
    kn->capacity = INITIAL_CAPACITY;
    
    obj->table[hash_idx] = kn;

    return;
  }

  int curr_size = obj->table[hash_idx]->size;
  int curr_cap = obj->table[hash_idx]->capacity;

  if (curr_size == curr_cap)
  {
    obj->table[hash_idx]->capacity *= 2;
    obj->table[hash_idx]->values = realloc(obj->table[hash_idx]->values, curr_cap * 2 * sizeof(*obj->table[hash_idx]->values));
  }

  obj->table[hash_idx]->values[curr_size].val = malloc((val_len + 1) * sizeof(*obj->table[hash_idx]->values[curr_size].val));
  memcpy(obj->table[hash_idx]->values[curr_size].val, value, (val_len + 1) * sizeof(*obj->table[hash_idx]->values[curr_size].val));
  obj->table[hash_idx]->values[curr_size].time = timestamp;
  obj->table[hash_idx]->size++;
}

static int binary_floor(Pair *values, int target, int low, int high)
{
  int result = -1;

  while (low <= high)
  {
    int mid = low + (high - low) / 2;

    if (values[mid].time <= target)
    {
      result = mid; 
      low = mid + 1; 
    }

    else
      high = mid - 1;
  }

  return result;
}

char *timeMapGet(TimeMap *obj, char *key, int timestamp)
{
  if (!obj || !key || !obj->table)
    return "";

  int hash_idx;
  if (!find(obj, key, &hash_idx)) 
    return "";

  int val_idx = binary_floor(obj->table[hash_idx]->values, timestamp, 0, obj->table[hash_idx]->size - 1);
  if (val_idx == -1)
    return "";

  return obj->table[hash_idx]->values[val_idx].val;
}

void timeMapFree(TimeMap *obj)
{
  if (!obj)
    return;

  for (int i = 0; i < TABLE_SIZE; i++)
  {
    if (!obj->table[i])
      continue;

    for (int j = 0; j < obj->table[i]->size; j++)
      free(obj->table[i]->values[j].val);

    free(obj->table[i]->key);
    free(obj->table[i]->values);
    free(obj->table[i]);
  }

  free(obj);
}