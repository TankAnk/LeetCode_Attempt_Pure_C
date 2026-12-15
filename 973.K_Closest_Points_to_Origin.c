typedef struct Point
{
  int x;
  int y;
  int dist;
} Point;

void swap(Point *a, Point *b)
{
  Point tmp = *a;
  *a = *b;
  *b = tmp;
}

typedef struct Heap
{
  Point *points;
  int size;
  int capacity;
} Heap;

Heap *create_heap(int capacity)
{
  Heap *heap = malloc(sizeof(*heap));
  heap->size = 0;
  heap->capacity = capacity;
  heap->points = malloc(capacity * sizeof(*heap->points));

  return heap;
}

void fix_up(Heap *heap, int idx)
{
  while (idx > 0 && heap->points[(idx - 1) / 2].dist < heap->points[idx].dist)
  {
    swap(&heap->points[(idx - 1) / 2], &heap->points[idx]);
    idx = (idx - 1) / 2;
  }
}

bool push_max_heap(Heap *heap, Point p)
{
  if (heap->size == heap->capacity)
    return false;

  heap->points[(heap->size)++] = p; 
  fix_up(heap, heap->size - 1);

  return true;
}

void fix_down(Heap *heap, int idx)
{
  while (1)
  {
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;
    int largest = idx;
 
    if (left < heap->size && heap->points[left].dist > heap->points[largest].dist)
      largest = left;

    if (right < heap->size && heap->points[right].dist > heap->points[largest].dist)
      largest = right;
 
    if (largest != idx)
    {
      swap(&heap->points[idx], &heap->points[largest]);
      idx = largest;
    } else {
        break;
    }
  }
}

bool pop_max_heap(Heap *heap, Point *out)
{
  if (heap->size == 0)
    return false;

  *out = heap->points[0];
  heap->size--;
 
  if (heap->size > 0)
  {
    heap->points[0] = heap->points[heap->size];
    fix_down(heap, 0);
  }
  
  return true;
}

void free_heap(Heap *heap)
{
  if (!heap)
    return;

  free(heap->points);
  free(heap);
}

int square_euclidean_distance_origin(int x, int y)
{
  return x * x + y * y;
}

int **kClosest(int **points, int pointsSize, int *pointsColSize, int k, int *returnSize, int **returnColumnSizes)
{
  Heap *heap = create_heap(k);
  for (int i = 0; i < pointsSize; i++)
  {
    int x = points[i][0];
    int y = points[i][1];
    int dist = square_euclidean_distance_origin(x, y);

    // If there are less than k points, just push.
    if (heap->size < heap->capacity)
      push_max_heap(heap, (Point){x, y, dist});

    // If there are already k points in heap.
    else
    {
      // If the current distance is more than or equal to the root distance, ignore it.
      if (dist >= heap->points[0].dist)
        continue;

      // If the current distance is less than the root distance, pop root and push current point.
      // Or just replace the root with the current point and fix down.
      else
      {
        heap->points[0] = (Point){x, y, dist};
        fix_down(heap, 0);
      }
    }
  }

  *returnSize = k;
  *returnColumnSizes = malloc(k * sizeof(**returnColumnSizes));
  int **result = malloc(k * sizeof(*result));
  for (int i = 0; i < k; i++)
  {
    (*returnColumnSizes)[i] = 2;
    result[i] = malloc(2 * sizeof(**result));
    result[i][0] = heap->points[i].x;
    result[i][1] = heap->points[i].y;
  }

  free_heap(heap);
  return result;
}