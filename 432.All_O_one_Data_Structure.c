/*
Doubly-linked list (nested):
HEAD <-> [count: 1 | apple, banana, melon]
<-> [count: 3 | orange, grape]
<-> [count: 5 | mango]
<-> TAIL
It's now the list of bucket. Each bucket has the count AND 2 pointers: 1 to the first string and 1 to the last string (the strings inside that bucket form their own doubly linked list). 
head->[1| first: pointer to apple, last: pointer to melon]

Increase:
- If the key already existed: There are 2 cases:
  + The next bucket count matches: Remove the string from the inner linked list of the current bucket and insert it to the tail of the inner linked list of the next bucket:
  Ex: head -> [1| apple->banana] -> [2| melon]
  Increase banana: head -> [1| apple] -> [2| melon->banana]

  + The next bucket count doesn't match: Create a bucket with the corresponding count right after the current bucket and remove and insert normally.
  Ex: head -> [1| apple->banana] -> [3| melon] -> [6| carrot]
  Increase banana: head -> [1| apple] -> [2| banana] -> [3| melon] -> [6| carrot]

- If the key not yet existed: We can conveniently check the first bucket if its count is 1. If yes, insert to the tail of the inner linked list of the bucket 1. Else, create and insert.

Decrease:
- If the key does not exist, we can simply ignore.
- If the key exists, there will be 2 cases:
  + If the count is larger than 1, we can check the previous bucket and the logic is like the increasing logic above, just reverse.
  + If the count is 1, we just remove.
-->At both increasing and decreasing, after we are done, check the original bucket to remove that bucket only when it's empty.


Hash table:
apple -> KeyNode(apple)
banana -> KeyNode(banana)
orange -> KeyNode(orange)
grape -> KeyNode(grape)
mango -> KeyNode(mango)

- An entry (slot) of the hash table contains:
  + The key itself char *key.
  + The pointer to the node of the inner linked list.
- An inner node also contains:
  + The key itself char *key
  + The previous and next node within the inner linked list.
  + The pointer to the bucket containing this node.
--> Entry is the permanent reference to the inner node. The inner node itself can move between the buckets, but the entry pointer still point to that exact inner node.
--> Once we decrease the string of count 1, we have to also remove it from the hash table.
*/

#define TABLE_SIZE 65537

typedef struct Bucket Bucket;
typedef struct KeyNode KeyNode;
typedef struct Entry Entry;

typedef enum
{
  EMPTY,
  OCCUPIED,
  DELETED
} State;

/*
The bucket has:
- A designated count.
- An inner doubly-linked list of all strings having that count.
- Pointers to the previous and next buckets.
*/
struct Bucket
{
  size_t count;

  KeyNode *key_head;
  KeyNode *key_tail;

  Bucket *bucket_prev;
  Bucket *bucket_next;
};

/*
KeyNode represents a node inside a bucket with:
- The string key.
- Pointers to the previous and next KeyNodes.
- A pointer to the bucket containing this KeyNode.
*/
struct KeyNode
{
  char *key;

  KeyNode *key_prev;
  KeyNode *key_next;

  Bucket *parent_bucket;
};

/*
Entry is a slot in the hash table with:
- A pointer to a KeyNode inside a bucket.
*/
struct Entry
{
  State state;
  KeyNode *key_node;
};

/*
The complete ADT with:
- The hash table.
- The doubly-linked list of buckets.
*/
typedef struct
{
  Entry *table;

  Bucket *bucket_head;
  Bucket *bucket_tail;
} AllOne;

AllOne *allOneCreate()
{
  AllOne *obj = malloc(sizeof(*obj));

  // This will assign all the obj->table->key_node into NULL.
  obj->table = calloc(TABLE_SIZE, sizeof(*obj->table));

  obj->bucket_head = NULL;
  obj->bucket_tail = NULL;

  return obj;
}

/*=============== HASH TABLE HELPER FUNCTIONS ===============*/

static unsigned long hash(const char *str)
{
  unsigned long hash = 5381;
  int c;
  while ((c = *str++) != '\0')
    hash = ((hash << 5) + hash) + c;
  return hash;
}

static void insert_table(Entry *table, size_t idx, KeyNode *key_node)
{
  table[idx].key_node = key_node;
  table[idx].state = OCCUPIED;
}

/*
- Find the corresponding index of the key in the hash table.
- Return true if found, return false otherwise.
- In each case return the found index or the next available index to insert to.
*/

