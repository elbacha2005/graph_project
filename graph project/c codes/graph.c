/**
 * V2V Network Threat Propagation Simulator
 * Implementation file - Graph management and data protection
 *
 * Authors: mohamed amine el bacha
 * Date: December 2025
 * Course: Graph Algorithms - UM6P
 */

#include "../include/v2v_network.h"
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
/* ============================================================
 * GRAPH INITIALIZATION AND MANAGEMENT
 * ============================================================ */

// Creates and initializes a new graph with specified number of vehicles
Graph *create_graph(int num_vehicles)
{
    // Validate vehicle count
    if (num_vehicles > MAX_VEHICLES)
    {
        fprintf(stderr, "Error: Maximum vehicles exceeded (%d)\n", MAX_VEHICLES);
        return NULL;
    }

    // Allocate memory for graph structure
    Graph *graph = (Graph *)malloc(sizeof(Graph));
    if (!graph)
    {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return NULL;
    }

    // Initialize graph properties
    graph->num_vehicles = num_vehicles;
    graph->vehicle_list = NULL;

    // Initialize all matrices
    for (int i = 0; i < MAX_VEHICLES; i++)
    {
        graph->contamination[i] = 0; // All vehicles start safe
        for (int j = 0; j < MAX_VEHICLES; j++)
        {
            graph->adjacency[i][j] = 0;                // No connections initially
            graph->weights[i][j] = (i == j) ? 0 : INF; // Diagonal is 0, rest infinity
        }
    }

    return graph;
}

// Adds a vehicle with its sensitive information to the network
void add_vehicle(Graph *graph, int id, const char *info)
{
    // Validate parameters
    if (!graph || id < 0 || id >= graph->num_vehicles)
    {
        fprintf(stderr, "Error: Invalid graph or vehicle ID\n");
        return;
    }

    // Allocate memory for new vehicle node
    Vehicle *new_vehicle = (Vehicle *)malloc(sizeof(Vehicle));
    if (!new_vehicle)
    {
        fprintf(stderr, "Error: Memory allocation failed\n");
        return;
    }

    // Initialize vehicle data
    new_vehicle->id = id;
    strncpy(new_vehicle->info, info, MAX_INFO_LENGTH - 1);
    new_vehicle->info[MAX_INFO_LENGTH - 1] = '\0'; // Ensure null termination

    // Insert at head of linked list
    new_vehicle->next = graph->vehicle_list;
    graph->vehicle_list = new_vehicle;
}

// Adds a bidirectional connection between two vehicles with given weight
void add_connection(Graph *graph, int src, int dest, int weight)
{
    // Validate parameters
    if (!graph || src < 0 || dest < 0 ||
        src >= graph->num_vehicles || dest >= graph->num_vehicles)
    {
        fprintf(stderr, "Error: Invalid connection parameters\n");
        return;
    }

    // Create bidirectional edge (V2V communication is two-way)
    graph->adjacency[src][dest] = 1;
    graph->adjacency[dest][src] = 1;
    graph->weights[src][dest] = weight;
    graph->weights[dest][src] = weight;
}

// Frees all memory allocated for the graph and its vehicles
void free_graph(Graph *graph)
{
    if (!graph)
        return;

    // Free all vehicle nodes in the linked list
    Vehicle *current = graph->vehicle_list;
    while (current)
    {
        Vehicle *temp = current;
        current = current->next;
        free(temp);
    }

    // Free the graph structure itself
    free(graph);
}

/* ============================================================
 * DATA PROTECTION FUNCTIONS
 * ============================================================ */

// Static buffers for returning messages
static char protected_msg[] = "[ACCESS DENIED - Vehicle data protected]";
static char not_infected_msg[] = "[Vehicle not infected - Cannot steal data]";

// Returns vehicle info only if vehicle is NOT infected (owner's perspective)
const char *get_vehicle_info_safe(Graph *graph, int vehicle_id)
{
    // Validate parameters
    if (!graph || vehicle_id < 0 || vehicle_id >= graph->num_vehicles)
    {
        return "[Invalid vehicle ID]";
    }

    // If infected, owner cannot access their own data
    if (graph->contamination[vehicle_id] == 1)
    {
        return protected_msg;
    }

    // Vehicle is safe - find and return info
    Vehicle *current = graph->vehicle_list;
    while (current)
    {
        if (current->id == vehicle_id)
        {
            return current->info;
        }
        current = current->next;
    }
    return "[Vehicle not found]";
}

