#define TABLE_SIZE 65537

typedef struct Entry
{
  int key;
  int frequency;
  bool occupied;
} Entry;

int hash(int key)
{
  int idx = key % TABLE_SIZE;
  if (idx < 0)
    idx += TABLE_SIZE;

  return idx;
}

/*
- Find by key.
- If key is found, return true and the index of the corresponding entry.
- Else, return false and the next available index to insert.
*/
bool find(Entry *table, int key, int *out)
{
  int idx = hash(key);
  while (table[idx].occupied && table[idx].key != key)
    idx = (idx + 1) % TABLE_SIZE;

  *out = idx;
  if (!table[idx].occupied)
    return false;
  
  return true;
}

void insert(Entry *table, int key)
{
  int idx;
  if (!find(table, key, &idx))
  {
    table[idx].key = key;
    table[idx].occupied = true;
  }
  table[idx].frequency++;
}

int subarraySum(int *nums, int numsSize, int k)
{
  Entry *table = calloc(TABLE_SIZE, sizeof(*table));
  insert(table, 0);

  int result = 0;
  int sum = 0;

  for (int i = 0; i < numsSize; i++)
  {
    sum += nums[i];
    int key = sum - k;
    int hash_idx;
    if (find(table, key, &hash_idx))
      result += table[hash_idx].frequency;
    
    insert(table, sum);
  }
  
  return result;
}