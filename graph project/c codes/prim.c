/**
 * V2V Network Threat Propagation Simulator
 * Prim's Algorithm - Minimum Spanning Tree (Propagation Backbone)
 * 
 * This algorithm identifies the critical infrastructure of the network -
 * the minimum set of connections that can reach all vehicles with
 * minimum total propagation time.
 * 
 * Authors: mohamed amine el bacha
 * Date: December 2025
 * Course: Graph Algorithms - UM6P
 */

#include "../include/v2v_network.h"

/* ============================================================
 * PRIM'S MINIMUM SPANNING TREE ALGORITHM
 * Time Complexity: O(V^2) - can be improved with priority queue
 * Space Complexity: O(V)
 * ============================================================ */

// Prim's MST algorithm - finds minimum spanning tree (critical infrastructure)
int prim_mst(Graph* graph, Edge* mst_edges) {
    // Validate parameters
    if (!graph || !mst_edges) {
        fprintf(stderr, "Error: Invalid parameters\n");
        return 0;
    }

    bool in_mst[MAX_VEHICLES] = {false};  // Tracks vertices included in MST
    int key[MAX_VEHICLES];                // Minimum edge weight to reach each vertex
    int parent[MAX_VEHICLES];             // Parent of each vertex in MST

    // Initialize all keys to infinity, no parents
    for (int i = 0; i < graph->num_vehicles; i++) {
        key[i] = INF;
        parent[i] = -1;
    }

    // Start from vertex 0 (arbitrary choice)
    key[0] = 0;

    int edge_count = 0;

    printf("\n=== Prim's MST ===\n");
    
    // Prim's main loop - add vertices one by one
    for (int count = 0; count < graph->num_vehicles; count++) {
        // Find vertex with minimum key value not yet in MST
        int min_key = INF;
        int u = -1;

        for (int v = 0; v < graph->num_vehicles; v++) {
            if (!in_mst[v] && key[v] < min_key) {
                min_key = key[v];
                u = v;
            }
        }

        if (u == -1) break;  // No more reachable vertices (disconnected graph)

        in_mst[u] = true;  // Add vertex to MST

        // Add edge to MST (except for the starting vertex)
        if (parent[u] != -1) {
            mst_edges[edge_count].src = parent[u];
            mst_edges[edge_count].dest = u;
            mst_edges[edge_count].weight = graph->weights[parent[u]][u];

            printf("Edge: V%d--(%d)--V%d\n",
                   parent[u], mst_edges[edge_count].weight, u);
            edge_count++;
        }

        // Update keys for adjacent vertices not in MST
        for (int v = 0; v < graph->num_vehicles; v++) {
            // If edge exists, v not in MST, and offers better key
            if (graph->adjacency[u][v] && !in_mst[v] &&
                graph->weights[u][v] < key[v]) {
                key[v] = graph->weights[u][v];
                parent[v] = u;
            }
        }
    }
    
    printf("\n");
    return edge_count;
}

// Displays the MST edges in a formatted table
void display_backbone(Edge* mst_edges, int num_edges) {
    if (!mst_edges || num_edges <= 0) {
        printf("No MST edges\n");
        return;
    }

    printf("\n=== MST Edges ===\n");
    for (int i = 0; i < num_edges; i++) {
        printf("%2d. V%d--(%d)--V%d\n",
               i + 1, mst_edges[i].src, mst_edges[i].weight, mst_edges[i].dest);
    }
}

// Calculates the total weight of the MST
int calculate_mst_weight(Edge* mst_edges, int num_edges) {
    int total = 0;
    // Sum up all edge weights
    for (int i = 0; i < num_edges; i++) {
        total += mst_edges[i].weight;
    }
    return total;
}

// Analyzes the MST to identify critical infrastructure and bottlenecks
void analyze_backbone(Graph* graph) {
    Edge mst_edges[MAX_VEHICLES];
    int num_edges = prim_mst(graph, mst_edges);

    // Check if MST was constructed successfully
    if (num_edges == 0) {
        printf(" Could not construct MST - network may be disconnected\n");
        return;
    }

    display_backbone(mst_edges, num_edges);

    int total_weight = calculate_mst_weight(mst_edges, num_edges);

    // Find bottleneck edge (highest weight in MST)
    int max_weight = 0;
    int critical_edge_idx = 0;
    for (int i = 0; i < num_edges; i++) {
        if (mst_edges[i].weight > max_weight) {
            max_weight = mst_edges[i].weight;
            critical_edge_idx = i;
        }
    }

    // Calculate degree of each vertex in MST
    int degree[MAX_VEHICLES] = {0};
    for (int i = 0; i < num_edges; i++) {
        degree[mst_edges[i].src]++;
        degree[mst_edges[i].dest]++;
    }

    // Display analysis results
    printf("\n BACKBONE ANALYSIS:\n");
    printf("   ├── Total edges in backbone: %d\n", num_edges);
    printf("   ├── Total propagation cost: %d units\n", total_weight);
    printf("   ├── Average edge weight: %.2f units\n", (float)total_weight / num_edges);
    printf("   │\n");
    printf("   ├──  Critical Edge (bottleneck):\n");
    printf("   │   └── V%d ──(%d)──> V%d\n",
           mst_edges[critical_edge_idx].src,
           mst_edges[critical_edge_idx].weight,
           mst_edges[critical_edge_idx].dest);
    printf("   │\n");
    printf("   └──  Leaf Vehicles (degree 1):\n");
    printf("       └── ");

    // List all leaf nodes (endpoints of the tree)
    bool first = true;
    for (int i = 0; i < graph->num_vehicles; i++) {
        if (degree[i] == 1) {
            if (!first) printf(", ");
            printf("V%d", i);
            first = false;
        }
    }
    printf("\n");

}
