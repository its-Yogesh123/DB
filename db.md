
> `Ad hoc queries are one-time, on-demand database queries written to get some specific information that wasn't necessarily planned as part of the application's regular functionality.`


# Normalization 
- Core Idea :  One table should ideally represent one type of entity or relationship, and each fact should be stored in an appropriate place.

- Insert :
- Update :
- Delete : Accidentaly Delete

- Normalization happens through different levels called `Normal Forms` logically these are constraint on any relational table to main data integrity.
- Normal forms describe the state of DB
- `A candidate key` is a minimal set of attributes that can uniquely identify a row or `minimal superkey`.

## 1NF 
- 1NF ensures that every attribute contains atomic, single values and eliminates repeating groups. This makes data easier to query and manipulate and provides the foundation for further normalization such as 2NF and 3NF
- Why ? => query performance and complexity
    - We can't do a fast, indexed lookup like WHERE Tech_Stack = 'Python'
    - Instead we have to do a slow, expensive string search: WHERE Tech_Stack LIKE '%Python%
- 1NF might increase the redundancy but give more efficient table(query) and further using 2NF and 3NF we can elliminate that redundancy

Normal (Key = SID)
| SID        | Student_Name | CID       |
| ---------- | ------------ | --------- | 
| 101        | Rahul        | C1,C2,C3  |
| 102        | Amit         | C1,C3     |
| 103        | Yogesh       | C4        |

1NF Form (Key  = SID,CID)
| SID        | Student_Name | CID       |
| ---------- | ------------ | --------- | 
| 101        | Rahul        | C1        |
| 101        | Rahul        | C2        |
| 101        | Rahul        | C3        |
| 102        | Amit         | C1        |
| 102        | Amit         | C3        |
| 103        | Yogesh       | C4        |
`Note : While a table now perfectly satisfies 1st Normal Form, we can probably see that we've created a lot of duplicate data in the other columns. That exact duplication is why we immediately move on to 2nd Normal Form to clean it up.`

## 2NF 
- After doing 1NF if we flattened the data(any one atleast) then OLD_PRIMARY_KEY is no more key
- We need new Composite_KEY Due to which partial dependency arises and in 2NF we will remove this
- Partial Dependency : When a non-key attribute is functionally dependent on a proper subset of a composite candidate key
- In above table Key is(SID + CID) but SID determines S_name uniqly => Partial Dependency
- As we know SID => S_NAME, and SID itself not a KEY(can be dublicate) so wherever a SID comes its corresponding name also come in table 
- `Intution` : So we can break SID => NAME relation into other table because we know SID can uniquely idenfiy s_name so if in future it require of s_name then we just add name correspoonding to given SID (kind of mapping) we need not to store that part into main table
    - e.g (A,B,C) is key then and column X depend on (A,B) so when we'll be inly tuning C then X will remain same => redundancy => remove X from main table as it is partially depend on key
- Actaullu 2NF reduce much redundancy
- Before 2NF - Update anamoly biggest problem => we have to update whole table
- Key-attribute of table must be in table (cannot split these)
Main Table (Key  = SID,CID)
| SID        | CID       |
| ---------- | --------- | 
| 101        | C1        |
| 101        | C2        |
| 101        | C3        |
| 102        | C1        |
| 102        | C3        |
| 103        | C4        |

Table 2 (Key  = SID)
| SID        | Student_Name |
| ---------- | ------------ |
| 101        | Rahul        |
| 102        | Amit         |
| 103        | Yogesh       |


## 3NF - Transitive Dependency
- We must have removed partial dependencies
Table(u_id,u_name,u_plan,rate_limit) , key = u_id

- Does Alice's rate limit of 100 exist because she is Alice? No.
- It exists because she is on the Basic plan.
- u_id => u_plan and u_plan => rate_limit | Transitive dependency and rate_limit also a regular column we can remove this


## Now why not 3NF before 2NF
- NF : It means certain normal form we can fix certain/every kind of problem by any mechanism in any order but when we say relation is 
    - 1NF then it means realtion must satisfies certain constraints like => must be single/atomic valued attribute
    - 2NF means => Relation in which every attribute must need the entire key to identify.
    - 3NF means => Realtino must not contain any transitive realtion ship

## Boyce-Codd Normal Form (BCNF) or 3.5NF
- Stricter version of 3NF
- Determinant must become a primary key in its own table.
- 0 redundancy but not guarantee `Dependency Preservation`
## 4NF
- 4NF deals with multivalued dependencies.
- Table(S_id,Hobby,language) hobby and language are not related so put them into diff-2 table
- Table(S_id,Hobby,language) = hobby(s_id,hobby) + language(s_id,language)


## Lossless Decomposition
- When we merge 2 normalized table/relation then no data should `lost`, and critically, no `fake data should created`.
- Every single normalization step (1NF $\rightarrow$ BCNF) must be a lossless decomposition
- Condition :  When splitting table $R$ into $R_1$ and $R_2$, the common column between the two new tables must be a Candidate Key or Superkey in at least one of the new tables.

