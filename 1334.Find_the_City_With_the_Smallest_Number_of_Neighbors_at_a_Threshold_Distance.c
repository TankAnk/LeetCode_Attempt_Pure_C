/*
- For each city i, count how many cities reachable from i within the threshholder.
- Return the city the smallest count.
*/
int findTheCity(int n, int **edges, int edgesSize, int *edgesColSize, int distanceThreshold)
{
  /*
  - Build nxn distance martrix.
  - Floyd–Warshall algorithm CAN TAKE NEGATIVE weight, but for this problem's constraint,
  we can use -1 as INFINITY.
  */
  int **dist = malloc(n * sizeof(*dist));
  for (int i = 0; i < n; i++)
  {
    dist[i] = malloc(n * sizeof(**dist));
    memset(dist[i], -1, n * sizeof(**dist));
  }

  for (int i = 0; i < edgesSize; i++)
  {
    dist[edges[i][0]][edges[i][1]] = edges[i][2];
    dist[edges[i][1]][edges[i][0]] = edges[i][2];
  }

  for (int i = 0; i < n; i++)
    dist[i][i] = 0;

  for (int k = 0; k < n; k++)
  {
    for (int src = 0; src < n; src++)
    {
      for (int des = 0; des < n; des++)
      {
        if (src == des || dist[src][k] == -1 || dist[k][des] == -1)
          continue;

        int curr_dist = dist[src][k] + dist[k][des];

        if (dist[src][des] == -1 || dist[src][des] > curr_dist)
          dist[src][des] = curr_dist;
      }
    }
  }

  int result = 0;
  int min = INT_MAX;
  for (int src = 0; src < n; src++)
  {
    int total = 0;
    for (int des = 0; des < n; des++)
      if (src != des && dist[src][des] != -1 && dist[src][des] <= distanceThreshold)
        total++;

    if (min >= total)
    {
      min = total;
      result = src;
    }
  }

  return result;
}
