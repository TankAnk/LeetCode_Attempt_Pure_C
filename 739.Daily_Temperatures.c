typedef struct Node
{
  int val;
  int idx;
} Node;

int *dailyTemperatures(int *temperatures, int temperaturesSize, int *returnSize)
{
  *returnSize = temperaturesSize;
  int *result = calloc(temperaturesSize, sizeof(*result));
  
  // Stack contains days for which we haven't found a warmer future day yet.
  Node *stk = malloc(temperaturesSize * sizeof(*stk));
  int top = -1;

  for (int i = 0; i < temperaturesSize; i++)
  {
    /*
    As long as the stack is not empty AND
    the current temperature is higher than the temperature at the top of the stack,
    we have found the answer for that previous day.
    */
    while (top > -1 && stk[top].val < temperatures[i])
    {
      Node n = stk[top--];
      result[n.idx] = i - n.idx;
      // printf("res[%d] = %d\n", n.idx, result[n.idx]);
    }

    stk[++top] = (Node){temperatures[i], i};

    /*
    for (int j = 0; j <= top; j++)
      printf("%d ", stk[j]);
    printf("\n");
    */
  }

  free(stk);
  return result;
}