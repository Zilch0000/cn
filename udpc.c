#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

int main() {
  int sd = socket(AF_INET, SOCK_DGRAM, 0);
  char buff[1024];
  struct sockaddr_in servaddr = {.sin_family = AF_INET,
                                 .sin_port = htons(5669),
                                 .sin_addr.s_addr = INADDR_ANY};
  socklen_t len = sizeof(servaddr);

  while (1) {
    printf("Enter data: ");
    fgets(buff, sizeof(buff), stdin);
    sendto(sd, buff, strlen(buff), 0, (struct sockaddr *)&servaddr, len);

    memset(buff, 0, sizeof(buff));
    recvfrom(sd, buff, sizeof(buff), 0, (struct sockaddr *)&servaddr, &len);
    printf("From Server: %s", buff);
  }
  return 0;
}
