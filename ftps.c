#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
  char buffer[1024], dest[100];
  int sd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in serv = {.sin_family = AF_INET,
                             .sin_port = htons(2000),
                             .sin_addr.s_addr = INADDR_ANY};

  bind(sd, (struct sockaddr *)&serv, sizeof(serv));
  listen(sd, 5);

  printf("Waiting for connection...\n");
  int nsd = accept(sd, NULL, NULL);

  printf("Enter destination file name: ");
  scanf("%s", dest);
  FILE *fp = fopen(dest, "w");

  // Fix: Loop recv() to catch all incoming data chunks
  int bytes;
  while ((bytes = recv(nsd, buffer, sizeof(buffer) - 1, 0)) > 0) {
    buffer[bytes] = '\0';
    fprintf(fp, "%s", buffer); // Save each chunk to the file
  }

  printf("File received and saved to %s\n", dest);
  fclose(fp);
  close(nsd);
  close(sd);
  return 0;
}
