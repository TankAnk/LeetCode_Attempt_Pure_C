#define MAX_LEVEL 16

typedef struct Node
{
  int val;
  int level;
  struct Node **next;
} Node;

typedef struct
{
  int level;
  int size;
  Node *header;
} Skiplist;

Skiplist *skiplistCreate()
{
  Skiplist *obj = malloc(sizeof(*obj));
  obj->level = 0;
  obj->size = 0;

  obj->header = malloc(sizeof(*obj->header));
  obj->header->val = -1;
  obj->header->level = MAX_LEVEL;
  obj->header->next = malloc((MAX_LEVEL + 1) * sizeof(*obj->header->next));

  for (int i = 0; i <= MAX_LEVEL; i++)
    obj->header->next[i] = NULL;

  return obj;
}

static int rand_level()
{
  int level = 0;

  while (level < MAX_LEVEL && rand() < RAND_MAX / 2)
    level++;

  return level;
}

bool skiplistSearch(Skiplist *obj, int target)
{
  Node *n = obj->header;

  for (int i = obj->level; i >= 0; i--)
    while (n->next[i] != NULL && n->next[i]->val < target)
      n = n->next[i];

  n = n->next[0];

  return n != NULL && n->val == target;
}

void skiplistAdd(Skiplist *obj, int num)
{
  Node *update[MAX_LEVEL + 1];
  Node *n = obj->header;

  // Find predecessors at every active level.
  for (int i = obj->level; i >= 0; i--)
  {
    while (n->next[i] != NULL && n->next[i]->val < num)
      n = n->next[i];

    update[i] = n;
  }

  int level = rand_level();

  // Allocate the new node.
  Node *new_node = malloc(sizeof(*new_node));
  if (new_node == NULL)
    return;

  new_node->next = malloc((level + 1) * sizeof(*new_node->next));
  new_node->val = num;
  new_node->level = level;

  // Activate additional levels if necessary.
  if (level > obj->level)
  {
    for (int i = obj->level + 1; i <= level; i++)
      update[i] = obj->header;

    obj->level = level;
  }

    // Insert the node.
  for (int i = 0; i <= level; i++)
  {
    new_node->next[i] = update[i]->next[i];
    update[i]->next[i] = new_node;
  }

  obj->size++;
}

bool skiplistErase(Skiplist *obj, int num)
{
  Node *update[MAX_LEVEL + 1];
  Node *n = obj->header;

  // Find predecessors at every active level.
  for (int i = obj->level; i >= 0; i--)
  {
    while (n->next[i] != NULL && n->next[i]->val < num)
      n = n->next[i];

    update[i] = n;
  }

  n = n->next[0];

  // Target does not exist.
  if (n == NULL || n->val != num)
    return false;

  // Remove the node from every level it belongs to.
  for (int i = 0; i <= obj->level; i++)
    if (update[i]->next[i] == n)
      update[i]->next[i] = n->next[i];

  free(n->next);
  free(n);

  obj->size--;

  // Remove inactive top levels.
  while (obj->level > 0 && obj->header->next[obj->level] == NULL)
    obj->level--;

  return true;
}

void skiplistFree(Skiplist *obj)
{
if (obj == NULL)
  return;

  Node *n = obj->header->next[0];

  // Free every node using the bottom level.
  while (n != NULL)
  {
    Node *next = n->next[0];

    free(n->next);
    free(n);

    n = next;
  }

  free(obj->header->next);
  free(obj->header);
  free(obj);
}