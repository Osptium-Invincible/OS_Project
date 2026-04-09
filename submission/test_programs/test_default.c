// Part A: Test program to observe the default (now priority-based) scheduler.
// Creates several child processes using fork() and observes how they are scheduled.
// Before priority modifications, xv6 uses round-robin. After our changes,
// all processes start with the same default priority (10), so they still
// get scheduled in a round-robin-like fashion among equal priorities.

#include "types.h"
#include "stat.h"
#include "user.h"

#define NUM_CHILDREN 5
#define ITERATIONS   30

int
main(int argc, char *argv[])
{
  int pid;
  int i, j;

  printf(1, "=== Part A: Default Scheduler Test ===\n");
  printf(1, "Creating %d child processes, each printing %d messages.\n",
         NUM_CHILDREN, ITERATIONS);
  printf(1, "All processes have default priority 10 (equal).\n");
  printf(1, "Observe interleaving of output (round-robin among equal priority).\n\n");

  for(i = 0; i < NUM_CHILDREN; i++){
    pid = fork();
    if(pid < 0){
      printf(1, "fork failed!\n");
      exit();
    }
    if(pid == 0){
      // Child process
      int mypid = getpid();
      int myprio = getpriority(mypid);
      printf(1, "[Child %d] PID=%d, Priority=%d started\n", i, mypid, myprio);
      for(j = 0; j < ITERATIONS; j++){
        printf(1, "[Child %d] PID=%d iter=%d\n", i, mypid, j);
      }
      printf(1, "[Child %d] PID=%d finished\n", i, mypid);
      exit();
    }
  }

  // Parent waits for all children
  for(i = 0; i < NUM_CHILDREN; i++){
    wait();
  }

  printf(1, "\n=== Default Scheduler Test Complete ===\n");
  printf(1, "Note: With equal priorities, processes are scheduled\n");
  printf(1, "in a manner similar to round-robin.\n");
  exit();
}
