/*========== MAX HEAP ==========*/
// A node in the MaxHeap.
typedef struct Node
{
  double probability;
  int vertex;
} Node;

void swap(Node *a, Node *b)
{
  Node tmp = *a;
  *a = *b;
  *b = tmp;
}

// MaxHeap to maintain the vertex with the highest probability.
typedef struct MaxHeap
{
  Node *array;
  int size;
  int capacity;
} MaxHeap;

MaxHeap *create(int capacity)
{
  MaxHeap *heap = malloc(sizeof(*heap));
  heap->capacity = capacity;
  heap->size = 0;
  heap->array = malloc(capacity * sizeof(*heap->array));
  return heap;
}

void push(MaxHeap *heap, Node *n)
{
  if (heap->size == heap->capacity)
    return;

  int i = heap->size;
  heap->array[i] = *n;
  heap->size++;

  // Fix up
  while (i > 0 && heap->array[(i - 1) / 2].probability < heap->array[i].probability)
  {
    swap(&heap->array[(i - 1) / 2], &heap->array[i]);
    i = (i - 1) / 2;
  }
}

bool pop(MaxHeap *heap, Node *out)
{
  if (heap->size == 0)
    return false;

  *out = heap->array[0];
  heap->array[0] = heap->array[heap->size - 1];
  heap->size--;

  // Fix down
  int i = 0;
  while (1)
  {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int largest = i;

    if (left < heap->size && heap->array[left].probability > heap->array[largest].probability)
      largest = left;

    if (right < heap->size && heap->array[right].probability > heap->array[largest].probability)
      largest = right;

    if (largest!= i)
    {
      swap(&heap->array[i], &heap->array[largest]);
      i = largest;
    } else{
        break;
    }
  }

  return true;
}

void free_heap(MaxHeap *heap)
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
  double probability;
} Neighbor;

typedef struct AdjList
{
  Neighbor *neighbors;
  int size;
  int capacity;
} AdjList;

void free_list(AdjList *list)
{
  if (!list)
    return;

  for (int i = 0; i < list->size; i++)
    free(list[i].neighbors);

  free(list);
}

/* This problem search for maximum probability and by multiplying probability.
- Create prob[] of size n and initialize all values to -1 since no paths are known yet.
- Set the probability of the source vertex to 1 and insert it into the priority queue.
- While the priority queue is not empty AND the probability for the end vertex is not calculated:
  + Pop the vertex u with the smallest distance value.
  + For each neighbor v of u, check if the path through u gives a larger probability than the current prob[v].
  + If it does, update prob[v] = prob[u] * probability and push (prob[v], v) into the priority queue.
  + Continue this process until the priority queue becomes empty.
*/
double maxProbability(int n, int **edges, int edgesSize, int *edgesColSize, double *succProb, int succProbSize, int start_node, int end_node)
{
  // Build the adjacency list.
  AdjList *graph = calloc(n, sizeof(*graph));
  for (int i = 0; i < edgesSize; i++)
  {
    graph[edges[i][0]].capacity++;
    graph[edges[i][1]].capacity++;
  }

  for (int i = 0; i < n; i++)
    graph[i].neighbors = malloc(graph[i].capacity * sizeof(*graph[i].neighbors));

  for (int i = 0; i < edgesSize; i++)
  {
    int u = edges[i][0];
    int v = edges[i][1];

    graph[u].neighbors[graph[u].size++] = (Neighbor){v, succProb[i]};
    graph[v].neighbors[graph[v].size++] = (Neighbor){u, succProb[i]};
  }

  // prob[i]: The highest probability from the source to vertex i.
  double prob[n];
  for (int i = 0; i < n; i++)
    prob[i] = -1.0;
  prob[start_node] = 1.0;

  MaxHeap *heap = create(2 * edgesSize + 1);
  push(heap, &(Node){1, start_node});

  // Stop when the heap is empty.
  while (heap->size > 0)
  {
    // Pop the root.
    Node curr;
    pop(heap, &curr);
    int u = curr.vertex;

    // For each adjacent vertex of the current vertex.
    for (int i = 0; i < graph[u].size; i++)
    {
      Neighbor neighbor = graph[u].neighbors[i];
      int v = neighbor.vertex;
      double edge_prob = neighbor.probability;
      double curr_prob = prob[u] * edge_prob;

      // If the path through u gives a larger probability
      if (prob[v] < curr_prob)
      {
        prob[v] = curr_prob;
        push(heap, &(Node){prob[v], v});
      }
    }
  }

  free_heap(heap);
  free_list(graph);
  return (prob[end_node] != -1 ? prob[end_node] : 0);
}
