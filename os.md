
`Diif-2 Threads means generally taking about same processes`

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
- In concurrent system multiple processes/threads use shared resources so to maintain consistency in this system we need synchronization
- It is process of coordinating multiple process that access shared resource without any inconsistency (no race condition)
- A sync solution must provide
-   - Mutex
-   - Progress
-   - Bounded Waiting

- Critical Section (CS) : Part that contains shared resources
- Any issue leads to RACE CONDITION
- To protect CS we need mutual exclusion
```bash
Entry Section (acquire lock / entery validation)
↓
Critical Section (accessing shared resource)
↓
Exit Section (release locks)
↓
Remaining Section
```


```scss
Synchronization
│
├── Software Solutions
│     ├── Peterson's Algorithm
│     ├── Dekker's Algorithm
│     └── Bakery Algorithm
│
├── Sync Hardware Solutions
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
    - In lock if no lock then CPU block the process sometime threw them out untill get locks (context switch)
   -  In non-blocking process always running waste CPU cycle but no context switch
   -  No deadlocks but Livelocks cum Starvation (as process fails due to other make progress)
   -  As here no one take over resource just everyone request to made change 1 thread get it request fullfilled 
- On basis of Progress Guarantee
- **Obstruction-free algorithm** : (Weakest) A thread completes if it runs alone.If another thread interferes, no guarantee.
- **Lock-free algorithm** : At least one thread always makes progress while other spins (made using CAS)
-   - No Deadlock Possible
- **Wait-free algorithm** :(Strongest) Every thread finishes in a finite number of steps.(slower and complex)


# Mutex (Mutual Exclusion) (Locking Mechanism)
- Use strictly binary => Protect a single resource
- Use 1 atomic operation
- It is a synchronization primitive/mechanism used in OS to prevent race conditions.
- A mutex operates strictly on the concept of ownership(owner who locks can only unlocks).
   - Acquire (lock):
   - Release (nnlock):
- Implementation
   - Atomic CPU instructions (e.g., Test-and-Set, Compare-and-Swap) to acquire the lock safely.
   - Blocking: If the mutex is unavailable, the thread is put to sleep
   - Scheduler: Wakes a waiting thread when the mutex is released.

- Advantages :
   - Provide Mutual Exclusion
   - Solve Priority Inversion 
   - No Busy Waiting 
   - Save CPU cycle 
- Disadvantages :
   - Only provide mutual exclusion
   - Deadlock
   - Context Switch 
   - Serializes Execution (Bottlenecking) : lock contention
   - ISR cannot be blocked so in ISR service use spinlocks
 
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

# Semaphore 
- A Semaphore is a synchronization primitive (an integer variable) used to control access to shared resources by multiple processes or threads.
- Semaphore seems to manage resources rather than protect data
- It user 2 atomic operations 
-   - wait() down() P()
-   - signal() up() V()
- Binary Semaphore can provide Mutex
- Busy Wait or Blocking : Depends on implimentation
- For Producer-Consumer Type probelm we need sync
```cpp
void wait(S){   // atomic
    while (S <= 0);          // Wait
    S--;
}
void signal(S){  // also atomic because any thread can call it
    S++;
}
```

```bash
without semaphores
20 threads
↓
All grab connections
↓
Some threads use the same connection
↓
Corruption / failure

with semaphores

20 threads
↓
Only 5 get connections (controlled access to resource)
↓
15 wait
```

`Sync is not just Mutual Excusion`
## Why need Semaphores ?
Mutex can only prevent simultaneous access of CS

For e.g Producer-Consumer Problem (buffer size = 5) if buffer size is full then producer must wait and if empty then consumer should wait  `Mutex` cannot provide this kind of sync/coordination So we need Semaphore

```cpp
mutex mtx;
semaphore empty(5);   // initially 5 empty slots
semaphore full(0);    // initially 0 items
//  Producer
wait(empty); 
lock(mutex);
insert item;   // CS
unlock(mutex);
signal(full);  // one more item available

