typedef struct
{
  int *tree;
  size_t capacity;
} NumArray;

/*
- tree[0 ... n-1]: leaves.
- tree[n ... 2*n-1]: internal nodes.
- tree[i] = tree[2*i] + tree[2*i+1] for i from n-1 down to 1.
*/
static void build_tree(int *tree, int base_size)
{
  for (int i = base_size - 1; i > 0; i--)
    tree[i] = tree[2 * i] + tree[2 * i + 1];
}

NumArray *numArrayCreate(int *nums, int numsSize)
{
  NumArray *obj = malloc(sizeof(*obj));
  obj->capacity = 2 * numsSize;
  obj->tree = malloc(obj->capacity * sizeof(*obj->tree));
  memcpy(obj->tree + numsSize, nums, numsSize * sizeof(*obj->tree));
  build_tree(obj->tree, numsSize);

  return obj;
}

void numArrayUpdate(NumArray *obj, int index, int val)
{
  // Find the actual index of the leaf node containing val.
  index += (obj->capacity / 2);
  obj->tree[index] = val;

  // Propagate the changes upward.
  while (index > 1)
  {
    // Parent node index.
    index /= 2;

    // Recalculate parent node value.
    obj->tree[index] = obj->tree[2 * index] + obj->tree[2 * index + 1];
  }
}

int numArraySumRange(NumArray *obj, int left, int right)
{
  int sum = 0;

  left += (obj->capacity / 2);
  right += (obj->capacity / 2);

  while (left <= right)
  {
    if (left % 2 == 1)
      sum += obj->tree[left++];

    if (right % 2 == 0)
      sum += obj->tree[right--];

    left /= 2;
    right /= 2;
  }

  return sum;
}

void numArrayFree(NumArray *obj)
{
  free(obj->tree);
  free(obj);
}