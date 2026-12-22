int cmp(const void *a, const void *b)
{
  int x = *(const int *)a;
  int y = *(const int *)b;

  if (x > y)
    return -1;

  if (x < y)
    return 1;

  return 0; 
}
/*
- At any match, we can use it to extend 1 of 4 sides.
- Return true if all the matches are used and all 4 sides have equal length.

Optimization:
- Sort in descending order: As we try to place longer matchsticks first, which helps us fail faster if a solution doesn't exist.
- Avoid duplicate states:
  + If edges[i] == 0 after rollback, we just finished exploring the first empty edge. All subsequent edges are also empty, so we can break.
  + If edges[i] != 0, we just tried an already occupied edge. We must continue searching.
*/
bool solve(int *matchsticks, int matchsticksSize, int idx, int max_len, int *edges)
{
  if (edges[0] > max_len || edges[1] > max_len || edges[2] > max_len || edges[3] > max_len)
    return false;

  if (idx >= matchsticksSize)
    return (edges[0] == edges[1] && edges[1] == edges[2] && edges[2] == edges[3]);

  for (int i = 0; i < 4; i++)
  {
    if (edges[i] + matchsticks[idx] > max_len)
      continue;

    edges[i] += matchsticks[idx];

    if (solve(matchsticks, matchsticksSize, idx + 1, max_len, edges))
      return true;

    edges[i] -= matchsticks[idx];
    
    // Skip equivalent empty sides.
    if (edges[i] == 0)
      break;
  }

  return false;
}

bool makesquare(int *matchsticks, int matchsticksSize)
{
  qsort(matchsticks, matchsticksSize, sizeof(*matchsticks), cmp);

  int total_length = 0;
  for (int i = 0; i < matchsticksSize; i++)
    total_length += matchsticks[i];

  if (total_length % 4 != 0)
    return false;

  int edges[4] = {0};

  return solve(matchsticks, matchsticksSize, 0, total_length / 4, edges);
}