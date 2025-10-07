#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]){
  if(argc < 2){
    fprintf(2, "usage: time1 <command>\n");
    exit(1);
  }

  uint start = uptime();

  int pid = fork();
  if(pid < 0){
    fprintf(2, "time1: fork error\n");
    exit(1);
  }

  if(pid == 0){
    exec(argv[1], &argv[1]);
    fprintf(2, "time1: exec failed\n");
    exit(1);
  }

  int st;
  wait(&st);
  uint end = uptime();
  printf("elapsed time: %d ticks\n", end - start);
  exit(0);
}