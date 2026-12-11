int numBusesToDestination(int **routes, int routesSize, int *routesColSize, int source, int target)
{
  if (source == target)
    return 0;

  // Find the maximum stop number (or vertex id) because it can be any arbitrary number.
  int max_stop = -1;
  for (int i = 0; i < routesSize; i++)
    for (int j = 0; j < routesColSize[i]; j++)
      if (max_stop < routes[i][j])
        max_stop = routes[i][j];

  if (source > max_stop || target > max_stop)
    return -1;

  // min_bus[i]: Minimum number of bus to reach stop i from source.
  int min_bus[max_stop + 1];
  for (int i = 0; i < max_stop + 1; i++)
    min_bus[i] = INT_MAX;
  min_bus[source] = 0;

  // Did we dicover any improvement?
  bool flag = true;
  while (flag)
  {
    flag = false;
    for (int i = 0; i < routesSize; i++)
    {
      int bus_cnt = INT_MAX;

      // Among all the stops on this route, what's the cheapest so far to reach one of them?
      for (int j = 0; j < routesColSize[i]; j++)
        if (bus_cnt > min_bus[routes[i][j]])
          bus_cnt = min_bus[routes[i][j]];

      if (bus_cnt == INT_MAX)
        continue;

      // Bus_cnt: cheapest bus reachable so far.
      // Get on that bus, so +1.
      bus_cnt++;

      // I can now reach every stop on this route the bus I just got in.
      // If that is better than what I previously knew, update it.
      for (int j = 0; j < routesColSize[i]; j++)
      {
        if (bus_cnt < min_bus[routes[i][j]])
        {
          min_bus[routes[i][j]] = bus_cnt;

          // We just dicovered a new/better route, keep going.
          flag = true;
        }
      }
    }
  }

  return (min_bus[target] != INT_MAX ? min_bus[target] : -1);
}
