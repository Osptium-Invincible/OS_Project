// Stress Test: Creates maximum number of processes with varying priorities
// Tests scheduler stability under heavy load.

#include "types.h"
#include "stat.h"
#include "user.h"

#define MAX_PROCS   50
#define WORK_ITERS  200

// Simple busy work to consume CPU
int
busy_work(int iters)
{
  int i, sum = 0;
  for(i = 0; i < iters; i++){
    sum += i * i;
    sum = sum % 100003;  // Prevent overflow
  }
  return sum;
}

int
main(int argc, char *argv[])
{
  int i;
  int pid;
  int created = 0;
  int start_time, end_time;

  printf(1, "=== Stress Test: Priority Scheduler ===\n");
  printf(1, "Attempting to create %d processes with varying priorities.\n\n", MAX_PROCS);

  start_time = uptime();

  for(i = 0; i < MAX_PROCS; i++){
    pid = fork();
    if(pid < 0){
      printf(1, "fork failed after %d processes (expected, xv6 limit)\n", created);
      break;
    }
    if(pid == 0){
      // Child: set priority based on index (spread across range)
      int mypid = getpid();
      int prio = (i % 32);  // Priorities 0-31 cyclically
      setpriority(mypid, prio);

      // Do some busy work
      int result = busy_work(WORK_ITERS);

      // Only print occasionally to avoid output flood
      if(i < 5 || i >= MAX_PROCS - 5 || i % 10 == 0){
        printf(1, "  [Proc %d] PID=%d Prio=%d work=%d\n", i, mypid, prio, result);
      }
      exit();
    }
    created++;
  }

  printf(1, "Parent: Created %d child processes\n", created);

  // Wait for all children
  int waited = 0;
  while(wait() >= 0){
    waited++;
  }

  end_time = uptime();

  printf(1, "\n=== Stress Test Results ===\n");
  printf(1, "Processes created:  %d\n", created);
  printf(1, "Processes reaped:   %d\n", waited);
  printf(1, "Time elapsed:       %d ticks\n", end_time - start_time);
  printf(1, "Status:             %s\n",
         (waited == created) ? "PASS - All processes completed" :
                               "WARN - Some processes may have been lost");
  printf(1, "=== Stress Test Complete ===\n");
  exit();
}
