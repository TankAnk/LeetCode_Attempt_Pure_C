int solve(int *coins, int coinsSize, int idx, int remain, int **memo)
{
  if (remain == 0)
    return 1;

  if (remain < 0 || idx >= coinsSize)
    return 0;

  if (memo[idx][remain] != -1)
    return memo[idx][remain];

  // Skip.
  int skip = solve(coins, coinsSize, idx + 1, remain, memo);

  // Take.
  int take = solve(coins, coinsSize, idx, remain - coins[idx], memo);

  return (memo[idx][remain] = skip + take);
}

int change(int amount, int *coins, int coinsSize)
{
  if (amount == 0)
    return 1;

  int **memo = malloc(coinsSize * sizeof(*memo));
  for (int i = 0; i < coinsSize; i++)
  {
    memo[i] = malloc((amount + 1) * sizeof(**memo));
    memset(memo[i], -1, (amount + 1) * sizeof(**memo));
  }
    
  int result = solve(coins, coinsSize, 0, amount, memo);
  
  for (int i = 0; i < coinsSize; i++)
    free(memo[i]);
  free(memo);
  return result;
}