static bool find_table(const Entry *table, const char *key, size_t *out_idx)
{
  size_t start_idx = hash(key) % TABLE_SIZE;
  size_t first_deleted = TABLE_SIZE;

  for (size_t i = 0; i < TABLE_SIZE; i++)
  {
    size_t idx = (start_idx + i) % TABLE_SIZE;

    // 1. Occupied slot.
    if (table[idx].state == OCCUPIED)
    {
      if (strcmp(table[idx].key_node->key, key) == 0)
      {
        *out_idx = idx;
        return true;
      }
    }

    // 2. Deleted slot.
    else if (table[idx].state == DELETED)
    {
      if (first_deleted == TABLE_SIZE)
        first_deleted = idx;
    }

    // 3. Empty slot.
    else
    {
      *out_idx = (first_deleted != TABLE_SIZE) ? first_deleted : idx;
      return false;
    }
  }

  // The entire table was examined.
  *out_idx = first_deleted;

  return false;
}

/*==================================================*/

/*=============== DOUBLY LINKED-LIST HELPER FUNCTIONS ===============*/

static void remove_key_node(KeyNode *target)
{
  Bucket *bucket = target->parent_bucket;

  // Update the previous KeyNode or the bucket's head.
  if (target->key_prev != NULL)
    target->key_prev->key_next = target->key_next;
  else
    bucket->key_head = target->key_next;

  // Update the next KeyNode or the bucket's tail.
  if (target->key_next != NULL)
    target->key_next->key_prev = target->key_prev;
  else
    bucket->key_tail = target->key_prev;

  // Detach the target node.
  target->key_prev = NULL;
  target->key_next = NULL;
  target->parent_bucket = NULL;
}

static void insert_key_node_end(Bucket *bucket, KeyNode *target)
{
  // Connect target to the current tail.
  target->key_prev = bucket->key_tail;
  target->key_next = NULL;
  target->parent_bucket = bucket;

  // If the bucket is not empty.
  if (bucket->key_tail != NULL)
    bucket->key_tail->key_next = target;
  else
    bucket->key_head = target;

  // Update the tail.
  bucket->key_tail = target;
}

static void insert_bucket_between(AllOne *obj, Bucket *prev, Bucket *next, Bucket *target)
{
  target->bucket_prev = prev;
  target->bucket_next = next;

  // Update the previous bucket or the head.
  if (prev != NULL)
    prev->bucket_next = target;

  else
    obj->bucket_head = target;

  // Update the next bucket or the tail.
  if (next != NULL)
    next->bucket_prev = target;

  else
    obj->bucket_tail = target;
}

static void remove_bucket(AllOne *obj, Bucket *target)
{
  Bucket *prev = target->bucket_prev;
  Bucket *next = target->bucket_next;

  // Update the previous bucket or the head.
  if (prev != NULL)
    prev->bucket_next = next;

  else
    obj->bucket_head = next;

  // Update the next bucket or the tail.
  if (next != NULL)
    next->bucket_prev = prev;
  else
    obj->bucket_tail = prev;

  // Detach the target bucket.
  target->bucket_prev = NULL;
  target->bucket_next = NULL;
}

/*==================================================*/

void allOneInc(AllOne *obj, char *key)
{
  int len = strlen(key);

  // Find the key in the hash table.
  size_t hash_idx;

  // If the key already existed.
  if (find_table(obj->table, key, &hash_idx))
  {
    KeyNode *curr_key_node = obj->table[hash_idx].key_node;

    Bucket *curr_bucket = curr_key_node->parent_bucket;
    size_t new_count = curr_bucket->count + 1;

    Bucket *next_bucket = curr_bucket->bucket_next;
    Bucket *destination = NULL;

    // Check whether the next bucket already has the desired count.
    if (next_bucket != NULL && next_bucket->count == new_count)
      destination = next_bucket;

    else
    {
      // Create a new bucket.
      Bucket *new_bucket = malloc(sizeof(*new_bucket));
      new_bucket->count = new_count;
      new_bucket->key_head = NULL;
      new_bucket->key_tail = NULL;
      new_bucket->bucket_prev = NULL;
      new_bucket->bucket_next = NULL;

      // Insert immediately after the current bucket.
      insert_bucket_between(obj, curr_bucket, next_bucket, new_bucket);
      destination = new_bucket;
    }

    // Move the KeyNode to the destination bucket.
    remove_key_node(curr_key_node);
    insert_key_node_end(destination, curr_key_node);

    // Remove the original bucket if it is empty.
    if (curr_bucket->key_head == NULL)
    {
      remove_bucket(obj, curr_bucket);
      free(curr_bucket);
    }
  }

  // If the key does not exist.
  else
  {
    // Check whether the hash table has an available slot.
    if (hash_idx == TABLE_SIZE)
      return;

    // Create a new KeyNode.
    KeyNode *new_node = malloc(sizeof(*new_node));
    new_node->key = malloc((len + 1) * sizeof(*new_node->key));
    memcpy(new_node->key, key, (len + 1) * sizeof(*new_node->key));

    new_node->key_prev = NULL;
    new_node->key_next = NULL;
    new_node->parent_bucket = NULL;

    // Check whether the first bucket has count 1.
    Bucket *one_bucket = obj->bucket_head;

    if (one_bucket == NULL || one_bucket->count != 1)
    {
      // Create a new bucket with count 1.
      Bucket *new_bucket = malloc(sizeof(*new_bucket));

      new_bucket->count = 1;
      new_bucket->key_head = NULL;
      new_bucket->key_tail = NULL;
      new_bucket->bucket_prev = NULL;
      new_bucket->bucket_next = NULL;

      // Insert at the beginning of the outer linked list.
      insert_bucket_between(obj, NULL, obj->bucket_head, new_bucket);

      one_bucket = new_bucket;
    }

    // Insert the new KeyNode into the new bucket.
    insert_key_node_end(one_bucket, new_node);

    // Insert the new KeyNode into the hash table.
    insert_table(obj->table, hash_idx, new_node);
  }
}

