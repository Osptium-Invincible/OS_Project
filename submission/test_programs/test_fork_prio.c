// Test: Priority inheritance via fork
// Verifies that child processes inherit their parent's priority.
// Also tests changing priority after fork.

#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
  int pid, cpid;
  int parent_pid = getpid();

  printf(1, "=== Fork Priority Inheritance Test ===\n\n");

  // Test 1: Default priority inheritance
  printf(1, "--- Test 1: Default Priority Inheritance ---\n");
  printf(1, "Parent PID=%d, Priority=%d (default)\n",
         parent_pid, getpriority(parent_pid));

  pid = fork();
  if(pid == 0){
    cpid = getpid();
    printf(1, "Child  PID=%d, Priority=%d (should be 10, inherited)\n",
           cpid, getpriority(cpid));
    exit();
  }
  wait();

  // Test 2: Set parent priority, then fork
  printf(1, "\n--- Test 2: Modified Parent Priority Inheritance ---\n");
  setpriority(parent_pid, 25);
  printf(1, "Parent PID=%d, Priority=%d (set to 25)\n",
         parent_pid, getpriority(parent_pid));

  pid = fork();
  if(pid == 0){
    cpid = getpid();
    printf(1, "Child  PID=%d, Priority=%d (should be 25, inherited)\n",
           cpid, getpriority(cpid));
    exit();
  }
  wait();

  // Test 3: Child changes its own priority independently
  printf(1, "\n--- Test 3: Child Changes Own Priority ---\n");
  setpriority(parent_pid, 15);
  printf(1, "Parent PID=%d, Priority=%d\n",
         parent_pid, getpriority(parent_pid));

  pid = fork();
  if(pid == 0){
    cpid = getpid();
    printf(1, "Child  PID=%d, Priority=%d (inherited 15)\n",
           cpid, getpriority(cpid));
    setpriority(cpid, 30);
    printf(1, "Child  PID=%d, Priority=%d (changed to 30)\n",
           cpid, getpriority(cpid));
    exit();
  }
  wait();
  printf(1, "Parent PID=%d, Priority=%d (should still be 15)\n",
         parent_pid, getpriority(parent_pid));

  // Test 4: Invalid inputs
  printf(1, "\n--- Test 4: Invalid Input Handling ---\n");
  int ret;
  ret = setpriority(parent_pid, -1);
  printf(1, "setpriority(pid, -1)  = %d (expected -1)\n", ret);
  ret = setpriority(parent_pid, 32);
  printf(1, "setpriority(pid, 32)  = %d (expected -1)\n", ret);
  ret = setpriority(9999, 10);
  printf(1, "setpriority(9999, 10) = %d (expected -1)\n", ret);
  ret = getpriority(9999);
  printf(1, "getpriority(9999)     = %d (expected -1)\n", ret);
  ret = setpriority(parent_pid, 0);
  printf(1, "setpriority(pid, 0)   = %d (expected 0, min valid)\n", ret);
  ret = setpriority(parent_pid, 31);
  printf(1, "setpriority(pid, 31)  = %d (expected 0, max valid)\n", ret);
  printf(1, "Priority now = %d (should be 31)\n", getpriority(parent_pid));

  printf(1, "\n=== Fork Priority Inheritance Test Complete ===\n");
  exit();
}
