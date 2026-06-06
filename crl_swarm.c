#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define AGENTS 4
#define MAX_TASKS 10
#define SIMULATION_STEPS 15
#define LOW_THRESHOLD 30

typedef struct {
    int id;
    int battery;
    int tasks;
    float willingness; // 0.0 to 1.0 (Q-Learning inspired)
} Agent;

Agent swarm[AGENTS];
int totalWorkDone = 0;
int totalEnergySpent = 0;

void updateBattery(Agent *a) {
    if(a->battery <= 0) return;
    int drain = (a->tasks * 2) + 1;
    a->battery -= drain;
    totalEnergySpent += drain;
    
    // Reward / Penalty based on battery state
    if(a->tasks > 0) {
        if(a->battery > LOW_THRESHOLD) {
            a->willingness += 0.05; // Positive Reinforcement
        } else {
            a->willingness -= 0.10; // Negative Reinforcement (Risk)
        }
    }
    
    if(a->willingness > 1.0) a->willingness = 1.0;
    if(a->willingness < 0.1) a->willingness = 0.1;
    if(a->battery < 0) a->battery = 0;
}

void assignTaskCRL(int step) {
    int winner = -1;
    float maxScore = -1.0;
    
    for(int i = 0; i < AGENTS; i++) {
        if(swarm[i].battery <= 0 || swarm[i].tasks >= MAX_TASKS) continue;
        
        // Probability to participate based on willingness and battery
        float participationScore = swarm[i].willingness * (swarm[i].battery / 100.0);
        
        if(participationScore > maxScore) {
            maxScore = participationScore;
            winner = i;
        }
    }
    
    if(winner != -1) {
        swarm[winner].tasks++;
        totalWorkDone++;
    }
}

int main() {
    srand(time(NULL));
    
    for(int i = 0; i < AGENTS; i++) {
        swarm[i].id = i + 1;
        swarm[i].battery = 100 - (i * 15);
        swarm[i].tasks = 0;
        swarm[i].willingness = 0.5; // Start with neutral learning
    }
    
    printf("--- CRL-Inspired (Learning) Allocation Simulation ---\n");
    
    for(int step = 1; step <= SIMULATION_STEPS; step++) {
        assignTaskCRL(step);
        
        for(int i = 0; i < AGENTS; i++) {
            updateBattery(&swarm[i]);
            printf("A-%d | Bat: %d%% | Tasks: %d | Willingness: %.2f\n", 
                   swarm[i].id, swarm[i].battery, swarm[i].tasks, swarm[i].willingness);
        }
    }
    
    printf("\n--- FINAL RESULTS (CRL) ---\n");
    printf("TOTAL_WORK_DONE: %d\n", totalWorkDone);
    printf("TOTAL_ENERGY_SPENT: %d\n", totalEnergySpent);
    printf("EFFICIENCY: %.2f\n", (float)totalWorkDone / (totalEnergySpent + 1));
    
    return 0;
}