// Consumer 
wait(full);    // wait until item exists
lock(mutex);
remove item
unlock(mutex);
signal(empty); // one more empty slot
```
### Disadvantages od Semaphores
- Deadlock, Priority Inversion, Starvation, No Ownership Concept

## Mutex Vs Semaphore
- A Mutex is strictly a locking mechanism designed to protect a CS while a  Semaphore is a `signaling mechanism` designed to coordinate execution order across different threads.
- Mutex works on ownership only threat that lock can unlock but in semaphore any thread can signal()
- Semaphore controll access over resources where Mutex protect CS from race condition
- We use both together to achieve sync system



# Condition Variables
It is a synchronization primitive in OS that allows threads to wait until a specific condition becomes true.
- It is always used with a mutex lock because condition check itself is not atomic so concurrency may lead to race condition
- Three operations
   - **wait(cv,mutex)** : Release lock and puat into waiting queue(sleep)
   - **signal(cv) / notify** : Wakes up exactly one random thread(if multiple in condition queue) that is currently sleeping on the condition variable. If no threads are waiting, the signal is lost (it does nothing).
   - **broadcast(cv)/notifyall()** : Wakes up all threads waiting on the condition variable. They will all wake up, but they must compete to re-acquire the mutex one by one.
- Mutex tells `who can access` but condition variable tells `when can I access`
- It is like stateless version if semaphores
### Why we need ?
- Instead keep checking a condition just sleeps the thread until someone wakes it up.
- Saves CPU cycle  + Scalable

### Disadvantages 
- Lost Wakeup Problem : notify before wait() -> block forever
- Spurious Wakeups : 
- Must be with Mutex
- No Memory of Previous Notifications
- Possible Starvation
- Context Switching
- Thundering Herd Problem : after notify_all() all threads wakes up but 1 will get all other again blocks
```cpp
//  in Produce/ Consumer Problem 
// Consumer is waiting and spin 

while(buffer.empty()){   // spins / busy waiting
    // keep checking
}

// 
void produce(){
  mutex m;
  m.lock();
  while(empty == 0){  // condition do not meet
    wait(empty,m);    // release lock + put into waiting queue
  }
  //
  signal(full);
  m.release();
}
```
#### Why while ?
```cpp
if(condition){
  wait()   // execution interupted here (thread sleeps)
  // after waking it continue its execution from here just jump out of if block
}

// after waking thread just execute this without re-checking condition
// what if somehow accidently threads wake up but condition not satisfies then 🚨 Yeh Wrong Number hai 😡 🚨

//  Now in while

while(condition){
  wait()
  // even thread wakes up condition will be re-check as it is in whiele block
}
// safe 
```
`Without condition variables, a thread waiting for a shared resource to change state would have to repeatedly check the condition in a loop. This is called busy waiting or spinning:`
 
### Wakeups
- Spurious Wakeup : A thread wakes up without any notify() or signal().
- - It will happen when someone signal then another thread comes and make condition again false but thread is waked up so....
- Lost Wakeup : A notification happens before the waiting thread actually starts waiting.
-   - Always use condition with mutex ot shared predicate
- Valid/NormalWakeup : Normal
- Timesd Wakeup : A thread wakes up when time expires

### Semaphores vs Condition Variables
- Semaphores is statefull (counting) but CV are stateless
- In semaphore signal never lost but in CV signal losss if no thread in waiting queue

# Monitor : High level abstract synchronization Tool
 - A monitor is an Abstract Data Type (ADT) used for synchronization.
- Its like real class monitor Teacher appoint Monitor instruct him all rules/protocols which will do many stuffs on which teacher need to concern about monitor will handle it...
- Components : Mutex, Condition Varibles 
   - Entry Queue : Threads trying to enter the monitor competing to get mutex
   - Condition Queue : Threads that executed wait(cv) and were blocked waiting for signal(cv).
- Function of Monitor ?
   - Automate Mutex : No manual sync overhead - Locking,unlocking,order of sync instructions
   - Provide Encapsulation : Not anyone can modify shared resources
   - Clean overall sync code
   - Also have conditoin variable implimentation
   - Provide Modular Design - Plug and play

```bash
No Synchronization (Race Condition)
       ↓
Critical Section Problem
       ↓
Mutex (Only provide mutual exclusion but does not solve coordination between threads.) e.g Producer-Consumer
       ↓
Semaphore : For Coordination among threads/processes
 Now we have mutual exclusion + coordination b/w threads but everything is manual => error prune(order mistake unlocking missing etc...)
 like lock then manual unlock - these kind of overhead now we need some abstraction that does these work more safely
 Secondly we neeed some kind of encapsulation for shared resources
 We need a system that connect all dots with reliability/predictability
       ↓
Monitor (Automate the sync overhead)
```

##  Hoare vs Mesa monitors.
### Hoare Monitors - Signal and Wait
- When Thread B signals, it is instantly suspended. The lock is handed directly to Thread A, which wakes up and begins executing immediately. Once Thread A finishes or blocks again, Thread B is resumed.
- Guarantee there will be no sprious wakeup as instantly only waiting thread will go as condition satisfies in meantime none other thread can change condition
- For Hoare Monitors we can use `if` instead of while in condition variable
- High context switch
### Mesa Monitors - Signal and Continue
- When Thread B signals, Thread A is simply moved from the condition variable's waiting queue to the monitor's main ready queue. Thread B finishes its work and releases the lock. Thread A must now `compete with any other threads waiting` to enter the monitor to acquire that lock.
- Not guarantee offer by Hoare Monitors so we must use `while()` in condition variable other wise `stolen/sprious wakeup`
- For Hoare Monitors we can use `if` instead of while in condition variable
- Comparatively lower context switch

```bash
             Monitor
