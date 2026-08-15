#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_REFERENCES 100
#define MAX_FRAMES 10

// Struct to store state at each step of the simulation
typedef struct {
    int frames[MAX_FRAMES];
    int is_fault;
    int page;
} StepState;

// Print a formatted trace table of the simulation
void print_trace(int reference_string[], int n, int capacity, StepState history[]) {
    printf("\n--- Simulation Trace Grid ---\n\n");
    
    // Print reference string row
    printf("Ref String: ");
    for (int i = 0; i < n; i++) {
        printf("%3d", reference_string[i]);
    }
    printf("\n");
    
    // Print frame rows
    for (int f = 0; f < capacity; f++) {
        printf("Frame %2d  : ", f + 1);
        for (int i = 0; i < n; i++) {
            if (history[i].frames[f] == -1) {
                printf("   ");
            } else {
                printf("%3d", history[i].frames[f]);
            }
        }
        printf("\n");
    }
    
    // Print status row (Page Faults)
    printf("Status    : ");
    for (int i = 0; i < n; i++) {
        if (history[i].is_fault) {
            printf("  F");
        } else {
            printf("   ");
        }
    }
    printf("\n\n");
}

// 1. First-In-First-Out (FIFO)
int run_fifo(int reference_string[], int n, int capacity, StepState history[]) {
    int frames[MAX_FRAMES];
    for (int i = 0; i < capacity; i++) frames[i] = -1;
    
    int faults = 0;
    int front = 0; // Circular pointer to the next slot to evict
    int count = 0; // Number of active pages in frame
    
    for (int i = 0; i < n; i++) {
        int page = reference_string[i];
        int found = 0;
        
        for (int j = 0; j < count; j++) {
            if (frames[j] == page) {
                found = 1;
                break;
            }
        }
        
        if (!found) {
            faults++;
            history[i].is_fault = 1;
            if (count < capacity) {
                frames[count++] = page;
            } else {
                frames[front] = page;
                front = (front + 1) % capacity;
            }
        } else {
            history[i].is_fault = 0;
        }
        
        history[i].page = page;
        for (int f = 0; f < capacity; f++) {
            history[i].frames[f] = (f < count) ? frames[f] : -1;
        }
    }
    return faults;
}

// 2. Least Recently Used (LRU)
int run_lru(int reference_string[], int n, int capacity, StepState history[]) {
    int frames[MAX_FRAMES];
    int last_used[MAX_FRAMES];
    for (int i = 0; i < capacity; i++) {
        frames[i] = -1;
        last_used[i] = -1;
    }
    
    int faults = 0;
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        int page = reference_string[i];
        int found = -1;
        
        for (int j = 0; j < count; j++) {
            if (frames[j] == page) {
                found = j;
                break;
            }
        }
        
        if (found == -1) {
            faults++;
            history[i].is_fault = 1;
            if (count < capacity) {
                frames[count] = page;
                last_used[count] = i;
                count++;
            } else {
                // Find index with minimum last_used timestamp
                int lru_idx = 0;
                int min_val = last_used[0];
                for (int j = 1; j < capacity; j++) {
                    if (last_used[j] < min_val) {
                        min_val = last_used[j];
                        lru_idx = j;
                    }
                }
                frames[lru_idx] = page;
                last_used[lru_idx] = i;
            }
        } else {
            history[i].is_fault = 0;
            last_used[found] = i; // Update timestamp
        }
        
        history[i].page = page;
        for (int f = 0; f < capacity; f++) {
            history[i].frames[f] = (f < count) ? frames[f] : -1;
        }
    }
    return faults;
}

// 3. Optimal Page Replacement (OPT)
int run_opt(int reference_string[], int n, int capacity, StepState history[]) {
    int frames[MAX_FRAMES];
    for (int i = 0; i < capacity; i++) frames[i] = -1;
    
    int faults = 0;
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        int page = reference_string[i];
        int found = 0;
        
        for (int j = 0; j < count; j++) {
            if (frames[j] == page) {
                found = 1;
                break;
            }
        }
        
        if (!found) {
            faults++;
            history[i].is_fault = 1;
            if (count < capacity) {
                frames[count++] = page;
            } else {
                // Look ahead in reference string
                int victim_idx = 0;
                int max_next_use = -1;
                
                for (int j = 0; j < capacity; j++) {
                    int next_use = n + 1; // Default to infinity if not used again
                    for (int k = i + 1; k < n; k++) {
                        if (reference_string[k] == frames[j]) {
                            next_use = k;
                            break;
                        }
                    }
                    if (next_use > max_next_use) {
                        max_next_use = next_use;
                        victim_idx = j;
                    }
                }
                frames[victim_idx] = page;
            }
        } else {
            history[i].is_fault = 0;
        }
        
        history[i].page = page;
        for (int f = 0; f < capacity; f++) {
            history[i].frames[f] = (f < count) ? frames[f] : -1;
        }
    }
    return faults;
}

