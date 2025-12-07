/**
 * V2V Network Threat Propagation Simulator
 * Header file containing all data structures and function declarations
 *
 * Authors: mohamed amine el bacha
 * Date: December 2025
 * Course: Graph Algorithms - UM6P
 */

#ifndef V2V_NETWORK_H
#define V2V_NETWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_VEHICLES 100 // maximum number of vehicles a graph can hold
#define MAX_INFO_LENGTH 256 // maximum length of the car information
#define INF INT_MAX // represent the infinity for the Dijkstra algorithm

/* ============================================================
 * DATA STRUCTURES
 * ============================================================ */

/**
 * Vehicle Node Structure
 * Represents a single vehicle in the V2V network
 * Each node represents a vehicle with sensitive information
 */
typedef struct Vehicle {
    int id;                          // Unique vehicle identifier
    char info[MAX_INFO_LENGTH];      // Sensitive vehicle information (plate, GPS, owner)
    struct Vehicle* next;            // Pointer to next vehicle (linked list)
} Vehicle;

/**
 * Graph Structure
 * Represents the entire V2V communication network
 */
typedef struct Graph {
    int num_vehicles;                          // Total number of vehicles
    Vehicle* vehicle_list;                     // Linked list of all vehicles, (it represents how the vehicles are stored in our memory)
    int adjacency[MAX_VEHICLES][MAX_VEHICLES]; // Adjacency matrix (0/1 for connections)
    int weights[MAX_VEHICLES][MAX_VEHICLES];   // Weight matrix (propagation time), it's more suitable for Dijkstra
    int contamination[MAX_VEHICLES];           // Contamination status: 0=safe, 1=infected
} Graph;

/**
 * Priority Queue Node for Dijkstra's Algorithm
 */
typedef struct PQNode {
    int vertex;
    int distance;
} PQNode;

/**
 * Priority Queue Structure for the Dijkstra algorithm using the min-heap implementation
 */
typedef struct PriorityQueue {
    PQNode* nodes;
    int size;
    int capacity;
} PriorityQueue;

/**
 * Edge Structure for MST algorithms
 */
typedef struct Edge {
    int src;
    int dest;
    int weight;
} Edge;

/* ============================================================
 * GRAPH INITIALIZATION AND MANAGEMENT
 * ============================================================ */

/**
 * Initialize a new graph with a specified number of vehicles
 * @param num_vehicles Number of vehicles in the network
 * @return Pointer to newly created graph
 */
Graph* create_graph(int num_vehicles);

/**
 * Add a vehicle to the network
 * @param graph Pointer to the graph
 * @param id Vehicle ID
 * @param info Vehicle sensitive information
 */
void add_vehicle(Graph* graph, int id, const char* info);

/**
 * Add a bidirectional connection between two vehicles
 * @param graph Pointer to the graph
 * @param src Source vehicle ID
 * @param dest Destination vehicle ID
 * @param weight Edge weight (propagation time)
 */
void add_connection(Graph* graph, int src, int dest, int weight);

/**
 * Free all memory allocated for the graph
 * @param graph Pointer to the graph
 */
void free_graph(Graph* graph);

/* ============================================================
 * DATA PROTECTION FUNCTIONS
 * ============================================================ */

/**
 * Data protection function
 * Get vehicle information (PROTECTED - only if not infected)
 * Returns info only if vehicle is NOT compromised
 * @param graph Pointer to the graph
 * @param vehicle_id Vehicle ID
 * @return Vehicle info if safe, access denied message if infected
 */
const char* get_vehicle_info_safe(Graph* graph, int vehicle_id);

/**
 * Steal vehicle information (ATTACKER VIEW - only if infected)
 * Returns info only if the vehicle IS compromised
 * @param graph Pointer to the graph
 * @param vehicle_id Vehicle ID
 * @return Vehicle info if infected, not accessible message if safe
 */
const char* steal_vehicle_info(Graph* graph, int vehicle_id);

/**
 * Display all vehicles with their protection status
 * @param graph Pointer to the graph
 */
void display_all_vehicles(Graph* graph);

/* ============================================================
 * ALGORITHM 1: BFS - INFECTION SPREAD WAVE
 * ============================================================ */

/**
 * Simulate infection spread from patient zero using BFS
 * Propagates infection level by level through the network
 * @param graph Pointer to the graph
 * @param patient_zero Initial infected vehicle ID
 */
