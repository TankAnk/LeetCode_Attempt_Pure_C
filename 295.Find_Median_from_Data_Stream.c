typedef struct Heap
{
  int *arr;
  int size;
  int capacity;
} Heap;

Heap *create_heap(int capacity)
{
  Heap *heap = malloc(sizeof(*heap));
  heap->size = 0;
  heap->capacity = capacity;
  heap->arr = malloc(capacity * sizeof(*heap->arr));

  return heap;
}

void push_max_heap(Heap *heap, int value)
{
  if (heap->size == heap->capacity)
  {
    (heap->capacity) *= 2;
    heap->arr = realloc(heap->arr, heap->capacity * sizeof(*heap->arr));
  }

  int i = heap->size;
  heap->arr[i] = value;
  heap->size++;

  // Fix up
  while (i > 0 && heap->arr[(i - 1) / 2] < heap->arr[i])
  {
    int temp = heap->arr[(i - 1) / 2];
    heap->arr[(i - 1) / 2] = heap->arr[i];
    heap->arr[i] = temp;
    i = (i - 1) / 2;
  }
}

bool pop_max_heap(Heap *heap, int *out)
{
  if (heap->size == 0)
    return false;

  *out = heap->arr[0];
  heap->arr[0] = heap->arr[heap->size - 1];
  heap->size--;

  // Fix down
  int i = 0;
  while (1)
  {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int largest = i;

    if (left < heap->size && heap->arr[left] > heap->arr[largest])
      largest = left;

    if (right < heap->size && heap->arr[right] > heap->arr[largest])
      largest = right;

    if (largest != i)
    {
      int temp = heap->arr[i];
      heap->arr[i] = heap->arr[largest];
      heap->arr[largest] = temp;
      i = largest;
    } else {
        break;
    }
  }

  return true;
}

void push_min_heap(Heap *heap, int value)
{
  if (heap->size == heap->capacity)
  {
    (heap->capacity) *= 2;
    heap->arr = realloc(heap->arr, heap->capacity * sizeof(*heap->arr));
  }

  int i = heap->size;
  heap->arr[i] = value;
  heap->size++;

  // Fix up
  while (i > 0 && heap->arr[(i - 1) / 2] > heap->arr[i])
  {
    int temp = heap->arr[(i - 1) / 2];
    heap->arr[(i - 1) / 2] = heap->arr[i];
    heap->arr[i] = temp;
    i = (i - 1) / 2;
  }
}

bool pop_min_heap(Heap *heap, int *out)
{
  if (heap->size == 0)
    return false;

  *out = heap->arr[0];
  heap->arr[0] = heap->arr[heap->size - 1];
  heap->size--;

  // Fix down
  int i = 0;
  while (1)
  {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;

    if (left < heap->size && heap->arr[left] < heap->arr[smallest])
      smallest = left;

    if (right < heap->size && heap->arr[right] < heap->arr[smallest])
      smallest = right;

    if (smallest != i)
    {
      int temp = heap->arr[i];
      heap->arr[i] = heap->arr[smallest];
      heap->arr[smallest] = temp;
      i = smallest;
    } else {
        break;
    }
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

typedef struct
{
  Heap *low; // Max Heap
  Heap *high; // Min Heap
} MedianFinder;

MedianFinder *medianFinderCreate()
{
  MedianFinder *mf = malloc(sizeof(*mf));
  mf->low = create_heap(128);
  mf->high = create_heap(128);

  return mf;
}

/*
Idea: Divide numbers into 2 balanced halves
- low stores in a max heap: smaller half of the numbers.
- high in a min heap: larger half of the numbers.
- Every element in low is less than or equal to every element in high.
- low->size == high->size OR low->size == high->size + 1

When insert a number:
- Put it on the max heap low to maintain the largest number among the low.
- Pop from max heap low and push to min heap high. After this, the min heap high root has the smallest number of the high.
- If the min heap high has larger size, we pop the smallest number from it and push to max heap high.

When find median:
- If both heap size are equal, return (low root + high root) / 2.
- Else, return low root.
*/
void medianFinderAddNum(MedianFinder *obj, int num)
{
  push_max_heap(obj->low, num);

  int val;
  pop_max_heap(obj->low, &val);
  push_min_heap(obj->high, val);

  if (obj->low->size < obj->high->size)
  {
    pop_min_heap(obj->high, &val);
    push_max_heap(obj->low, val);
  }
}

double medianFinderFindMedian(MedianFinder *obj)
{
  if (obj->low->size > obj->high->size)
    return obj->low->arr[0];

  return ((double)obj->low->arr[0] + (double)obj->high->arr[0]) / 2.0;
}

void medianFinderFree(MedianFinder *obj)
{
  if (!obj)
    return;

  free_heap(obj->low);
  free_heap(obj->high);
  free(obj);
}
