/*
- uint16_t seen is the alternative for bool seen[16].
- If numer i used, then the bit ith (LSB to MSB) is setted. 
*/
void solve(int curr_pos, int size, uint16_t used, int *result)
{
  if (curr_pos > size)
    (*result)++;

  for (int i = 1; i <= size; i++)
  {
    /*
    Put number i in the current position if:
    - i is not used yet (bit ith, LSB to MSB is 0) AND
    - i % curr_pos == 0 OR curr_pos % i = 0.
    */
    uint16_t mask = 1 << i;
    if
    (
      ((mask & used) == 0) &&
      ((i % curr_pos == 0) || (curr_pos % i == 0))
    )
      solve(curr_pos + 1, size, used | mask, result);
  }
}

int countArrangement(int n)
{
  int result = 0;
  solve(1, n, (uint16_t)0, &result);

  return result;
}