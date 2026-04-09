// Test: Multiple processes with the same priority
// All processes have equal priority and should share CPU fairly.

#include "types.h"
#include "stat.h"
#include "user.h"

#define NUM_CHILDREN 4
#define ITERATIONS   40

int
main(int argc, char *argv[])
{
  int i, j;
  int pid;

  printf(1, "=== Same Priority Test ===\n");
  printf(1, "Creating %d processes, all with priority 15.\n", NUM_CHILDREN);
  printf(1, "They should share CPU approximately equally.\n\n");

  for(i = 0; i < NUM_CHILDREN; i++){
    pid = fork();
    if(pid < 0){
      printf(1, "fork failed!\n");
      exit();
    }
    if(pid == 0){
      // Child
      int mypid = getpid();
      setpriority(mypid, 15);
      printf(1, "[Child %d] PID=%d, Priority=%d started\n",
             i, mypid, getpriority(mypid));

      for(j = 0; j < ITERATIONS; j++){
        if(j % 10 == 0)
          printf(1, "[Child %d] PID=%d iteration %d\n", i, mypid, j);
      }

      printf(1, "[Child %d] PID=%d finished\n", i, mypid);
      exit();
    }
  }

  // Parent waits
  for(i = 0; i < NUM_CHILDREN; i++){
    wait();
  }

  printf(1, "\n=== Same Priority Test Complete ===\n");
  printf(1, "With equal priorities, scheduling is fair (round-robin-like).\n");
  exit();
}