void allOneDec(AllOne *obj, char *key)
{
  size_t hash_idx;

  // If the key does not exist, do nothing.
  if (!find_table(obj->table, key, &hash_idx))
    return;

  KeyNode *curr_key_node = obj->table[hash_idx].key_node;
  Bucket *curr_bucket = curr_key_node->parent_bucket;

  // If the current count is 1, remove the key entirely.
  if (curr_bucket->count == 1)
  {
    remove_key_node(curr_key_node);

    // Mark the hash-table entry as deleted.
    obj->table[hash_idx].key_node = NULL;
    obj->table[hash_idx].state = DELETED;

    free(curr_key_node->key);
    free(curr_key_node);

    // Remove the original bucket if empty.
    if (curr_bucket->key_head == NULL)
    {
      remove_bucket(obj, curr_bucket);
      free(curr_bucket);
    }

    return;
  }

  size_t new_count = curr_bucket->count - 1;

  Bucket *prev_bucket = curr_bucket->bucket_prev;
  Bucket *destination = NULL;

  // Check whether the previous bucket has the desired count.
  if (prev_bucket != NULL && prev_bucket->count == new_count)
    destination = prev_bucket;

  else
  {
    // Create a new bucket.
    Bucket *new_bucket = malloc(sizeof(*new_bucket));
    new_bucket->count = new_count;
    new_bucket->key_head = NULL;
    new_bucket->key_tail = NULL;
    new_bucket->bucket_prev = NULL;
    new_bucket->bucket_next = NULL;

    // Insert immediately before the current bucket.
    insert_bucket_between(obj, prev_bucket, curr_bucket, new_bucket);

    destination = new_bucket;
  }

  // Move the KeyNode to the destination bucket.
  remove_key_node(curr_key_node);
  insert_key_node_end(destination, curr_key_node);

  // Remove the original bucket if empty.
  if (curr_bucket->key_head == NULL)
  {
    remove_bucket(obj, curr_bucket);
    free(curr_bucket);
  }
}

char *allOneGetMaxKey(AllOne *obj)
{
  if (obj == NULL || obj->bucket_tail == NULL)
    return "";

  return obj->bucket_tail->key_head->key;
}

char *allOneGetMinKey(AllOne *obj)
{
  if (obj == NULL || obj->bucket_head == NULL)
    return "";

  return obj->bucket_head->key_head->key;
}

void allOneFree(AllOne *obj)
{
  if (obj == NULL)
    return;

  Bucket *curr_bucket = obj->bucket_head;

  // Traverse the outer linked list.
  while (curr_bucket != NULL)
  {
    Bucket *next_bucket = curr_bucket->bucket_next;

    KeyNode *curr_node = curr_bucket->key_head;

    // Traverse the inner linked list.
    while (curr_node != NULL)
    {
      KeyNode *next_node = curr_node->key_next;

      free(curr_node->key);
      free(curr_node);

      curr_node = next_node;
    }

    free(curr_bucket);

    curr_bucket = next_bucket;
  }

  // The hash table only contains references to KeyNodes.
  free(obj->table);

  // Finally, free the ADT itself.
  free(obj);
}