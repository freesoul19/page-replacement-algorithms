# Academic Project Report: Analytical Evaluation of Page Replacement Algorithms

**Course Title:** Operating System Lab  
**Course Code:** PCC CSBS 602  
**Academic Year:** 2025 - 2026  
**Department:** Computer Science and Business Systems  
**Institution:** Techno Main Salt Lake  

---

## 1. Abstract
This project presents a comprehensive, trace-based simulation and analytical evaluation of classical page replacement algorithms used in operating system virtual memory management. Virtual memory systems rely on paging schemes where physical memory is divided into fixed-size frames, and logical memory is divided into pages. When a page requested by a running process is not in physical RAM, a page fault occurs, requiring the OS to evict a page to load the new one. This simulator implements five prominent page replacement policies: First-In-First-Out (FIFO), Least Recently Used (LRU), Optimal (OPT), Least Frequently Used (LFU), and Second Chance (Clock). The system simulates execution traces on standard reference strings, generates step-by-step frame state tables, calculates comparative hit ratios, and provides a programmatic demonstration of **Belady's Anomaly**. The analysis validates theoretical expectations, demonstrating that the Optimal algorithm establishes a lower bound on page faults, while LRU performs closest to this bound under temporal locality workloads.

---

## 2. Problem Definition and Objectives
### 2.1 Problem Statement
Given a fixed number of physical memory frames allocated to a process and a sequence of logical page references (a reference string) generated during program execution, the problem is to determine, at each page fault, which resident page should be evicted such that the total number of page faults is minimized. Except for the theoretical Optimal algorithm (which uses lookahead knowledge of future references as a benchmark), practical algorithms must make eviction decisions using only historically available access records.

### 2.2 Objectives of the Project
- **Algorithm Simulation:** Implement FIFO, OPT, LRU, LFU, and Second Chance (Clock) algorithms in C.
- **Trace Visualization:** Output a detailed trace table mapping the content of each frame slot at each page reference step.
- **Empirical Comparison:** Generate comparative metrics (page faults, hits, hit ratios) under identical configurations.
- **Belady's Anomaly Demonstration:** Programmatically prove that under the FIFO policy, increasing the physical frame capacity can lead to an increase in page faults.

### 2.3 System Exclusions and Assumptions
- The simulator operates on a static reference string and a fixed, user-configured frame capacity.
- The reference string is assumed to consist of non-negative integers representing page IDs.
- Disk access latency and page swap time overheads are excluded from the analytical model.

---

## 3. System Design and Architecture
### 3.1 Mermaid Flowchart
The processing workflow of the simulator is illustrated below:

```mermaid
graph TD
    A([Start]) --> B[Configure Settings: Frames & Reference String]
    B --> C[Select Algorithm or Comparison Mode]
    C --> D{Choice?}
    
    D -- Single Algorithm --> E[Execute Selected Policy]
    E --> F[Record Frame States & Faults per Step]
    F --> G[Print Grid Trace Table & Metrics]
    
    D -- Compare All --> H[Run All 5 Policies sequentially]
    H --> I[Generate & Print Comparative Evaluation Matrix]
    
    D -- Belady Anomaly --> J[Run FIFO with 3 and 4 Frames on anomaly string]
    J --> K[Print Side-by-Side Traces & Prove Anomaly]
    
    G --> L{Run Again?}
    I --> L
    K --> L
    
    L -- Yes --> B
    L -- No --> M([Exit])
```

### 3.2 Data Structures & Modules
- **Frame Representation:** Represented as an integer array `frames[capacity]` where `-1` represents an unallocated slot.
- **Simulation History Structure:** A structure array `StepState history[n]` records the frame state array, the page referenced, and the fault/hit status at each step.
- **Frequency Map:** LFU uses an array to track access frequency counters indexed by page value.
- **Timestamp Map:** LRU uses an array `last_used[capacity]` to store the step index of the last access for each slot.
- **Reference Bit Array:** The Clock algorithm uses an array `ref_bits[capacity]` to track the "second chance" status of each slot.

---

## 4. Algorithmic Logic
### 4.1 Page Eviction Policies
1.  **FIFO:** Evicts the page that has been resident in memory the longest. Implemented as a circular queue using a `front` pointer that increments modulo `capacity` upon each eviction.
2.  **LRU:** Evicts the page that has not been referenced for the longest period. The slot `j` with the minimum `last_used[j]` timestamp is selected for eviction.
3.  **Optimal (OPT):** Evicts the page that will not be referenced for the longest duration in the future. The simulator scans ahead in the reference string from index `i + 1`. The frame slot containing the page with the highest next-use index (or `n+1` if it never appears again) is evicted.
4.  **LFU:** Evicts the page with the lowest reference count. If a tie occurs, the FIFO policy (oldest insertion time) is applied as a tie-breaker.
5.  **Clock (Second Chance):** Simulates a circular list of frames with a `hand` pointer. If a page fault occurs and all frames are full:
    - If `ref_bits[hand] == 1`, set it to `0` and advance the hand.
    - If `ref_bits[hand] == 0`, evict the page in this frame, insert the new page, set its `ref_bit` to `1`, advance the hand, and break.