## Lossy Decomposition
- Due to bad split : Split on a attribute which is not a key on either of resultant table
- Because the "bridge" column isn't a unique key, joining the tables causes a Cartesian product on the duplicate values, generating data combinations that never existed in the real world.
- Lossy decomposition does not mean you lose rows. It actually means you gain fake rows (called` spurious tuples`)
- We didn't lose data, we `lost accuracy`

## Dependency Preservation
- When you decompose a table, every original functional dependency ($X \rightarrow Y$) can still be verified inside a single table
- R(A,B,C) into R1(A,B) K = A and R2(B,C) K = B
    - Dependencies are {A $\rightarrow$ B , B $\rightarrow$ C}
    - Now in R1 {A $\rightarrow$ B} preserved
    - In R2 {B $\rightarrow$ C} preserved
    - Hence all original rules preserved in single table
- R(A,B,C) into R1(A,B) K = A and R2(B,C) K = A
    - Dependencies are {A $\rightarrow$ B , B $\rightarrow$ C}
    - Now in R1 {A $\rightarrow$ B} preserved
    - In R2  A $\rightarrow$ C 
    - Any table can't directly enforce B $\rightarrow$ C

### Example

You are given two strict business rules (Functional Dependencies) that the system must enforce:
1. `Mentor → Project`
   A mentor can lead only one project.
2. `{Junior, Project} → Mentor`
   A junior can have only one mentor for a particular project.

### Original Table

| Junior | Project     | Mentor |
| ------ | ----------- | ------ |
| Alice  | API Gateway | Sarah  |
| Bob    | API Gateway | David  |
| Alice  | UI Overhaul | John   |

Rule 1 is enforced by making `Mentor` the primary key in the Mentor table, and Rule 2 is easy to enforce using:

```sql
UNIQUE (Junior, Project)
```

## Why BCNF Decomposition?

`Mentor → Project` violates BCNF because `Mentor` is not a superkey of the original table.

So we split:

**Mentor_Assignments**

| Mentor | Project     |
| ------ | ----------- |
| Sarah  | API Gateway |
| David  | API Gateway |
| John   | UI Overhaul |

**Dev_Assignments**

| Junior | Mentor |
| ------ | ------ |
| Alice  | Sarah  |
| Bob    | David  |
| Alice  | John   |

Now `Mentor → Project` can be enforced easily because `Mentor` is the primary key of `Mentor_Assignments`.

## but but but ... we lost Dependency

How do we enforce:

`{Junior, Project} → Mentor`?

`Dev_Assignments` doesn't contain `Project`.

Suppose we insert:

```text
Alice → David
```

The database sees no duplicate in `Dev_Assignments`.

But David leads **API Gateway**, and Alice already has Sarah for **API Gateway**.

So the database must look at `Mentor_Assignments` to discover the violation it needed join operation to check insert valid or not.


> **BCNF removes more redundancy, but sometimes sacrifices dependency preservation. 3NF is sometimes preferred because important business rules remain directly enforceable.**


```text
INSERT
   ↓
Check Dev_Assignments
   ↓
JOIN Mentor_Assignments
   ↓
Determine Mentor's Project
   ↓
Check whether Junior already has
another Mentor for that Project
   ↓
Accept / Reject
```
> In high-write systems, engineers will intentionally stop at 3NF rather than pushing to BCNF, specifically to avoid the massive performance penalty of cross-table constraint checking


# Denormalization (Reverse of Normalization)
- It is the intentional re-introduction of redundancy into a database to optimize for read latency and query performance
- After Normalization we have multiple table means require multiple joins (which are expensive) and nightmare on distributed system
    - To join we have to fetch all table from every node then perform join over all records
- Basically a tradeoff b/w performance and space

- OLTP (Transaction Processing) : 
    - Write-heavy, point queries (fetching one row). Requires strict ACID guarantees.
    - Must use `Strictly Normalized(BCNF) Relations`
- OLAP (Analytics Processing) :  
    - Read-heavy, massive aggregations, complex reporting. Infrequent, batch writes
    - Denorm form means havign flat data (single or lesser tables) - may have millions of repeated data but it is < joins on highly scaled server (distributed)
    - Use `Denormalized Relations`

`Denormalization doesn't mean we just design bad schemas from the start. We design a perfectly normalized 3NF database first to understand our entity relationships, and then we strategically denormalize specific bottlenecks based on our query access patterns`



# Transactions
- It is a single, logical unit of work that consists of one or more database operations (like reading, updating, inserting, or deleting data)
- Individual operation itself a transaction

## Atomicity - ALl or Nothing
- This ensure a transaction is treated as a single, indivisible logical unit of work
- How ?
    - `Undo Logs`: DB save old data before modifying it. If a crash occurs or a rollback is triggered, the DB engine traverses the undo log backward to restore the previous state.
    - `Shadow Paging`: The DB creates a copy (shadow) of the memory page. Modifications happen on the copy. When transaction commits just swap pointer.

