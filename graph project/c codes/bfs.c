/**
 * V2V Network Threat Propagation Simulator
 * BFS Algorithm - Infection Spread Wave Simulation
 * 
 * This algorithm simulates how malware spreads through the V2V network
 * level by level, starting from an initially compromised vehicle (patient zero).
 * 
 * Authors: mohamed amine el bacha
 * Date: December 2025
 * Course: Graph Algorithms - UM6P
 */

#include "../include/v2v_network.h"

/* ============================================================
 * BFS INFECTION SPREAD WAVE
 * Time Complexity: O(V + E) where V = vertices, E = edges
 * Space Complexity: O(V)
 * ============================================================ */

// Simulates infection spread using BFS - propagates in waves level by level
void bfs_infection_spread(Graph* graph, int patient_zero) {
    // Validate inputs
    if (!graph || patient_zero < 0 || patient_zero >= graph->num_vehicles) {
        fprintf(stderr, "Error: Invalid graph or patient zero\n");
        return;
    }

    // Queue for BFS traversal (simple array-based implementation)
    int queue[MAX_VEHICLES];
    int front = 0, rear = 0;

    // Track visited nodes and their wave (distance) from patient zero
    bool visited[MAX_VEHICLES] = {false};
    int wave_level[MAX_VEHICLES];
    for (int i = 0; i < MAX_VEHICLES; i++) wave_level[i] = -1;

    printf("\n=== BFS Infection from V%d ===\n", patient_zero);

    queue[rear++] = patient_zero;
    visited[patient_zero] = true;
    graph->contamination[patient_zero] = 1;
    wave_level[patient_zero] = 0;

    printf("Wave 0: V%d (patient zero)\n", patient_zero);

    int current_wave = 0;
    bool wave_started = false;

    // BFS traversal - process nodes wave by wave
    while (front < rear) {
        int current = queue[front++];  // Dequeue next vehicle

        // Check if we've moved to a new wave level
        if (wave_level[current] > current_wave) {
            current_wave = wave_level[current];
            wave_started = false;
        }

        // Explore all neighbors of current vehicle
        for (int neighbor = 0; neighbor < graph->num_vehicles; neighbor++) {
            // If connected and not yet visited, infect it
            if (graph->adjacency[current][neighbor] && !visited[neighbor]) {
                visited[neighbor] = true;
                graph->contamination[neighbor] = 1;
                wave_level[neighbor] = wave_level[current] + 1;  // One level deeper
                queue[rear++] = neighbor;  // Enqueue for later processing

                if (wave_level[neighbor] > current_wave && !wave_started) {
                    printf("Wave %d:\n", wave_level[neighbor]);
                    wave_started = true;
                    current_wave = wave_level[neighbor];
                }

                printf("  V%d <- V%d (%dms)\n",
                       neighbor, current, graph->weights[current][neighbor]);
            }
        }
    }
    
    printf("\nTotal waves: %d, Infected: %d/%d\n",
           current_wave + 1, count_infected(graph), graph->num_vehicles);
}

// Returns wave level for each vehicle (distance from patient zero)
void get_infection_waves(Graph* graph, int patient_zero, int* levels) {
    // Validate parameters
    if (!graph || patient_zero < 0 || patient_zero >= graph->num_vehicles || !levels) {
        return;
    }

    // Initialize all levels to -1 (unreachable)
    for (int i = 0; i < graph->num_vehicles; i++) {
        levels[i] = -1;
    }

    // Setup BFS
    int queue[MAX_VEHICLES];
    int front = 0, rear = 0;
    bool visited[MAX_VEHICLES] = {false};

    // Start from patient zero
    queue[rear++] = patient_zero;
    visited[patient_zero] = true;
    levels[patient_zero] = 0;

    // BFS to calculate distances
    while (front < rear) {
        int current = queue[front++];

        // Process all neighbors
        for (int neighbor = 0; neighbor < graph->num_vehicles; neighbor++) {
            if (graph->adjacency[current][neighbor] && !visited[neighbor]) {
                visited[neighbor] = true;
                levels[neighbor] = levels[current] + 1;  // One hop further
                queue[rear++] = neighbor;
            }
        }
    }
}

// Displays infection wave levels grouped by distance from patient zero
void display_infection_waves(Graph* graph, int patient_zero) {
    int levels[MAX_VEHICLES];
    get_infection_waves(graph, patient_zero, levels);

    printf("\n=== INFECTION WAVE LEVELS FROM VEHICLE %d ===\n", patient_zero);

    // Find maximum wave level reached
    int max_level = 0;
    for (int i = 0; i < graph->num_vehicles; i++) {
        if (levels[i] > max_level) max_level = levels[i];
    }

    // Display vehicles grouped by wave
    for (int wave = 0; wave <= max_level; wave++) {
        printf("Wave %d: ", wave);
        bool first = true;
        for (int i = 0; i < graph->num_vehicles; i++) {
            if (levels[i] == wave) {
                if (!first) printf(", ");
                printf("V%d", i);
                first = false;
            }
        }
        printf("\n");
    }

    // Show vehicles that couldn't be reached
    printf("Unreachable: ");
    bool first = true;
    for (int i = 0; i < graph->num_vehicles; i++) {
        if (levels[i] == -1) {
            if (!first) printf(", ");
            printf("V%d", i);
            first = false;
        }
    }
    printf("\n");
}
