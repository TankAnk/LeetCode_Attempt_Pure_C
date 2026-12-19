/*
1 <= nums.length <= 20
0 <= nums[i] <= 1000
Max value: 20000
Min value: -20000
Total possible numbers: 40001
*/
#define MAX_SIZE 40001
#define OFFSET 20000

int solve(int *nums, int numsSize, int idx, int sum, int target, int **memo)
{
  if (idx >= numsSize)
    return (sum == target ? 1 : 0);

  if (memo[idx][sum + OFFSET] != -1)
    return memo[idx][sum + OFFSET];

  // Subtract.
  int s = solve(nums, numsSize, idx + 1, sum - nums[idx], target, memo);

  // Add.
  int a = solve(nums, numsSize, idx + 1, sum + nums[idx], target, memo);

  memo[idx][sum + OFFSET] = s + a;

  return memo[idx][sum + OFFSET];
}

int findTargetSumWays(int *nums, int numsSize, int target)
{
  int col_size = abs(target);

  // memo[idx][current sum].
  int **memo = malloc(numsSize * sizeof(*memo));
  for (int i = 0; i < numsSize; i++)
  {
    memo[i] = malloc(MAX_SIZE * sizeof(**memo));
    memset(memo[i], -1, MAX_SIZE * sizeof(**memo));
  }

  int result = solve(nums, numsSize, 0, 0, target, memo);

  for (int i = 0; i < numsSize; i++)
    free(memo[i]);
  free(memo);

  return result;
}