#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
  int i = 1, noframes, x;

  printf("Enter the number of frames: ");
  scanf("%d", &noframes);

  while (noframes > 0) {
    printf("\nSending frame %d...", i);

    // Simulate random network conditions (ACK vs. Timeout)
    x = rand() % 10;

    // If x is even, we simulate a successful ACK
    if (x % 2 == 0) {
      printf("\nAcknowledgment (ACK) received for frame %d", i);
      noframes--;
      i++;
    }
    // If x is odd, we simulate a lost frame or delayed ACK
    else {
      printf("\nWaiting for acknowledgment...");
      sleep(1); // Simulate the 'wait' period
      printf("\nTimeout! Retransmitting frame %d...", i);
    }
  }

  printf("\nEnd of stop and wait protocol\n");
  return 0;
}
