#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define AGENTS 4
#define MAX_TASKS 10
#define SIMULATION_STEPS 15
#define MAP_SIZE 100

typedef struct {
    int id;
    int x, y;
    int battery;
    int tasks;
    float energyEfficiency;
} Agent;

typedef struct {
    int x, y;
} Task;

Agent swarm[AGENTS];
int totalWorkDone = 0;
int totalEnergySpent = 0;

float calculateDistance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

void updateBattery(Agent *a) {
    if(a->battery <= 0) return;
    
    // Drain = (Current Tasks * 2) + idle drain (1)
    int drain = (a->tasks * 2) + 1;
    a->battery -= drain;
    totalEnergySpent += drain;
    
    if(a->battery < 0) a->battery = 0;
}

// Distributed Voronoi Partitioning (Weighted by Battery)
void assignTaskVoronoi(int step) {
    Task t;
    t.x = rand() % MAP_SIZE;
    t.y = rand() % MAP_SIZE;
    
    int winner = -1;
    float minWeightedDist = 1e9;
    
    printf("\n--- Task #%d at (%d, %d) ---\n", step, t.x, t.y);
    
    for(int i = 0; i < AGENTS; i++) {
        if(swarm[i].battery <= 0 || swarm[i].tasks >= MAX_TASKS) continue;
        
        float dist = calculateDistance(swarm[i].x, swarm[i].y, t.x, t.y);
        
        // Voronoi Weighting: Stronger agents have "larger" cells
        // Effective Distance = True Distance / Battery Percentage
        float batteryFactor = (swarm[i].battery / 100.0);
        float weightedDist = dist / (batteryFactor + 0.1); 
        
        if(weightedDist < minWeightedDist) {
            minWeightedDist = weightedDist;
            winner = i;
        }
    }
    
    if(winner != -1) {
        swarm[winner].tasks++;
        totalWorkDone++;
        // Move agent to task location (simulating movement)
        swarm[winner].x = t.x;
        swarm[winner].y = t.y;
        printf("Assigned to Agent %d (Weighted Dist: %.2f)\n", swarm[winner].id, minWeightedDist);
    } else {
        printf("No active agent in range!\n");
    }
}

int main() {
    srand(time(NULL));
    
    // Initialize Agents with random positions
    for(int i = 0; i < AGENTS; i++) {
        swarm[i].id = i + 1;
        swarm[i].x = rand() % MAP_SIZE;
        swarm[i].y = rand() % MAP_SIZE;
        swarm[i].battery = 100 - (i * 10);
        swarm[i].tasks = 0;
    }
    
    printf("--- Voronoi-Based Allocation Simulation ---\n");
    
    for(int step = 1; step <= SIMULATION_STEPS; step++) {
        printf("\nStep %d:\n", step);
        assignTaskVoronoi(step);
        
        for(int i = 0; i < AGENTS; i++) {
            updateBattery(&swarm[i]);
            printf("A-%d | (%d,%d) | Bat: %d%% | Tasks: %d\n", 
                   swarm[i].id, swarm[i].x, swarm[i].y, swarm[i].battery, swarm[i].tasks);
        }
    }
    
    printf("\n--- FINAL RESULTS (Voronoi) ---\n");
    printf("TOTAL_WORK_DONE: %d\n", totalWorkDone);
    printf("TOTAL_ENERGY_SPENT: %d\n", totalEnergySpent);
    printf("EFFICIENCY: %.2f\n", (float)totalWorkDone / (totalEnergySpent + 1));
    
    return 0;
}
