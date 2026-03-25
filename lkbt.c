#include <stdio.h>

int main() {
  int incoming, outgoing, buck_size, n, store = 0;

  // Get basic configuration: Capacity, leak rate, and number of time steps
  printf("Enter bucket size, outgoing rate, and no. of inputs: ");
  scanf("%d %d %d", &buck_size, &outgoing, &n);

  while (n-- > 0) {
    printf("\nEnter incoming packet size: ");
    scanf("%d", &incoming);

    // Check if the incoming packet fits in the remaining bucket space
    if (incoming <= (buck_size - store)) {
      store += incoming; // Add packet to the bucket
    } else {
      // Drop packets that exceed the capacity
      printf("Dropped %d packets (bucket full)\n",
             incoming - (buck_size - store));
      store = buck_size;
    }

    printf("Bucket buffer size: %d out of %d\n", store, buck_size);

    // Leak packets at a constant outgoing rate
    if (store >= outgoing) {
      store -= outgoing;
    } else {
      store = 0; // Empty the buffer if store is less than outgoing rate
    }
    printf("After outgoing, %d packets left in buffer\n", store);
  }
  return 0;
}
