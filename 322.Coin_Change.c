int solve(int *coins, int coinsSize, int remain, int *memo)
{
  if (remain < 0)
    return -1;

  if (remain == 0)
    return 0;

  if (memo[remain] != -2)
    return memo[remain];
    
  int best = INT_MAX;
  for (int i = 0; i < coinsSize; i++)
  {
    int curr = solve(coins, coinsSize, remain - coins[i], memo);
    if (curr >= 0 && curr < best)
      best = 1 + curr;
  }

  memo[remain] = (best == INT_MAX) ? -1 : best;
  return memo[remain];
}

int coinChange(int *coins, int coinsSize, int amount)
{
  if (amount == 0)
    return 0;
  
  int *memo = malloc((amount + 1) * sizeof(*memo));
  for (int i = 0; i <= amount; i++)
    memo[i] = -2;
    
  int result = solve(coins, coinsSize, amount, memo);
    
  free(memo);
  return result;
}