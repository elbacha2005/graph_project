/**
 * V2V Network Threat Propagation Simulator
 * Main Program
 * 
 * Authors: mohamed amine el bacha
 * Date: December 2025
 * Course: Graph Algorithms - UM6P
 */

#include "../include/v2v_network.h"

/* ============================================================
 * NETWORK CREATION
 * ============================================================ */

// Creates a demo V2V network with 12 vehicles and 20 connections
Graph* create_demo_network() {
    printf("\n=== V2V Network Simulator - Initializing ===\n\n");

    // Create network with 12 vehicles
    Graph* graph = create_graph(12);

    /* Add vehicles with sensitive information */
    add_vehicle(graph, 0, "Plate:ABC-123|Owner:John|GPS:33.5N,7.6W");
    add_vehicle(graph, 1, "Plate:XYZ-789|Owner:Alice|GPS:33.6N,7.5W");
    add_vehicle(graph, 2, "Plate:DEF-456|Owner:Bob|GPS:33.4N,7.7W");
    add_vehicle(graph, 3, "Plate:GHI-321|Owner:Carol|GPS:33.7N,7.4W");
    add_vehicle(graph, 4, "Plate:JKL-654|Owner:David|GPS:33.3N,7.8W");
    add_vehicle(graph, 5, "Plate:MNO-987|Owner:Eve|GPS:33.8N,7.3W");
    add_vehicle(graph, 6, "Plate:PQR-147|Owner:Frank|GPS:33.2N,7.9W");
    add_vehicle(graph, 7, "Plate:STU-258|Owner:Grace|GPS:33.9N,7.2W");
    add_vehicle(graph, 8, "Plate:VWX-369|Owner:Henry|GPS:33.45N,7.65W");
    add_vehicle(graph, 9, "Plate:YZA-741|Owner:Iris|GPS:33.55N,7.55W");
    add_vehicle(graph, 10, "Plate:BCD-852|Owner:Jack|GPS:33.65N,7.45W");
    add_vehicle(graph, 11, "Plate:EFG-963|Owner:Kate|GPS:33.75N,7.35W");

    /* Add connections with weights (propagation time in ms) */
    // Core network connections
    add_connection(graph, 0, 1, 10);
    add_connection(graph, 0, 2, 15);
    add_connection(graph, 1, 2, 12);
    add_connection(graph, 1, 3, 8);
    add_connection(graph, 2, 4, 20);
    add_connection(graph, 3, 4, 14);
    add_connection(graph, 3, 5, 9);
    add_connection(graph, 4, 6, 11);
    add_connection(graph, 5, 7, 7);
    add_connection(graph, 6, 7, 13);

    // Additional connections for complexity
    add_connection(graph, 0, 8, 18);
    add_connection(graph, 2, 8, 16);
    add_connection(graph, 1, 9, 11);
    add_connection(graph, 3, 9, 10);
    add_connection(graph, 5, 10, 8);
    add_connection(graph, 7, 10, 12);
    add_connection(graph, 9, 10, 14);
    add_connection(graph, 4, 11, 17);
    add_connection(graph, 6, 11, 9);
    add_connection(graph, 10, 11, 6);

    printf("Network: %d vehicles, 20 connections (mesh topology with cycles)\n", graph->num_vehicles);
    printf("Edge weights = propagation time (ms)\n\n");
    return graph;
}

/* ============================================================
 * DFS STEALTH PROPAGATION HELPER
 * ============================================================ */

// Recursive DFS to propagate infection deep into the network
void dfs_stealth_propagate(Graph* graph, int vertex, int* visited, int* order, int* count) {
    // Mark as visited and infected
    visited[vertex] = 1;
    graph->contamination[vertex] = 1;
    order[*count] = vertex;
    (*count)++;

    // Display infection step
    printf("Step %d: Infecting V%d\n", *count, vertex);
    printf("        Data stolen: %s\n", steal_vehicle_info(graph, vertex));

    // Recursively infect all unvisited neighbors (go deep first)
    for (int i = 0; i < graph->num_vehicles; i++) {
        if (graph->adjacency[vertex][i] && !visited[i]) {
            printf("        Moving through edge V%d -- V%d (weight: %d ms)\n",
                   vertex, i, graph->weights[vertex][i]);
            dfs_stealth_propagate(graph, i, visited, order, count);
        }
    }
}