// 4. Least Frequently Used (LFU)
int run_lfu(int reference_string[], int n, int capacity, StepState history[]) {
    int frames[MAX_FRAMES];
    int usage_count[MAX_REFERENCES + 100] = {0}; // frequency of references
    int enter_time[MAX_FRAMES]; // Tie-breaker tracking (FIFO style)
    
    for (int i = 0; i < capacity; i++) {
        frames[i] = -1;
        enter_time[i] = -1;
    }
    
    int faults = 0;
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        int page = reference_string[i];
        int found = 0;
        
        usage_count[page]++;
        
        for (int j = 0; j < count; j++) {
            if (frames[j] == page) {
                found = 1;
                break;
            }
        }
        
        if (!found) {
            faults++;
            history[i].is_fault = 1;
            if (count < capacity) {
                frames[count] = page;
                enter_time[count] = i;
                count++;
            } else {
                // Find frame with minimum frequency; use oldest entry (FIFO) as tie-breaker
                int lfu_idx = 0;
                int min_freq = usage_count[frames[0]];
                int oldest_time = enter_time[0];
                
                for (int j = 1; j < capacity; j++) {
                    int freq = usage_count[frames[j]];
                    if (freq < min_freq) {
                        min_freq = freq;
                        lfu_idx = j;
                        oldest_time = enter_time[j];
                    } else if (freq == min_freq) {
                        // Tie breaker: FIFO
                        if (enter_time[j] < oldest_time) {
                            lfu_idx = j;
                            oldest_time = enter_time[j];
                        }
                    }
                }
                frames[lfu_idx] = page;
                enter_time[lfu_idx] = i;
            }
        } else {
            history[i].is_fault = 0;
        }
        
        history[i].page = page;
        for (int f = 0; f < capacity; f++) {
            history[i].frames[f] = (f < count) ? frames[f] : -1;
        }
    }
    return faults;
}

// 5. Second Chance (Clock)
int run_clock(int reference_string[], int n, int capacity, StepState history[]) {
    int frames[MAX_FRAMES];
    int ref_bits[MAX_FRAMES] = {0};
    for (int i = 0; i < capacity; i++) frames[i] = -1;
    
    int faults = 0;
    int hand = 0; // Clock hand index
    int count = 0;
    
    for (int i = 0; i < n; i++) {
        int page = reference_string[i];
        int found = -1;
        
        for (int j = 0; j < count; j++) {
            if (frames[j] == page) {
                found = j;
                break;
            }
        }
        
        if (found == -1) {
            faults++;
            history[i].is_fault = 1;
            
            if (count < capacity) {
                frames[count] = page;
                ref_bits[count] = 1;
                count++;
            } else {
                // Find slot with ref_bit == 0
                while (ref_bits[hand] == 1) {
                    ref_bits[hand] = 0;
                    hand = (hand + 1) % capacity;
                }
                // Evict
                frames[hand] = page;
                ref_bits[hand] = 1;
                hand = (hand + 1) % capacity;
            }
        } else {
            history[i].is_fault = 0;
            ref_bits[found] = 1; // Set second chance bit
        }
        
        history[i].page = page;
        for (int f = 0; f < capacity; f++) {
            history[i].frames[f] = (f < count) ? frames[f] : -1;
        }
    }
    return faults;
}

// Demonstrate Belady's Anomaly
void run_belady_demo() {
    // Belady's anomaly reference string: 1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5
    int belady_str[] = {1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5};
    int n = 12;
    StepState history[MAX_REFERENCES];
    
    printf("\n============================================================\n");
    printf("           DEMONSTRATING BELADY'S ANOMALY (FIFO)\n");
    printf("============================================================\n");
    printf("Reference String: 1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5\n\n");
    
    // Test 3 frames
    int faults3 = run_fifo(belady_str, n, 3, history);
    printf("--- Running with 3 Page Frames ---\n");
    print_trace(belady_str, n, 3, history);
    printf("Total Page Faults (3 frames): %d (Hit Ratio: %.2f%%)\n\n", faults3, (1.0 - (double)faults3/n) * 100.0);
    
    // Test 4 frames
    int faults4 = run_fifo(belady_str, n, 4, history);
    printf("--- Running with 4 Page Frames ---\n");
    print_trace(belady_str, n, 4, history);
    printf("Total Page Faults (4 frames): %d (Hit Ratio: %.2f%%)\n\n", faults4, (1.0 - (double)faults4/n) * 100.0);
    
    printf("Observation: Increasing frames from 3 to 4 INCREASED page faults from %d to %d!\n", faults3, faults4);
    printf("This counter-intuitive behavior is known as Belady's Anomaly.\n");
    printf("============================================================\n\n");
}

