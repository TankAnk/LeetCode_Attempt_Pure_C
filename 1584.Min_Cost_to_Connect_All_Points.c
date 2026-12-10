int distance(int x1, int y1, int x2, int y2)
{
  return abs(x1 - x2) + abs(y1 - y2);
}

int find(int *represents, int i)
{
  if (represents[i] != i)
    represents[i] = find(represents, represents[i]);

  return represents[i];
}

void unite(int u, int v, int *represents, int *rank)
{
  // Finding the representatives.
  u = find(represents, u);
  v = find(represents, v);

  if (u == v)
    return;

  if (rank[u] < rank[v])
    represents[u] = v;

  else if (rank[u] > rank[v])
    represents[v] = u;

  else
  {
    represents[v] = u;
    rank[u]++;
  }
}

typedef struct Edge
{
  int from;
  int to;
  int weight;
} Edge;

int compare(const void *a, const void *b)
{
  const Edge *e1 = a;
  const Edge *e2 = b;

  return (e1->weight > e2->weight) - (e1->weight < e2->weight);
}

int minCostConnectPoints(int **points, int pointsSize, int *pointsColSize)
{
  if (pointsSize <= 1)
    return 0;

  // Build the edges and sort.
  int edges_size = pointsSize * (pointsSize - 1) / 2;
  Edge *edges = malloc(edges_size * sizeof(*edges));
  int idx = 0;
  for (int i = 0; i < pointsSize; i++)
  {
    for (int j = i + 1; j < pointsSize; j++)
    {
      int dist = distance(points[i][0], points[i][1], points[j][0], points[j][1]);
      edges[idx++] = (Edge){i, j, dist};
    }
  }

  qsort(edges, edges_size, sizeof(*edges), compare);

  // Build represents and rank array.
  int represents[pointsSize];
  int rank[pointsSize];
  for (int i = 0; i < pointsSize; i++)
  {
    represents[i] = i;
    rank[i] = 0;
  }

  /*
  - Pick the smallest edge.
  - Check if it forms a cycle:
    + If the cycle is not formed, include this edge.
    + Else, discard it.
  - Repeat until there are (V-1) edges.
  */
  int result = 0;
  int edges_used = 0;

  for (int i = 0; i < edges_size && edges_used < pointsSize - 1; i++)
  {
    int u = edges[i].from;
    int v = edges[i].to;

    if (find(represents, u) == find(represents, v))
      continue;

    unite(u, v, represents, rank);

    result += edges[i].weight;
    edges_used++;
  }

  free(edges);
  return result;
}
