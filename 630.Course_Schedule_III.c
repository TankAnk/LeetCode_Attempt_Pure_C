typedef struct Node
{
  int duration;
  int deadline;
} Node;

typedef struct MaxHeap
{
  Node *arr;
  int size;
  int capacity;
} MaxHeap;

void swap(Node *a, Node *b)
{
  Node tmp = *a;
  *a = *b;
  *b = tmp;
}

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
  while (idx != 0 && parent >= 0 && heap->arr[parent].duration < heap->arr[idx].duration)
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

    if (left < heap->size && heap->arr[left].duration > heap->arr[largest].duration)
      largest = left;

    if (right < heap->size && heap->arr[right].duration > heap->arr[largest].duration)
      largest = right;

    if (largest != idx)
    {
      swap(&heap->arr[largest], &heap->arr[idx]);
      idx = largest;
    }

    else
      break;
  }
}

bool pop(MaxHeap *heap, Node *out)
{
  if (heap->size == 0)
    return false;

  *out = heap->arr[0];
  swap(&heap->arr[0], &heap->arr[heap->size - 1]);
  (heap->size)--;

  fix_down(heap, 0);

  return true;
}

void free_heap(MaxHeap *heap)
{
  if (!heap)
    return;

  free(heap->arr);
  free(heap);
}

/*
- Sort the courses by deadlines.
- Maintain the courses taken in a max heap by duration.
- At every course:
  + Push the course to the heap and update total time.
  + If total time exceed the current course deadline: pop the course with the largest duration and substract its duration from total_time.
  + Else, keep moving.
*/

void print_heap(MaxHeap *heap)
{
  for (int i = 0; i < heap->size; i++)
    printf("    Du: %d, De: %d\n", heap->arr[i].duration, heap->arr[i].deadline);
}

void swap_course(int **course1, int **course2)
{
  int tmp_duration = (*course1)[0];
  int tmp_deadline = (*course1)[1];

  (*course1)[0] = (*course2)[0];
  (*course1)[1] = (*course2)[1];

  (*course2)[0] = tmp_duration;
  (*course2)[1] = tmp_deadline;
}

// Sort by deadlines.
void quick_sort(int **courses, int left, int right)
{
  if (left >= right)
    return;

  int i = left;
  int j = right;
  int pivot = courses[left + (right - left) / 2][1];

  while (i <= j)
  {
    while (courses[i][1] < pivot)
      i++;

    while (courses[j][1] > pivot)
      j--;

    if (i <= j)
    {
      swap_course(&courses[i], &courses[j]);
      i++;
      j--;
    }
  }

  if (left < j)
    quick_sort(courses, left, j);

  if (i < right)
    quick_sort(courses, i, right);
}

int scheduleCourse(int **courses, int coursesSize, int *coursesColSize)
{
  quick_sort(courses, 0, coursesSize - 1);

  /*
  for (int i = 0; i < coursesSize; i++)
    printf("%d, %d\n", courses[i][0], courses[i][1]);
  */

  MaxHeap *heap = create(coursesSize);
  int total_time = 0;

  for (int i = 0; i < coursesSize; i++)
  {
    int curr_duration = courses[i][0];
    int curr_deadline = courses[i][1];
    push(heap, (Node){curr_duration, curr_deadline});
    total_time += curr_duration;

    while (heap->size > 0 && (total_time > curr_deadline))
    {
      Node n;
      pop(heap, &n);
      total_time -= n.duration;
    }
  }

  int result = heap->size;
  free_heap(heap);
  return result;
}
