// Part D: Priority Scheduler Test
// Creates three processes with different priorities and observes
// that higher priority processes are scheduled more frequently / first.

#include "types.h"
#include "stat.h"
#include "user.h"

#define ITERATIONS 50

void
workload(int id, int priority)
{
  int pid = getpid();
  int i;
  int count = 0;

  printf(1, "[Process %d] PID=%d, Priority=%d - START\n", id, pid, priority);

  for(i = 0; i < ITERATIONS; i++){
    count++;
    if(i % 10 == 0){
      printf(1, "[Process %d] PID=%d, Prio=%d, iter=%d\n", id, pid, priority, i);
    }
  }

  printf(1, "[Process %d] PID=%d, Prio=%d - DONE (total iterations=%d)\n",
         id, pid, priority, count);
}

int
main(int argc, char *argv[])
{
  int pid1, pid2, pid3;
  int parent_pid = getpid();

  printf(1, "=== Part D: Priority Scheduler Test ===\n");
  printf(1, "Parent PID=%d\n", parent_pid);
  printf(1, "Creating 3 processes with priorities: HIGH(20), MEDIUM(10), LOW(1)\n");
  printf(1, "Higher priority processes should execute first/more frequently.\n\n");

  // Create child 1 - HIGH priority
  pid1 = fork();
  if(pid1 == 0){
    setpriority(getpid(), 20);  // HIGH priority
    workload(1, 20);
    exit();
  }

  // Create child 2 - MEDIUM priority
  pid2 = fork();
  if(pid2 == 0){
    setpriority(getpid(), 10);  // MEDIUM priority
    workload(2, 10);
    exit();
  }

  // Create child 3 - LOW priority
  pid3 = fork();
  if(pid3 == 0){
    setpriority(getpid(), 1);   // LOW priority
    workload(3, 1);
    exit();
  }

  // Set parent to low priority so children run first
  setpriority(parent_pid, 0);

  printf(1, "\nParent: Children created with PIDs %d(HIGH), %d(MED), %d(LOW)\n",
         pid1, pid2, pid3);

  // Verify priorities
  printf(1, "PID %d priority: %d\n", pid1, getpriority(pid1));
  printf(1, "PID %d priority: %d\n", pid2, getpriority(pid2));
  printf(1, "PID %d priority: %d\n", pid3, getpriority(pid3));

  // Wait for all children
  wait();
  wait();
  wait();

  printf(1, "\n=== Priority Scheduler Test Complete ===\n");
  printf(1, "Expected: Process 1 (prio 20) finishes first,\n");
  printf(1, "          then Process 2 (prio 10),\n");
  printf(1, "          then Process 3 (prio 1).\n");
  exit();
}
