typedef struct Heap
{
  int *arr;
  int size;
  int capacity;
} Heap;

void swap(int *a, int *b)
{
  int temp = *a;
  *a = *b;
  *b = temp;
}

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

void fix_up_min(Heap *heap, int idx)
{
  while (idx > 0 && heap->arr[(idx - 1) / 2] > heap->arr[idx])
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

    if (left < heap->size && heap->arr[left] < heap->arr[smallest])
      smallest = left;

    if (right < heap->size && heap->arr[right] < heap->arr[smallest])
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

bool push_min_heap(Heap *heap, int val)
{
  if (!heap || heap->size == heap->capacity)
    return false;

  heap->arr[heap->size++] = val;
  fix_up_min(heap, heap->size - 1);

  return true;
}

bool pop_min_heap(Heap *heap, int *out)
{
  if (!heap || heap->size == 0)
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

/*
1. Be greedy and use ladders for each gap, but also maintain a priority queue for each gap.
2. When you run out of ladders, try to see if the smallest used ladder is smaller than current gap; this way you switch them and replace the smallest one with bricks.
3. If out of ladders, unable to swap and replace, stop there.
*/

int furthestBuilding(int *heights, int heightsSize, int bricks, int ladders)
{
  Heap *gaps = create_heap(heightsSize);

  int idx = 0;  
  for (idx = 0; idx < heightsSize - 1; idx++)
  {
    int curr_gap = heights[idx + 1] - heights[idx];

    if (curr_gap <= 0)
      continue;

    push_min_heap(gaps, curr_gap);

    if (gaps->size > ladders)
    {
      int min_gap;
      pop_min_heap(gaps, &min_gap);

      if (bricks >= min_gap)
        bricks -= min_gap;
      else
        break;
    }
  }

  free_heap(gaps);
  return idx;
}