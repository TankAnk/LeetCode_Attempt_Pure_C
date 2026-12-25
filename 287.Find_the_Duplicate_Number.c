/*
[1, 2, 3, 4, 2]
- Every array value is a valid index. Therefore, we can interpret each index as pointing to another index:
index 0 -> nums[0] -> index 1
index 1 -> nums[1] -> index 2
index 2 -> nums[2] -> index 3
index 3 -> nums[3] -> index 4
index 4 -> nums[4] -> index 2
0 -> 1 -> 2 -> 3 -> 4
          ^         |
          |_________|

slow: 0 -> 1 -> 2 -> [3] -> 4 -> ...
fast: 0 -> 2 -> 4 -> [3] -> 2 -> ...
Met at 3, but 3 is not the cycle entry.

- Distance of starting point to cycle entry == Distance of meeting point to cycle entry.
- Reset 1 pointer to 0, leave the other at the meeting point, and move both one step at a time.
*/

int findDuplicate(int *nums, int numsSize)
{
  int fast_ptr = 0;
  int slow_ptr = 0;

  //printf("Phase 1: \n");
  // 1. Detect the cycle.
  do
  {
    fast_ptr = nums[nums[fast_ptr]];
    slow_ptr = nums[slow_ptr];
    //printf("    f: %d, s: %d\n", fast_ptr, slow_ptr);
  } while (fast_ptr != slow_ptr);


  //printf("Phase 2: \n");
  // 2. Find the cycle's entry point.
  slow_ptr = 0;

  while (fast_ptr != slow_ptr)
  {
    //printf("    f: %d, s: %d\n", fast_ptr, slow_ptr);
    fast_ptr = nums[fast_ptr];
    slow_ptr = nums[slow_ptr];
  }

  return fast_ptr;
}