+------------------------------------+
| Shared Variables                   |
|                                    |
| int count                          |
| Queue buffer                       |
|                                    |
| Condition Variables                |
| notEmpty                           |
| notFull                            |
|                                    |
| Procedures                         |
| produce()                          |
| consume()                          |
+------------------------------------+

Only ONE thread can be here at a time.
```

`C++ does not have built-in monitor as it provide  only low-level synchronization primitives. while java has keyword synchronized`

# Barriers
- Barriers synchronize the execution flow of multiple threads
- A Barrier is a synchronization mechanism where every thread must arrive before any thread can continue.
- Sync Checkpoints
- Untill all participating threads reach the checkpoint, everyone waits.
- How  ?
When a thread reaches a barrier, it calls a wait() operation. The OS (or language runtime) suspends the thread.

- .join() is a `termination synchronizer` joined thread dead while barriers are `phase synchronizer` all thread are  resumed after
# Atomic Variables: 
- An atomic variable guarantees that operations performed on it are indivisible means no other threads can intervene while one is modifying it.



# Deadlock 

## Deadlock Prevention (Breaks any of 4 Coddmann Condition) - Strict Approach:
1. Mutex : Remove ownership via make resources sharable
    - Either make every process independent resources 
    - Spooling (not practicle as not all resources are sharable e.g mutexex,semaphore are not)
2. Hold & Wait : Either hold or wait 
    - i. Before executing request all resource only start when got every
      - Reduce concurrency as process may not need every resource at a time
    - ii. Release all holding resources before request new one
    - Resource Underutilizes (hold & release cycle), 
    - Starvation Possible
3. No Preemption : Preempt process that holding resource
    - Resource stealing => make system unstable
    - Context Switch
3. Circular Wait : Enforce strict order (Most Practicle)
    - Most practical and commonly implemented approach
    - Reduce Concurrency
    - Waiting time increases

## Deadlock Avoidance : Dynamic 
- Goal is to ketp the sys always in `safe state`
- Unsafe state - Possibiliyt of deadlock
- A system is in a `Safe State` if there exists at least one order in which all processes can finish (`safe sequence`).
### How ?
- On every request os dynamically check whether granting the request may eventually cause deadlock or not => if yes reject that Request else allocate resource.
- Using 2 major Algos

### Resource Allocation Graph
- For `single instance resources`
- R (Resource) : square
- P (Process) : Circle
- If cycle in RAG then unsafe state/deadlock
```bash
P → R   (Requesting edge)
R → P   (Assignment Edge => R acquired/hold by P)
P -----> R (Claim edge in future dotted)
```
### Banker's Algo
- For multiple instance resource system
- Data Structures : Available Resource, Max Req of every Process, Allocated Resources
- `The Safety Algorithm` determines whether the current state is safe.
    - Time Complexity => (n^2 * m) n process and m resource type
- Resource Request Algorithm  : 
    - C1 : request <= need
    - C2 : request <= available (else invalid request)
- Advantage : No deadlocks, Efficient resource utilization than prevention methods.
- Disadvantage : Requires future knowledge(MAX NEED), Runtime overhead of safety algo, For unpredictable resource need process ❌ .
```bash
1. Calculate Need
2. check process for need <= Available
3. Run that process and release resources
4. Repeat till we get a process <= Available
5. IF all process finish => Safe state
    else RollBACK => request reject
```

## Deadlock Detection & Recovery :
- Run deadlock detection algo to detect wheater deadlock or not
    - Wait for graph - for single instance resource
    - Detectino ALgo  -like banker's safty algo
- Recovery 
    - Process Termination : Abort all or one by one abort and check
    - Resource Preemption :
       - Starvatoin
       - Victim Selection : which process to loose
       - Rollback : Checkpointing can help to not lose full data

```bash

Resource Utilization : Detection > Avoidance > Prevention
Concurrency / Throughput : Detection > Avoidance > Prevention
Runtime CPU Overhead :   Avoidance(per request) > Detection(periodic) > Prevention
Preemption :  Detection > Prevention > Avoidance 
```

# Spooling : (SPOOL : Simultaneous Peripheral Operations On-Line)
- Technique used to queue the entire tasks/jobs of multiple process for a single shared slow peripheral device (printer / netwroking etc)
- Its primary purpose is to allow multiple applications to share a dedicated, `single-task device` without strict ownership
- E.g. Multiple Apps wants to print 
## Why ?
```bash
Without Spooling 
Process → Printer
          (Busy for 30 sec)
