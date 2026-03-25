#include <stdio.h>

#define INF 9999
#define MAX 10

struct node {
  int dist[MAX];
  int from[MAX];
} rt[MAX];

int main() {
  int cost[MAX][MAX], nodes, i, j, k, updated;

  printf("Enter number of nodes: ");
  scanf("%d", &nodes);

  printf("Enter cost matrix (use 9999 for INF):\n");
  for (i = 0; i < nodes; i++) {
    for (j = 0; j < nodes; j++) {
      scanf("%d", &cost[i][j]);
      // Initialize routing table with direct costs
      rt[i].dist[j] = cost[i][j];
      rt[i].from[j] = j;
    }
  }

  // Iteratively update routing tables until no more changes occur
  do {
    updated = 0;
    for (i = 0; i < nodes; i++) {
      for (j = 0; j < nodes; j++) {
        for (k = 0; k < nodes; k++) {
          // Bellman-Ford: If path through neighbor k is shorter, update
          if (rt[i].dist[j] > cost[i][k] + rt[k].dist[j]) {
            rt[i].dist[j] = cost[i][k] + rt[k].dist[j];
            rt[i].from[j] = k;
            updated = 1;
          }
        }
      }
    }
  } while (updated);

  // Display the final routing table for each router
  for (i = 0; i < nodes; i++) {
    printf("\nRouter %d Table:\nDest | Next Hop | Dist\n", i + 1);
    for (j = 0; j < nodes; j++) {
      printf("%d    | %d        | %d\n", j + 1, rt[i].from[j] + 1,
             rt[i].dist[j]);
    }
  }
  return 0;
}
