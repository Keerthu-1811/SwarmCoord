#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define AGENTS 4
#define LOW_THRESHOLD 30
#define CRITICAL_THRESHOLD 20
#define MAX_TASKS 10
#define SIMULATION_STEPS 15

// Global policy parameters (Dynamic Weights)
float g_alpha = 2.0; 
float g_beta = 1.0;  

typedef struct {
    int id;
    int battery;
    int tasks;
} Agent;

typedef struct {
    int id;
    int priority; // 1 (Low) to 10 (Critical)
} Task;

Agent swarm[AGENTS];
int totalWorkDone = 0;
int totalEnergySpent = 0;
char currentPolicy[32] = "INITIALIZING";

void updateBattery(Agent *a) {
    if(a->battery <= 0) return;
    int drain = (a->tasks * 2) + 1;
    a->battery -= drain;
    totalEnergySpent += drain;
    if(a->battery < 0)
        a->battery = 0;
}

void renderDashboard() {
    printf("\n================================ SWARM DASHBOARD ================================\n");
    printf("%-5s | %-20s | %-8s | %-8s | %-15s\n", "ID", "Battery Status", "Level", "Tasks", "Policy");
    printf("--------------------------------------------------------------------------------\n");
    
    for(int i = 0; i < AGENTS; i++) {
        // Simple ASCII Bar [#####-----]
        char bar[11] = "----------";
        int filled = swarm[i].battery / 10;
        for(int j = 0; j < filled; j++) bar[j] = '#';
        
        printf("S-%02d  | [%-10s]         | %3d%%    | %-8d | %-15s\n", 
               swarm[i].id, bar, swarm[i].battery, swarm[i].tasks, currentPolicy);
    }
    printf("================================================================================\n");
}

void updateGlobalPolicy() {
    int minBattery = 101;
    int maxBattery = -1;
    
    for(int i = 0; i < AGENTS; i++) {
        if(swarm[i].battery < minBattery) minBattery = swarm[i].battery;
        if(swarm[i].battery > maxBattery) maxBattery = swarm[i].battery;
    }
    
    int spread = maxBattery - minBattery;
    
    // Priority 1: Survival (If any single agent is critical)
    if(minBattery < CRITICAL_THRESHOLD) {
        g_alpha = 1.0; 
        g_beta = 4.0;  // Maximum focus on saving the weak
        sprintf(currentPolicy, "CRITICAL_SURVIVAL");
    } 
    // Priority 2: High Imbalance (If the fleet is uneven)
    else if(spread > 40) {
        g_alpha = 1.5; 
        g_beta = 2.5; 
        sprintf(currentPolicy, "FLEET_BALANCE");
    } 
    // Priority 3: Healthy Throughput (If everyone is doing well)
    else if(minBattery > 60) {
        g_alpha = 3.5; 
        g_beta = 1.0;
        sprintf(currentPolicy, "MAX_THROUGHPUT");
    } 
    // Default: Balanced
    else {
        g_alpha = 2.0;
        g_beta = 1.8;
        sprintf(currentPolicy, "STEADY_STATE");
    }
}

int computeBid(int i, Task t) {
    if(swarm[i].battery <= 0 || swarm[i].tasks >= MAX_TASKS)
        return 10000;

    // Survival Risk Calculation
    int projectedDrain = (swarm[i].tasks + 1) * 2;
    
    // Priority Override: If task priority > 8, bypass the critical threshold check
    if(t.priority < 8 && swarm[i].battery - projectedDrain < CRITICAL_THRESHOLD) {
        return 10000;
    }

    // Bid calculation (Higher priority reduces the "cost" bid)
    // Formula: Bid = (Load Factor + Battery Factor) / Priority Incentive
    float priorityIncentive = 1.0 + (t.priority * 0.2); 
    int bid = (int)((g_alpha * swarm[i].tasks + g_beta * (100 - swarm[i].battery)) / priorityIncentive);
    
    return bid;
}

