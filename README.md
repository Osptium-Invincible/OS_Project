# CPU Scheduling in xv6 — Priority-Based Scheduler

> **PCS-II Lab** | IIT Jodhpur | Department of CSE

## Overview

This project implements a **priority-based CPU scheduler** in the xv6 operating system. It replaces the default round-robin scheduler with one that always selects the highest-priority runnable process.

### What's Implemented

| Part | Description |
|------|-------------|
| **Part A** | Study of the default round-robin scheduler |
| **Part B** | Priority-based scheduler (priority range 0–31, higher = more priority) |
| **Part C** | `setpriority(pid, value)` and `getpriority(pid)` system calls |
| **Part D** | Comprehensive test suite (6 test programs) |

---

## Prerequisites

Make sure you have the following installed:

```bash
# On Ubuntu/Debian:
sudo apt-get install build-essential gcc-multilib qemu-system-x86

# On Fedora:
sudo dnf install gcc gcc-c++ qemu-system-x86 glibc-devel.i686

# For LaTeX report compilation (optional):
sudo apt-get install texlive-latex-base texlive-latex-extra texlive-fonts-recommended
```

### Verify Installation

```bash
qemu-system-i386 --version
gcc --version
make --version
```

---

## How to Build

```bash
# Navigate to the xv6 directory
cd xv6

# Clean previous builds
make clean

# Build everything (kernel + filesystem with all test programs)
make
```

This compiles:
- The xv6 kernel with the modified priority scheduler
- All user programs including the 6 test programs
- The filesystem image (`fs.img`)

---

## How to Run

### Boot xv6 in QEMU

```bash
# Run with text-mode (no GUI window needed)
make qemu-nox CPUS=1

# Or with graphical QEMU window
make qemu CPUS=1
```

> **Note**: We use `CPUS=1` to observe priority scheduling behavior clearly on a single CPU.

### Run Test Programs

Once xv6 boots and you see the `$` shell prompt, type any of the following:

```
$ test_default      # Part A: Observe equal-priority (default RR) scheduling
$ test_priority     # Part D: See HIGH(20) → MEDIUM(10) → LOW(1) execution order
$ test_same_prio    # Equal priority fairness test (all at priority 15)
$ test_fork_prio    # Priority inheritance via fork + error handling tests
$ stress_test       # Stress test with 50 concurrent processes
$ benchmark         # Benchmark: measure scheduling performance by priority
```

### Exit xv6

Press `Ctrl+A` then `X` to quit QEMU.

---

## Test Programs Description

### `test_default` — Default Scheduler Observation
- Creates 5 child processes, each printing 30 messages
- All processes have default priority 10 (equal)
- Demonstrates round-robin-like behavior among equal priorities

### `test_priority` — Priority Scheduling Demonstration
- Creates 3 processes: HIGH (priority 20), MEDIUM (10), LOW (1)
- **Expected**: HIGH finishes entirely first, then MEDIUM, then LOW
- Confirms strict priority scheduling

### `test_same_prio` — Same Priority Fairness
- Creates 4 processes all at priority 15
- Verifies fair scheduling among equal-priority processes

### `test_fork_prio` — Fork Inheritance & Error Handling
- **Test 1**: Default priority inheritance (child gets 10)
- **Test 2**: Parent changes priority to 25, child inherits 25
- **Test 3**: Child changes its own priority independently
- **Test 4**: Invalid inputs are handled gracefully
  - `setpriority(pid, -1)` → returns -1
  - `setpriority(pid, 32)` → returns -1
  - `setpriority(9999, 10)` → returns -1
  - Boundary values 0 and 31 work correctly

### `stress_test` — Stress Test
- Attempts to create 50 processes with priorities cycling 0–31
- Each performs compute-bound work
- Verifies all processes complete without crashes or deadlocks
- Reports elapsed time

### `benchmark` — Performance Benchmark
- 3 processes doing identical work at priorities HIGH=30, MEDIUM=15, LOW=1
- Measures completion time per priority level
- Confirms priority-based execution order

---

## Modified Files Summary

| File | Change |
|------|--------|
| `proc.h` | Added `int priority` field to `struct proc` |
| `proc.c` | Priority init, fork inheritance, new scheduler, `setpriority()`/`getpriority()` |
| `syscall.h` | Added `SYS_setpriority` (22), `SYS_getpriority` (23) |
| `syscall.c` | Extern declarations + dispatch table entries |
| `sysproc.c` | System call wrappers with argument extraction |
| `defs.h` | Kernel function prototypes |
| `usys.S` | Assembly syscall stubs |
| `user.h` | User-space function declarations |
| `Makefile` | Added 6 new test programs to `UPROGS` |

---

## LaTeX Report

A comprehensive report is provided:

```bash
# Compile the report
cd /path/to/PCS-2
pdflatex report.tex
pdflatex report.tex   # Run twice for table of contents

# The report is: report.pdf
```

The report covers:
- Detailed explanation of the default xv6 scheduler
- Design decisions for the priority scheduler
- All code modifications with explanations
- Complete test results with output
- Complexity analysis and design discussion

---

## Quick Reference

```
Priority range:     0 – 31  (higher number = higher priority)
Default priority:   10
System calls:       setpriority(pid, value)  →  returns 0 or -1
                    getpriority(pid)          →  returns priority or -1
Fork behavior:      Child inherits parent's priority
```

---

## Troubleshooting

| Issue | Solution |
|-------|----------|
| `qemu-system-i386: not found` | Install QEMU: `sudo apt-get install qemu-system-x86` |
| Build errors about 32-bit | Install multilib: `sudo apt-get install gcc-multilib` |
| xv6 hangs at boot | Try `make qemu-nox CPUS=1` instead |
| `fork failed` in stress test | Normal — xv6 has a limit of 64 processes total |
