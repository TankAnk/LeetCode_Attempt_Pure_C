#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Event
{
  int start;
  int end;
} Event;

typedef struct Heap
{
  Event *arr;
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

void swap(Event *a, Event *b)
{
  Event temp = *a;
  *a = *b;
  *b = temp;
}

void fix_up_min(Heap *heap, int idx)
{
  while (idx > 0 && heap->arr[(idx - 1) / 2].end > heap->arr[idx].end)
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

    if (left < heap->size && heap->arr[left].end < heap->arr[smallest].end)
      smallest = left;

    if (right < heap->size && heap->arr[right].end < heap->arr[smallest].end)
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

bool push_min_heap(Heap *heap, Event e)
{
  if (!heap)
    return false;

  if (heap->size == heap->capacity)
  {
    int new_capacity = heap->capacity * 2;
    Event *new_arr = realloc(heap->arr, new_capacity * sizeof(*heap->arr));

    if (!new_arr)
      return false;

    heap->arr = new_arr;
    heap->capacity = new_capacity;
  }

  heap->arr[heap->size++] = e;
  fix_up_min(heap, heap->size - 1);

  return true;
}

bool pop_min_heap(Heap *heap, Event *out)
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

// Sort ascending based on start day.
void quick_sort(int **events, int left, int right)
{
  if (left >= right)
    return;

  int i = left;
  int j = right;
  int pivot = events[left + (right - left) / 2][0];

  while (i <= j)
  {
    while (events[i][0] < pivot)
      i++;

    while (events[j][0] > pivot)
      j--;

    if (i <= j)
    {
      int tmp_start = events[i][0];
      int tmp_end = events[i][1];

      events[i][0] = events[j][0];
      events[i][1] = events[j][1];

      events[j][0] = tmp_start;
      events[j][1] = tmp_end;

      i++;
      j--;
    }
  }

  if (left < j)
    quick_sort(events, left, j);

  if (i < right)
    quick_sort(events, i, right);
}

int maxEvents(int **events, int eventsSize, int *eventsColSize)
{
  quick_sort(events, 0, eventsSize - 1);

  /*
  for (int i = 0; i < eventsSize; i++)
    printf("start: %d, end: %d\n", events[i][0], events[i][1]);
  */

  Heap *heap = create_heap(eventsSize);
  int today = events[0][0];
  int idx = 0;
  int result = 0;

  /*
  - Heap is NOT empty: There is at least one available event. Attend one today, then advance one day.
  - Heap is empty: There is no available event. Jump to the next event's starting day.
  */
  while (idx < eventsSize || heap->size > 0)
  {
    if (heap->size == 0 && idx < eventsSize)
      today = events[idx][0];

    // 1. Process ALL events that start today.
    while (idx < eventsSize && events[idx][0] <= today)
    {
      int start = events[idx][0];
      int end = events[idx][1];
      push_min_heap(heap, (Event){start, end});

      idx++;
    }

    // 2. Attend ONLY 1 event has the earliest end date AND not end yet.
    // Ignore event that already ended.
    Event e;
    while (heap->size > 0 && heap->arr[0].end < today)
      pop_min_heap(heap, &e);

    // Attend event that has the earliest end date.
    if (heap->size > 0 && heap->arr[0].start <= today)
    {
      result++;
      today++;
      pop_min_heap(heap, &e);      
    }
  }

  return result;
}