Process will wait untill tasks finish => waste CPU cycle + Ownership cause deadlock
In mean time if other process need Printer they will be waiting/blocked
# with Spooling
            +----------------+
Process --->| Print Queue    |--Printer Daemon Handle this--> Printer
            | (Spool)        |
            +----------------+
No Ownership
Task queued and process can continue
Other process will not wait they also can queue data into SPOOL
```
### Advantages 
- Better CPU utilization.
- Multiple users can submit jobs simultaneously => No strict ownership => no blocking.
- Higher system throughput .
- Jobs are executed in order (mey help in Deadlock prevention).
### Disadvantages 
- Requires extra storage for the spool. Large queues can consume disk space.
- If the spooler crashes, queued jobs may be delayed or lost.
# Buffering
- Process of temporarily storing data in a dedicated area of RAM (the buffer) while it is being moved from one place to another.
- Its primary purpose is to smooth out `speed mismatches` between a fast device (like the CPU) and a slower device (like a hard drive or network connection or I/O).
- E.g. It happens in Live incoming Video 


# Memory Management
## Memory Hierarchy
Moving Downward : 
  - Speed decreases
  - Cost per bit decreases
  - Capacity increases
  - Latency increases
```bash
(hierarchy =>  depend on CPU architechture)
Registers (Flip/Flops) 0.2 ns
    ↓
L1 Cache   (SRAM) 1-3ns
    ↓
L2 Cache   (SRAM) 1-3ns
    ↓
L3 Cache    (DRAM) 1-3ns
    ↓
RAM (Main Memory)
    ↓
SSD/HDD

```
### Registers (Flip/Flops circuits) - Memory of CPU
- These are integral part of CPU and smallest storage unit directly access by CPUs used to store operands, instructions, addresses, and intermediate results during program execution.
- General Purpose Register : Hold intermeidate result
- Special Purpose regiters : Stack Pointer, Program Counter, MBR, MDR, MAR etc.
- Flag registers
- Extremly fast access time ~ 1 CPU cycle

### Cache
- It is used to  stores copies of frequently accessed data and instructions so the CPU can access them much faster than fetching them from RAM.
- Used to reduce CPU-Memory Gap
- Uses SRAM while MM uses DRAM
- L1 : Per CPU ( ~1ns)
- L2 : Larger and slower than L1 ( ~ 1-3ns)
- L3 - Shared among cores  (~10ns)
- `Cache Locality` : Tendency of programs to access the same memory locations or nearby memory locations repeatedly. 2 types
- `Temporal Locality` : May access same memory location multiple times
    - e.g counter in loop
- `Spatial Locality` : May access nearby memory location next time
    - e.g loops on arrays

### SRAM vs DRAM
- Static RAM is a type of `volatile memory` that stores each bit using a flip-flop circuit made of transistors.
- Since a flip-flop maintains its state as long as power is supplied, SRAM does not need to be refreshed and usually require 6 transistor to store 1 bit.
- Dynamic RAM stores each bit as an electrical charge in a capacitor controlled by a transistor.
- As capacitor decay so it need refresh (which make it slower than SRAM)


## Address Binding
 - The process of mapping the addresses generated by a program(CPU) to actual physical memory addresses.
- Mapping of Logical(Virtual) Address  to Physical Address
### Types of Binding
- Compile Time Binding : The compiler already knows where your programm will be load so 
    - the compiler translates your variables directly into exact physical memory addresses.
    - Fast no runtime overhead but only for single programming OS
    - In multiprogramming system may be that location acquired by another process then => crash/undefined behaviour => change location compile again => check
- Load Time Binding : Programm may load anywhere so compile assign relocatable code. 
    - Compiler maps variables to relative addresse(base/starting address of programm in RAM)
    - OS loader load programm and binds all the relative addresses to that physical starting point.
    - Once loaded we cann't move our programm to any other loacation in RAM as all the variables binds relatively to programms address => we need to close and re-run the programm
- Execution/Run Time Binding (modern OS): Handles by MMU
    - Compiler generates logical addresses. MMU translate into Physical location
    - Base Regiter : Store location where programm start
    - If process location change just chnage base register value only

## Memory Management Technique
1. Contiguous Allocation : Full Process store in a single continuous block of memory
    - Fixed Partitioning : Memory is divided into fixed block
    - Variable Size Partitioning : Memory is divided acc to the size of process (No internal Frag)
        - First Fit : External Fragmentation
        - Best Fit : External Fragmentation
        - Next Fit : External Fragmentation
        - Worst Fit : External Fragmentation
        - External Fragmentation due to multiple small process come  into large hole leave that empty hole unusable
2. Non-Contiguous Allocation : Process Fragmented into multiple parts => store anywhere 
    - Paging (internal Frag)
    - Segmentation (external Fragmentation)
    - Segmented Paging/ Paged Segmentation
- `Compaction` is a memory management technique in which the operating system moves processes in memory to combine scattered free spaces into one contiguous block => eliminating external fragmentation.
```bash
| P1 | Free | P2 | Free | P3 | Free |
compaction
| P1 | P2 | P3 | Free (large block) |

