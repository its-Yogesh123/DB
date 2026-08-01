


# Priority Based Algorithm

### Rate Monotonic Scheduling (RMS)
* It is a static/fixed priority algorithm. The rule is simple: the shorter a task's period (how often it needs to run), the higher its priority.
* **Max CPU Utilization:**  ~69.3% for a large number of tasks.
* **Key Advantages:** 
  * Highly predictable system behavior.
  * Minimal scheduling overhead ($O(1)$ priority lookup).
  * Graceful degradation during transient overloads (the lowest priority tasks predictably fail first).
* **Key Disadvantages:** Cannot fully utilize the CPU while mathematically guaranteeing deadlines.
* **Best Use Case:** Mission-critical, hard real-time systems (e.g., avionics, pacemakers) where `predictability over hardware efficiency`.

`RMS is mathematically the optimal fixed-priority scheduling algorithm`

### Earliest Deadline First (EDF)
* **Priority Type:** Dynamic.
* **Assignment Rule:** Closest absolute deadline = Higher CPU priority.
* **Max CPU Utilization:** Can safely utilize 100% of the CPU.
* **Key Advantages:** 
  * Maximizes hardware efficiency (no wasted CPU cycles).
  * Mathematically optimal for dynamic scheduling on a single processor.
* **Key Disadvantages:** 
  * High computational overhead (constantly recalculating deadlines and re-sorting the queue).
  * EDF suffers from a cascading failure(Domino Effect). It will desperately try to meet impossible deadlines, causing every task to miss its deadline, rather than sacrificing one task to save the rest.
* **Best Use Case:** Soft real-time systems (e.g., video decoding, consumer electronics) where maximizing resource efficiency is prioritized over absolute safety.CDF

`EDF is mathematically proven to be the optimal dynamic-priority algorithm on a single processor.`


# For each scheduling algorithm, be prepared to answer these six points:

- Is it preemptive or non-preemptive?
- What are its advantages?
- Can it cause starvation or convoy effect?
- Where is it used in practice?
- What are its time complexity and implementation data structures (e.g., FIFO queue, priority queue, min-heap)?



# Synchronization

## Critical Section : Part that contains shared resources
- Any issue leads to RACE CONDITION
- To protect CS we need SYNC
```bash
Entry Section (acquire lock / entery validation)

↓

Critical Section (accessing shared resource)

↓

Exit Section (release locks)

↓

Remaining Section
```

- Soltions
```scss
Synchronization
│
├── Software Solutions
│     ├── Peterson's Algorithm
│     ├── Dekker's Algorithm
│     └── Bakery Algorithm
│
├── Hardware Solutions
│     ├── Disable Interrupts
│     ├── Test-and-Set (TAS)
│     ├── Compare-and-Swap (CAS)
│     ├── Swap Instruction
│     └── Fetch-and-Add
│
└── OS-Level Synchronization Primitives/Tools
      ├── Mutex
      ├── Semaphore
      ├── Spinlock
      ├── Condition Variable
      ├── Monitor
      ├── Reader-Writer Lock
      ├── Barrier
      └── Atomic Variables
```
`Spinlocks a mechanism which keeps spinning/running instead of sleep/block until gets it`

# Software Solutions
## Dekker's Algorithm : 
- flag (shared): store which process willing to enter in CS
- turn (shared): in case of both flag true this acts as a tie-breaker to ensure only 1 process has privilege (the other must yield)
- Assumptions : Only 2 Process, Shared Memory(for turn and flag b/w process), Atomic Read/Write Operation
- Advantages : Ensure Mutual Exclusion, Bounded Waiting, Progress
- Disadvantages : Only for 2 process, Busy Waiting, More complex logic than Peterson's

- Reactive : on collision, it checks turn to see who must withdraw their request.
## Peterson's Algorithm : Provide Softer sync for only  2 process system
- all same as dekker's
- Proactive : on collision it Gives away the turn immediately upon requesting entry.