## Consistency - All transition states must valid
- Valid State : If DB/realtion satisfies all the defined contraints (NULL , UNIQUE, Foreign key constraints, dependencies etc)
    - e.g If we define condition like Balance >=0 then it must ensure in every state
## Isolation (Concurrency Control)
- In concurrent system we need isolation
- Tradeoff b/w performance and security
    - Perfect Serializable -> No Concurrency -> Highest Security
- How ?
    - Locking
    - MVCC
## Durability (Persistence)
- Changes must persist once transaction commited even after power failure/crash
- How ?
    - Main Memory : Keep all changes in MM -> Cannot handles crash -> All data can loose -> we need failure resistance
    - Disk I/O : Change actual data block on every commit in DB => But too expensive search + write => 
    - We need something in b/w these too
    - WAL (Write Ahead Logging) : All the commits must write squentially (which is much fast) on Disk 
        - Non Volatile Memory => Survive Failures
        - No random I/O on main DB => Give speed and efficiency
    - Periodically, a background process wakes up, update/sync the acutal blocks with RAM

# Schedule 
A schedule is simply the chronological execution sequence of operations across multiple transactions.
```
Transaction A =>  R_A1, W_A1, R_A2 
Transaction B => R_B1, W_B1, R_B2 

schedule => Execution order
R_A1    -> A's opertaion
R_B1    -> B's opertaion
W_B1    -> B's opertaion
W_A1    -> A's opertaion
R_A2    -> A's opertaion
R_B2    -> B's opertaion
```

```mermaid
flowchart TD
    A["Schedules in DBMS"]

    A --> B["Based on Execution Order"]
    A -. "Correctness Test" .-> C["Based on Serializability"]
    A -. "Safety Test" .-> D["Based on Recoverability"]

    B --> B1["Serial"]
    B --> B2["Non-Serial"]

    C --> C1["Serializable"]
    C --> C2["Non-Serializable"]
    C1 --> C3["Conflict Serializable"]
    C1 --> C4["View Serializable"]

    D --> D1["Recoverable"]
    D --> D2["Non-Recoverable"]
    D1 --> D3["Cascadeless"]
    D1 --> D4["Cascading"]
    D3 --> D5["Strict"]
```

- Serial : Transactions execute completely one after the other.
    - 100% Safe & Consistent
    - but worst performance. No concurrency.
- Non Serial : Operations of multiple transaction mixed.
    - High throughput and resource utilization.
    - Concurrent anomalies

## Serializability (The "Correctness" Test)
A non-serial schedule is serializable(safe) if =>  final outcome == serial execution of those same transactions

> `Serializability` is just to prove that your interleaved, highly concurrent schedule produces the exact same final data state as if you had run them safely one-by-one

- Conflict (b/w 2 operations if) :
    - They belong to different transactions.
    - They access the same piece of data
    - At least one of them is a Write
    - R-R => Not a conflict
    - R-W, W-R, W-W => Conflict

### Conflict Serializability (The Engineering Standard)
- If you can slide or "swap" the non-conflicting operations around until all of $T_1$'s operations are on one side, and all of $T_2$'s are on the other, your schedule is Conflict Serializable.
- How ?
    - Using Preceence graph :  If $T_1$ reads a value, and then $T_2$ writes to that same value, the DB draws an arrow: $T_1 \rightarrow T_2$
    - If cycle means cyclic dependencies and not conflict serializable.
    - Cycle detect => O(V+E)
### View Serializability (Theory )
- Condition :
    - Any first read must be by same transaction in both schedule
    - Every last write must be by same transaction in both schedule
    - Read - Write order must same
- Every Conflict Serializable schedule is also View Serializable. but due blind write inverse not true
- How ?
    - View Equivalence to any serial schedule
    - NP Complete => Not practicle

## Recoverability (The "Safety" Test)
In non-serial schedule T1 modify data, T2 read it now T1 abort then the data T2 has is dirty read => lead to inconsistency => so we need some rule such that we cann't do this
- It is simply the set of rules a DB uses to ensure that DB always in valid/consistent state

> $T_1$ writes a value, and $T_2$ interacts with it.

### Recoverable Schedule (The Bare Minimum) for every non-serial
The Rule: $T_2$ is allowed to read $T_1$'s uncommitted data, but $T_2$ cannot COMMIT until $T_1$ commits.

- How ?
    - $T_2$ does all its processing using the `dirty` data, but when it asks the database to commit, the database forces $T_2$ to wait.
    - If $T_1$ crashes: The database simply kills $T_2$ also
    - Cons : Domino Effect (Cascading Rollbacks)

### Cascadeless (Fixing the Domino Effect)
The Rule: $T_2$ cannot READ the data until $T_1$ commits.
- $T_2$ is completely blocked from seeing the dirty data.
- If $T_1$ crashes: Nothing happens to $T_2$ => No Rollback
- But but but => Due to blind write(write without read) It make recovery algo much complex

```bash
X = 100
T1: WRITE(X = 200)
T2: WRITE(X = 300)
Commit T2
Abort T1

=> "Recovery algo need to remove T1's effect, but  must NOT remove T2's effect."
```
### Strict (The Engineering Standard)
The Rule: $T_2$ cannot READ OR WRITE the data until $T_1$ commits.
- How ?
    - Using exclusive locks