```

## Paging
- Paging is a non Contiguous memory management technique in which the operating system divides 
    - Logical (Virtual) Memory/Process into fixed-size blocks called Pages 
    - Physical Memory (RAM) into fixed-size blocks called Frames
    - `Page size = Frame Size`
- When a process runs, its pages can be placed into any available frames in RAM => No external Fragmentation
- Page : A fixed-size block of logical memory.
- Frame : A fixed-size(equal to page) block of main memory.
- Page Table : Mapping of page to frames. Every process has its own Page Table.
- MMU : is hardware that translates logical addresses into physical addresses using the page table.
- Translation Lookaside Buffer (TLB) : It is a high-speed hardware cache inside the MMU called the Translation Lookaside Buffer (TLB). is cache the recent page -frame to minimize access time
- Normal Access => 1(RAM Access for page table) + 1 (access that frame from page table)
- With TLB Access =>  Cache Table Access ===if hit===> 1 RAM Access(for frame)

- Multi-Level Paging : For very large process page table itself become very large > max frame size so page table also divivded into pages 
    - Increase RAM Lookups(Multilevel Lookup requires)
- Page table scales with process size for pages in process more size of page table
    - Solution : But RAM frames are fixed whatever the condition at any moment 1 page binds with exactly one frames
    - What if we reverse binding no matter how many pages are there page table size = Constant (no. of frames) => so we have `Inverted Page Table`
- Inveted Page Table : frames => page, Each entry contain page_offset as it is Inverted
    - Only 1 global table for every process no seperate table per process
    - CPU may generate same page num to distinguise we use PID
    - Virtual Address = page_offset + PID + byte_offset
    - MMU search with PID + page_offset
    - `Due to inverted scannig it need O(n) to search any page squential so we have to use HashMap which may have collision issue but paging takes O(1) look_up time as direcly access page_offset`

- Advantages :
    - No External Fragmentation
    - Efficient Memory Utilization
    - Supports Virtual Memory : Easily swapping, Better Multiprogramming
    - Easy Memory Allocation
- Disadvantages
    - Internal Fragmentation
    - Page Table Scaling : Each process requires its own page table.
        - Solution : Inverted Page Table
    - Page Fault Overhead
    - Context Switch Overhead : Each process have diff page table
## Segmentaion
- It is a memory management technique where a process is divided into `logical parts` instead of fixed-size blocks.
- Program's logical structure, such as:
    - Code (Text)
    - Data
    - Heap
    - Stack
    - Functions
    - Arrays
- Segmentation Table :  on each index => store (Base_location(in RAM),limit)
```bash
Logicall address = (19,offset)

Lets say segment no. 19 contains => 3000,2000

if( offset <= 2000)then grant
else segmentation_fault => accessnig memory location outside segment
```
- Advantages :
    - No Internal Fragmentation
    - Logical Memory Protection : Every segment we can mark read/write/execute permission to a particular segment easily
    - Logical Memory Protection : Every segment we can mark read/write/execute permission to a particular segment easily
- Disadvantages
    - External Fragmentation (The Dealbreaker)
    - Difficult Swapping: we have to move whole segment out of RAM rather than small pages(liek in paging)
    - Complex Allocation Algorithms: To find memory holes (first fit , best fit, next fit etc..)

```bash
The Logical Layer (Segmentation): First, the compiler and OS divide the program into logical segments (Code, Data, Stack) to provide security, sharing, and logical isolation.