---

## 5. Implementation Summary
The program is implemented as a single, self-contained C application.
- **Target OS:** Ubuntu 22.04 LTS (or any Unix-like / Windows command line shell)
- **Compiler:** GCC (GNU Compiler Collection)
- **Execution Commands:**
  ```bash
  # Compile the simulator
  gcc page_replacement.c -o page_replacement
  
  # Run the simulator
  ./page_replacement
  ```

---

## 6. Empirical Results and Trace Analysis
### 6.1 Comparative Trace Analysis
Using the standard academic reference string: `R = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1}` with a frame capacity of `3`:

#### FIFO Trace Table
- Total Page Faults: `15` | Hit Ratio: `25.00%`

| Frame | 7 | 0 | 1 | 2 | 0 | 3 | 0 | 4 | 2 | 3 | 0 | 3 | 2 | 1 | 2 | 0 | 1 | 7 | 0 | 1 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **Frame 1** | 7 | 7 | 7 | 2 | 2 | 2 | 0 | 0 | 0 | 3 | 3 | 3 | 2 | 2 | 2 | 0 | 0 | 0 | 1 | 1 |
| **Frame 2** |   | 0 | 0 | 0 | 3 | 3 | 3 | 4 | 4 | 4 | 0 | 0 | 0 | 1 | 1 | 1 | 2 | 2 | 2 | 7 |
| **Frame 3** |   |   | 1 | 1 | 1 | 0 | 0 | 0 | 2 | 2 | 2 | 0 | 0 | 0 | 1 | 1 | 1 | 7 | 0 | 0 |
| **Fault** | F | F | F | F | F | F | F | F | F | F | F |   | F | F |   | F | F | F | F | F |

#### LRU Trace Table
- Total Page Faults: `12` | Hit Ratio: `40.00%`

| Frame | 7 | 0 | 1 | 2 | 0 | 3 | 0 | 4 | 2 | 3 | 0 | 3 | 2 | 1 | 2 | 0 | 1 | 7 | 0 | 1 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **Frame 1** | 7 | 7 | 7 | 2 | 2 | 2 | 0 | 4 | 4 | 4 | 0 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 0 | 0 |
| **Frame 2** |   | 0 | 0 | 0 | 0 | 3 | 3 | 3 | 2 | 2 | 2 | 3 | 3 | 3 | 2 | 2 | 0 | 0 | 0 | 1 |
| **Frame 3** |   |   | 1 | 1 | 1 | 1 | 0 | 0 | 0 | 3 | 3 | 3 | 2 | 2 | 2 | 0 | 0 | 7 | 7 | 7 |
| **Fault** | F | F | F | F |   | F | F | F | F | F | F |   | F | F |   | F |   | F | F | F |

### 6.2 Summary Comparison Table
Under the standard reference string configuration (capacity = 3, references = 20):

| Algorithm | Page Faults | Page Hits | Hit Ratio |
|---|---|---|---|
| **FIFO** | 15 | 5 | 25.00% |
| **LRU** | 12 | 8 | 40.00% |
| **Optimal** | 9 | 11 | 55.00% |
| **LFU** | 12 | 8 | 40.00% |
| **Clock** | 12 | 8 | 40.00% |

---

## 7. Demonstration of Belady's Anomaly
Belady's Anomaly describes a situation where increasing the number of physical frames results in an increase in the number of page faults. This occurs in non-stack algorithms such as FIFO. 

To demonstrate this, the simulator runs a test string `R' = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5}`:
- **FIFO with 3 Frames:** Page Faults = `9` (Hit Ratio: `25.00%`)
- **FIFO with 4 Frames:** Page Faults = `10` (Hit Ratio: `16.67%`)

The increase in capacity from 3 to 4 frames increases the total page fault count by `1`. This is because the set of pages resident under 3 frames is not guaranteed to be a subset of the pages resident under 4 frames at each step, violating the inclusion property of stack-based algorithms (like LRU and OPT).

---

## 8. Conclusion and Future Scope
### 8.1 Conclusion
The simulator successfully models the operations of the five page replacement algorithms. The empirical analysis demonstrates that the Optimal policy provides the benchmark limit of 9 faults. LRU, LFU, and Clock achieve a balanced performance of 12 faults, outperforming FIFO's 15 faults. The demonstration validates that FIFO alone is susceptible to Belady's Anomaly due to its lack of the stack-inclusion property.

### 8.2 Future Scope
- **Working Set Simulation:** Expand the program to simulate variable-frame allocation policies like the Working Set model.
- **Reference Profiling:** Integrate the simulator with actual memory access tracing files generated by profiling tools (like Valgrind/Cachegrind) to evaluate real-world program workloads.

---

## 9. References
1. L. A. Belady, "A study of replacement algorithms for a virtual-storage computer," *IBM Systems Journal*, vol. 5, no. 2, pp. 78-101, 1966.
2. A. Silberschatz, P. B. Galvin, and G. Gagne, *Operating System Concepts*, 10th ed. Wiley, 2018.
3. A. S. Tanenbaum and H. Bos, *Modern Operating Systems*, 4th ed. Pearson, 2015.
