/**
 * V2V Network Threat Propagation Simulator
 * DFS Algorithm - Cycle Detection
 * 
 * This algorithm detects cycles in the V2V network. Cycles are problematic
 * because they can cause infinite propagation loops and make it harder
 * to contain an infection.
 * 
 * Authors: mohamed amine el bacha
 * Date: December 2025
 * Course: Graph Algorithms - UM6P
 */

#include "../include/v2v_network.h"

/* ============================================================
 * DFS CYCLE DETECTION
 * Time Complexity: O(V + E)
 * Space Complexity: O(V)
 * ============================================================ */

// Global variables for cycle tracking
static int cycle_path[MAX_VEHICLES];
static int cycle_length = 0;
static bool cycle_found = false;

// DFS helper function for cycle detection using recursion stack
bool dfs_cycle_util(Graph* graph, int vertex, bool* visited, bool* rec_stack, int parent) {
    visited[vertex] = true;
    rec_stack[vertex] = true;  // Add to recursion stack

    // Explore all neighbors
    for (int neighbor = 0; neighbor < graph->num_vehicles; neighbor++) {
        if (graph->adjacency[vertex][neighbor]) {
            // Skip the edge we came from (for undirected graphs)
            if (neighbor == parent) continue;

            if (!visited[neighbor]) {
                // Recursively visit unvisited neighbor
                if (dfs_cycle_util(graph, neighbor, visited, rec_stack, vertex)) {
                    return true;
                }
            } else if (rec_stack[neighbor]) {
                // Neighbor is in recursion stack - cycle detected!
                return true;
            }
        }
    }

    rec_stack[vertex] = false;  // Remove from recursion stack
    return false;
}

// Detects if any cycle exists in the graph
bool detect_cycles(Graph* graph) {
    if (!graph) return false;

    bool visited[MAX_VEHICLES] = {false};
    bool rec_stack[MAX_VEHICLES] = {false};  // Tracks current recursion path

    // Check all connected components
    for (int i = 0; i < graph->num_vehicles; i++) {
        if (!visited[i]) {
            if (dfs_cycle_util(graph, i, visited, rec_stack, -1)) {
                return true;  // Cycle found
            }
        }
    }

    return false;  // No cycles
}

// Finds and records a cycle starting from a specific vertex
static bool find_cycle_from(Graph* graph, int start, int current, bool* visited,
                           int* path, int path_len, int parent) {
    visited[current] = true;
    path[path_len] = current;  // Add current to path

    // Explore all neighbors
    for (int neighbor = 0; neighbor < graph->num_vehicles; neighbor++) {
        if (graph->adjacency[current][neighbor]) {
            if (neighbor == parent) continue;  // Skip parent edge

            // Found cycle back to start
            if (neighbor == start && path_len >= 2) {
                cycle_length = path_len + 1;
                for (int i = 0; i <= path_len; i++) {
                    cycle_path[i] = path[i];
                }
                return true;
            }

            // Continue DFS on unvisited neighbor
            if (!visited[neighbor]) {
                if (find_cycle_from(graph, start, neighbor, visited, path, path_len + 1, current)) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Finds and displays all cycles in the network
void find_all_cycles(Graph* graph) {
    if (!graph) return;

    printf("\n=== DFS Cycle Detection ===\n");

    bool has_cycles = detect_cycles(graph);

    if (!has_cycles) {
        printf("No cycles found (tree/forest)\n");
        return;
    }

    printf("Cycles found:\n");

    int cycles_found = 0;
    bool global_visited[MAX_VEHICLES] = {false};

    // Try to find a cycle starting from each vertex
    for (int start = 0; start < graph->num_vehicles; start++) {
        bool visited[MAX_VEHICLES] = {false};
        int path[MAX_VEHICLES];

        cycle_found = false;
        cycle_length = 0;

        // Look for cycle from this starting vertex
        if (find_cycle_from(graph, start, start, visited, path, 0, -1)) {
            cycles_found++;

            printf("%d. ", cycles_found);
            for (int i = 0; i < cycle_length; i++) {
                printf("V%d%s", cycle_path[i], (i < cycle_length - 1) ? "->" : "");
            }
            printf("->V%d", cycle_path[0]);

            int cycle_weight = 0;
            for (int i = 0; i < cycle_length - 1; i++) {
                cycle_weight += graph->weights[cycle_path[i]][cycle_path[i+1]];
            }
            cycle_weight += graph->weights[cycle_path[cycle_length-1]][cycle_path[0]];

            printf(" (weight:%d, len:%d)\n", cycle_weight, cycle_length);

            global_visited[start] = true;
        }

        if (cycles_found >= 5) {
            printf("... (first 5 shown)\n");
            break;
        }
    }
}

// Performs iterative DFS traversal and displays visit order
void dfs_traversal(Graph* graph, int start) {
    if (!graph || start < 0 || start >= graph->num_vehicles) return;

    bool visited[MAX_VEHICLES] = {false};
    int stack[MAX_VEHICLES];
    int top = -1;

    printf("\n=== DFS TRAVERSAL FROM VEHICLE %d ===\n", start);
    printf("Order: ");

    // Initialize stack with starting vertex
    stack[++top] = start;

    // Iterative DFS using explicit stack
    while (top >= 0) {
        int current = stack[top--];  // Pop from stack

        if (!visited[current]) {
            visited[current] = true;
            printf("V%d ", current);

            // Push unvisited neighbors (reverse order for consistent output)
            for (int i = graph->num_vehicles - 1; i >= 0; i--) {
                if (graph->adjacency[current][i] && !visited[i]) {
                    stack[++top] = i;
                }
            }
        }
    }
    printf("\n");
}
