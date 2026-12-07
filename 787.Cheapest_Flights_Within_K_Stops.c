int solve(int **graph, int **memo, int city_cnt, int n, int src, int dst, int max_city)
{
  if (city_cnt > max_city)
    return -1;

  if (src == dst)
    return 0;

  if (memo[src][city_cnt] != -2)
    return memo[src][city_cnt];

  int min_time = INT_MAX;
  for (int city = 0; city < n; city++)
  {
    if (graph[src][city] != -1)
    {
      int curr_time = solve(graph, memo, city_cnt + 1, n, city, dst, max_city);
      if (curr_time != -1)
      {
        int total_time = graph[src][city] + curr_time;

        if (total_time < min_time)
          min_time = total_time;
      }
    }
  }

  memo[src][city_cnt] = (min_time < INT_MAX) ? min_time : -1;
  return memo[src][city_cnt];
}

int findCheapestPrice(int n, int **flights, int flightsSize, int *flightsColSize, int src, int dst, int k)
{
  // Build the nxn graph.
  // graph[i][j]: the cost of travel from i to j.
  int **graph = malloc(n * sizeof(*graph));
  for (int i = 0; i < n; i++)
  {
    graph[i] = malloc(n * sizeof(**graph));
    memset(graph[i], -1, n * sizeof(**graph));
  }

  // Poplutate the graph.
  for (int i = 0; i < flightsSize; i++)
    graph[flights[i][0]][flights[i][1]] = flights[i][2];

  // Calculate maximum allowed cities visited for k stop.
  int max_city = k + 2;

  /*
  memo[src][city_cnt]: minimum remaining cost to reach dst, starting at src, having visited city_cnt cities.
  -2: Not calculated yet.
  -1: Calculated but invalid route.
  0+: Minimum remaining cost.
  */

  int **memo = malloc(n * sizeof(*memo));
  for (int i = 0; i < n; i++)
  {
    memo[i] = malloc((max_city + 1) * sizeof(**memo));
    for (int j = 0; j <= max_city; j++)
      memo[i][j] = -2;
  }

  int result = solve(graph, memo, 1, n, src, dst, max_city);

  for (int i = 0; i < n; i++)
    free(graph[i]);
  free(graph);
  return result;
}
