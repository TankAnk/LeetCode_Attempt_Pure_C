int findMaxLength(int *nums, int numsSize)
{
  /*
  - indices[i]: Stores the FIRST index that has the sum of i.
  - Sum value range: [-numsSize, numsSize] -> Total (2 * numsSize + 1) slots.
  - Handle negative sum by adding numsSize.
  */
  int size = 2 * numsSize + 1;
  int *indices = malloc(size * sizeof(*indices));
  // -2 means that the sum has not been encountered.
  for (int i = 0; i < size; i++)
    indices[i] = -2;

  // The first occurrence of sum = 0 was at position -1, before we even started traversing nums.
  indices[numsSize] = -1;

  int result = 0;
  int sum = 0;
  for (int i = 0; i < numsSize; i++)
  {
    sum += (nums[i] == 0) ? -1 : 1;

    // First time saw this sum.
    if (indices[sum + numsSize] == -2)
      indices[sum + numsSize] = i;

    // We already saw this sum, the number of 0's and 1's
    // are equal between the indices.
    else
      result = (result >= (i - indices[sum + numsSize])) ? result : i - indices[sum + numsSize];
  }

  free(indices);
  return result;
}