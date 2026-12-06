bool is_safe(int **graph, int *graphColSize, int *state, int node, bool *visited)
{
  if (state[node] != -1)
    return state[node];

  // Loop detected.
  if (visited[node])
    return (state[node] = false);

  // Mark this node as visited.
  visited[node] = true;

  // Explore this node.
  for (int i = 0; i < graphColSize[node]; i++)
  {
    // If any of its path is unsafe, this node is unsafe.
    if (!is_safe(graph, graphColSize, state, graph[node][i], visited))
    {
      // We finish exploring this node, unvisit it.
      visited[node] = false;
      return (state[node] = false);
    }
  }

  // We finish exploring this node, unvisit it.
  visited[node] = false;
  return (state[node] = true);
}

int *eventualSafeNodes(int **graph, int graphSize, int *graphColSize, int *returnSize)
{
  int *result = NULL;
  *returnSize = 0;
  /*
  0: not safe
  1: safe
  -1: undefined
  */
  int state[graphSize];
  memset(state, -1, graphSize * sizeof(*state));

  // Terminal node is a safe node.
  // Find initial terminal nodes.
  // If this graph does not have at least 1 terminal node,
  // it has no safe node.
  bool found = false;
  for (int i = 0; i < graphSize; i++)
  {
    if (graphColSize[i] == 0)
    {
      found = true;
      // Mark this node as terminal (or safe).
      state[i] = 1;
    }
  }

  if (!found)
    return result;

  result = malloc(graphSize * sizeof(*result));
  bool visited[graphSize];
  memset(visited, 0, graphSize * sizeof(*visited));

  for (int i = 0; i < graphSize; i++)
    if (is_safe(graph, graphColSize, state, i, visited))
      result[(*returnSize)++] = i;

  return result;
}
