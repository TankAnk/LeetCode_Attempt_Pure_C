typedef struct Job
{
  int start;
  int end;
  int profit;
} Job;

void swap(Job *a, Job *b)
{
  Job tmp = *a;
  *a = *b;
  *b = tmp;
}

void quick_sort(Job *jobs, int left, int right)
{
  if (left >= right)
    return;

  int i = left;
  int j = right;
  int pivot = jobs[left + (right - left) / 2].start;

  while (i <= j)
  {
    while (jobs[i].start < pivot)
      i++;

    while (jobs[j].start > pivot)
      j--;

    if (i <= j)
    {
      swap(&jobs[i], &jobs[j]);
      i++;
      j--;
    }
  }

  if (left < j)
    quick_sort(jobs, left, j);

  if (i < right)
    quick_sort(jobs, i, right);
}

// Find index of a job j such that j > idx and jobs[j].start >= jobs[idx].end
int search(Job *jobs, int idx, int size)
{
  int left = idx + 1;
  int right = size; // Exclusive upper bound
  int target = jobs[idx].end;

  while (left < right)
  {
    int mid = left + (right - left) /2;

    if (jobs[mid].start < target)
      left = mid + 1;

    else
      right = mid;
  }

  return left;
}

int jobScheduling(int *startTime, int startTimeSize, int *endTime, int endTimeSize, int *profit, int profitSize)
{
  Job *jobs = malloc(profitSize * sizeof(*jobs));
  for (int i = 0; i < profitSize; i++)
    jobs[i] = (Job){startTime[i], endTime[i], profit[i]};

  // Ascending sort by start time.
  quick_sort(jobs, 0, profitSize - 1);

  /*
  for (int i = 0; i < profitSize; i++)
    printf("(%d, %d, %d)\n", jobs[i].start, jobs[i].end, jobs[i].profit);
  */

  // memo[i]: Max profit in range [i, n - 1].
  int *memo = calloc((profitSize + 1), sizeof(*memo));

  /*
  - At any job, we can either skip or take.
  - Skip job i, then the max profit will be the same as the next job max profit.
  memo[i + 1]
  - Take job i, then the total profit is the profit of the current job and the max profit of the next profit j such that j > i && jobs[j].start >= jobs[i].end
  jobs[i].profit + memo[j]
  */
  for (int i = profitSize - 1; i >= 0; i--)
  {
    int next = search(jobs, i, profitSize);
    int skip = memo[i + 1];
    int take = jobs[i].profit + memo[next];
    memo[i] = (skip > take) ? skip : take;
  }

  return memo[0];
}