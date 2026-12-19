/*
- If the sum of all numbers is odd, return false.
- Else, each group must have equal total of sum/2:
  + If 1 subset has total of sum/2, the other subset will automatically has the same total.
  --> Find a subset from nums that have total of sum/2.
*/
bool canPartition(int *nums, int numsSize)
{
  int sum = 0;
  for (int i = 0; i < numsSize; i++)
    sum += nums[i];

  if (sum & 1 == 1)
    return false;

  sum /= 2;

  // memo[i][j]: Can sum of value j can be formed by the first i numbers?
  bool **memo = malloc((numsSize + 1) * sizeof(*memo));
  for (int i = 0; i <= numsSize; i++)
    memo[i] = calloc((sum + 1), sizeof(**memo));

  // Value 0 can be formed by 0 number.
  memo[0][0] = true;

  // Value 0 can be formed by any amount of numbers.
  for (int i = 1; i <= numsSize; i++)
    memo[i][0] = true;

  // Any value > 0 CANNOT be formed by 0 number.
  for (int j = 1; j <= sum; j++)
    memo[0][j] = false;

  /*
  At any number, we can either skip or pick it.
  - If not, then the result is the same as whether the first i - 1 elements has made it to j.
  memo[i-1][j]
  - Else, then the result is the same as whether the the first i - 1 elements has made it to j-nums[i - 1]
  memo[i - 1][j - nums[i]]
  - We only need 1 of them to be true
  memo[i][j] = memo[i-1][j] || memo[i - 1][j - nums[i - 1]]
  */

  for (int i = 1; i <= numsSize; i++)
  {    
    for (int j = 1; j <= sum; j++)
    {
      // Skip.
      memo[i][j] = memo[i - 1][j];
      // Pick when we have not made it yet.
      if (j >= nums[i - 1])
        memo[i][j] = memo[i][j] || memo[i - 1][j - nums[i - 1]];
    }
  }

  bool result = memo[numsSize][sum];

  for (int i = 0; i <= numsSize; i++)
    free(memo[i]);
  free(memo);

  return result;
}