#define MAX_KEY_SIZE 100001
#define MAX_FREQUENCY_SIZE 200001

// A node within the linked list.
typedef struct Node
{
  // Pointers to others keys within the linked list.
  struct Node *prev;
  struct Node *next;

  // How many times it's referred.
  int freq;

  // Information.
  int key;
  int val;
} Node;

typedef struct List
{
  Node *head;
  Node *tail;
} List;

typedef struct LFUCache
{
  /*
  - Array of pointer to the corresponding node.
  - keys[i] == NULL: key i does not exist in the table.
  - keys[i] != NULL: key i exists and we can retrieve information from the pointer.
  */
  Node **keys;

  /*
  - Frequencies bucket (Array of linked list).
  - frequencies[i] contains a linked list that have all nodes with i frequeny.
  */
  List *frequencies;

  int size;
  int capacity;
  int min_freq;
} LFUCache;

LFUCache *lFUCacheCreate(int capacity)
{
  LFUCache *obj = malloc(sizeof(*obj));

  // Allocate memory for array of pointer.
  // calloc assign all pointers to NULL.
  obj->keys = calloc(MAX_KEY_SIZE, sizeof(*obj->keys));

  // Allocate memory for frequency buckets.
  // calloc assign all head and tail inside List to NULL.
  obj->frequencies = calloc(MAX_FREQUENCY_SIZE, sizeof(*obj->frequencies));

  // Assign data.
  obj->size = 0;
  obj->capacity = capacity;
  obj->min_freq = 0;

  return obj;
};

/*=============== HELPER FUNCTIONS ===============*/
/*================================================*/

/*
- Insert new node at the beginning of the frequency bucket 0.
- This assume information in n is valid.
- This DOES NOT concern with the cache capacity.
*/
static void insert_new_node(LFUCache *obj, Node *n)
{
  if (!obj || !n || !obj->frequencies)
    return;

  Node **head_ref = &obj->frequencies[0].head;
  Node **tail_ref = &obj->frequencies[0].tail;

  n->prev = NULL;
  n->next = *head_ref;

  if (*head_ref)
    (*head_ref)->prev = n;

  else
    *tail_ref = n;

  *head_ref = n;

  obj->size++;
}

/*
- Move the current node to the beginning of the next frequenies bucket.
- This DOES NOT concern with cache minimum frequency.
*/
static void update_node(LFUCache *obj, Node *n)
{
  if (!obj || !n || !obj->frequencies)
    return;

  // Detach (not delete) the current node from the old linked list.
  Node **curr_head_ref = &obj->frequencies[n->freq].head;
  Node **curr_tail_ref = &obj->frequencies[n->freq].tail;
  if (n->prev)
    n->prev->next = n->next;
  else
    *curr_head_ref = n->next;

  if (n->next)
    n->next->prev = n->prev;
  else
    *curr_tail_ref = n->prev;

  // Attach the node to the beginning of the linked list of the next frequency bucket.
  Node **next_head_ref = &obj->frequencies[n->freq + 1].head;
  Node **next_tail_ref = &obj->frequencies[n->freq + 1].tail;
  n->prev = NULL;
  n->next = *next_head_ref;

  if (*next_head_ref)
    (*next_head_ref)->prev = n;
  else
    *next_tail_ref = n;

  *next_head_ref = n;

  n->freq++;
}

/*
- Remove the least frequently used node.
- We only remove the last node (least recently used node) from the bucket with minum frequency.
- Also remove the record of the node in the corresponding keys array.
- This check for valid minimum frequencies but DOES NOT concern with updating the new minimum frequency.
*/
static void remove_node(LFUCache *obj)
{
  if (!obj || !obj->frequencies || !obj->keys)
    return;

  List *list = &obj->frequencies[obj->min_freq];
  // The target is always the tail (least recently used).
  Node *target = list->tail;
  if (!target)
    return;

  // Remove the record of the key.
  obj->keys[target->key] = NULL;

  // Detach the node from the linked list.
  if (target->prev)
    target->prev->next = target->next;
  else
    list->head = target->next;

  if (target->next)
    target->next->prev = target->prev;
  else
    list->tail = target->prev;

  free(target);

  obj->size--;
}

/*================================================*/

int lFUCacheGet(LFUCache *obj, int key)
{
  if (!obj || !obj->keys || !obj->frequencies || !obj->keys[key])
    return -1;

  Node *n = obj->keys[key];
  int result = n->val;
  int old_freq = n->freq;

  update_node(obj, n);
  // Update new minimum frequency when the old frequency matches AND
  // the linked list in the corresponding bucket is empty.
  if (old_freq == obj->min_freq && !obj->frequencies[old_freq].head)
    obj->min_freq++;

  return result;
}

void lFUCachePut(LFUCache *obj, int key, int value)
{
  if (!obj || !obj->keys)
    return;

  // If the key does not exist yet.
  if (!obj->keys[key])
  {
    // Create a new node with frequency 0.
    Node *n = malloc(sizeof(*n));
    n->prev = NULL;
    n->next = NULL;
    n->freq = 0;
    n->key = key;
    n->val = value;

    // Clean cache if it's full.
    if (obj->size == obj->capacity)
      remove_node(obj);

    // Insert new node.
    insert_new_node(obj, n);
    // Now the new minimum frequency is 0.
    obj->min_freq = 0;

    // Record this new node.
    obj->keys[key] = n;

    return;
  }

  // If the key already existed.
  // Update the value.
  obj->keys[key]->val = value;

  // Update new minimum frequency if the old frequency matches AND
  // the bucket of old frequency is empty.
  int old_freq = obj->keys[key]->freq;
  update_node(obj, obj->keys[key]);

  if (old_freq == obj->min_freq && !obj->frequencies[old_freq].head)
    obj->min_freq++;
}

void lFUCacheFree(LFUCache *obj)
{
  if (!obj)
    return;

  if (obj->keys)
    for (int i = 0; i < MAX_KEY_SIZE; i++)
      free(obj->keys[i]);

  free(obj->frequencies);
  free(obj);
}