# Hardware Solutions
## TAS (Test & Set) 
- It is an `atomic hardware instruction` to implement mutual exclusion (locks).
- lock -> shared variable
- Read old value + write in 1 atomic step
- Advantages : Ensure Mutual Exclusion, Progress | Simple | Fast 
- Disadvantages : Busy Waiting, ❌ Not satisfies Bounded Waiting lead to `Starvation` Not fair to all process, Problem in
    scaling as it do unconditional write -> Huge Memory Traffic
- Locks by TAS are `spinlocks` cause `Busy Waiting`
```cpp
bool TestAndSet(bool *target) {
    bool old_value = *target;
    *target = true;           // Unconditionally set to true
    return old_value;   
}

bool lock = false;
while(TestAndSet(&lock))
{
    // busy waiting
}
// Critical Section
lock = false;
// Remainder Section
```
## Swap Instruction
- Exactly same as TAS but different implimentation
- Only lock(shared) key(local/private) variable
```cpp
swap(bool& a,bool& b){
  bool temp =a;
  a = b;
  b = temp;
}

void spinlock(bool& lock){
  bool key = true;
  while(key){
    swap(key,lock)
  }
  // CS
  lock = false;
  // Remainder
}
```
## Compare and Swap CAS
- It's an atomic hardware instruction used in multithreading for sync
- It performs three operations (read -> compare -> write)  atomically
- Used in : Spin Locks, Lock free data-structures
- Advantages : No System Calls / Foundation of lock-free algorithms / modern multicore CPU, 
- Better scalability than TAS because of `conditional write` operation reducing cache coherence traffic
- Disadvantage : Busy Waiting, Starvation (No Bounded Wait), Live Locks, ABA Problem

```cpp
// CAS(address, expected, newValue)
int CAS(int& x,int a,int b){
  int old = x;
  if(x == a)x =b;
  return old;
}
```

### ABA Problem
- It occurs when a location is read twice, has the same value both times, and CAS succeeds—but the state did change in between.


- Solution : Tagged Pointers / Versino Numbers ? Hazard Pointers
```
Current Thread - 1 read A (expected = A new = B)
T1 Preemted
Thread 2 come and change A -> B and then same or another thread come change again B -> A
Now T1 come and see A (expected A) so change but this A is different and it has been already changed
and T1 not aware about that

Thread1 reads:

A

↓

Thread2 changes:

A → B → A

↓

Thread1 executes CAS

↓

CAS sees only:

A == A

↓

CAS succeeds

↓

But the state has changed, so the algorithm may operate on stale or invalid data.
```
`Note : Spin lock cause busy waiting more long CS => more busy wait(waste CPU cycle) Spinlock preferred for mutex in short CS` 


# Non-blocking algorithms 
- These are synchronization techniques that allow multiple threads to operate on shared data without using traditional locks (mutexes, semaphores, monitors)
- why ?
-   -  In lock if no lock then CPU block the process sometime threw them out untill get locks (context switch)
-   -  In non-blocking process always running waste CPU cycle but no context switch
-   -  No deadlocks but Livelocks cum Starvation (as process fails due to other make progress)
-   -  As here no one take over resource just everyone request to made change 1 thread get it request fullfilled 
- On basis of Progress Guarantee
- Obstruction-free algorithm : (Weakest) A thread completes if it runs alone.If another thread interferes, no guarantee.
- Lock-free algorithm : At least one thread always makes progress while other spins (made using CAS)
-   - No Deadlock Possible
- Wait-free algorithm :(Strongest) Every thread finishes in a finite number of steps.(slower and complex)


# Mutex (Mutual Exclusion)
- It is a synchronization primitive/mechanism used in operating systems to prevent race conditions.
- A mutex operates strictly on the concept of ownership.
-   - Acquire (Lock):
-   - Release (Unlock):
- Implementation
-   - Atomic CPU instructions (e.g., Test-and-Set, Compare-and-Swap) to acquire the lock safely.
-   - Blocking: If the mutex is unavailable, the thread is put to sleep
-   - Scheduler: Wakes a waiting thread when the mutex is released.

```bash
Mutex unavailable

↓

OS blocks Thread B

↓

Scheduler runs another thread

↓

Mutex released

↓

OS wakes Thread B
```