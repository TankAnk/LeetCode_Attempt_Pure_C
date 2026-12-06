/*
Parallel transmissions don't add their durations together.
We care about when the last vertex receives the signal.

Ex: [[2,1,1],[2,3,1],[3,4,1]]; n = 4; k = 2
(2)---1--->(1)
|
1
|
v
(3)---1--->(4)

Signal at vertex (2) travel to both vertex (1) and vertex (3) in 1s.
Signal at vertex (3) travel to vertex (4) in 1s
--> Total 2s.
*/

// Struct for a node in doubly linked list.
typedef struct Node {
  int value;
  struct Node *prev;
  struct Node *next;
} Node;

// Struct for doubly linked list.
typedef struct {
  Node *head;
  Node *tail;
} List;

// Initialize an empty doubly linked list.
List *create_list()
{
  List *list = malloc(sizeof(*list));
  list->head = NULL;
  list->tail = NULL;

  return list;
}

bool is_empty(List *list)
{
  return (!list || !list->head);
}

// Insert a value at the rear of the doubly linked list.
bool push_back(List *list, int value)
{
  Node *node = malloc(sizeof(*node));
  if (!node)
    return false;

  node->value = value;
  node->prev = list->tail;
  node->next = NULL;

  if (list->tail)
    list->tail->next = node;
  else
    list->head = node;

  list->tail = node;

  return true;
}

// Delete a node from the doubly linked list.
void remove_node(List *list, Node *node)
{
  if (node->prev)
    node->prev->next = node->next;
  else
    list->head = node->next;

  if (node->next)
    node->next->prev = node->prev;
  else
    list->tail = node->prev;

  free(node);
}

void free_list(List *list)
{
  if (!list)
    return;

  Node *curr = list->head;

  while (curr)
  {
    Node *next = curr->next;
    free(curr);
    curr = next;
  }

  free(list);
}

/*
Core idea: At every second, check how many vertices receive the signal
*/
int networkDelayTime(int **times, int timesSize, int *timesColSize, int n, int k)
{
  int result = 0;

  // received[i] = The earliest time vertex i + 1 received the signal.
  int received[n];
  memset(received, -1, n * sizeof(*received));
  // Starting signal from vertex k.
  received[k - 1] = 0;
  // Keep track of how many distinct vertex the signal reached.
  int cnt = 0;

  // Build the nxn graph.
  // graph[i][j] = how many second the signal needs to travel from vertex i + 1 to vertex j + 1.
  int **graph = malloc(n * sizeof(*graph));
  for (int i = 0; i < n; i++)
  {
    graph[i] = malloc(n * sizeof(**graph));
    memset(graph[i], -1, n * sizeof(**graph));
  }

  // neighbours[i] = how many outgoing neighbors of vertex i + 1 that haven't received the signal.
  int neighbours[n];
  memset(neighbours, 0, n * sizeof(*neighbours));

  for (int i = 0; i < timesSize; i++)
  {
    graph[times[i][0] - 1][times[i][1] - 1] = times[i][2];
    neighbours[times[i][0] - 1]++;
  }

  // Decrease the neigbours count for vertices that point to the starting vertex.
  for (int pre = 0; pre < n; pre++)
    if (graph[pre][k - 1] != -1)
      neighbours[pre]--;

  /*
  Double linked list contains vertex that:
  - Already received the signal AND
  - Still have outgoing vertexs.
  */
  List *list = create_list();
  push_back(list, k - 1);

  int second = 0;
  while (!is_empty(list))
  {
    // Check for all vertices in the list.
    Node *curr = list->head;
    while (curr)
    {
      int vertex = curr->value;

      // If there is no outgoing edges from this vertex, we are done with it.
      if (neighbours[vertex] <= 0)
      {
        Node *next = curr->next;
        remove_node(list, curr);
        cnt++;
        curr = next;
        continue;
      }

      // Check for every outgoing edges from this vertex.
      for (int out = 0; out < n; out++)
      {
        /*
        If an outgoing vertex which:
        - Not yet received any signal AND
        - Will receive a signal from the current vertex.

        Then we:
        - Push it in the doubly linked list.
        - Record the time it receive the signal.
        - Decrease the neighbours count of ALL the vertices that point to it;
        */
        if (received[out] == - 1 && received[vertex] + graph[vertex][out] == second)
        {
          push_back(list, out);
          received[out] = second;

          for (int pre = 0; pre < n; pre++)
            if (graph[pre][out] != -1)
              neighbours[pre]--;

          // Only record for a meaningful change, or
          // when we know that a vertex receive the signal.
          result = second;
        }
      }

      curr = curr->next;
    }

    second++;
  }

  // If the visited vertices are less than the total vertices,
  // the graph is disconnected.
  for (int i = 0; i < n; i++)
    free(graph[i]);
  free(graph);
  free_list(list);

  return (cnt == n ? result : -1);
}