- It makes database recovery trivial. If $T_1$ crashes, the database simply restores the memory to before $T_1$ started. It doesn't have to check if $T_2$ or $T_3$ logs
- Makes system recovery algorithms fast and simple

# Concurrency Control
- For high throughput we add concurrency
- Concurrency Control is engine of DB that execute thousand of transaction concurrently while maintaing isolation


## Concurrency Anomalies
- `Dirty Read`: A read uncommited value of B and if  B rollback then A still that valie that doesn't exists now
- `Non-Repeatable Read`: A read  but B comes commit chnaged value and then A again read => the data has changed mid-transaction.
-` Lost Update`: Two transactions read the same value, modify and write back. The last write overwrites the first, losing an update `race condition`.

### Phantom Read
Think about locks physically. When you lock a row in a database table (or a node in a B-Tree), you are locking an existing piece of memory.
Now if run ->  SELECT * FROM accounts WHERE balance > 10000.
The database finds 5 rows, acquires 5 S-locks, and holds them.

Now, Transaction B comes along. It doesn't want to modify your 5 rows (which are locked). Instead, Transaction B wants to INSERT a brand new account with a balance of $15,000 require no lock.

Because that 6th row didn't exist when you ran your query, you couldn't lock it. Transaction B's INSERT succeeds. If you run your SELECT query a second time within your same transaction, a 6th "phantom" row suddenly appears in your results.

> Non-repeatable → VALUE changes

> Phantom        → ROWSET changes
## Locking
- Shared Lock (S-Lock): 
    - for reading
    - Multiple transaction can hold multiple S-locks
- Exclusive Lock (X-Lock): 
    - for writing
    - A trans can only hold X-lock 

> We use locks in hierarchical(`Multiple Granularity Locking`) like on DB > on table > on a page > on individual rows

- Now Row 500 has X-lock but another transaction comes want lock on table then Lock manager have to scan all rows are lock free or not `Too expensive`

- Solution => Intent Locks : Intent locks allow the DBMS to efficiently determine whether a higher-level lock conflicts with lower-level locks.

- Intent-Shared IS → I intend to Read below
- Intent-Exclusive IX → I intend to Write below
- SIX → I Read everything here, but Write some things below

> Intent Locking is `Top-Down Acquisition`. To lock a row, you must first place an Intent Lock on the table.

```mermaid
graph LR
    DB["DB (Database)"]
    T1["Table 1"]
    P1["Page 1"]
    R1(("Row 1"))
    R2(("Row 2"))

    DB -->|IS| T1
    T1 -->|IS| P1
    P1 -->|S| R1
    P1 --> R2
```

## Solutions
## 1. Pessimistic Concurrency Control (Locking)
Prevents conflicts proactively.

> Like using mutex in programming => Acquire Lock -> Do work -> Release Lock | Any transaction try access while locked => block that

- Best For : systems with heavy write-write conflicts.
- Disadvantages : Thread blocking and deadlocks.

> High safety, but high overhead => thread contention + deadlocks.

`Simply having locks isn't enough to guarantee Conflict Serializability.`

### 2PL - Two Phase Locking
- 2PL is the mathematical protocol that guarantees serializability.
- Phase 1: Growing Phase. Transaction can acquire new locks, but it cannot release any.
- Phase 2: Shrinking Phase. Transaction can release locks, but cannot acquire new ones.

> Okay we got serializability but what about recoverability

- This Basic 2PL have serializability but due to dirty read => Cascading Rollback Issue
- Strict 2PL (S2PL) : 
    - Additional Rule : X-locks released only after commits or aborts. S-locks can be released
    - Completely eliminates Dirty Reads. `Guarantees Strict Recoverability`.
- Rigorous 2PL (SS2PL / Strong Strict 2PL)
    - Additional Rule : All lock released only after commits or aborts.
    - Its main advantages are simpler `lock management`, easy recovery, at the cost of `lower concurrency`.

## 2. Optimistic Concurrency Control (OCC)
Instead of locking data and blocking threads, lets transactions do whatever they want in a private workspace, and only checks for collisions at the very end.
- How ?
    - `Read Phase`: T reads data and writes locally, temporary buffer (like a private thread cache).
    - `Validation Phase`: Right before committing, the DBMS checks if any other transaction modified the original data while this transaction was working.
    - `Write Phase`: If no conflicts occurred, the changes commited If a conflict did occur, the transaction aborts, discards buffer, and restarts from scratch.
- Tradeoff : 
    - Extremely fast when conflicts are low 
    - In highly contention environment it wastes massive amounts of CPU cycles doing work => then discard whole work again & again

> Best for read heavy system

## 3. Multi-Version Concurrency Control (MVCC)
It completely changes the paradigm by treating `data as immutable`.
> Readers never block writers, and writers never block readers.
- How ?
    - Instead of overwriting row, DB creates a brand new row with a new timestamp. The old version is kept around.
    - If T1 read then T2 comes and commit chnage => add that row with new timestamp 
        - If T1 again read then it can read old version once T1 commit/abort we can remove old(as no transaction depend on it)
