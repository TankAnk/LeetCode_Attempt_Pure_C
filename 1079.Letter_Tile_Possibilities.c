int cmp(const void *a, const void *b)
{
  int x = *(const char *)a;
  int y = *(const char *)b;

  if (x < y)
    return -1;
  if (x > y)
    return 1;
  return 0;
}

void solve(char *tiles, int max_len, int curr_len, int idx, bool *used, int *result)
{
  if (idx >= curr_len)
  {
    (*result)++;
    return;
  }

  for (int i = 0; i < max_len; i++)
  {
    /*
    - Must select identical characters from left to right.
    - Restrict the select order the indices representing identical characters, NOT the order of characters in the final permutation.

    Ex: A A A B <==> A0 A1 A2 B
    - Restricted order: A0 must come before A1, which must come before A2.
    - (A0 A1 B A2) and (A1 A0 B A2) and (A2 A0 B A1) are the same as the final result AABA, but the indices are different.
    - We allow only 1 path: A0 A1 B A2

    Constraint:
    - If: used[i - 1] == false && used[i] == false
    -> Skip i because i - 1 is still available. Selecting i instead of index i - 1 would produce an equivalent permutation.
    - If: used[i - 1] == true && used[i] == false
    -> Allow choosing i.
    */
    if (
      used[i] ||
      (i > 0 && (tiles[i - 1] == tiles[i]) && !used[i - 1])
    )
      continue;

    used[i] = true;
    solve(tiles, max_len, curr_len, idx + 1, used, result);
    used[i] = false;
  }
}

int numTilePossibilities(char *tiles)
{
  int len = strlen(tiles);
  qsort(tiles, len, sizeof(*tiles), cmp);

  int result = 0;
  bool used[len];
  memset(used, 0, len * sizeof(*used));

  for (int i = 1; i <= len; i++)
    solve(tiles, len, i, 0, used, &result);
  
  return result;
}