#include <stdio.h>

#define INF 1000
#define MAX 10

void dijkstra(int n, int cost[MAX][MAX], int src) {
  int dist[MAX], visited[MAX], last[MAX];
  int i, count, u, v, min;

  // Initialize distances and visited status
  for (i = 0; i < n; i++) {
    dist[i] = cost[src][i];
    visited[i] = 0;
    last[i] = src;
  }

  dist[src] = 0;
  visited[src] = 1;

  // Main loop to find shortest paths for all nodes
  for (count = 1; count < n; count++) {
    min = INF;

    // Find the unvisited node with the minimum distance
    for (i = 0; i < n; i++) {
      if (!visited[i] && dist[i] < min) {
        min = dist[i];
        u = i;
      }
    }

    visited[u] = 1;

    // Update distances of neighboring nodes
    for (v = 0; v < n; v++) {
      if (!visited[v] && dist[u] + cost[u][v] < dist[v]) {
        dist[v] = dist[u] + cost[u][v];
        last[v] = u; // Track the predecessor for the routing table
      }
    }
  }

  // Display the Routing Table
  printf("\nRouting Table for Node %d:\n", src + 1);
  printf("Dest | Cost | Next Hop\n");
  for (i = 0; i < n; i++) {
    if (i == src)
      printf("%d    | -    | -\n", i + 1);
    else
      printf("%d    | %d   | %d\n", i + 1, dist[i], last[i] + 1);
  }
}

int main() {
  int n, i, j, src, cost[MAX][MAX];

  printf("Enter number of nodes: ");
  scanf("%d", &n);

  printf("Enter cost matrix (use 1000 for no direct path):\n");
  for (i = 0; i < n; i++) {
    for (j = 0; j < n; j++) {
      scanf("%d", &cost[i][j]);
      if (i == j)
        cost[i][j] = 0;
    }
  }

  printf("Enter source node (1-%d): ", n);
  scanf("%d", &src);

  dijkstra(n, cost, src - 1);

  return 0;
}