void auctionTask(int taskId) {
    Task currentTask;
    currentTask.id = taskId;
    currentTask.priority = (rand() % 10) + 1; // 1-10 Random Priority

    int minBid = 10000;
    int winner = -1;

    printf("\n>>> New Task #%d Announced! | PRIORITY: %d/10 <<<\n", currentTask.id, currentTask.priority);

    for(int i = 0; i < AGENTS; i++) {
        int bid = computeBid(i, currentTask);
        if(bid < 10000) {
            printf("Agent %d says: I'll take it for a cost of %d\n", swarm[i].id, bid);
            if(bid < minBid) {
                minBid = bid;
                winner = i;
            }
        }
    }

    if(winner != -1) {
        swarm[winner].tasks++;
        totalWorkDone++;
        printf(">>> WINNER: Task #%d assigned to Agent %d <<<\n", currentTask.id, swarm[winner].id);
        if(currentTask.priority > 8) {
            printf("[!] CRITICAL MISSION: Agent %d engaged in high-risk task.\n", swarm[winner].id);
        }
    } else {
        printf(">>> WARNING: No agent willing to take Task #%d (Health too low) <<<\n", currentTask.id);
    }
}

int findHighBatteryNeighbor(int self) {
    int maxBattery = swarm[self].battery;
    int index = -1;
    for(int i = 0; i < AGENTS; i++) {
        if(i != self && swarm[i].battery > maxBattery &&
           swarm[i].battery > 0 && swarm[i].tasks < MAX_TASKS) {
            maxBattery = swarm[i].battery;
            index = i;
        }
    }
    return index;
}

void advancedOffloadTask(int from) {
    int to = findHighBatteryNeighbor(from);
    if(to != -1 && swarm[from].tasks > 0) {
        if(swarm[from].battery < CRITICAL_THRESHOLD) {
             int moveCount = 0;
             while(swarm[from].tasks > 0 && swarm[to].tasks < MAX_TASKS) {
                 swarm[from].tasks--;
                 swarm[to].tasks++;
                 moveCount++;
             }
             printf("[!] EMERGENCY: Agent %d abandoned %d tasks to Agent %d\n", 
                    swarm[from].id, moveCount, swarm[to].id);
        } else {
             swarm[from].tasks--;
             swarm[to].tasks++;
             printf("[!] OFFLOAD: Task moved from Agent %d to Agent %d\n",
                    swarm[from].id, swarm[to].id);
        }
    }
}

void makeDecision(int i) {
    if(swarm[i].battery == 0) return;
    if(swarm[i].battery < LOW_THRESHOLD && swarm[i].tasks > 0) {
        advancedOffloadTask(i);
    }
}

void executeTasks(int i) {
    if(swarm[i].battery > 0 && swarm[i].tasks > 0) {
        // Task work logic (already counted in totalWorkDone at assignment)
    }
}

int countAliveAgents() {
    int count = 0;
    for(int i = 0; i < AGENTS; i++) {
        if(swarm[i].battery > 0) count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    int i, step;

    printf("\n********************************************************************************\n");
    printf("*                    ENHANCED SWARM COORDINATION SIMULATOR                     *\n");
    printf("*                    (Task Priorities & Interactive Mode)                      *\n");
    printf("********************************************************************************\n");

    for(i = 0; i < AGENTS; i++) {
        swarm[i].id = i + 1;
        swarm[i].battery = 100 - (i * 15); // Varied starting energy
        swarm[i].tasks = 0;
    }

    for(step = 1; step <= SIMULATION_STEPS; step++) {
        renderDashboard();
        printf("\n--- Step %d of %d ---\n", step, SIMULATION_STEPS);
        
        updateGlobalPolicy();
        auctionTask(step);

        for(i = 0; i < AGENTS; i++) updateBattery(&swarm[i]);
        for(i = 0; i < AGENTS; i++) makeDecision(i);
        for(i = 0; i < AGENTS; i++) executeTasks(i);

        int alive = countAliveAgents();
        if(alive == 0) {
            printf("\n[CRITICAL FAILURE] All agents out of power! Simulation halted.\n");
            break;
        }

        printf("\n>> Total Work Done: %d units <<\n", totalWorkDone);
        printf("\nPress ENTER to proceed to the next step...\n");
        getchar(); // Standard C pause
    }

    printf("\n--- FINAL RESULTS (Enhanced) ---\n");
    printf("TOTAL_WORK_DONE: %d\n", totalWorkDone);
    printf("TOTAL_ENERGY_SPENT: %d\n", totalEnergySpent);
    printf("EFFICIENCY: %.2f\n", (float)totalWorkDone / (totalEnergySpent + 1));
    printf("==============================================================================\n");

    return 0;
}
