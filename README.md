# Social Network Analysis & Friend Recommendation (C)

A terminal-based social network analyzer written in C using an undirected graph (adjacency list). It supports user and friendship management, mutual-friend recommendations via Breadth-First Search (BFS), connectivity checks via Depth-First Search (DFS), file persistence, and Graphviz `.dot` export.

![Social Network Graph Preview](outputs/network.png)

## Repository Structure

```text
social-network-graph-c/
├── src/
│   └── social_network.c       # Interactive CLI and graph algorithms
├── data/
│   ├── test_input.txt         # Sample CLI input sequence
│   └── network.dat            # Saved graph state (users & edges)
├── outputs/
│   ├── network.dot            # Exported Graphviz graph
│   ├── network.png            # Rendered network diagram
│   ├── sample_output.txt      # Reference CLI output
│   ├── clean_output.txt       # Formatted run output
│   └── full_output.txt        # Full interactive trace
├── docs/
│   └── DS_Project_Report.pdf  # Project report
├── LICENSE
└── README.md
```

## Key Features

- **Graph Management:** Add users, create or remove bidirectional friendships, and inspect the adjacency list (`MAX_USERS = 50`).
- **Friend Recommendations (BFS Level-2):** Finds friends-of-friends not yet connected to a user and ranks suggestions by mutual friend count (`Strong`, `Moderate`, `Weak`).
- **Connectivity Check (DFS):** Determines whether two users belong to the same connected component or isolated subgraphs.
- **Persistence:** Loads from and saves to `network.dat`.
- **Graph Visualization:** Exports the network structure to `network.dot` for rendering with Graphviz (`neato` layout).

## Build & Run

Compile with `gcc` and run from the project root:

```bash
gcc src/social_network.c -o social_network
./social_network
```

To run with the included sample input:

```bash
./social_network < data/test_input.txt
```

To render the exported `.dot` graph as an image (requires [Graphviz](https://graphviz.org/)):

```bash
dot -Tpng outputs/network.dot -o outputs/network.png
```
