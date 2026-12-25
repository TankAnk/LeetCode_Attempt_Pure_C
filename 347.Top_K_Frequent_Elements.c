typedef struct Node
{
  int val;
  int frequency;
} Node;

typedef struct Heap
{
  Node *arr;
  int size;
  int capacity;
} Heap;

Heap *create_heap(int capacity)
{
  if (capacity < 1)
    capacity = 1;

  Heap *heap = malloc(sizeof(*heap));
  if (!heap)
    return NULL;

  heap->size = 0;
  heap->capacity = capacity;
  heap->arr = malloc(capacity * sizeof(*heap->arr));

  if (!heap->arr)
  {
    free(heap);
    return NULL;
  }

  return heap;
}

void swap(Node *a, Node *b)
{
  Node temp = *a;
  *a = *b;
  *b = temp;
}

void fix_up_min(Heap *heap, int idx)
{
  while (idx > 0 && heap->arr[(idx - 1) / 2].frequency > heap->arr[idx].frequency)
  {
    int parent = (idx - 1) / 2;
    swap(&heap->arr[parent], &heap->arr[idx]);
    idx = parent;
  }
}

void fix_down_min(Heap *heap, int idx)
{
  while (1)
  {
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    int smallest = idx;

    if (left < heap->size && heap->arr[left].frequency < heap->arr[smallest].frequency)
      smallest = left;

    if (right < heap->size && heap->arr[right].frequency < heap->arr[smallest].frequency)
      smallest = right;

    if (smallest != idx)
    {
      swap(&heap->arr[idx], &heap->arr[smallest]);
      idx = smallest;
    } else {
        break;
    }
  }
}

bool push_min_heap(Heap *heap, Node p)
{
  if (!heap || heap->size == heap->capacity)
    return false;

  heap->arr[heap->size++] = p;
  fix_up_min(heap, heap->size - 1);

  return true;
}

bool pop_min_heap(Heap *heap, Node *out)
{
  if (!heap || heap->size == 0 || !out)
    return false;

  *out = heap->arr[0];
  heap->size--;

  if (heap->size > 0)
  {
    heap->arr[0] = heap->arr[heap->size];
    fix_down_min(heap, 0);
  }

  return true;
}

void free_heap(Heap *heap)
{
  if (!heap)
    return;

  free(heap->arr);
  free(heap);
}

#define OFFSET 10000
#define MAX_SIZE 20001

int *topKFrequent(int *nums, int numsSize, int k, int *returnSize)
{
  *returnSize = 0;
  int *result = malloc(k * sizeof(*result));

  int *memo = calloc(MAX_SIZE, sizeof(*memo));
  for (int i = 0; i < numsSize; i++)
    memo[nums[i] + OFFSET]++;

  Heap *heap = create_heap(k);
  for (int i = 0; i < MAX_SIZE; i++)
  {
    if (heap->size < k)
      push_min_heap(heap, (Node){i - OFFSET, memo[i]});

    else
    {
      if (memo[i] <= heap->arr[0].frequency)
        continue;

      else
      {
        heap->arr[0] = (Node){i - OFFSET, memo[i]};
        fix_down_min(heap, 0);
      }
    }
  }

  for (int i = 0; i < k; i++)
    result[(*returnSize)++] = heap->arr[i].val;

  free(memo);
  free(heap);

  return result;
}