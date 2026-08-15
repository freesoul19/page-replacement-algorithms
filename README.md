# Page Replacement Algorithms Simulator (C)

A modular, CLI-based simulator written in C that implements and compares five classical page replacement policies used in operating system virtual memory systems.

## 🚀 Implemented Algorithms
1.  **First-In-First-Out (FIFO):** Evicts the oldest page resident in memory.
2.  **Least Recently Used (LRU):** Evicts the page that has not been accessed for the longest period.
3.  **Optimal Page Replacement (OPT):** Evicts the page that will not be used for the longest period in the future (theoretical lower bound).
4.  **Least Frequently Used (LFU):** Evicts the page with the lowest reference count, using FIFO as a tie-breaker.
5.  **Second Chance (Clock):** Approximates LRU using a reference bit and a circular clock pointer.

---

## 📂 Repository Structure
- `page_replacement.c`: The core C source code file.
- `PROJECT_SUMMARY.md`: Condensed academic summary report (submission format).

*(Note: The personal `VIVA_PREP_GUIDE.docx` study guide is located locally in your parent scratch directory on your PC).*

---

## 💻 Quick Start

### Prerequisites
You need a C compiler (such as `gcc`) installed on your system.
```bash
# Debian / Ubuntu
sudo apt-get install build-essential

# Windows
# Install MinGW or use WSL (Windows Subsystem for Linux)
```

### Compile & Run
1. Navigate to the project directory:
   ```bash
   cd page-replacement-algorithms
   ```
2. Compile the source code:
   ```bash
   gcc page_replacement.c -o page_replacement
   ```
3. Run the compiled executable:
   ```bash
   ./page_replacement
   ```

---

## 📊 Features & Output Modes

### 1. Single Algorithm Simulation
Select choices `1` to `5` to run a specific algorithm. The console displays a grid trace table mapping the contents of the page frames at each step, and outputs the total page faults, hits, and the calculated hit ratio.

### 2. Comparison Mode
Select choice `6` to evaluate all five algorithms side-by-side using the same reference string and frame capacity, displaying a comparison table of faults and hit ratios.

### 3. Belady's Anomaly Demo
Select choice `7` to run a pre-configured simulation that programmatically demonstrates **Belady's Anomaly**. It traces the reference string `1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5` under FIFO for both 3 and 4 frames, showing that increasing the capacity increases page faults from 9 to 10.
