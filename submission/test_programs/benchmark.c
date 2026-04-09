// Benchmark Test: Measures how priority affects scheduling order and throughput.
// Creates processes at different priority levels and measures completion times.

#include "types.h"
#include "stat.h"
#include "user.h"

#define WORK_AMOUNT 5000
#define NUM_PRIORITY_LEVELS 3

// CPU-intensive work: compute-bound loop
int
cpu_work(int amount)
{
  int i, sum = 0;
  for(i = 0; i < amount; i++){
    sum += i;
    sum = sum % 999983;
  }
  return sum;
}

int
main(int argc, char *argv[])
{
  int priorities[NUM_PRIORITY_LEVELS] = {30, 15, 1};  // High, Medium, Low
  char *labels[NUM_PRIORITY_LEVELS];
  labels[0] = "HIGH  ";
  labels[1] = "MEDIUM";
  labels[2] = "LOW   ";

  int pid;
  int i;
  int start_time;
  int parent_pid = getpid();

  printf(1, "=== Benchmark Test: Priority Scheduling ===\n");
  printf(1, "Each priority level gets one process doing %d iterations of work.\n", WORK_AMOUNT);
  printf(1, "Priority levels: HIGH=30, MEDIUM=15, LOW=1\n");
  printf(1, "Measuring completion time for each.\n\n");

  start_time = uptime();

  // Lower parent priority so children run
  setpriority(parent_pid, 0);

  for(i = 0; i < NUM_PRIORITY_LEVELS; i++){
    pid = fork();
    if(pid < 0){
      printf(1, "fork failed!\n");
      exit();
    }
    if(pid == 0){
      int mypid = getpid();
      setpriority(mypid, priorities[i]);

      int t_start = uptime();
      int result = cpu_work(WORK_AMOUNT);
      int t_end = uptime();

      printf(1, "  [%s prio=%d] PID=%d | Work=%d | Time=%d ticks | Result=%d\n",
             labels[i], priorities[i], mypid, WORK_AMOUNT,
             t_end - t_start, result);
      exit();
    }
  }

  // Wait for all children in order
  for(i = 0; i < NUM_PRIORITY_LEVELS; i++){
    int finished_pid = wait();
    int t_now = uptime();
    printf(1, "  Parent: PID %d finished at tick %d (elapsed %d from start)\n",
           finished_pid, t_now, t_now - start_time);
  }

  int end_time = uptime();

  printf(1, "\n=== Benchmark Results ===\n");
  printf(1, "Total time: %d ticks\n", end_time - start_time);
  printf(1, "Expected order of completion: HIGH -> MEDIUM -> LOW\n");
  printf(1, "The priority scheduler should preferentially schedule\n");
  printf(1, "higher-priority processes, leading them to complete first.\n");
  printf(1, "=== Benchmark Test Complete ===\n");
  exit();
}
