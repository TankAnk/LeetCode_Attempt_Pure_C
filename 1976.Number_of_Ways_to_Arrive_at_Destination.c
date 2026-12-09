#define MOD 1000000007

/*========== MIN HEAP ==========*/
typedef struct Node
{
  long long time;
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

  while (current > 0 && heap->array[(current - 1) / 2].time > heap->array[current].time)
  {
    swap(&heap->array[current], &heap->array[(current - 1) / 2]);
    current = (current - 1) / 2;
  }

  return true;
}

bool pop(MinHeap *heap, Node *out)
{
  if (heap->size == 0)
    return false;;

  *out = heap->array[0];
  heap->array[0] = heap->array[heap->size - 1];
  heap->size--;

  int current = 0;
  while (1)
  {
    int leftChild = 2 * current + 1;
    int rightChild = 2 * current + 2;
    int smallest = current;

    if (leftChild < heap->size && heap->array[leftChild].time < heap->array[smallest].time)
      smallest = leftChild;

    if (rightChild < heap->size && heap->array[rightChild].time < heap->array[smallest].time)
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

/*========== NEIGHBOURS LIST ==========*/
typedef struct Neighbor
{
  int vertex;
  double time;
} Neighbor;

typedef struct AdjListNode
{
  Neighbor *neighbors;
  int size;
} AdjListNode;

void free_list(AdjListNode *list)
{
  if (!list)
    return;

  for (int i = 0; i < list->size; i++)
    free(list[i].neighbors);

  free(list);
}

int countPaths(int n, int **roads, int roadsSize, int *roadsColSize)
{
  long long result = 0;

  AdjListNode *list = calloc(n, sizeof(*list));
  for (int i = 0; i < roadsSize; i++)
  {
    list[roads[i][0]].size++;
    list[roads[i][1]].size++;
  }

  for(int i = 0; i < n; i++)
  {
    list[i].neighbors = malloc(list[i].size * sizeof(*list[i].neighbors));
    list[i].size = 0; // Reuse as index.
  }

  for (int i = 0; i < roadsSize; i++)
  {
    int u = roads[i][0];
    int v = roads[i][1];

    list[u].neighbors[list[u].size++] = (Neighbor){v, roads[i][2]};
    list[v].neighbors[list[v].size++] = (Neighbor){u, roads[i][2]};
  }

  // time[i]: shortest time (so far) from source vertex to vertex i.
  long long min_times[n];
  memset(min_times, -1, n * sizeof(*min_times));
  min_times[0] = 0;

  // ways[i]: total count of the path with minimum travel time from source vertex to vertex i.
  long long ways[n];
  ways[n - 1];
  memset(ways, 0, n * sizeof(*ways));
  ways[0] = 1;

  MinHeap *heap = create(n * (n - 1) / 2);
  push(heap, (Node){0, 0});

  while (heap->size > 0)
  {
    Node curr;
    pop(heap, &curr);
    int u = curr.vertex;

    // Ignore outdated entries.
    if (curr.time != min_times[u])
      continue;

    // printf("result: %ld, u: %d, min_times[u]: %d\n", result, u, min_times[u]);

    for (int i = 0; i < list[u].size; i++)
    {
      Neighbor neighbor = list[u].neighbors[i];
      int v = neighbor.vertex;
      long long curr_time = min_times[u] + neighbor.time;

      /*
      - Discover a NEW shortest path from v.
      - New path count: ways[u] because it must go through u.
      */
      if (min_times[v] == -1 || min_times[v] > curr_time)
      {
        min_times[v] = curr_time;
        push(heap, (Node){min_times[v], v});
        ways[v] = ways[u];
      }

      /*
      - Discover ANOTHER shortest path from v.
      - New path count: ways[u] (current path count) + ways[v] (path count that goes through u).
      */
      else if (min_times[v] == curr_time)
        ways[v] = (ways[u] + ways[v]) % MOD;
    }
  }

  free_heap(heap);
  free_list(list);
  return ways[n - 1];
}
