/**
 * V2V Network Threat Propagation Simulator
 * Dijkstra's Algorithm - Fastest Propagation Path
 * 
 * This algorithm finds the shortest/fastest path for malware to propagate
 * from a source vehicle to any target vehicle in the network.
 * 
 * Authors: mohamed amine el bacha
 * Date: December 2025
 * Course: Graph Algorithms - UM6P
 */

#include "../include/v2v_network.h"

/* ============================================================
 * PRIORITY QUEUE IMPLEMENTATION
 * Min-heap-based priority queue for Dijkstra's algorithm
 * ============================================================ */

// Creates a new min-heap priority queue for Dijkstra
PriorityQueue* create_priority_queue(int capacity) {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->nodes = (PQNode*)malloc(capacity * sizeof(PQNode));
    pq->size = 0;
    pq->capacity = capacity;
    return pq;
}

// Swaps two nodes in the priority queue
void swap_nodes(PQNode* a, PQNode* b) {
    PQNode temp = *a;
    *a = *b;
    *b = temp;
}

// Moves a node up the heap to maintain min-heap property
void heapify_up(PriorityQueue* pq, int idx) {
    while (idx > 0) {
        int parent = (idx - 1) / 2;
        // If child has smaller distance, swap with parent
        if (pq->nodes[idx].distance < pq->nodes[parent].distance) {
            swap_nodes(&pq->nodes[idx], &pq->nodes[parent]);
            idx = parent;
        } else {
            break;
        }
    }
}

// Moves a node down the heap to maintain min-heap property
void heapify_down(PriorityQueue* pq, int idx) {
    while (2 * idx + 1 < pq->size) {
        int smallest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        // Find smallest among node and its children
        if (left < pq->size && pq->nodes[left].distance < pq->nodes[smallest].distance)
            smallest = left;
        if (right < pq->size && pq->nodes[right].distance < pq->nodes[smallest].distance)
            smallest = right;

        // Swap if needed and continue down
        if (smallest != idx) {
            swap_nodes(&pq->nodes[idx], &pq->nodes[smallest]);
            idx = smallest;
        } else {
            break;
        }
    }
}

// Inserts a new vertex with distance into the priority queue
void pq_insert(PriorityQueue* pq, int vertex, int distance) {
    if (pq->size >= pq->capacity) return;

    // Add at end and bubble up
    pq->nodes[pq->size].vertex = vertex;
    pq->nodes[pq->size].distance = distance;
    heapify_up(pq, pq->size);
    pq->size++;
}

// Extracts and returns the node with minimum distance
PQNode pq_extract_min(PriorityQueue* pq) {
    PQNode min = pq->nodes[0];  // Root has minimum
    pq->nodes[0] = pq->nodes[--pq->size];  // Replace with last
    heapify_down(pq, 0);  // Restore heap property
    return min;
}

// Checks if priority queue is empty
bool pq_is_empty(PriorityQueue* pq) {
    return pq->size == 0;
}

// Frees memory allocated for priority queue
void free_priority_queue(PriorityQueue* pq) {
    if (pq) {
        free(pq->nodes);
        free(pq);
    }
}

/* ============================================================
 * DIJKSTRA'S ALGORITHM
 * Time Complexity: O((V + E) log V) with priority queue
 * Space Complexity: O(V)
 * ============================================================ */

// Dijkstra's algorithm - finds shortest paths from source to all vertices
void dijkstra(Graph* graph, int source, int* distances, int* predecessors) {
    // Validate parameters
    if (!graph || source < 0 || source >= graph->num_vehicles) {
        fprintf(stderr, "Error: Invalid graph or source\n");
        return;
    }

    bool visited[MAX_VEHICLES] = {false};

    // Initialize all distances to infinity, predecessors to -1
    for (int i = 0; i < graph->num_vehicles; i++) {
        distances[i] = INF;
        predecessors[i] = -1;
    }
    distances[source] = 0;  // Distance to self is 0

    // Create priority queue (min-heap based on distance)
    PriorityQueue* pq = create_priority_queue(graph->num_vehicles * graph->num_vehicles);
    pq_insert(pq, source, 0);

    // Main Dijkstra loop
    while (!pq_is_empty(pq)) {
        PQNode current = pq_extract_min(pq);  // Get closest unvisited vertex
        int u = current.vertex;

        if (visited[u]) continue;  // Skip if already processed
        visited[u] = true;

        // Relax edges to all neighbors
        for (int v = 0; v < graph->num_vehicles; v++) {
            if (graph->adjacency[u][v] && !visited[v]) {
                int new_dist = distances[u] + graph->weights[u][v];

                // If found shorter path, update distance and predecessor
                if (new_dist < distances[v]) {
                    distances[v] = new_dist;
                    predecessors[v] = u;
                    pq_insert(pq, v, new_dist);
                }
            }
        }
    }

    free_priority_queue(pq);
}

// Finds and displays the fastest path between source and target
void find_fastest_path(Graph* graph, int source, int target) {
    // Validate parameters
    if (!graph || source < 0 || target < 0 ||
        source >= graph->num_vehicles || target >= graph->num_vehicles) {
        fprintf(stderr, "Error: Invalid parameters\n");
        return;
    }

    int distances[MAX_VEHICLES];
    int predecessors[MAX_VEHICLES];

    printf("\n=== Dijkstra: V%d -> V%d ===\n", source, target);

    // Run Dijkstra's algorithm
    dijkstra(graph, source, distances, predecessors);

    // Check if target is reachable
    if (distances[target] == INF) {
        printf("No path exists from V%d to V%d\n", source, target);
        return;
    }

    // Reconstruct path by following predecessors backward
    int path[MAX_VEHICLES];
    int path_length = 0;
    int current = target;

    while (current != -1) {
        path[path_length++] = current;
        current = predecessors[current];
    }

    printf("Path: ");
    for (int i = path_length - 1; i >= 0; i--) {
        printf("V%d", path[i]);
        if (i > 0) {
            int from = path[i];
            int to = path[i-1];
            printf("--(%d)-->", graph->weights[from][to]);
        }
    }
    printf("\nTime: %d ms, Hops: %d\n", distances[target], path_length - 1);
}

// Propagates infection along the fastest path from source to target
void propagate_along_path(Graph* graph, int source, int target) {
    // Validate parameters
    if (!graph || source < 0 || target < 0 ||
        source >= graph->num_vehicles || target >= graph->num_vehicles) {
        return;
    }

    int distances[MAX_VEHICLES];
    int predecessors[MAX_VEHICLES];

    // Find fastest path
    dijkstra(graph, source, distances, predecessors);

    // Check if path exists
    if (distances[target] == INF) {
        printf("Cannot propagate: No path exists\n");
        return;
    }

    int path[MAX_VEHICLES];
    int path_length = 0;
    int current = target;

    while (current != -1) {
        path[path_length++] = current;
        current = predecessors[current];
    }

    printf("\n=== Infection Along Path ===\n");
    int cumulative_time = 0;

    for (int i = path_length - 1; i >= 0; i--) {
        int vehicle = path[i];
        graph->contamination[vehicle] = 1;

        if (i == path_length - 1) {
            printf("T+%3d: V%d (source)\n", cumulative_time, vehicle);
        } else {
            int prev = path[i+1];
            cumulative_time += graph->weights[prev][vehicle];
            printf("T+%3d: V%d <- V%d\n", cumulative_time, vehicle, prev);
        }
    }

    printf("Target compromised in %d ms\n", distances[target]);
}
