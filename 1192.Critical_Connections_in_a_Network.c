/*
- disc[i]: When we first visit vertex i.
- low[i]: The earliest discovery TIME of a vertex reachable from vertex i or any of its i's descendants.
- disc[] and low[] store discovery timestamps, not vertex idx.

For edge (A, B):
If the earliest discovery time reachable from vertex B (or its descendants) is greater than the first discovery time of A, then the subtree rooted at B cannot reach A (or ancestor of A) without using edge (A,B).
--> low[B] > disc[A] indicates (A,B) is critical.

Ex1:

 0 (a)
/ \
1 2 (b)
\ /
 3
vert = [0 1 3 2]
disc = [1 2 3 4]
low  = [1 1 1 1]

(0,2): Vertex 2 can reach vertex 0 through its descendant 3, therefore:
- low[2] = disc[0] = 1 OR low[2] = 1 <= disc[0] = 1
- The subtree rooted at 2 has an alternative route back to 0.
- (0, 2) is not critical

Ex2:
0 (a)
|
1
|
2 (b)
vert = [0 1 2]
disc = [1 2 3]
low  = [1 2 3]

(0,2): There are no alternative routes:
- low[2] = 3, disc[0] = 1 OR low[2] > disc[0]
- (0, 2) is critical

For vertex u and its neighbor v:
- If v is not visited:
  + Recursively visit v.
  + v becomes a DFS child of u.
  + Update: low[u] = min(low[u], low[v]).
  + Reason: v is a descendant of u, whatever the subtree rooted at v can reach, the subtree rooted at u can also reach.

- Else:
  + v is an ancestor of u in the DFS tree.
  + Update: low[u] = min(low[u], disc[v])
  + Reason: This edge directly connects u to v, we can immediately reach v, whose discovery time is disc[v].
*/
void solve(int n, int vertex, int parent, int *time, int **graph, int *degree, int *disc, int *low, bool *visited, int ***result, int **returnColumnSizes, int *returnSize, int *capacity)
{
  // Discover this vertex.
  visited[vertex] = true;
  disc[vertex] = ++(*time);
  low[vertex] = disc[vertex];

  for (int i = 0; i < degree[vertex]; i++)
  {
    int neighbor = graph[vertex][i];

    // Skip the edge back to the parent.
    if (neighbor == parent)
      continue;

    if (!visited[neighbor])
    {
      // Explore the DFS subtree.
      solve(n, neighbor, vertex, time, graph, degree, disc, low, visited, result, returnColumnSizes, returnSize, capacity);

      // Propagate the lowest reachable discovery time.
      if (low[neighbor] < low[vertex])
        low[vertex] = low[neighbor];

      // Check whether the tree edge is a bridge.
      if (low[neighbor] > disc[vertex])
      {
        if (*returnSize == *capacity)
        {
          *capacity *= 2;
          *result = realloc(*result, *capacity * sizeof(**result));
          *returnColumnSizes = realloc(*returnColumnSizes, *capacity * sizeof(**returnColumnSizes));
        }

        (*result)[*returnSize] = malloc(2 * sizeof(int));
        (*result)[*returnSize][0] = vertex;
        (*result)[*returnSize][1] = neighbor;
        (*returnColumnSizes)[*returnSize] = 2;
        (*returnSize)++;
      }
    }

    else
    {
      // Back edge: update using the neighbor's discovery time.
      if (disc[neighbor] < low[vertex])
        low[vertex] = disc[neighbor];
    }
  }
}

int** criticalConnections(int n, int** connections, int connectionsSize, int* connectionsColSize, int* returnSize, int** returnColumnSizes)
{
  // 1. Allocate adjacency-list structures.
  int **graph = malloc(n * sizeof(*graph));
  // degree[i]: how many edges involve vertex i.
  int *degree = calloc(n, sizeof(*degree));

  // 2. Count the number of neighbors of each vertex.
  for (int i = 0; i < connectionsSize; i++)
  {
    int u = connections[i][0];
    int v = connections[i][1];

    degree[u]++;
    degree[v]++;
  }

  // 3. Allocate exact space for each adjacency list.
  for (int i = 0; i < n; i++)
    graph[i] = malloc(degree[i] * sizeof(**graph));

  // 4. Populate adjacency lists.
  // index[i]: the next available position in graph[i].
  int *index = calloc(n, sizeof(*index));

  for (int i = 0; i < connectionsSize; i++)
  {
    int u = connections[i][0];
    int v = connections[i][1];

    graph[u][index[u]++] = v;
    graph[v][index[v]++] = u;
  }

  free(index);

  // 5. Allocate DFS structures.
  int *disc = calloc(n, sizeof(*disc));
  int *low = calloc(n, sizeof(*low));
  bool *visited = calloc(n, sizeof(*visited));

  int time = 0;

  // 6. Allocate result structures.
  *returnSize = 0;
  int capacity = 128;

  int **result = malloc(capacity * sizeof(*result));
  *returnColumnSizes = malloc(capacity * sizeof(**returnColumnSizes));

  // 7. Run DFS.
  for (int i = 0; i < n; i++)
    if (!visited[i])
      solve(n, i, -1, &time, graph, degree, disc, low, visited, &result, returnColumnSizes, returnSize, &capacity);

  // 8. Free temporary memory.
  for (int i = 0; i < n; i++)
    free(graph[i]);

  free(graph);
  free(degree);
  free(disc);
  free(low);
  free(visited);

  return result;
}
