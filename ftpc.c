#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int main() {
  char filename[100], buffer[1024];

  printf("Enter file name: ");
  scanf("%s", filename);
  FILE *fp = fopen(filename, "r");
  if (!fp)
    return 1;

  int sd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in serv = {.sin_family = AF_INET,
                             .sin_port = htons(2000),
                             .sin_addr.s_addr = inet_addr("127.0.0.1")};
  connect(sd, (struct sockaddr *)&serv, sizeof(serv));

  // Fix: send() is now inside the loop to send every line
  while (fgets(buffer, 1024, fp) != NULL) {
    send(sd, buffer, strlen(buffer), 0);
  }

  printf("File sent successfully!\n");
  fclose(fp);
  close(sd);
  return 0;
}
