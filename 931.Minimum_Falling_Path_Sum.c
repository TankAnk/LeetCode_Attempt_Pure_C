int solve(int **matrix, int size, int row, int col, int **memo)
{
  if (row >= size || col >= size || row < 0 || col < 0)
    return INT_MAX;

  if (memo[row][col] != INT_MIN)
    return memo[row][col];

  int best = INT_MAX;

  // Down left.
  int down_left = solve(matrix, size, row + 1, col - 1, memo);
  if (best > down_left)
    best = down_left;

  // Straight down.
  int down = solve(matrix, size, row + 1, col, memo);
  if (best > down)
    best = down;

  // Down right.
  int down_right = solve(matrix, size, row + 1, col + 1, memo);
  if (best > down_right)
    best = down_right;

  if (best == INT_MAX)
    best = 0;

  memo[row][col] = matrix[row][col] + best;

  return memo[row][col];
}

int minFallingPathSum(int **matrix, int matrixSize, int *matrixColSize)
{
  int **memo = malloc(matrixSize * sizeof(*memo));
  for (int i = 0; i < matrixSize; i++)
  {
    memo[i] = malloc(matrixSize * sizeof(**memo));
    for (int j = 0; j < matrixSize; j++)
      memo[i][j] = INT_MIN;
  }

  int result = INT_MAX;
  for (int i = 0; i < matrixSize; i++)
  {
    int curr = solve(matrix, matrixSize, 0, i, memo);
    if (result > curr)
      result = curr;
  }

  return result;
}