- Tradeoff : 
    - `Massive read/write concurrency and throughput`. 
    - It introduce `storage/space overhead`. DB requires a background "Garbage Collection" process to delete versions that are no longer needed by any active transaction.

> Best for general scalable systems

## Deadlocks
- Coffman Condition like OS
- Detection & Recovery :
    - A deamon in the DBMS periodically runs a cycle detection algorithm (like Depth-First Search) on this graph.
    - Kill Victim : If a cycle is detected, the DBMS chooses the victim based on cost—aborting the transaction that has performed the fewest updates or is the youngest.
- Deadlock Prevention :
    - Wait-Die : Older waits, younger dies.
        - Non-preemptive
    - Wound-Wait : Older preempts, younger waits.
        - Preemptive

> Modern systems often rely on `Lock Timeouts`. Instead of graph traversal, if a transaction waits for a lock longer than threshold, DBMS assumes a deadlock or do recovery.

## Isolation Levels (The Tradeoff Data Consistency vs. Concurrent Performance.)

### 1. Read Uncommitted
- Highest Concurrency low Safety
- No s-lock for reading
- X-Locks acquired but not in strict order like in 2PL

### 2. Read Committed
- Shared (S) Locks: Released immediately after the statement finishes.
- Exclusive (X) Locks: Held until the end of the transaction (either COMMIT or ROLLBACK)
- Prevent Dirty Read but not phantom or Non-repeatable

### 3. Repeatable Read
- Both S-Lock and X-Lock held until the end of the transaction (either COMMIT or ROLLBACK)
- Prevent Dirty Read +  Non-repeatable
- Block Writers more that Read Commited => S-Lock not released immdiately
### 4. Serializable
- Use Strict 2PL to main serializability

| **Isolation Level**  | **Dirty Read** | **Non-Repeatable Read** | **Phantom Read** | **Common Use Case / Engine**                   |
| -------------------- | -------------- | ----------------------- | ---------------- | ---------------------------------------------- |
| **Read Uncommitted** | Possible       | Possible                | Possible         | Analytics, where slight inaccuracies are fine. |
| **Read Committed**   | Prevented      | Possible                | Possible         | Default in **PostgreSQL** and Oracle.          |
| **Repeatable Read**  | Prevented      | Prevented               | Possible\*       | Default in **MySQL (InnoDB)**.                 |
| **Serializable**     | Prevented      | Prevented               | Prevented        | Strict financial ledgers                       |

## How to handle Phantom Read
> As S/X Locks only can apply one existing data but in phantom read we deal with future data
`Goal is how to prevent future values to insert`
- Solution : 
    - Table Lock : Remove row/page level concurrency
        - We cannot use everytime table lock
        - `Use this in Wrost case e.g SELECT ... WHERE AGE > 20`
    - Gap Locks : Lock the gaps  between index records.

## Next-Key Lock
- Next-Key Locks (Gap Locks) for locking reads to protect the B+ tree index gaps
- If Transaction A updates rows WHERE age > 20, InnoDB locks the existing records and places `Gap Locks on the empty spaces `in the B+ Tree index. Transaction B's attempt to insert age = 25 hits the Gap Lock and waits.

# Indexing
It minimizes the number of disk blocks the database engine has to load into memory to find a row/set of rows.
> The entire goal of a database index is to minimize the number of disk pages loaded into RAM.

## Why Indexing

A users table with 10 million rows. This unordered pile of data on disk is called a Heap.
Now we run `SELECT * FROM users WHERE age = 30;` Because the data is completely unsorted, the database engine has no idea which 8KB pages(data block) contain 30-year-olds. Its only option search in every page (load every to RAM one by one ).
This is a `Full Table Scan`. It is an $O(N)$ operation  => Bottleneck for DBMS

## Basic Solution
- What if sort actual heap on disk  => apply Binary Search => Log(N)
- But if an insert statement then ? => Disaster => Have to shift millions of rows
- What if scanning required acc to attribute other than age because `physically we can sort table only one way (by id or by age or by name but only one)`

## Using B/B+ Trees
- Basic 2.0 : Use a DS that map age value to actual disk pointer now sort age
    - Sounds Good
    - Problem is scalling if Rows increasing the DS itself become too large then => An Index for the Index => We need Multilevel/hierarchical something
        - What about sorted Trees => Nice => balanced => for range queries => B+ is one who fulfill all the requirement
    - B+Tree Also have doubly linked list nodes for sequential access
> B+ Trees guarantee $O(\log n)$ time complexity for search, insert, and delete. Because the branching factor (how many children a node has) is typically in the hundreds, a tree with a billion rows might only be 3 or 4 levels deep. That means finding any record takes a maximum of 4 disk reads.

