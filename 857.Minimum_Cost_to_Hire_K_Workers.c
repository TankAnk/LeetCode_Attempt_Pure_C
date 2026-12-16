typedef struct Worker
{
  int wage;
  int quality;
  double ratio;
} Worker;

typedef struct Heap
{
  Worker *arr;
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

void swap(Worker *a, Worker *b)
{
  Worker temp = *a;
  *a = *b;
  *b = temp;
}

void fix_up_max(Heap *heap, int idx)
{
  while (idx > 0)
  {
    int parent = (idx - 1) / 2;

    if (heap->arr[parent].quality >= heap->arr[idx].quality)
      break;

    swap(&heap->arr[parent], &heap->arr[idx]);
    idx = parent;
  }
}

void fix_down_max(Heap *heap, int idx)
{
  while (1)
  {
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    int largest = idx;

    if (left < heap->size &&
        heap->arr[left].quality > heap->arr[largest].quality)
      largest = left;

    if (right < heap->size &&
        heap->arr[right].quality > heap->arr[largest].quality)
      largest = right;

    if (largest == idx)
      break;

    swap(&heap->arr[idx], &heap->arr[largest]);
    idx = largest;
  }
}

bool push_max_heap(Heap *heap, Worker w)
{
  if (!heap || heap->size == heap->capacity)
    return false;

  heap->arr[heap->size++] = w;
  fix_up_max(heap, heap->size - 1);

  return true;
}

bool pop_max_heap(Heap *heap, Worker *out)
{
  if (!heap || heap->size == 0 || !out)
    return false;

  *out = heap->arr[0];
  heap->size--;

  if (heap->size > 0)
  {
    heap->arr[0] = heap->arr[heap->size];
    fix_down_max(heap, 0);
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

void quick_sort(Worker *workers, int left, int right)
{
  if (left >= right)
    return;

  int i = left;
  int j = right;
  double pivot = workers[left + (right - left) / 2].ratio;

  while (i <= j)
  {
    while (workers[i].ratio < pivot)
      i++;

    while (workers[j].ratio > pivot)
      j--;

    if (i <= j)
    {
      swap(&workers[i], &workers[j]);
      i++;
      j--;
    }
  }

  if (left < j)
    quick_sort(workers, left, j);

  if (i < right)
    quick_sort(workers, i, right);
}

double mincostToHireWorkers(int *quality, int qualitySize,
                            int *wage, int wageSize, int k)
{
  // 1. Create workers and calculate wage/quality ratios.
  Worker *workers = malloc(qualitySize * sizeof(*workers));
  if (!workers)
    return 0.0;

  for (int i = 0; i < qualitySize; i++)
  {
    int mw = wage[i];
    int q = quality[i];

    workers[i] = (Worker){
      .wage = mw,
      .quality = q,
      .ratio = (double)mw / q
    };
  }

  // 2. Sort workers by ascending wage/quality ratio.
  quick_sort(workers, 0, qualitySize - 1);

  // 3. Maintain k smallest qualities using a max-heap.
  Heap *heap = create_heap(k);
  if (!heap)
  {
    free(workers);
    return 0.0;
  }

  int sum_quality = 0;
  double min_cost = DBL_MAX;

  for (int i = 0; i < qualitySize; i++)
  {
    Worker current = workers[i];

    if (heap->size < k)
    {
      push_max_heap(heap, current);
      sum_quality += current.quality;
    }
    else if (current.quality < heap->arr[0].quality)
    {
      sum_quality -= heap->arr[0].quality;

      heap->arr[0] = current;
      sum_quality += current.quality;

      fix_down_max(heap, 0);
    }

    // 4. Calculate the minimum cost for this ratio.
    if (heap->size == k)
    {
      double cost = current.ratio * sum_quality;

      if (cost < min_cost)
        min_cost = cost;
    }
  }

  // 5. Clean up.
  free_heap(heap);
  free(workers);

  return min_cost;
}