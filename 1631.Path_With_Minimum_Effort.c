/*========== MIN HEAP ==========*/
typedef struct Node
{
  long long effort;
  int vertex;
} Node;

void swap(Node *a, Node *b)
{
  Node tmp = *a;
  *a = *b;
  *b = tmp;
}

typedef struct MinHeap
{
  Node *array;
  int capacity;
  int size;
} MinHeap;

// Function to create a new min heap
MinHeap* create(int capacity) {
  MinHeap *heap = malloc(sizeof(*heap));
  heap->capacity = capacity;
  heap->size = 0;
  heap->array = malloc(capacity * sizeof(*heap->array));
  return heap;
}

bool push(MinHeap *heap, Node n)
{
  if (heap->size == heap->capacity)
    return false;

  heap->array[heap->size] = n;
  int current = heap->size;
  heap->size++;

  while (current > 0 && heap->array[(current - 1) / 2].effort > heap->array[current].effort)
  {
    swap(&heap->array[current], &heap->array[(current - 1) / 2]);
    current = (current - 1) / 2;
  }

  return true;
}

bool pop(MinHeap *heap, Node *out)
{
  if (heap->size == 0)
    return false;

  *out = heap->array[0];
  heap->array[0] = heap->array[heap->size - 1];
  heap->size--;

  int current = 0;
  while (1)
  {
    int leftChild = 2 * current + 1;
    int rightChild = 2 * current + 2;
    int smallest = current;

    if (leftChild < heap->size && heap->array[leftChild].effort < heap->array[smallest].effort)
      smallest = leftChild;

    if (rightChild < heap->size && heap->array[rightChild].effort < heap->array[smallest].effort)
      smallest = rightChild;

    if (smallest!= current)
    {
      swap(&heap->array[current], &heap->array[smallest]);
      current = smallest;
    } else {
        break;
    }
  }

  return true;
}

void free_heap(MinHeap *heap)
{
  if (!heap)
    return;

  free(heap->array);
  free(heap);
}

/*
1. What's the LARGEST height difference we must undergo along your route.
2. Among all possible routes, find the one whose largest height difference is the SMALLEST.
*/

int minimumEffortPath(int **heights, int heightsSize, int *heightsColSize)
{
  int total_vertices = heightsSize * heightsColSize[0];
  /*
  min_efforts[i]: minimum effort to go from source vertex to vertex i.
  2D to 1D: idx = row * col_size + col
  1D to 2D:
  row = idx / col_size
  col = idx % col_size
  */
  int min_efforts[total_vertices];
  for (int i = 0; i < total_vertices; i++)
    min_efforts[i] = INT_MAX;
  min_efforts[0] = 0;

  MinHeap *heap = create(2 * total_vertices);
  push(heap, (Node){0, 0});

  while (heap->size > 0)
  {
    Node curr;
    pop(heap, &curr);

    int u = curr.vertex;

    // Skip outdated entries.
    if (curr.effort > min_efforts[u])
      continue;

    // Destination reached.
    if (u == total_vertices - 1)
      return curr.effort;

    // Recover 2D coordinates
    int row = u / heightsColSize[0];
    int col = u % heightsColSize[0];

    // Four-directional movement
    // Up, down, left, right.
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0,-1, 1};

    for (int d = 0; d < 4; d++)
    {
      int nr = row + dr[d];
      int nc = col + dc[d];

      // Boundary checking.
      if (nr < 0 || nr >= heightsSize || nc < 0 || nc >= heightsColSize[0])
        continue;

      // Convert neighbor coordinates to vertex idx.
      int v = nr * heightsColSize[0] + nc;

      // Calculate the height difference between the current cell and its neighbor.
      int edge_effort = abs(heights[row][col] - heights[nr][nc]);

      // Determine the largest height difference encountered along this path.
      int new_effort = (curr.effort > edge_effort) ? curr.effort : edge_effort;

      // Check if this path has a smaller maximum difference
      if (new_effort < min_efforts[v])
      {
        min_efforts[v] = new_effort;
        push(heap, (Node){new_effort, v});
      }
    }
  }

  return min_efforts[total_vertices - 1];
}