## Types 
### Clustered Index
Instead of storing data as unsorted heap we can sort actual data on basis of `only one key` just choose best key sort on basis of that store.
> Clustered Index : It is actual table stores in B+ Tree format
> For every table we make Primary/Clustered Index on real data we can say it is default index DB provide with table search on basis of these will take log(n)
- A table can only have exactly one clustered index
- `By default, this index is built on the table's Primary Key`.
- We can decoulpe Primary key with Clustered Index and choose any other as Primary Index
- Root & Internal Nodes: Contains only routing keys and memory pointers to the next page down.
- Leaf Nodes (The Data Pages): In a clustered index, the leaf nodes `do not hold pointers` but hold actual data (all the columns: id, name, email, created_at).

### Non-Clustered/Secondary Indexes
If we want't sorting w.r.t to any other column accordign to our requirement then we impliment new B+ Tree(index)

> Like the clustered index, a secondary index is almost always a B+ Tree with other index except  the leaf nodes.

- Leaf Node contains: 
    - Indexe Value
    - Pointer : 2 Type
        - Heap based : Physical Pointer : Pointer to actual Data Block (in PostgreSQL)
        - Indexed Organized : Logical Pointer : It is Index value of Leaf in Primary Index that hold that data (in Mysql)
        - If any change occur in actual data block like Page split then Secondary index(logical based) does not need to care but secondary index(physical based) must update its pointer also
        - `Tradeoffs` : 
            - Logical Pointer based SI require 2 Time B+ Tree scan 1 SI then 1 PI => slow read but in write Don't worry
            - Physical Pointer based SI require fast read(1 jump require) but if actual page change it also need to update

> Read heavy use Physical Pointer and for Write heavy Use logical pointer

## Tradeoffs
- `Write Penalty`: Every time you INSERT, UPDATE, or DELETE a row, the database must not only update the table but also update every single index attached to it. Over-indexing a write-heavy table => degrade Performance
- `Storage Overhead`: Indexes are data structures require space. A heavily indexed table can easily see its indexes consume more space than the actual data.
- `Index Selectivity` : If you put a B-Tree index on a boolean column (e.g., is_deleted), the database optimizer will likely ignore it. If an index isn't highly selective (narrowing the search down to a tiny fraction of rows), scanning the index and then jumping to the table is slower than just doing a Full Table Scan.

- `The Bookmark Lookup (Key Lookup)` : DB like MySQL(Indexed organized type DB engine)
    - Search on secondary index => $O(\log N)$ + $O(\log N)$
    - One for search indx in secondary index which will give to index_value (where actual data is present)
    - Other search for search in Clustered Index using that index_value => `Bookmark Lookup`

> If your query matches 70-80% of table, DB must execute too much indexes individual + random bookmark lookups into the clustered index. The query optimizer will  realize index_search_cost > full_table_scan so it does full table scan

### The Solution: Covering Indexes

> Instead using bookmark lookup we create a composite index (indexes on multiple column) -> this also work as like embedding data on leaf. This is called a Covering Index.
```sql
SELECT status FROM orders WHERE user_id = 99;

--  if more freuent is this
SELECT *
FROM Employee
WHERE department = ?
AND salary > ?;

-- use composite index (department, salary) => No bookmark Lookup
```
- You can create a composite secondary index on (user_id, status).
    - Every leaf node will contain status with itself
    - So we can skip the bookmark lookup

## When Not Primary index a Primary Key | Page Split Problem
Clustered index creates a catastrophic failure mode if you choose the wrong Primary Key.

Disk pages have a fixed size (e.g., 16KB). When you use an auto-incrementing integer (1, 2, 3...) for your Primary Key, new rows are always appended to the very end of the right-most page in the tree. When that page fills up, the engine allocates a new empty page next to it. This is highly efficient.

But what if you use a random UUID (v4) as your Primary Key?

UUIDs are random, a new insert (e.g., starting with 8f4b...) might logically belong in the middle of a leaf page that is already 100% full.

Because the physical order must be maintained, the database cannot just append it to the end. It must execute a Page Split:

> TOO MUCH OVERHEAD | Split Page | Move Rows | Update every splits Double Pointers

> Page splits degrade performance drastically + fragmentgation

> `NOTE: Primary Index(Not Primary Key) decide how the structure/layout of actual data is going to `

## Bypassing Indexing => Index Scan vs Full Table Scan
Query Optimizer
# Views
-  View is a virtual table generated by an SQL query.
- No physical data / No new Table is created
- Dynamic: Every time you query a view, the DBMS executes the underlying query against the base tables to fetch the most up-to-date data.
    - If we were making actually table then we need to sync with main DB
- Behaves like a table: To an end-user or application, a view looks and acts exactly like a regular table. You can SELECT, and in specific cases, INSERT, UPDATE, or DELETE from it.

## Why View ?
- Security & Access Control : We don't give direct access of our DB to users `Work as Filtering layer b/w user and DB`
    - We can exclude sensitive info
- Simplicity & Abstraction: You can hide complex, multi-table JOINs, subqueries, and calculations behind a simple SELECT * FROM view_name.
- `Logical Data Independence` : As scale we want to normalize our table then client that depends on older version not compatiable
    - But with view : Just normalize table and make view with exact name+schema as it was => Both work done