The Physical Layer (Paging): Then, instead of loading those segments directly into physical RAM as variable-sized chunks (which causes external fragmentation), the MMU takes those segments and paginates them.
```
## Virtual Memory
- It is a memory management technique that gives every process the illusion that it has a large, continuous memory space, even if the physical RAM is much smaller.
- Virtual memory uses paging
- Improve multiprogramming.
- Page fault
- Demand Paging
- Pure Demand Paging
- Pure Demand Paging
- Swap Space : Disk area reserved for Virtual Memory.
    - used when there are more pages in RAM and some edited pages needed to out of RAM

- Local Page Replacement
    - Process replace pages of own process
    - Stable
- Global Page Replacement
    - Process can replace pages of other process
    - Better utilization.

- Copy-on-Write (CoW) :
    - If a child process is create then all pages are copied only when writing happens
    - Only when one writes => OS creates a separate copy.
    - else shares page

- Page Replacement Algo
    - FIFO : Suffers from Belady's Anomaly
        - High Page Fault rate
    - LRU : 
        - Low Page fault rate
        - O(1) with hash + linked list (higher bookkeeping cost) 
    - MRU : 
        - Only 1 frame's page swap every time
    - Optimal : Lowest Page Fault rate
    - Second Chance : Improves FIFO pr (FIFO + Second chance)
        - Have a refrence bit 0 => can replace,  1 => give second chance set bit = 0
        - better than FIFO
    - Enhanced Second Chance : Second Chance + dirty bit (write happens or not)
        - 00 => ALready use its chance + not written => most favourable to swap out
        - 11 => least favourable
        - Avoids unnecessary disk writes,better than secodn chance

```bash
    Page Fault
    ↓
Available Frame?
    ├── Yes → Swap In Required Page
    └── No
          ↓
   Choose Victim Page
          ↓
   Victim Modified?
      ├── Yes → Write Back to Disk
      │              ↓
      └──────────→ Replace Victim
                     ↓
          Swap In Required Page
```

### Thrashing 
A condition where excessive page faults cause the system to spend most of its time swapping pages between RAM and disk instead of executing instructions.
- why ?
    - Global Page Replacement : Any process(high prior) can remove page ffo another process now after sometime that process get cpu and demand same page => page fault
    - High DOM : 
    - Long Term Schduler worng Interpretation => Due to frequent page fault => CPU utilization down => LTS increases DOM => inevitable page faults
    - Poor Page Replacement Policy => High Page Faults => Thrashing
    - Poor Locality of Reference => frequent page faults => Thrashing
- Solution
    - Local Page Replacement: Processes only allowed to swap its own pages => other process never page fault by action fo current
    - Page Fault Frequency : Os observe fault frquency for prior actions
    - The Working Set Model : OS observes `working set`— the specific cluster of pages it has actively used in the last few milliseconds. If sum of all working sets > total RAM frames, the OS knows thrashing is imminent. It will temporarily suspend a process entirely to free up breathing room.
- Working Set Model : How many pages does each process really need right now?
    - WSS = Number of distinct pages referenced in last Δ references
    - summ of all preocess WSS > RAM frames => thrashing => OS suspend some process


# Process
- After running any programms
1. Shell ----system_call--> Kernel(to start a process)
2. Kernel start process with PCB
3. Kernel create Virtual Address Space 
    - Text Area : Compiled machine instructions(ready-only) + shared
      - Why shared - If we open chrome multiple time each process use same m/c code
    - Data Segment : Global / Static / const variable whose lifetime tied to programm's
      - Initialized Data Segment : Contains initialized global variables.
      - Uninitialized?BSS Data Segment : Block Started by Symbol, INIT evertying 0
        - Why seperate => If we initialize that OS should keep location as well as data but if we used uninitalized variable os know just give it location no need to put any data into it so it reserve a block of memory with all value 0 and put all uninitalized data here when we access those value = 0 automatically with explicit init that is why in some language like C we get garbage value
    - Heap Segment : The pool for dynamic memory allocation requested at runtime
      - Starts right above the BSS segment and grows upward toward stack area.
      - Memory lifetime is handle by programmer not end with fucntion return
    - Stack Segment : The pool for dynamic memory allocation requested at runtime
      - `Starts at a high memory address and grows downward toward the Heap`
      - Stack and Heap grow toward each other, it maximizes the use of unallocated space in the middle
      - if heap and stack collide => stack overflow / Out of memory
      - why stack => temporary memory management in call stack /function call
4. Load executable
5. Initialize Registers
    - IR - Instruction Register
    - PC - Programm Counter
6. Scheduler puts process in Ready Queue
7. Dispatched to CPU 
```bash
(Virtual Address Memory Layout )
High Address (0xFFFF)
----------------------
Kernel Space
----------------------

Stack (fills from higher to lower address)
|
|
v

Free Space

^
|
|

