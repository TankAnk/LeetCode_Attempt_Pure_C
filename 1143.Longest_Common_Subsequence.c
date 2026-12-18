int longestCommonSubsequence(char *text1, char *text2)
{
  int len1 = strlen(text1);
  int len2 = strlen(text2);

  // memo[i][j]: longest common subsequence between
  // the first i chars from text 1 and first j chars from text 2.
  int **memo = malloc((len1 + 1) * sizeof(*memo));
  for (int i = 0; i <= len1; i++)
    memo[i] = calloc((len2 + 1), sizeof(**memo));

  /*
  - If text1[i] matches text2[j], extend the sequence already found by one character.:
  memo[i][j] = memo[i - 1][j - 1] + 1;
  - Else, we have 2 choices. Either:
    + Skip the character from text1 and keep the one from text2 OR
    + Skip the character from text2 and keep the one from text1.
  max(memo[i - 1][j], memo[i][j - 1])
  */

  for (int i = 1; i <= len1; i++)
  {
    for (int j = 1; j <= len2; j++)
    {
      if (text1[i - 1] == text2[j - 1])
        memo[i][j] = memo[i - 1][j - 1] + 1;

      else
        memo[i][j] = (memo[i - 1][j] > memo[i][j - 1]) ? memo[i - 1][j] : memo[i][j - 1];
    }
  }

  int result = memo[len1][len2];

  for (int i = 0; i <= len1; i++)
    free(memo[i]);
  free(memo);

  return result;
}