/* ============================================================
 * ATTACK SCENARIOS
 * ============================================================ */

// Scenario 1: Worm attack using BFS - spreads in waves to all neighbors
void run_scenario_worm(Graph* graph) {
    int patient_zero;

    printf("\n=== SCENARIO 1: WORM ATTACK (BFS) ===\n");
    printf("Infects all neighbors simultaneously in waves\n\n");

    printf("Enter patient zero (0-%d): ", graph->num_vehicles - 1);
    scanf("%d", &patient_zero);

    if (patient_zero < 0 || patient_zero >= graph->num_vehicles) {
        printf("Invalid. Using V0.\n");
        patient_zero = 0;
    }

    reset_contamination(graph);
    bfs_infection_spread(graph, patient_zero);
    printf("\nInfected: %d/%d vehicles\n", count_infected(graph), graph->num_vehicles);
}

// Scenario 2: Targeted attack using Dijkstra - follows optimal path to specific target
void run_scenario_targeted(Graph* graph) {
    int source, target;

    printf("\n=== SCENARIO 2: TARGETED ATTACK (Dijkstra) ===\n");
    printf("Follows fastest path to target\n\n");

    printf("Source (0-%d): ", graph->num_vehicles - 1);
    scanf("%d", &source);
    printf("Target (0-%d): ", graph->num_vehicles - 1);
    scanf("%d", &target);

    if (source < 0 || source >= graph->num_vehicles) source = 0;
    if (target < 0 || target >= graph->num_vehicles) target = graph->num_vehicles - 1;

    reset_contamination(graph);
    find_fastest_path(graph, source, target);

    reset_contamination(graph);
    propagate_along_path(graph, source, target);
    printf("\nInfected: %d/%d vehicles\n", count_infected(graph), graph->num_vehicles);
}

// Scenario 3: Stealth attack using DFS - goes deep before spreading wide
void run_scenario_stealth(Graph* graph) {
    int start;
    int visited[MAX_VEHICLES] = {0};
    int order[MAX_VEHICLES];
    int count = 0;

    printf("\n=== SCENARIO 3: STEALTH ATTACK (DFS) ===\n");
    printf("Goes deep before spreading wide\n\n");

    printf("Start (0-%d): ", graph->num_vehicles - 1);
    scanf("%d", &start);

    if (start < 0 || start >= graph->num_vehicles) {
        start = 0;
    }

    reset_contamination(graph);
    dfs_stealth_propagate(graph, start, visited, order, &count);

    printf("\nPath: ");
    for (int i = 0; i < count; i++) {
        printf("V%d%s", order[i], (i < count - 1) ? " -> " : "\n");
    }
    printf("Infected: %d/%d vehicles\n", count_infected(graph), graph->num_vehicles);
}

// Compare all three attack scenarios side by side
void run_scenario_comparison(Graph* graph) {
    int patient_zero = 0;
    int target = graph->num_vehicles - 1;
    int worm_infected, targeted_infected, stealth_infected;
    int visited[MAX_VEHICLES];
    int order[MAX_VEHICLES];
    int count;

    printf("\n=== SCENARIO COMPARISON ===\n");
    printf("Patient Zero: V0, Target: V%d\n\n", target);

    printf("BFS Worm: ");
    reset_contamination(graph);
    bfs_infection_spread(graph, patient_zero);
    worm_infected = count_infected(graph);

    printf("\nDijkstra Targeted: ");
    reset_contamination(graph);
    find_fastest_path(graph, patient_zero, target);
    propagate_along_path(graph, patient_zero, target);
    targeted_infected = count_infected(graph);

    printf("\nDFS Stealth: ");
    reset_contamination(graph);
    for (int i = 0; i < MAX_VEHICLES; i++) visited[i] = 0;
    count = 0;
    dfs_stealth_propagate(graph, patient_zero, visited, order, &count);
    stealth_infected = count_infected(graph);

    printf("\n\nResults:\n");
    printf("BFS:      %2d/%d infected (wave)\n", worm_infected, graph->num_vehicles);
    printf("Dijkstra: %2d/%d infected (path)\n", targeted_infected, graph->num_vehicles);
    printf("DFS:      %2d/%d infected (deep)\n", stealth_infected, graph->num_vehicles);
}

