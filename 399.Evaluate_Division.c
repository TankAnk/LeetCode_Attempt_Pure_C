#define MAX_TABLE_SIZE 211

typedef struct Entry
{
  char *key;
  int vertex_idx;
} Entry;

unsigned int hash(unsigned char *str)
{
  unsigned long hash = 5381;
  int c;

  while (c = *str++)
    hash = ((hash << 5) + hash) + c; /* hash * 33 + c */

  return hash % MAX_TABLE_SIZE;
}

bool insert(Entry *table, int idx, char *s, int v_idx)
{
  // Reject invalid index or insert to an occupied slot.
  if (idx < 0 || idx >= MAX_TABLE_SIZE || table[idx].key)
    return false;

  int len = strlen(s);
  table[idx].key = malloc((len + 1) * sizeof(*table[idx].key));
  memcpy(table[idx].key, s, ((len + 1) * sizeof(*table[idx].key)));
  table[idx].vertex_idx = v_idx;

  return true;
}

/*
- Find the if the input string exist in the hash table:
  + If found, return the index of the string.
  + If not found, return the available index to insert to.
*/
bool find_by_key(Entry *table, char *str, int *out)
{
  int idx = hash(str);
  while (table[idx].key && strcmp(table[idx].key, str))
    idx = (idx + 1) % MAX_TABLE_SIZE;

  *out = idx;

  // Empty slot OR str is not in the hash table.
  if (!table[idx].key)
    return false;

  // str is in the hash table.
  return true;
}

typedef struct Edge
{
  int to;
  double weight;

  // Index of the next edge in edges[], not the vertex idx.
  int next;
} Edge;

void add_edge(int *head, Edge *edges, int *edge_count, int from, int to, double weight)
{
  edges[*edge_count].to = to;
  edges[*edge_count].weight = weight;

  // Insert the new edge before the existing edges, NOT after.
  edges[*edge_count].next = head[from];
  head[from] = (*edge_count)++;
}

double solve(int *head, Edge *edges, int src, int des, bool *visited)
{
  if (src == des)
    return 1.0;

  if (head[src] == -1 || visited[src])
    return -1.0;

  visited[src] = true;

  int edges_idx = head[src];
  double res = -1.0;

  while (edges_idx != -1)
  {
    int adj = edges[edges_idx].to;
    double weight = edges[edges_idx].weight;
    double val = weight * solve(head, edges, adj, des, visited);
    if (val > 0)
    {
      res = val;
      break;
    }

    edges_idx = edges[edges_idx].next;
  }

  visited[src] = false;
  return res;
}

/*
- If x / y is asked and either x or y are not in equations, we return -1, even if it is x / x.
- In example 2, "bc" is a single variable, it is NOT b * c. Treat every string equations[i][j] as an atomic variable, not a product of some.
*/
double *calcEquation(char ***equations, int equationsSize, int *equationsColSize, double *values, int valuesSize, char ***queries, int queriesSize, int *queriesColSize, int *returnSize)
{
  // Build the directed graph & hash table to keep track of vertex indices.
  // For a/b = n: (A) --n--> (B) and (A) <--1/n-- (B)
  Entry *table = calloc(MAX_TABLE_SIZE, sizeof(*table));

  Edge *edges = malloc(2 * equationsSize * sizeof(*edges));
  int edges_size = 0;
  int vertex_cnt = 0;

  /*
  - head[i] == -1: Vertex i has no outgoing edges.
  - head[i] != -1: Vertex i has at least one outgoing edge.
  - head[i] == x: The first outgoing edge from vertex i is stored at edges[x]
  */
  int *head = malloc(2 * equationsSize * sizeof(*head));
  for (int i = 0; i < 2 * equationsSize; i++)
    head[i] = -1;

  for (int i = 0; i < equationsSize; i++)
  {
    // Indices for HASH TABLE, not vertex indices.
    int first_hash, second_hash;
    // Indices for VERTEX, not hash table.
    int first_vertex, second_vertex;

    // The vertex is already in the hash table.
    if (find_by_key(table, equations[i][0], &first_hash))
      first_vertex = table[first_hash].vertex_idx;
    // The vertex is not in the hash table.
    else
    {
      first_vertex = vertex_cnt++;
      insert(table, first_hash, equations[i][0], first_vertex);
    }

    // Same logic for the second vertex.
    if (find_by_key(table, equations[i][1], &second_hash))
      second_vertex = table[second_hash].vertex_idx;
    else
    {
      second_vertex = vertex_cnt++;
      insert(table, second_hash, equations[i][1], second_vertex);
    }

    add_edge(head, edges, &edges_size, first_vertex, second_vertex, values[i]);
    add_edge(head, edges, &edges_size, second_vertex, first_vertex, 1.0 / values[i]);
  }

  *returnSize = 0;
  double *result = malloc(queriesSize * sizeof(*result));
  bool visited[vertex_cnt];
  memset(visited, 0, vertex_cnt * sizeof(*visited));

  for (int i = 0; i < queriesSize; i++)
  {
    int src, des;
    double val = -1.0;
    if (find_by_key(table, queries[i][0], &src) && find_by_key(table, queries[i][1], &des))
      val = solve(head, edges, table[src].vertex_idx, table[des].vertex_idx, visited);

    result[(*returnSize)++] = val;
  }

  return result;
}
