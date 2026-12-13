/*========== MAX HEAP FOR PROFIT ==========*/
typedef struct Project
{
  int profit;
  int capital;
} Project;

typedef struct MaxHeap
{
  Project *arr;
  int size;
  int capacity;
} MaxHeap;

void swap(Project *a, Project *b)
{
  Project tmp = *a;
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
  while (idx != 0 && parent >= 0 && heap->arr[parent].profit < heap->arr[idx].profit)
  {
    swap(&heap->arr[parent], &heap->arr[idx]);
    idx = parent;
    parent = get_parent(idx);
  }
}

bool push(MaxHeap *heap, Project n)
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

    if (left < heap->size && heap->arr[left].profit > heap->arr[largest].profit)
      largest = left;

    if (right < heap->size && heap->arr[right].profit > heap->arr[largest].profit)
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

bool pop(MaxHeap *heap, Project *out)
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

// Sort ascending by capital.
void quick_sort(Project *projects, int left, int right)
{
  if (left >= right)
    return;

  int i = left;
  int j = right;
  int pivot = projects[left + (right - left) / 2].capital;

  while (i <= j)
  {
    while (projects[i].capital < pivot)
      i++;

    while (projects[j].capital > pivot)
      j--;

    if (i <= j)
    {
      swap(&projects[i], &projects[j]);
      i++;
      j--;
    }
  }

  if (left < j)
    quick_sort(projects, left, j);

  if (i < right)
    quick_sort(projects, i, right);
}

void print_heap(MaxHeap *heap)
{
  if (heap->size == 0)
  {
    printf("Empty heap!\n");
    return;
  }

  for (int i = 0; i < heap->size; i++)
    printf("(%d, %d) ", heap->arr[i].profit, heap->arr[i].capital);
  printf("\n");
}

/*
- k: maximum distinct projects taken.
- w: initial capital (money or other assets used to fund a business.)
- We do not consume capital to start a project.

Approach:
- Sort all projects descending based on capital.
- At a certain w (capital):
  + Push all affordable projects into the max heap.
  + If there is no project left, return.
  + Else, pop the project with the highest profit and proceed.
*/
int findMaximizedCapital(int k, int w, int *profits, int profitsSize, int *capital, int capitalSize)
{
  Project *projects = malloc(profitsSize * sizeof(*projects));
  for (int i = 0; i < profitsSize; i++)
    projects[i] = (Project){profits[i], capital[i]};

  // Acsending sort by capital.
  quick_sort(projects, 0, profitsSize - 1);

  /*
  for (int i = 0; i < profitsSize; i++)
    printf("(%d, %d)\n", projects[i].profit, projects[i].capital);
  */

  MaxHeap *heap = create(profitsSize);
  int project_cnt = 0;
  int i = 0;
  while (project_cnt < k)
  {
    // Push ALL currently affordable projects.
    while (i < profitsSize && projects[i].capital <= w)
    {
      push(heap, projects[i]);
      i++;
    }

    // Pop the affordable project with the highest profit.
    Project p;

    // If no affordable projects remain, return.
    if (!pop(heap, &p))
      break;

    w += p.profit;
    project_cnt++;
  }

  free(projects);
  free_heap(heap);
  return w;
}
