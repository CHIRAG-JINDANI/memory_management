#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_BLOCKS 5
#define PAGE_SIZE 1024

// Structure to represent a Memory Block
typedef struct {
    int id;
    int size;
    int is_allocated;
} MemoryBlock;

// Shared Global Data
MemoryBlock blocks[MAX_BLOCKS] = {
    {1, 100, 0}, {2, 500, 0}, {3, 200, 0}, {4, 300, 0}, {5, 600, 0}
};
pthread_mutex_t lock;

// --- PART 1: Allocation Algorithms ---

int find_best_fit(int request_size) {
    int best_idx = -1;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (!blocks[i].is_allocated && blocks[i].size >= request_size) {
            if (best_idx == -1 || blocks[i].size < blocks[best_idx].size) {
                best_idx = i;
            }
        }
    }
    return best_idx;
}

int find_worst_fit(int request_size) {
    int worst_idx = -1;
    for (int i = 0; i < MAX_BLOCKS; i++) {
        if (!blocks[i].is_allocated && blocks[i].size >= request_size) {
            if (worst_idx == -1 || blocks[i].size > blocks[worst_idx].size) {
                worst_idx = i;
            }
        }
    }
    return worst_idx;
}

// --- PART 2: Paging Simulation ---

void translate_address(int logical_addr) {
    int page_num = logical_addr / PAGE_SIZE;
    int offset = logical_addr % PAGE_SIZE;
    
    // Simple Page Table: Mapping Page X to Frame X+10 (Example)
    int frame_num = page_num + 10; 
    int physical_addr = (frame_num * PAGE_SIZE) + offset;

    printf("\n--- Paging Translation ---");
    printf("\nLogical Address: %d", logical_addr);
    printf("\nPage: %d, Offset: %d", page_num, offset);
    printf("\nPhysical Address: %d (Frame %d + Offset %d)\n", physical_addr, frame_num, offset);
}

// --- PART 3: Threading Logic ---

void* process_request(void* arg) {
    int request_size = *((int*)arg);

    pthread_mutex_lock(&lock); // Enter Critical Section
    
    printf("\n[Thread] Requesting %d KB...", request_size);
    
    // Switch between find_best_fit or find_worst_fit here
    int index = find_best_fit(request_size); 

    if (index != -1) {
        blocks[index].is_allocated = 1;
        printf("\nSUCCESS: Allocated to Block %d (Size: %d KB)", blocks[index].id, blocks[index].size);
    } else {
        printf("\nFAILURE: No suitable block found for %d KB", request_size);
    }

    pthread_mutex_unlock(&lock); // Leave Critical Section
    return NULL;
}

int main() {
    pthread_t threads[3];
    int requests[3] = {120, 450, 50}; // Sizes requested by 3 threads
    
    pthread_mutex_init(&lock, NULL);

    printf("Starting Memory Management Simulation...\n");

    // Create threads to simulate concurrent memory requests
    for (int i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, process_request, &requests[i]);
    }

    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    // Demonstrate Paging
    translate_address(2500); // Example logical address

    pthread_mutex_destroy(&lock);
    return 0;
}