void bfs_infection_spread(Graph* graph, int patient_zero);

/**
 * Get the infection wave level for each vehicle
 * @param graph Pointer to the graph
 * @param patient_zero Initial infected vehicle ID
 * @param levels Array to store wave levels (-1 if not reached)
 */
void get_infection_waves(Graph* graph, int patient_zero, int* levels);

/* ============================================================
 * ALGORITHM 2: DIJKSTRA - FASTEST PROPAGATION PATH
 * ============================================================ */

/**
 * Find the fastest propagation path from source to all vehicles
 * @param graph Pointer to the graph
 * @param source Source vehicle ID
 * @param distances Array to store shortest distances
 * @param predecessors Array to store path predecessors
 */
void dijkstra(Graph* graph, int source, int* distances, int* predecessors);

/**
 * Find and display the fastest path to a specific target
 * @param graph Pointer to the graph
 * @param source Source vehicle ID
 * @param target Target vehicle ID
 */
void find_fastest_path(Graph* graph, int source, int target);

/**
 * Propagate infection along the fastest path
 * @param graph Pointer to the graph
 * @param source Source vehicle ID
 * @param target Target vehicle ID
 */
void propagate_along_path(Graph* graph, int source, int target);

/* ============================================================
 * ALGORITHM 3: PRIM'S MST - PROPAGATION BACKBONE
 * ============================================================ */

/**
 * Find the Minimum Spanning Tree using Prim's algorithm
 * Identifies the critical propagation backbone
 * @param graph Pointer to the graph
 * @param mst_edges Array to store MST edges
 * @return Number of edges in MST
 */
int prim_mst(Graph* graph, Edge* mst_edges);

/**
 * Display the propagation backbone (MST)
 * @param mst_edges Array of MST edges
 * @param num_edges Number of edges
 */
void display_backbone(Edge* mst_edges, int num_edges);

/**
 * Calculate the total weight of the MST
 * @param mst_edges Array of MST edges
 * @param num_edges Number of edges
 * @return Total weight
 */
int calculate_mst_weight(Edge* mst_edges, int num_edges);

/* ============================================================
 * ALGORITHM 4: DFS - CYCLE DETECTION
 * ============================================================ */

/**
 * Detect cycles in the network using DFS
 * Identifies problematic propagation loops
 * @param graph Pointer to the graph
 * @return true if cycle exists, false otherwise
 */
bool detect_cycles(Graph* graph);

/**
 * DFS helper function for cycle detection
 * @param graph Pointer to the graph
 * @param vertex Current vertex
 * @param visited Array tracking visited vertices
 * @param rec_stack Recursion stack for cycle detection
 * @param parent Parent vertex
 * @return true if cycle found, false otherwise
 */
bool dfs_cycle_util(Graph* graph, int vertex, bool* visited, bool* rec_stack, int parent);

/**
 * Find and display all cycles in the network
 * @param graph Pointer to the graph
 */
void find_all_cycles(Graph* graph);

/* ============================================================
 * UTILITY FUNCTIONS
 * ============================================================ */

/**
 * Print the adjacency matrix
 * @param graph Pointer to the graph
 */
void print_adjacency_matrix(Graph* graph);

/**
 * Print the weight matrix
 * @param graph Pointer to the graph
 */
void print_weight_matrix(Graph* graph);

/**
 * Print the contamination status of all vehicles
 * @param graph Pointer to the graph
 */
void print_contamination_status(Graph* graph);

/**
 * Reset all vehicles to a safe (uninfected) state
 * @param graph Pointer to the graph
 */
void reset_contamination(Graph* graph);

/**
 * Count the number of infected vehicles
 * @param graph Pointer to the graph
 * @return Number of infected vehicles
 */
int count_infected(Graph* graph);

/**
 * Display simulation statistics
 * @param graph Pointer to the graph
 */
void display_statistics(Graph* graph);

/* ============================================================
 * PRIORITY QUEUE FUNCTIONS (for Dijkstra)
 * ============================================================ */

PriorityQueue* create_priority_queue(int capacity);
void pq_insert(PriorityQueue* pq, int vertex, int distance);
PQNode pq_extract_min(PriorityQueue* pq);
bool pq_is_empty(PriorityQueue* pq);
void pq_decrease_key(PriorityQueue* pq, int vertex, int distance);
void free_priority_queue(PriorityQueue* pq);

#endif // V2V_NETWORK_H
