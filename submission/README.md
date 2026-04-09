# PCS-II Lab Submission: CPU Scheduling in xv6

> **Priority-Based Scheduler Implementation**  
> IIT Jodhpur — Department of CSE  
> Course Instructor: Dr. Sidharth Sharma

---

## 📁 Folder Structure

```
submission/
├── kernel_modifications/       # All modified xv6 source files
│   ├── proc.h                  # Added priority field to struct proc
│   ├── proc.c                  # Priority scheduler + setpriority/getpriority
│   ├── syscall.h               # System call numbers (22, 23)
│   ├── syscall.c               # Syscall dispatch table entries
│   ├── sysproc.c               # System call wrappers
│   ├── defs.h                  # Kernel function prototypes
│   ├── usys.S                  # Assembly syscall stubs
│   ├── user.h                  # User-space declarations
│   └── Makefile                # Updated with test programs
│
├── test_programs/              # All user-space test programs
│   ├── test_default.c          # Part A: Default scheduler observation
│   ├── test_priority.c         # Part D: HIGH/MEDIUM/LOW priority test
│   ├── test_same_prio.c        # Same priority fairness test
│   ├── test_fork_prio.c        # Fork inheritance + error handling
│   ├── stress_test.c           # 50-process stress test
│   └── benchmark.c             # Performance benchmark
│
├── documentation/
│   ├── report.pdf              # Compiled lab report (17 pages)
│   ├── report.tex              # LaTeX source for the report
│   └── README.md               # Detailed build & run instructions
│
└── README.md                   # This file
```

---

## 🚀 Quick Start

### 1. Clone xv6 and apply changes

```bash
git clone https://github.com/mit-pdos/xv6-public.git xv6
cd xv6

# Copy modified kernel files
cp ../submission/kernel_modifications/* .

# Copy test programs
cp ../submission/test_programs/* .
```

### 2. Build

```bash
make clean && make
```

### 3. Boot and test

```bash
make qemu-nox CPUS=1
```

At the xv6 `$` prompt, run:

```
$ test_priority      # See HIGH → MEDIUM → LOW execution order
$ test_fork_prio     # Inheritance + error handling (all pass)
$ stress_test        # 50 processes, all complete
$ benchmark          # Performance measurement
```

Exit: `Ctrl+A` then `X`

---

## ✅ What Was Implemented

| Part | Requirement | Status |
|------|------------|--------|
| **A** | Understand default scheduler, write observation program | ✅ Done |
| **B** | Priority field in `struct proc`, priority-based `scheduler()` | ✅ Done |
| **C** | `setpriority(pid, value)` system call with error handling | ✅ Done |
| **D** | Test programs demonstrating priority scheduling | ✅ Done |
| **Bonus** | `getpriority(pid)` system call | ✅ Done |
| **Extra** | Stress test (50 procs), benchmark, comprehensive error tests | ✅ Done |

---

## 📄 Report

See `documentation/report.pdf` for the full 17-page report covering:
- Default scheduler analysis (code walkthrough)
- Priority scheduler design decisions and implementation
- System call plumbing (all 7 files explained)
- Complete test results with output
- Complexity analysis and starvation discussion
- Appendix with submission file listing
