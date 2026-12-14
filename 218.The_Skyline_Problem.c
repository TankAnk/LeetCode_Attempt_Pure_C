typedef struct Building
{
  int start;
  int end;
  int height;
} Building;

typedef struct Heap
{
  Building *buildings;
  int size;
  int capacity;
} Heap;

Heap *create_heap(int capacity)
{
  Heap *heap = malloc(sizeof(*heap));
  heap->size = 0;
  heap->capacity = capacity;
  heap->buildings = malloc(capacity * sizeof(*heap->buildings));

  return heap;
}

bool push_max_heap(Heap *heap, Building b)
{
  if (heap->size == heap->capacity)
    return false;

  int i = heap->size;
  heap->buildings[i] = b;
  heap->size++;
 
  // Fix up
  while (i > 0 && heap->buildings[(i - 1) / 2].height < heap->buildings[i].height)
  {
    Building temp = heap->buildings[(i - 1) / 2];
    heap->buildings[(i - 1) / 2] = heap->buildings[i];
    heap->buildings[i] = temp;
    i = (i - 1) / 2;
  }

  return true;
}

bool pop_max_heap(Heap *heap, Building *out)
{
  if (heap->size == 0)
    return false;

  *out = heap->buildings[0];
  heap->buildings[0] = heap->buildings[heap->size - 1];
  heap->size--;
 
  // Fix down
  int i = 0;
  while (1)
  {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int largest = i;
 
    if (left < heap->size && heap->buildings[left].height > heap->buildings[largest].height)
      largest = left;

    if (right < heap->size && heap->buildings[right].height > heap->buildings[largest].height)
      largest = right;
 
    if (largest != i)
    {
      Building temp = heap->buildings[i];
      heap->buildings[i] = heap->buildings[largest];
      heap->buildings[largest] = temp;
      i = largest;
    } else {
        break;
    }
  }
  
  return true;
}

void free_heap(Heap *heap)
{
  if (!heap)
    return;

  free(heap->buildings);
  free(heap);
}

int **getSkyline(int **buildings, int buildingsSize, int *buildingsColSize, int *returnSize, int **returnColumnSizes)
{
  // Set up for result recording.
  *returnSize = 0;
  int capacity = 128;
  int **result = malloc(capacity * sizeof(*result));
  *returnColumnSizes = malloc(capacity * sizeof(**returnColumnSizes));

  Heap *heap = create_heap(buildingsSize);
  Building active = (Building){0, INT_MAX, 0};
  int next_idx = 0; // Index of INPUT buildings we have not processed.
  int event_x = buildings[0][0]; // Next x coordinate that can trigger an event.

  while (next_idx < buildingsSize || active.height > 0)
  {
    // Remember the skyline height before processing this event.
    int old_height = active.height;

    // 1. If the current active building ends.
    if (active.height > 0 && active.end <= event_x)
    {
      // No active building temporarily.
      active = (Building){0, INT_MAX, 0};

      // Find the tallest building that has not expired.
      while (heap->size > 0)
      {
        Building b;
        pop_max_heap(heap, &b);

        if (b.end > event_x)
        {
          active = b;
          break;
        }
      }
    }

    // 2. Process ALL buildings starting at this x coordinate.
    while (next_idx < buildingsSize && buildings[next_idx][0] <= event_x)
    {
      Building b = (Building)
      {
        buildings[next_idx][0],
        buildings[next_idx][1],
        buildings[next_idx][2]
      };

      // If this new building has higher high, make it the current active bulding and
      // push current active building on the heap.
      if (b.height > active.height)
      {
        // Only push a real active building, not the sentinel.
        if (active.height > 0)
          push_max_heap(heap, active);

        active = b;
      }

      // If this new building shorter or equal high, push it on the heap.
      else
        push_max_heap(heap, b);

      // Process the next input building.
      next_idx++;
    }

    // 3. Record a key point only if the final height changed.
    if (active.height != old_height)
    {
      if (*returnSize == capacity)
      {
        capacity *= 2;
        result = realloc(result, capacity * sizeof(*result));
        *returnColumnSizes = realloc(*returnColumnSizes, capacity * sizeof(**returnColumnSizes));
      }
  
      result[*returnSize] = malloc(2 * sizeof(**result));
      result[*returnSize][0] = event_x;
      result[*returnSize][1] = active.height;
      (*returnColumnSizes)[(*returnSize)++] = 2;
    }

    // 4. Find the next event x coordinate.
    // If the is still unprocessed buildings,
    // next event x coordinate = min(End time of current active building, Start time of the next building).
    if (next_idx < buildingsSize)
      event_x = (active.height > 0 && active.end < buildings[next_idx][0]) ? active.end : buildings[next_idx][0];

    // If there is no more new building, go to the end of the current active bulding.
    else if (active.height > 0)
      event_x = active.end;
  }

  free_heap(heap);
  return result;
}