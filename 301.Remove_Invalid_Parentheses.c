#define TABLE_SIZE 20011

unsigned long hash(const char *str)
{
  unsigned long hash = 5381;
  unsigned char c;

  while ((c = (unsigned char)*str++) != '\0')
    hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

  return hash;
}

/*
- Return true if insert new string successfully.
- Return false if the string is already on the hash table.
*/
bool insert(char **table, char *buf, int buf_size)
{
  int hash_idx = hash(buf) % TABLE_SIZE;

  // Stop when the next slot is empty OR the occupied slot matches current buffer.
  while (table[hash_idx] != NULL && strcmp(buf, table[hash_idx]) != 0)
    hash_idx = (hash_idx + 1) % TABLE_SIZE;

  // If this buffer already exists in the table, return.
  if (table[hash_idx] != NULL)
    return false;

  // Else, add current buffer to the hash table.
  table[hash_idx] = malloc((buf_size + 1) * sizeof(**table));
  memcpy(table[hash_idx], buf, buf_size * sizeof(**table));
  table[hash_idx][buf_size] = '\0';

  return true;
}

bool is_valid(char *s)
{
  // How many '(' NOT consumed yet.
  int cnt = 0;
  for (int i = 0; s[i] != '\0'; i++)
  {
    if (s[i] == '(')
      cnt++;

    else if (s[i] == ')')
    {
      if (cnt == 0)
        return false;

      else
        cnt--;
    }
  }

  // Are there any redundant '('?
  return (cnt == 0);
}

/*
- At any char of s, we either:
  + Take OR
  + Skip (but do not skip a letter).
- When s is exhausted, check if the buffer we have been building:
  + Has less than or equal to the amount of deleted chars compared to accepcted strings.
  + Is a valid string.
  + Not already existed.
If all 3 conditions are satisfied, add that to the result.
*/
void solve(char *s, int s_idx, int len, char *buf, int buf_size, int curr_del, int *min_del, char ***result, int *returnSize, int *capacity, char **table)
{
  // Reject early if this buffer has more deleted chars than accepted strings.
  if (curr_del > *min_del)
    return;

  if (s_idx >= len)
  {
    // Reject invalid string.
    if (!is_valid(buf))
      return;

    // If found a valid string with least deleted characters, update.
    if (curr_del < *min_del)
    {
      *min_del = curr_del;

      for (int i = 0; i < *returnSize; i++)
        free((*result)[i]);
      *returnSize = 0;

      for (int i = 0; i < TABLE_SIZE; i++)
      {
        free(table[i]);
        table[i] = NULL;
      }
    }

    // Check for duplicated string.
    if (!insert(table, buf, buf_size))
      return;

    // Check for sufficient result size.
    if (*returnSize == *capacity)
    {
      *capacity *= 2;
      *result = realloc(*result, *capacity * sizeof(**result));
    }

    // Copy into result.
    (*result)[*returnSize] = malloc((buf_size + 1) * sizeof(***result));
    memcpy((*result)[*returnSize], buf, buf_size * sizeof(***result));
    (*result)[*returnSize][buf_size] = '\0';
    (*returnSize)++;

    return;
  }

  // Take.
  buf[buf_size] = s[s_idx];
  solve(s, s_idx + 1, len, buf, buf_size + 1, curr_del, min_del, result, returnSize, capacity, table);
  buf[buf_size] = '\0';

  // Skip. We don't skip letter.
  if (s[s_idx] == '(' || s[s_idx] == ')')
    solve(s, s_idx + 1, len, buf, buf_size, curr_del + 1, min_del, result, returnSize, capacity, table);
}

char **removeInvalidParentheses(char *s, int *returnSize)
{
  *returnSize = 0;
  int capacity = 64;
  char **result = malloc(capacity * sizeof(*result));

  char **table = calloc(TABLE_SIZE, sizeof(*table));

  int len = strlen(s);
  int min_del = len + 1;
  char buf[len + 1];
  for (int i = 0; i <= len; i++)
    buf[i] = '\0';

  solve(s, 0, len, buf, 0, 0, &min_del, &result, returnSize, &capacity, table);

  for (int i = 0; i < TABLE_SIZE; i++)
    free(table[i]);
  free(table);

  return result;
}