- Consistency: Centralizes business logic. If the definition of an "Active Premium Customer" involves checking 5 different conditions, putting that in a view ensures every department is using the exact same logic.

## How ?
> When a query run against a view, the DBMS does not query the view and then filter it. Instead, it performs Query Modification (or View Merging).

e.g
```sql
-- view
CREATE VIEW Active_Users AS SELECT * FROM Users WHERE status = 'active';
-- user query
SELECT name FROM Active_Users WHERE age > 25;

-- The DBMS Engine merges them: this is waht it actually executes:
SELECT name FROM Users WHERE status = 'active' AND age > 25;
```

## Updatable Views
> 1:1 mapping required for updates

> A view is only updatable if the DBMS engine can trace the modification directly back to a single, unambiguous row in a base table.

- A view is generally NOT updatable if it contains: `Problem is Ambiguity`
    - Aggregate Functions: MIN(), MAX(), SUM(), COUNT() => These things actually not exits in DB
    - Grouping: GROUP BY or HAVING clauses.
    - Distinct: The DISTINCT keyword.
    - Set Operations: UNION, INTERSECT, EXCEPT.
    - If Joins in Views

- How to update ?
    - Update View Directly => For simple where not ambiguity => Keep `WITH_CHECK_OPTION` in mind
    - Change Architechture 
        - Use view for retrieval
        - Use commands to base table directly for update
        - Use Triggers (for complex Views)
### WITH CHECK OPTION
```sql
CREATE VIEW London_IT_Staff AS
SELECT EmpID, Name, Department, Location
FROM Employees
WHERE Department = 'IT' AND Location = 'London'
WITH CHECK OPTION;

-- In this view every data has dep = IT and location = London
--  WITH CHECK OPTION this query will be reject 
-- because after change location to Paris this current row will be removed from view
UPDATE London_IT_Staff 
SET Location = 'Paris' 
WHERE EmpID = 1;

--  it this like constraints
INSERT INTO London_IT_Staff (EmpID, Name, Department, Location) 
VALUES (4, 'David', 'HR', 'London');
```

## Materialized Views
Materialized View actually stores the query result on disk as a physical table.

- Why? For extreme performance. If a query joins 10 billion-row tables and calculates heavy aggregates, computing it on the fly every time (standard view) is too slow.

- The Trade-off: Because the data is physically stored, it becomes stale when the base tables change.

- Refresh Strategies: Materialized views must be refreshed. This can be done ON DEMAND (manually scheduled) or ON COMMIT (automatically when base tables change). You can do a COMPLETE REFRESH (recalculate everything) or a FAST REFRESH (only update the incremental changes using materialized view logs).

# Stored Procedure
A stored procedure is a saved collection of SQL statements that can be executed as a single unit. Think of it like a function or a script that lives permanently inside the database itself.

```sql
CREATE PROCEDURE GetEmployeesByDepartment 
    @DeptName VARCHAR(50)
AS
BEGIN
    SELECT FirstName, LastName, JobTitle
    FROM Employees
    WHERE Department = @DeptName;
END;

-- execute procedures
EXEC GetEmployeesByDepartment @DeptName = 'Engineering';

```
# Triggers
> A trigger in DB is a special type of stored procedure that automatically executes (or "fires") in the background when a specific event occurs in the database server.

## How

### 1. Event Type (What) :  which cause to fire a Trigger
- DML (Data Manipulation Language): Fires on INSERT, UPDATE, or DELETE statements `Most common`.

- DDL (Data Definition Language): Fires on CREATE, ALTER, or DROP statements (Used for schema auditing or preventing table drops).

- Logon/System Events: Fires when a user logs in or out of the database.

### 2. Timing (When Fire) : 
- `BEFORE`: Fires before the event is executed. 
    - Use case: Validating data, modifying incoming values, or preventing an invalid action.

- `AFTER` (or FOR): Fires after the event has successfully completed. 
    - Use case: Logging

- `INSTEAD OF`: Intercepts the event and executes the trigger logic instead of the original SQL statement. 
    - Use case: Often used on Views to allow inserts/updates on complex joins that wouldn't normally be updatable.
### 3. Execution Level (How often)
-` Row-Level (FOR EACH ROW)`: Executes once for every single row affected by the query. 
    - If an UPDATE changes 100 rows, the trigger runs 100 times.

- `Statement-Level`: Executes exactly once per query, regardless of how many rows were affected.

```sql
CREATE TRIGGER Before_Salary_Update
AFTER UPDATE ON employees
FOR EACH ROW
BEGIN
    -- Check if the salary actually changed
    IF OLD.salary <> NEW.salary THEN
        -- Insert the record into the audit table
        INSERT INTO employee_audit (emp_id, old_salary, new_salary, changed_on)
        VALUES (OLD.emp_id, OLD.salary, NEW.salary, NOW());
    END IF;
END;

```
## Why 
- Auditing and Logging
- Enforcing Business Rules / Constraints
- Data Validation attached to an event
### The Pros
- Enforces Integrity: Guarantees business rules are applied uniformly at the database level, regardless of which application (API, legacy system, manual script) is making the changes.

