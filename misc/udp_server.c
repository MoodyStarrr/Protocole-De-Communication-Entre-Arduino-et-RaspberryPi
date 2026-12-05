#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>

#include "framer.h"

#define UDP_PORT 1030 // UDP port adress
#define BUF_LENG 24 // Buffer length for received datagram

int main(void){

  struct sockaddr client, server;
  struct sockaddr_in ip;

  int new_socket = socket(AF_INET,SOCK_DGRAM,0);
  if( new_socket < 1 ){
    perror("Couldn't create socket");
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
