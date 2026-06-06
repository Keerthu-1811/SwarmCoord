#include <stdio.h>

#define AGENTS 4
#define LOW_THRESHOLD 30
#define MAX_TASKS 10
#define SIMULATION_STEPS 15

#define ALPHA 2
#define BETA 1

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
    if(a->battery < 0)
        a->battery = 0;
}

void broadcastStatus(int i) {
    printf("Agent %d | Battery: %d | Tasks: %d\n",
           swarm[i].id, swarm[i].battery, swarm[i].tasks);
}

int computeBid(int i) {
    if(swarm[i].battery == 0 || swarm[i].tasks >= MAX_TASKS)
        return 10000;
    int bid = ALPHA * swarm[i].tasks + BETA * (100 - swarm[i].battery);
    return bid;
}

void auctionTask() {
    int minBid = 10000;
    int winner = -1;
    int i;

    printf("New Task Announced!\n");

    for(i = 0; i < AGENTS; i++) {
        int bid = computeBid(i);
        printf("Agent %d Bid: %d\n", swarm[i].id, bid);

        if(bid < minBid) {
            minBid = bid;
            winner = i;
        }
    }

    if(winner != -1) {
        swarm[winner].tasks++;
        totalWorkDone++;
        printf("Task assigned to Agent %d\n", swarm[winner].id);
    }
}

int findHighBatteryNeighbor(int self) {
    int maxBattery = swarm[self].battery;
    int index = -1;
    int i;
    for(i = 0; i < AGENTS; i++) {
        if(i != self && swarm[i].battery > maxBattery &&
           swarm[i].battery > 0 && swarm[i].tasks < MAX_TASKS) {
            maxBattery = swarm[i].battery;
            index = i;
        }
    }
    return index;
}

void offloadTask(int from) {
    int to = findHighBatteryNeighbor(from);
    if(to != -1 && swarm[from].tasks > 0) {
        swarm[from].tasks--;
        swarm[to].tasks++;
        printf("Task moved from Agent %d to Agent %d\n",
               swarm[from].id, swarm[to].id);
    }
}

void makeDecision(int i) {
    if(swarm[i].battery == 0)
        return;

    if(swarm[i].battery < LOW_THRESHOLD && swarm[i].tasks > 0) {
        offloadTask(i);
    }
}

void executeTasks(int i) {
    if(swarm[i].battery > 0 && swarm[i].tasks > 0) {
        printf("Agent %d executing %d tasks\n",
               swarm[i].id, swarm[i].tasks);
    }
}

int countAliveAgents() {
    int i, count = 0;
    for(i = 0; i < AGENTS; i++) {
        if(swarm[i].battery > 0)
            count++;
    }
    return count;
}

int main() {

    int i;

    for(i = 0; i < AGENTS; i++) {
        swarm[i].id = i + 1;
        swarm[i].battery = 100 - (i * 10);
        swarm[i].tasks = i + 1;
    }

    int step;
    int aliveAgents;

    for(step = 1; step <= SIMULATION_STEPS; step++) {

        printf("\n--- Simulation Step %d ---\n", step);

        auctionTask();

        for(i = 0; i < AGENTS; i++)
            updateBattery(&swarm[i]);

        for(i = 0; i < AGENTS; i++)
            broadcastStatus(i);

        for(i = 0; i < AGENTS; i++)
            makeDecision(i);

        for(i = 0; i < AGENTS; i++)
            executeTasks(i);

        aliveAgents = countAliveAgents();
        printf("Alive Agents: %d\n", aliveAgents);

        if(aliveAgents == 0) {
            printf("\nSwarm died at step %d\n", step);
            break;
        }
    }

    printf("\n--- FINAL RESULTS (Baseline) ---\n");
    printf("TOTAL_WORK_DONE: %d\n", totalWorkDone);
    printf("TOTAL_ENERGY_SPENT: %d\n", totalEnergySpent);
    printf("EFFICIENCY: %.2f\n", (float)totalWorkDone / (totalEnergySpent + 1));
    return 0;
}