/* ============================================================
 * SCENARIOS MENU
 * ============================================================ */

void display_scenarios_menu() {
    printf("\n=== ATTACK SCENARIOS ===\n");
    printf("1. Worm Attack (BFS)\n");
    printf("2. Targeted Attack (Dijkstra)\n");
    printf("3. Stealth Attack (DFS)\n");
    printf("4. Compare All\n");
    printf("0. Back\n");
    printf("Choice: ");
}

// Handle scenario menu interaction
void run_scenarios_menu(Graph* graph) {
    int choice;

    do {
        display_scenarios_menu();
        scanf("%d", &choice);

        // Execute selected scenario
        switch (choice) {
            case 1:
                run_scenario_worm(graph);
                break;
            case 2:
                run_scenario_targeted(graph);
                break;
            case 3:
                run_scenario_stealth(graph);
                break;
            case 4:
                run_scenario_comparison(graph);
                break;
            case 0:
                printf("Returning to main menu...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

        if (choice >= 1 && choice <= 4) {
            printf("\n");
            getchar();
            getchar();
        }

    } while (choice != 0);
}

/* ============================================================
 * MAIN MENU
 * ============================================================ */

void display_main_menu() {
    printf("\n=== MAIN MENU ===\n");
    printf(" 1. Network Status\n");
    printf(" 2. Adjacency Matrix\n");
    printf(" 3. Weight Matrix\n");
    printf(" 4. BFS Infection\n");
    printf(" 5. Fastest Path (Dijkstra)\n");
    printf(" 6. Backbone (Prim MST)\n");
    printf(" 7. Detect Cycles (DFS)\n");
    printf(" 8. Reset\n");
    printf(" 9. Statistics\n");
    printf("10. Attack Scenarios\n");
    printf(" 0. Exit\n");
    printf("Choice: ");
}

/* ============================================================
 * MAIN FUNCTION
 * ============================================================ */

int main() {
    // Initialize demo network
    Graph* graph = create_demo_network();
    int choice, src, dest;

    // Main menu loop
    do {
        display_main_menu();
        scanf("%d", &choice);

        // Handle user choice
        switch (choice) {
            case 1:  // Display network status
                display_all_vehicles(graph);
                break;
            case 2:  // Show adjacency matrix
                print_adjacency_matrix(graph);
                break;
            case 3:  // Show weight matrix
                print_weight_matrix(graph);
                break;
            case 4:  // Run BFS infection
                printf("Enter patient zero (0-%d): ", graph->num_vehicles - 1);
                scanf("%d", &src);
                reset_contamination(graph);
                bfs_infection_spread(graph, src);
                break;
            case 5:  // Find fastest path (Dijkstra)
                printf("Enter source: ");
                scanf("%d", &src);
                printf("Enter target: ");
                scanf("%d", &dest);
                find_fastest_path(graph, src, dest);
                break;
            case 6:  // Analyze backbone (Prim MST)
                {
                    Edge mst_edges[MAX_VEHICLES];
                    int num_edges = prim_mst(graph, mst_edges);
                    display_backbone(mst_edges, num_edges);
                    printf("MST weight: %d ms\n", calculate_mst_weight(mst_edges, num_edges));
                }
                break;
            case 7:  // Detect cycles (DFS)
                find_all_cycles(graph);
                break;
            case 8:  // Reset contamination
                reset_contamination(graph);
                break;
            case 9:  // Display statistics
                display_statistics(graph);
                break;
            case 10:  // Attack scenarios submenu
                run_scenarios_menu(graph);
                break;
            case 0:  // Exit
                printf("\nExiting.\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 0);

    // Cleanup
    free_graph(graph);
    return 0;
}
