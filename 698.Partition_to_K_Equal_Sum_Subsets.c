// The general form of question 473.

int cmp(const void *a, const void *b)
{
  return (*(int *)b - *(int *)a);
}

bool solve(int *nums, int numsSize, int idx, int k, int *memo, int max_val)
{
  if (idx >= numsSize)
  {
    for (int i = 1; i < k; i++)
      if (memo[i - 1] != memo[i])
        return false;

    return true;
  }

  for (int i = 0; i < k; i++)
  {
    if (memo[i] + nums[idx] > max_val)
      continue;

    memo[i] += nums[idx];
    if (solve(nums, numsSize, idx + 1, k, memo, max_val))
      return true;
    memo[i] -= nums[idx];

    if (memo[i] == 0)
      break;
  }

  return false;
}

bool canPartitionKSubsets(int *nums, int numsSize, int k)
{
  if (k == 1)
    return true;

  qsort(nums, numsSize, sizeof(*nums), cmp);

  int total = 0;
  for (int i = 0; i < numsSize; i++)
    total += nums[i];

  if (total % k != 0)
    return false;

  // memo[i]: total sum of elements from group i.
  int memo[k];
  memset(memo, 0, k * sizeof(*memo));

  return solve(nums, numsSize, 0, k, memo, total / k);
}