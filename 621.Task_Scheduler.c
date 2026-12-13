/*
- To minimize idling:
  + Use priority queue as max heap that store the task with the largest frequency
  + If perform a task, decrease the frequency and fix down
  + When a task frequency go to 0, remove it from the heap

- Still need to check for n slots before?
  + Traverse the heap array, pick the task w/ largest frequency that was not performed within the interval, decrease its frequency, fix down?
  + Add last_performed field in the struct w/ -1 mean not performed?

Since all frequencies are nonnegative:
- A task whose frequency reaches 0 will sink towards the bottom during heap reordering.
- No task can have a frequency smaller than 0.
- Therefore, if heap[0].frequency == 0, there are no tasks with remaining work in that heap.
*/
typedef struct Node
{
  char task;
  int frequency;
  int next_available;
} Node;

void swap(Node *a, Node *b)
{
  Node tmp = *a;
  *a = *b;
  *b = tmp;
}

typedef struct MaxHeap
{
  Node *arr;
  int size;
  int capacity;
} MaxHeap;

MaxHeap *create(int capacity)
{
  MaxHeap *heap = malloc(sizeof(*heap));
  heap->capacity = capacity;
  heap->size = 0;
  heap->arr = malloc(capacity * sizeof(*heap->arr));

  return heap;
}

int get_parent(int i)
{
  return (i - 1) / 2;
}

int get_left_child(int i)
{
  return i * 2 + 1;
}

void fix_up(MaxHeap *heap, int idx)
{
  int parent = get_parent(idx);
  while (parent >= 0 && heap->arr[parent].frequency < heap->arr[idx].frequency)
  {
    swap(&heap->arr[parent], &heap->arr[idx]);
    idx = parent;
    parent = get_parent(idx);
  }
}

bool push(MaxHeap *heap, Node n)
{
  if (heap->size == heap->capacity)
    return false;

  heap->arr[(heap->size)++] = n;
  fix_up(heap, heap->size - 1);

  return true;
}

void fix_down(MaxHeap *heap, int idx)
{
  while (1)
  {
    int left = get_left_child(idx);
    int right = left + 1;
    int largest = idx;

    if (left < heap->size && heap->arr[left].frequency > heap->arr[largest].frequency)
      largest = left;

    if (right < heap->size && heap->arr[right].frequency > heap->arr[largest].frequency)
      largest = right;

    if (largest != idx)
    {
      swap(&heap->arr[idx], &heap->arr[largest]);
      idx = largest;
    }

    else
      break;
  }
}

void free_heap(MaxHeap *heap)
{
  if (!heap)
    return;

  free(heap->arr);
  free(heap);
}

int leastInterval(char *tasks, int tasksSize, int n)
{
  if (n == 0 || tasksSize <= 1)
    return tasksSize;

  MaxHeap *heap = create(26);
  int *counts = calloc(26, sizeof(*counts));
  for (int i = 0; i < tasksSize; i++)
    counts[tasks[i] - 'A']++;

  for (int i = 0; i < 26; i++)
    if (counts[i] > 0)
      push(heap, (Node){i + 'A', counts[i], 0});

  free(counts);

  /*
  for (int i = 0; i < heap->size; i++)
    printf("Task: %c, Frequency: %d, Available: %d\n", heap->arr[i].task, heap->arr[i].frequency, heap->arr[i].next_available);
  */

  int time = 0;
  while (heap->arr[0].frequency != 0)
  {
    /*
    - Find a task that:
      + Has the LARGEST frequency AND
      + Has available time less than or equal to current time.

    - If find a valid task:
      + Decrease the frequency of the task.
      + Update available time.
      + Fix down on that node.

    - If do not find any task, idle (just move on).
    */

    /*
    printf("Time: %d\n", time);
    for (int i = 0; i < heap->size; i++)
      printf("    Task: %c, Frequency: %d, Available: %d\n", heap->arr[i].task, heap->arr[i].frequency, heap->arr[i].next_available);
    */

    int best_idx = -1;
    int best_frequency = 0;
    for (int i = 0; i < heap->size; i++)
    {
      if (heap->arr[i].frequency > best_frequency && heap->arr[i].next_available <= time)
      {
        best_idx = i;
        best_frequency = heap->arr[i].frequency;
      }
    }

    if (best_idx != -1)
    {
      (heap->arr[best_idx].frequency)--;
      (heap->arr[best_idx].next_available) = n + time + 1;
      fix_down(heap, best_idx);
    }

    time++;
  }

  free_heap(heap);
  return time;
}
