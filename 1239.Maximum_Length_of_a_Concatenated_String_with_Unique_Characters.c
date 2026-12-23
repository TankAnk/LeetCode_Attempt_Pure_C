/* A state memo[i][j]:
- i: current index.
- j: what indices were chosen, represented as a number (bitmask):
  + Ex: We already chose elements with indices 0, 2, 3: 0000 1101
  + At most 1111 1111 1111 1111 = 65535
  + There are at most 16 elements:
    > Use datatype short (16 bits), but it may vary depending on platform.
    > Use uint16_t.

At each string from arr we can either:
- Skip OR
- Take only if:
  + The string itself is valid AND
  + There is no overlapped char.

Additional parameter:
- used_chars: characters already used by previously chosen strings.
  + This can be reconstructed from chosen.
  + We pass it recursively to avoid reconstructing it at every state.
  + It does not need to be included in the memoization state because
    chosen uniquely determines used_chars.
*/

int solve(int arrSize, int idx, int *lens, bool *valid, uint16_t chosen, uint32_t used_chars, uint32_t *char_masks, int **memo)
{
  // Exhausted.
  if (idx >= arrSize)
    return 0;

  if (memo[idx][chosen] != -1)
    return memo[idx][chosen];

  // Skip.
  int res = solve(arrSize, idx + 1, lens, valid, chosen, used_chars, char_masks, memo);

  // Take this string if valid and no character overlaps.
  if (valid[idx] && (used_chars & char_masks[idx]) == 0)
  {
    // Bitmask w/ 1 set bit at index idx.
    uint16_t mask = (uint16_t)(UINT32_C(1) << idx);

    // chosen | mask: record the chosen string from arr.
    // used_chars | char_masks[idx]: record characters used by this string.
    // By doing so, no need for manual rollback or state reconstruction.
    int take = lens[idx] + solve(arrSize, idx + 1, lens, valid, chosen | mask, used_chars | char_masks[idx], char_masks, memo);

    if (res < take)
      res = take;
  }

  return (memo[idx][chosen] = res);
}

int maxLength(char **arr, int arrSize)
{
  /*
  - Bit mask for all strings in arr.
  - Based 0, from LSB to MSB
  Ex: "abc"
  a = 0
  b = 1
  c = 2
  0000 0000 0000 0000 0000 0000 0000 0111
  */
  uint32_t char_masks[arrSize];

  // Length of each string from arr.
  int lens[arrSize];

  // Is the string from arr itself valid?
  bool valid[arrSize];
  for (int i = 0; i < arrSize; i++)
  {
    // Record length.
    lens[i] = strlen(arr[i]);

    // Check if the string is valid.
    valid[i] = true;

    // Build bit mask.
    char_masks[i] = 0;

    for (int j = 0; j < lens[i]; j++)
    {
      uint32_t set_bit = UINT32_C(1) << (arr[i][j] - 'a');

      if (char_masks[i] & set_bit)
        valid[i] = false;

      char_masks[i] |= set_bit;
    }
  }

  // memo[index][chosen].
  int **memo = malloc(arrSize * sizeof(*memo));
  for (int i = 0; i < arrSize; i++)
  {
    // At index i, only indices [0, i) could have been chosen.
    // Therefore, there are only 2^i possible states.
    int states = 1u << i;

    memo[i] = malloc(states * sizeof(**memo));

    for (int j = 0; j < states; j++)
      memo[i][j] = -1;
  }

  int result = solve(arrSize, 0, lens, valid, 0, 0, char_masks, memo);

  for (int i = 0; i < arrSize; i++)
    free(memo[i]);
  free(memo);

  return result;
}