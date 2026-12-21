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

/*
Backtracking:
- Try every possible operand starting from current digit index.
- An operand can contain multiple digits, but must not have leading zeros.
- For each operand, try the three available operators: '+', '-', and '*'.
- Continue recursively until every digit has been consumed.

Expression evaluation:
- Keep track of the current total and the last term.
- For addition and subtraction, update total and set last_term accordingly.
- For multiplication, remove the previous last_term from total and replace
  it with the multiplication result.

- Maintain the expression in buf while exploring different possibilities.
- If all digits have been consumed and total matches target, add the
  expression to the result.
- Avoiding duplicates using a hash table.
*/
void solve(char *num, int num_idx, int len, char *buf, int buf_size, char ***result, int *returnSize, int *capacity, long long last_term, char operator, long long total, int target, char **table)
{
  if (num_idx >= len)
  {
    if (total != target || !insert(table, buf, buf_size))
      return;

    if (*returnSize == *capacity)
    {
      *capacity *= 2;
      *result = realloc(*result, *capacity * sizeof(**result));
    }

    (*result)[*returnSize] = malloc((buf_size + 1) * sizeof(***result));
    memcpy((*result)[*returnSize], buf, buf_size * sizeof(***result));
    (*result)[*returnSize][buf_size] = '\0';
    (*returnSize)++;

    return;
  }

  long long curr = 0;
  for (int i = num_idx; i < len; i++)
  {
    // Reject operands with leading zeros.
    if (i > num_idx && num[num_idx] == '0')
      break;

    curr = curr * 10 + num[i] - '0';

    long long new_total;
    long long new_last_term;

    if (operator == '+')
    {
      new_total = total + curr;
      new_last_term = curr;
    }

    else if (operator == '-')
    {
      new_total = total - curr;
      new_last_term = -curr;
    }

    else
    {
      new_total = total - last_term + last_term * curr;
      new_last_term = last_term * curr;
    }

    int written = 0;
    if (num_idx == 0)
      written = sprintf(buf + buf_size, "%lld", curr);
    else
      written = sprintf(buf + buf_size, "%c%lld", operator, curr);

    // Add.
    solve(num, i + 1, len, buf, buf_size + written, result, returnSize, capacity, new_last_term, '+', new_total, target, table);

    // Subtract.
    solve(num, i + 1, len, buf, buf_size + written, result, returnSize, capacity, new_last_term, '-', new_total, target, table);

    // Multiply.
    solve(num, i + 1, len, buf, buf_size + written, result, returnSize, capacity, new_last_term, '*', new_total, target, table);
  }
}

char **addOperators(char *num, int target, int *returnSize)
{
  *returnSize = 0;
  int capacity = 64;
  char **result = malloc(capacity * sizeof(*result));

  char **table = calloc(TABLE_SIZE, sizeof(*table));

  int len = strlen(num);
  char buf[2 * len];
  for (int i = 0, cap = 2 * len; i < cap; i++)
    buf[i] = '\0';

  solve(num, 0, len, buf, 0, &result, returnSize, &capacity, 0, '+', 0, target, table);

  return result;
}