Heap (fill from lower to higher address )
Uninitialized Data (BSS)
Initialized Data
Text(Code)
----------------------
Low Address (0x0000)
```
- Process Termination
    - exit() is called
    - Returns from main()
    - Crashes
    - Killed using signals like SIGKILL(IPC signal)
### Zombie Process
A zombie process is a process that has finished execution but whose exit status has not yet been collected by its parent.
- OS keeps PCB till parent dosn't call wait()
- Parent doesn't call wait()
### Orphan Process
Parent dies before child
- system manager handles after exit()
## Context Switch in Mutlthreading
- We have IR and PC that define what next to execute now process can itself change them for e.g. for any function call IR and PC will now point to where ever that functions instruction will be  and function from there chnage PC and IR back to here next line to function call
- That's what actually happening in multithreading we have saem process in CPU just changing the IR and PC 
- Process P1 get 5ms of CPU time now for 3ms IR and PC run instruction in thread 1 and rfeaming 2ms they run instruction on thread 2
- But kernel only see whole process is running if for any reason while executing function of any thread kernel block that then full process(all thread) will be blocked
- Thread Control Block handle by process itself it gives CPU IR PC and toher register value from TCB

# File System FS
- It is the part of the OS responsible for storing, organizing, retrieving, and managing files on storage devices like HDDs, SSDs, and USB drives.
- File : It is a collection of related information stored on secondary storage.
- Directory : A specialized file that contains a list of references to other files and directories.
- File Attributes (Metadata) : Info about file to manage that
- Innode(index Node) : Data Structure in FS to store metadata of files except name
    - because by doing so we can allow `hard links`
    - name store by directory
    - It contains pointer that map file offset to data block on disks
- File Operations :
    - open() : return `file descriptor` : a non negative integer assign to every I/O resource
    - read() : Reads bytes using descriptor
    - write()
    - insert()
    - open()
    - seek()
    - delete()
    - close()

## Allocation Methods : 
1. Contiguous Allocation : Each file occupies a set of strictly contiguous blocks on the disk
    - only needs to store the starting block address and the length of the file.
    - Both sequential + Random access are fastest 
    - External Fragmentation
    - If adjacent blocks are occupied then growing an file is difficult (reallocation requires).
2. Linked Allocation :file is a LL of disk blocks, which can be scattered anywhere on the disk
    - No External Fragmentation
    - Can Grow Dynamically 
    - ONly Sequential access possible O(n)
3. Indexed Allocation : Solves the direct access problem of linked allocation 
    - No External Fragmentation
    - Random Access
    - Extra Memory Overhead


## Free Space Management
- OS must keep track of empty blocks
1. Bit Map(Bit Vector) : Every disk block is represented by a single bit (1 - occupied).
    - Fast bit manipulation to find empty slot
    - Entire bitMap must be in RAM size will large as blocks
2. Linked List : OS links all free disk blocks together, keeping a pointer to the first free block cached in memory.
    - No memory overhead just store pointer
    - For contiguous chunk it is tooo hard

- Hard Link : Creates another filename pointing to the same inode.
    - e.g. like another pointer pointing to same refrence
    - inode deletes only all hard links deleted
    - Can link only files
    - faster
- Soft Link (Symbolic Link) : Create aliase to any file
    - Create new inode that contain that path to file
    - Can link Any valid path
    - slower
    - Dnagling/broken Softlink => if path doesn't exists


# Disk Scheduling
- Needed when multiple process request to blocks
```bash
Single process request one by one not parally (not needed)
Read block 100
Read block 101
Read block 102
Read block 103

# but ==> we need Scheduling algo