- Automation: Reduces the amount of repetitive logic needed in your application backend.

### The Cons (The "Gotchas")
- Hidden Logic: Triggers run invisibly in the background. If a developer runs a simple UPDATE and it fails due to a trigger, it can be extremely difficult to debug without deep database knowledge.

- Performance Overhead: Extensive row-level triggers can severely slow down bulk inserts or updates.

- Cascading / Infinite Loops: Trigger A updates Table 2, which fires Trigger B, which updates Table 1, firing Trigger A again. This can crash your transaction.
# Cursors
> A cursor is a control structure—essentially a memory pointer—that allows you to iterate through a result set one row at a time.
# Query Optimization
`SQL is a declarative language`. We tell DB what data you want, but you do not write the control flow for how to retrieve it. 

Query optimization is the internal process where the DB engine evaluates multiple execution strategies for a given query and selects the most efficient one (the "Query Plan") before executing it.
- The optimizer's primary goals are to:
    - Minimize Disk I/O
    - Optimize Memory Usage : Complex Join require memory
    - Minimize CPU Cycles: Reducing the number of comparisons and transformations required.

## How it Works: The Execution Pipeline
### 1. Parsing and Semantic Analysis
- DBMS parses the raw SQL string, validate syntax & semantics and generate a Parse Tree (AST).
### 2. Logical Plan Generation (Relational Algebra)
- The Parse Tree is translated into a Logical Query Plan, modeled as a Relational Algebra Tree
- This tree uses mathematical operators like $\sigma$ (selection/filtering), $\pi$ (projection/selecting columns), and $\bowtie$ (joins).
- At this stage `Rule-Based Optimizer (RBO)` applies deterministic, heuristic rules to restructure the tree into a more efficient form
    - Predicate Pushdown: Moving WHERE clauses (the $\sigma$ nodes) as close to the leaf nodes. Filtering data before a join is exponentially cheaper than filtering it after.
    - Projection Pushdown: Discarding unused columns early to reduce the memory footprint of the intermediate result sets flowing up the tree.
    
### 3. Physical Optimization (Cost-Based Optimizer - CBO)
- Map actual algo with operaton in Relational Algebra Tree 
- The CBO generates multiple physical plans and estimates the cost of each using Database Statistics
    - Decision like : 
        - Access Paths Should it perform a Full Table Scan ($O(N)$) or an Index Seek using a B-Tree ($O(\log N)$)?
        - Join Ordering: If joining tables $A, B,$ and $C$, executing $(A \bowtie B) \bowtie C$ might generate 10,000 intermediate rows, while $A \bowtie (B \bowtie C)$ might generate 10,000,000. The CBO typically uses dynamic programming to evaluate permutations and find the cheapest sequence.
### 4. Code Generation and Execution
Final physical plan compiled into executable code. 


```sql
EXPLAIN
SELECT *
FROM users
WHERE email = 'abc@gmail.com';
```

# Partitoning - Intra-Node
> Partitioning is the process of dividing a very large table (or index) into smaller, more manageable pieces called partitions but end users sees it as single logical unit

`Partitioning = 1 Server vs Sharding = Multiple Servers`

## Why?
- `Performance (Partition Pruning)`:When a query is run, the DBMS query optimizer analyzes it and completely ignores partitions that don't contain the relevant data. Scanning a 1-million-row partition is vastly faster than scanning a 100-million-row table.
- Availability: Partitions operate somewhat independently. If one partition becomes corrupted, requires maintenance, or is taken offline, the rest of the table remains fully accessible to users.

## How Do We Partition? (The Two Main Types)
- 1. Horizontal Partitioning (Row-based) : Divide rows into smaller tables
    - All column remain same
    - Horizontal partitioning relies on a `Partition Key` (the column used to determine where data goes)
    - Strategy
        - Range based : Groups rows based on a continuous range of values.
            - e.g. Time-series data, dates, or sequential IDs (e.g., Partition 1: Jan-Mar, Partition 2: Apr-Jun).
        - List based : Groups rows based on a predefined list of discrete values.
            - Categorical data
        - Hash based : Applies a mathematical hash function to the key to assign the row to a partition.
        - Composite : Any 2 combination
- 2. Vertical Partitioning (Column-based)
    - Heavy less frequent used column is seperated
    - Quote like Normalizatoin

> `Normalization for dada redundancy (must for DB disign) but & Vertical Partitioning for performance`

# Sharding (Inter-Node)

# Backup & Recovery
# RAID

# Questions 
- Why partial dependency to key-attribute to non-key attribute
- Why cannot whole key -> attribute
- Can a table with a single-column Primary Key violate 2NF?
- Why not we are doing 3NF work before 2NF ?
- BCNF vs. 3NF Trade-off ?
- Why would we sometimes choose 3NF instead of BCNF?
- What is an ad-hoc query?