// Returns vehicle info only if vehicle IS infected (attacker's perspective)
const char *steal_vehicle_info(Graph *graph, int vehicle_id)
{
    // Validate parameters
    if (!graph || vehicle_id < 0 || vehicle_id >= graph->num_vehicles)
    {
        return "[Invalid vehicle ID]";
    }

    // Can only steal data from compromised vehicles
    if (graph->contamination[vehicle_id] == 0)
    {
        return not_infected_msg;
    }

    // Vehicle is infected - attacker has access to data
    Vehicle *current = graph->vehicle_list;
    while (current)
    {
        if (current->id == vehicle_id)
        {
            return current->info;
        }
        current = current->next;
    }
    return "[Vehicle not found]";
}

// Displays all vehicles with their contamination status and data visibility
void display_all_vehicles(Graph *graph)
{
    if (!graph)
        return;

    printf("\n=== NETWORK STATUS ===\n");
    for (int i = 0; i < graph->num_vehicles; i++)
    {
        const char *status = graph->contamination[i] ? "\x1b[31mINFECTED\x1b[0m" : "\x1b[32mSAFE\x1b[0m";
        printf("V%2d [%s]: ", i, status);
        if (graph->contamination[i])
        {
            printf("[COMPROMISED]\n");
        }
        else
        {
            printf("%s\n", get_vehicle_info_safe(graph, i));
        }
    }
}

/* ============================================================
 * UTILITY FUNCTIONS
 * ============================================================ */

// Displays the adjacency matrix showing all connections (0 = no connection, 1 = connected)
void print_adjacency_matrix(Graph *graph)
{
    if (!graph)
        return;

    printf("\n=== ADJACENCY MATRIX (Connections) ===\n");

    // Print column headers
    printf("    ");
    for (int i = 0; i < graph->num_vehicles; i++)
        printf("%3d ", i);
    printf("\n");

    // Print matrix rows with row labels
    for (int i = 0; i < graph->num_vehicles; i++)
    {
        printf("%3d ", i);
        for (int j = 0; j < graph->num_vehicles; j++)
        {
            printf("%3d ", graph->adjacency[i][j]);
        }
        printf("\n");
    }
}

// Displays the weight matrix showing propagation times between vehicles
void print_weight_matrix(Graph *graph)
{
    if (!graph)
        return;

    printf("\n=== WEIGHT MATRIX (Propagation Time) ===\n");

    // Print column headers
    printf("    ");
    for (int i = 0; i < graph->num_vehicles; i++)
        printf("%4d ", i);
    printf("\n");

    // Print matrix rows with infinity symbol for unreachable nodes
    for (int i = 0; i < graph->num_vehicles; i++)
    {
        printf("%3d ", i);
        for (int j = 0; j < graph->num_vehicles; j++)
        {
            if (graph->weights[i][j] == INF)
                printf("  ∞  ");
            else
                printf("%4d ", graph->weights[i][j]);
        }
        printf("\n");
    }
}

void print_contamination_status(Graph *graph)
{
    if (!graph)
        return;

    printf("\n=== CONTAMINATION STATUS ===\n");
    printf("Vehicle: ");
    for (int i = 0; i < graph->num_vehicles; i++)
        printf("%3d ", i);
    printf("\nStatus:  ");
    for (int i = 0; i < graph->num_vehicles; i++)
    {
        printf("%3d ", graph->contamination[i]);
    }
    printf("\n(0 = Safe, 1 = Infected)\n");
}

// Resets all vehicles to safe (uninfected) state
void reset_contamination(Graph *graph)
{
    if (!graph)
        return;
    for (int i = 0; i < graph->num_vehicles; i++)
    {
        graph->contamination[i] = 0;
    }
}

// Returns the number of currently infected vehicles
int count_infected(Graph *graph)
{
    if (!graph)
        return 0;

    // Count contaminated vehicles
    int count = 0;
    for (int i = 0; i < graph->num_vehicles; i++)
    {
        if (graph->contamination[i] == 1)
            count++;
    }
    return count;
}

// Displays comprehensive network statistics including infection spread
void display_statistics(Graph *graph)
{
    if (!graph)
        return;

    int infected = count_infected(graph);
    int safe = graph->num_vehicles - infected;
    int connections = 0;

    for (int i = 0; i < graph->num_vehicles; i++)
    {
        for (int j = i + 1; j < graph->num_vehicles; j++)
        {
            if (graph->adjacency[i][j])
                connections++;
        }
    }

    printf("\n=== STATISTICS ===\n");
    printf("Vehicles:    %d\n", graph->num_vehicles);
    printf("Connections: %d\n", connections);
    printf("\x1b[31mInfected:    %d (%.1f%%)\n\x1b[0m", infected, (float)infected / graph->num_vehicles * 100);
    printf("\x1b[32mSafe:        %d (%.1f%%)\n\x1b[0m", safe, (float)safe / graph->num_vehicles * 100);
}