Chrome      -> Read block 15
VS Code     -> Read block 180
Database    -> Read block 35
Game        -> Read block 150
Photoshop   -> Read block 60
```
1. FCFS (First Come First Serve) : 
    - Fair, Simple, No Starvation
2. SSTF (Shortest Seek Time first) :  Always service the nearest request.
    - Very low seek time, High Throughput
    - Not fair , Starvation possible
3. SCAN (Elevator Algorithm) : It keeps moving in one direction reverse dir at end
    - No starvation,Extra movement
    - For when load in middle
4. C-SCAN (Circular SCAN): Same as SCAN but not reverse direction jump to other end
    - Fair, No Starvation
    - For predictable reponse time
5. LOOK (Optimized SCAN): Only move to last requested block not end then reverse
    - Fair, No Starvation, Less movement than SCAN
    - Still reverses direction => have to clean in just swept aread
6. C-LOOK (Optimized C-SCAN): Only move to last requested block not end then reverse
    - Fair, No Starvation, Less movement
    - For predictable reponse time

- Today the OS uses `Logical Block Addressing (LBA)`, meaning it only sees a flat array of blocks only drive's internal firmware know struture
- SSDs have no moving part => 
# Native Command Queuing (NCQ) : SATA
- NCQ introduced with the SATA interface allow multiple read/wrote command (<= 32 command in SATA)
- Now task of fastest access handle drive's firmware itself OS just batch the request to drive
- `NVMe Evolution`: Non Volatile Memory Express supports up to 64,000 queues, each with a depth of 64,000 commands while NCQ support single queue with max 32 commands.


| Algorithm | Head Movement     | Starvation | Fairness  | Performance                 |
| --------- | ----------------- | ---------- | --------- | --------------------------- |
| FCFS      | Very High         | No         | High      | Poor                        |
| SSTF      | Lowest (usually)  | Yes        | Poor      | Excellent                   |
| SCAN      | Medium            | No         | Good      | Good                        |
| C-SCAN    | Medium-High       | No         | Excellent | Very Good                   |
| LOOK      | Lower than SCAN   | No         | Good      | Better                      |
| C-LOOK    | Lower than C-SCAN | No         | Excellent | Best among circular methods |



# System Calls
- `Zombie Process` : A child has exited, but its exit status hasn't been collected by the parent yet.
1. Process Control
    - fork() : create new child process (parent and child have diff virtual address space) => optimized by CoW
        - return child'pid to parent and 0 to child 
        - on failure => return -1
    - exec() : exchange programm with same pid
    - wait() : parent wait untill child finish if child already finished then collect signal and terminate that zombie
    - exit() : terminate the process
2. File Management : open() close() read() write()
3. Device Management
    - ioctl()
4. Memory Management
    - mmap()
    - brk()
4. Communication
- pipe()
- socket()
- shmget()

# IPC - Inter Process Communication
- As process runs in Isolation the OS provides IPC mechanism that allows two or more processes to communicate and exchange data.
- For resource sharing, Coordination
## 6 IPC mechanism
1. Shared Memory : OS creates a memory region accessible by multiple process
    - Fastest IPC, No copying, Less CPU overhead, Large data transfer.
    - Race Condition => Need Sync
    - e.g camera => shared memory => Encoder Process
2. Pipe : A one-way communication channel with read-end & write-end
    - Data written to the write-end file descriptor is stored in a `kernel buffer` until read from the read-end file descriptor
    - Simplest IPC, temporary,Anonymous
    - Only for identical process(parent <-> child only)
    - default pipes are blocking I/O if buffer empty read() => waits till wrtier writes()
3. Named Pipe : Pipe for unrealted process.
    - unrealted process, Exists as a file.
    - Because they have a file path, unrelated processes can open them for reading or writing. The data itself still passes through a kernel buffer, not the physical disk.
4. Message Queue : A linked list of messages maintained inside the kernel.
    - You send and receive discrete data structures
    - Processes can read messages based on assigned priorities or types, rather than strict FIFO order.
    - asynchronous communication
    - No synchronization overhead.
5. Sockets : Full duplex communication
    - Same computer : UNIX Domain Sockets
    - Different PC : Network Sockets
    - Slower than pipes due to network stack + extra protocol processing
6. Signals : Asynchronous software interrupts sent directly to a process.
    - Signals are notification mechanisms not for data transfer.
    - SIGKILL for kill a process e.g CTRL + C
    - Extremly fast but signals
# Questions
## Mutex
- Why can't two threads acquire the mutex? =>Atomaic Operatinos
- Can a mutex have count > 1?
- Is mutex only for threads?
- Is mutex hardware or software?
- Can another thread unlock someone else's mutex?
- What happens if another thread tries to lock a locked mutex?
- Busy waiting vs blocking.
- Which hardware instructions are used to implement mutexes?
- Why is lock acquisition atomic?
- What happens if a thread terminates while holding a Mutex?
- What is lock contention?
- Explain priority inversion.
- What is lock ordering?

## Condition Variables
- What is there are multiple thread in Condition queue then notify_one() is called?
- When Sprious wakeups ?
- After signal() which thread will continue execution ?
- What happens if signal() is called with nobody waiting?
## Monitor
- Components of Monitor.
- Can starvation still happen inside monitors ?
- If a thread executing inside Monitor A calls a procedure in Monitor B, and then blocks on a condition variable inside Monitor B, what happens to the lock on Monitor A?
- In a standard monitor implementation, threads waiting on the entry queue and threads waking up from the condition queue compete for the mutex. Which queue should have priority to prevent starvation, and how would you implement strict FIFO fairness in a custom C++ monitor
### Implimentation Monitor Problem
- Build Monitor only using semaphore
- Impliment Bounded Buffer (Producer-Consumer) with N size
- Cigarette Smokers Problem
- H2O Molecule Formation
- River Crossing Problem
- Concurrent Database Connection Pool
- Design a thread-safe LRU cache using monitors.
- Implement a read-write lock using a monitor.
- Implement a fair lock using a monitor.

## Memory
- Does multithreading itself cause context switch.

### IPC
- Difference b/w Shared Memory vs Pipe
- Why is Shared Memory faster?
- Why does Shared Memory need synchronization?
- Why are Pipes slower?
- Why are Sockets slower than Pipes on the same machine?

