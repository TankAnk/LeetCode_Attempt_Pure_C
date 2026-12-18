int lengthOfLIS(int *nums, int numsSize) 
{
  // memo[i]: the longest increasing sequence that MUST INCLUDE nums[i].
  // If I MUST end the subsequence at i, what is the longest subsequence I can construct?
  int memo[numsSize];
  for (int i = 0; i < numsSize; i++)
    memo[i] = 1;

  /*
  - At index i, if we find a number with index j which:
    + j < i AND 
    + nums[j] < nums[i]
  We can append number at index i to the increasing sequence: memo[i] = memo[j] + 1.
  - However, to make sure the maximum answer, check memo[i] < memo[j] + 1 to
  not overwrite the better answer.
  */

  for (int end = 0; end < numsSize; end++)
    for (int pre = 0; pre < end; pre++)
      if (nums[end] > nums[pre] && memo[end] < memo[pre] + 1)
        memo[end] = memo[pre] + 1;
  
  int result = -1;
  for (int i = 0; i < numsSize; i++)
    if (result < memo[i])
      result = memo[i];

  return result;
}