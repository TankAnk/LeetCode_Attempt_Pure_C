/*
top[1]: 4 -> 7 -> 5
top[2]: 7 -> 5
top[3]: 5

max_freq = 3
*/

#define SIZE 65536
#define MAX 20001

// Node for linked list.
typedef struct Node
{
  int val;
  struct Node *next;
} Node;

// Entry for the hash table.
// Each entry stores one distinct value and its current frequency.
//
// We use open addressing with linear probing to handle collisions.
// 'occupied' tells us whether this slot contains a valid entry.
typedef struct Entry
{
  bool occupied;
  int val;
  int freq;
} Entry;

// Main FreqStack structure.
//
// table:    Hash table mapping each distinct value to its current frequency.
// top:      Array of linked-list stack pointers, indexed by frequency.
// max_freq: Highest frequency currently present in the FreqStack.
typedef struct FreqStack
{
  Entry *table;
  Node **top;
  int max_freq;
} FreqStack;

// Hash function used to determine the initial hash-table index.
//
// SIZE is a power of two, so (SIZE - 1) can be used as a bit mask
// to keep the resulting index within the range [0, SIZE - 1].
int hash(int key)
{
  return ((unsigned int)key * 31u) & (SIZE - 1);
}

// Finds the hash-table entry associated with 'key'.
//
// If the key already exists, returns its index.
// Otherwise, creates a new entry with frequency 0 and returns its index.
//
// Linear probing is used to resolve collisions:
// if the current slot is occupied by another key,
// move to the next slot until we find the requested key or an empty slot.
int find(FreqStack *obj, int key)
{
  int i = hash(key);

  while (obj->table[i].occupied && obj->table[i].val != key)
    i = (i + 1) & (SIZE - 1);

  // The key does not exist in the hash table.
  // Initialize a new entry at the available slot.
  if (!obj->table[i].occupied)
  {
    obj->table[i].occupied = true;
    obj->table[i].val = key;
    obj->table[i].freq = 0;
  }

  return i;
}

// Creates and initializes an empty FreqStack.
//
// calloc() initializes all allocated memory to zero.
//
// Consequently:
// - Every hash-table entry initially has occupied = false.
// - Every frequency initially equals 0.
// - Every top[i] initially equals NULL.
// - max_freq initially equals 0.
FreqStack *freqStackCreate()
{
  FreqStack *obj = malloc(sizeof(*obj));

  obj->table = calloc(SIZE, sizeof(*obj->table));
  obj->top = calloc(MAX, sizeof(*obj->top));
  obj->max_freq = 0;

  return obj;
}

// Pushes 'val' into the FreqStack.
//
// Two things happen:
// 1. Update the value's frequency in the hash table.
// 2. Record that the value has reached its new frequency
//    by pushing it onto the corresponding frequency stack.
//
// IMPORTANT:
// top[f] contains values that have REACHED frequency f.
// It does not necessarily contain only values whose CURRENT
// frequency is f. A value can appear in multiple frequency stacks.
void freqStackPush(FreqStack *obj, int val)
{
  // Find the hash-table entry corresponding to 'val'.
  // If it does not exist, find() creates a new entry with frequency 0.
  int i = find(obj, val);

  // Increment the current frequency of 'val'.
  // Store the new frequency in f.
  //
  // For example:
  // If val currently has frequency 2, f becomes 3.
  int f = ++obj->table[i].freq;

  // Create a new linked-list node to record this occurrence
  // in the stack corresponding to frequency f.
  Node *node = malloc(sizeof(*node));

  // Store the actual value in the new node.
  node->val = val;

  // Link the new node to the current top of the frequency-f stack.
  //
  // This is the same operation used when pushing onto
  // a normal linked-list stack.
  //
  // The new node will become the new head of this linked list.
  node->next = obj->top[f];

  // Update the top pointer to point to the new node.
  //
  // This records that 'val' has just reached frequency f.
  //
  // Because insertion happens at the head, the most recently
  // recorded value will always be at the top of this frequency stack.
  obj->top[f] = node;

  // Update the maximum frequency if the new frequency
  // exceeds the previous maximum.
  if (f > obj->max_freq)
    obj->max_freq = f;
}

// Removes and returns the most frequent element.
//
// If multiple elements share the maximum frequency,
// the most recently pushed one is returned.
//
// This is achieved by popping from the top of the
// linked-list stack corresponding to max_freq.
int freqStackPop(FreqStack *obj)
{
  // Get the top node of the highest-frequency stack.
  //
  // Since max_freq represents the highest current frequency,
  // this stack contains the candidates for the next pop.
  Node *node = obj->top[obj->max_freq];

  // Save the value before removing its node.
  // We need it later to update its frequency in the hash table.
  int val = node->val;

  // Remove the top node from the highest-frequency stack.
  //
  // Move the top pointer to the next node in the linked list.
  //
  // The removed node is not freed yet because we still have
  // its address stored in 'node'.
  obj->top[obj->max_freq] = node->next;

  // Find the hash-table entry corresponding to the popped value.
  int i = find(obj, val);

  // Decrement its current frequency because one occurrence
  // has been removed from the FreqStack.
  obj->table[i].freq--;

  // Release the memory occupied by the removed linked-list node.
  free(node);

  // Check whether the highest-frequency stack has become empty.
  //
  // If it is empty, no value currently has max_freq anymore,
  // so the maximum frequency must decrease by one.
  //
  // We do not need to push the popped value into the next
  // lower-frequency stack because its previous occurrence
  // is already recorded there.
  if (obj->top[obj->max_freq] == NULL)
    obj->max_freq--;

  // Return the value that was removed.
  return val;
}

// Frees all memory allocated for the FreqStack.
//
// Each top[i] points to the head of a separate linked list.
// We must traverse and free every node in every frequency stack.
void freqStackFree(FreqStack *obj)
{
  for (int i = 0; i < MAX; i++)
  {
    // Start at the head of the current frequency stack.
    Node *node = obj->top[i];

    // Traverse the linked list and free each node.
    while (node != NULL)
    {
      Node *temp = node;
      node = node->next;
      free(temp);
    }
  }

  // Free the hash table.
  free(obj->table);

  // Free the array of frequency-stack pointers.
  free(obj->top);

  // Finally, free the FreqStack object itself.
  free(obj);
}