#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define AGENTS 4
#define MAX_TASKS 10
#define SIMULATION_STEPS 15

typedef struct {
    int id;
    int battery;
    int tasks;
} Agent;

Agent swarm[AGENTS];
int totalWorkDone = 0;
int totalEnergySpent = 0;

void updateBattery(Agent *a) {
    if(a->battery <= 0) return;
    int drain = (a->tasks * 2) + 1;
    a->battery -= drain;
    totalEnergySpent += drain;
    if(a->battery < 0) a->battery = 0;
}

// Phase 1: Simple Utility-Based Bidding
void assignInitialAuction(int taskId) {
    int winner = -1;
    int minCost = 10000;
    
    for(int i = 0; i < AGENTS; i++) {
        if(swarm[i].battery <= 0 || swarm[i].tasks >= MAX_TASKS) continue;
        
        // Cost = (Load * 3) + (100 - Battery)
        int cost = (swarm[i].tasks * 3) + (100 - swarm[i].battery);
        if(cost < minCost) {
            minCost = cost;
            winner = i;
        }
    }
    
    if(winner != -1) {
        swarm[winner].tasks++;
        totalWorkDone++;
    }
}

// Phase 2: Iterated Local Search / Refinement (Swap tasks to balance load)
void refineAllocation() {
    int improved = 1;
    while(improved) {
        improved = 0;
        for(int i = 0; i < AGENTS; i++) {
            for(int j = 0; j < AGENTS; j++) {
                if(i == j) continue;
                
                // If Agent i is overloaded/weak compared to Agent j
                // Move task IF Agent j has more battery AND Agent i has tasks
                if(swarm[i].tasks > 0 && swarm[j].tasks < MAX_TASKS) {
                    if(swarm[j].battery > swarm[i].battery + 20) {
                        swarm[i].tasks--;
                        swarm[j].tasks++;
                        improved = 1;
                        printf("ILS: Refined Task from A-%d to A-%d\n", swarm[i].id, swarm[j].id);
                    }
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    
    for(int i = 0; i < AGENTS; i++) {
        swarm[i].id = i + 1;
        swarm[i].battery = 100 - (i * 15);
        swarm[i].tasks = 0;
    }
    
    printf("--- ILS-Based (Refinement) Allocation Simulation ---\n");
    
    for(int step = 1; step <= SIMULATION_STEPS; step++) {
        assignInitialAuction(step);
        refineAllocation();
        
        for(int i = 0; i < AGENTS; i++) {
            updateBattery(&swarm[i]);
            printf("A-%d | Bat: %d%% | Tasks: %d\n", 
                   swarm[i].id, swarm[i].battery, swarm[i].tasks);
        }
    }
    
    printf("\n--- FINAL RESULTS (ILS) ---\n");
    printf("TOTAL_WORK_DONE: %d\n", totalWorkDone);
    printf("TOTAL_ENERGY_SPENT: %d\n", totalEnergySpent);
    printf("EFFICIENCY: %.2f\n", (float)totalWorkDone / (totalEnergySpent + 1));
    
    return 0;
}