int main() {
    int choice;
    int capacity = 3;
    int n = 20;
    int reference_string[MAX_REFERENCES] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    StepState history[MAX_REFERENCES];
    
    while (1) {
        printf("┌──────────────────────────────────────────────────────────┐\n");
        printf("│                 Page Replacement Simulator               │\n");
        printf("└──────────────────────────────────────────────────────────┘\n");
        printf("  1. Run FIFO (First-In-First-Out)\n");
        printf("  2. Run LRU (Least Recently Used)\n");
        printf("  3. Run OPT (Optimal Page Replacement)\n");
        printf("  4. Run LFU (Least Frequently Used)\n");
        printf("  5. Run Clock (Second Chance)\n");
        printf("  6. Compare All Algorithms\n");
        printf("  7. Demonstrate Belady's Anomaly (FIFO)\n");
        printf("  8. Configure Custom Settings\n");
        printf("  9. Exit\n");
        printf("Enter choice (1-9): ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }
        
        if (choice == 9) {
            break;
        }
        
        if (choice == 7) {
            run_belady_demo();
            continue;
        }
        
        if (choice == 8) {
            printf("\nEnter number of frames (1-%d) [current=%d]: ", MAX_FRAMES, capacity);
            scanf("%d", &capacity);
            if (capacity < 1 || capacity > MAX_FRAMES) capacity = 3;
            
            printf("Enter number of page references (1-%d) [current=%d]: ", MAX_REFERENCES, n);
            scanf("%d", &n);
            if (n < 1 || n > MAX_REFERENCES) n = 20;
            
            printf("Enter the %d page references separated by spaces:\n", n);
            for (int i = 0; i < n; i++) {
                scanf("%d", &reference_string[i]);
            }
            printf("\nConfiguration updated successfully!\n\n");
            continue;
        }
        
        int faults = 0;
        char name[20];
        
        switch (choice) {
            case 1:
                faults = run_fifo(reference_string, n, capacity, history);
                strcpy(name, "FIFO");
                break;
            case 2:
                faults = run_lru(reference_string, n, capacity, history);
                strcpy(name, "LRU");
                break;
            case 3:
                faults = run_opt(reference_string, n, capacity, history);
                strcpy(name, "Optimal");
                break;
            case 4:
                faults = run_lfu(reference_string, n, capacity, history);
                strcpy(name, "LFU");
                break;
            case 5:
                faults = run_clock(reference_string, n, capacity, history);
                strcpy(name, "Clock");
                break;
            case 6:
                printf("\n--- Comparison of Algorithms (%d frames, %d references) ---\n\n", capacity, n);
                printf("%-15s %-12s %-12s %-12s\n", "Algorithm", "Page Faults", "Page Hits", "Hit Ratio");
                printf("────────────────────────────────────────────────────────────\n");
                
                int f_fifo = run_fifo(reference_string, n, capacity, history);
                printf("%-15s %-12d %-12d %.2f%%\n", "FIFO", f_fifo, n - f_fifo, (1.0 - (double)f_fifo/n) * 100.0);
                
                int f_lru = run_lru(reference_string, n, capacity, history);
                printf("%-15s %-12d %-12d %.2f%%\n", "LRU", f_lru, n - f_lru, (1.0 - (double)f_lru/n) * 100.0);
                
                int f_opt = run_opt(reference_string, n, capacity, history);
                printf("%-15s %-12d %-12d %.2f%%\n", "Optimal", f_opt, n - f_opt, (1.0 - (double)f_opt/n) * 100.0);
                
                int f_lfu = run_lfu(reference_string, n, capacity, history);
                printf("%-15s %-12d %-12d %.2f%%\n", "LFU", f_lfu, n - f_lfu, (1.0 - (double)f_lfu/n) * 100.0);
                
                int f_clock = run_clock(reference_string, n, capacity, history);
                printf("%-15s %-12d %-12d %.2f%%\n", "Clock", f_clock, n - f_clock, (1.0 - (double)f_clock/n) * 100.0);
                
                printf("────────────────────────────────────────────────────────────\n\n");
                continue;
                
            default:
                printf("Invalid choice.\n\n");
                continue;
        }
        
        printf("\n============================================================\n");
        printf("Running %s Simulation (%d frames, %d references)\n", name, capacity, n);
        printf("============================================================\n");
        print_trace(reference_string, n, capacity, history);
        printf("Total Page Faults: %d\n", faults);
        printf("Total Page Hits  : %d\n", n - faults);
        printf("Hit Ratio        : %.2f%%\n", (1.0 - (double)faults/n) * 100.0);
        printf("============================================================\n\n");
    }
    
    printf("Goodbye!\n");
    return 0;
}
