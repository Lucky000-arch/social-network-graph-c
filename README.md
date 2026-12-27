# Social Network Analysis & Friend Recommendation (C)

A terminal-based social network analyzer written in C using an undirected graph (adjacency list). It supports user and friendship management, mutual-friend recommendations via Breadth-First Search (BFS), connectivity checks via Depth-First Search (DFS), file persistence, and Graphviz `.dot` export.

![Social Network Graph Preview](network.png)

## Key Features

- **Graph Management:** Add users, create or remove bidirectional friendships, and inspect the adjacency list (`MAX_USERS = 50`).
- **Friend Recommendations (BFS Level-2):** Finds friends-of-friends not yet connected to a user and ranks suggestions by mutual friend count (`Strong`, `Moderate`, `Weak`).
- **Connectivity Check (DFS):** Determines whether two users belong to the same connected component or isolated subgraphs.
- **Persistence:** Automatically loads from and saves to `network.dat`.
- **Graph Visualization:** Exports the network structure to `network.dot` for rendering with Graphviz (`neato` layout).

## Project Files

| File | Purpose |
| :--- | :--- |
| `social_network.c` | Primary implementation of the interactive CLI and graph algorithms |
| `social_network1.c` | Cleanly formatted source variant |
| `test_input.txt` | Sample menu input sequence for quick testing |
| `sample_output.txt` | Reference CLI output |
| `network.dat` | Saved graph state (users and edges) |
| `network.dot` / `network.png` | Exported Graphviz graph and rendered diagram |

## Build & Run

Compile with `gcc` and run from the project directory:

```bash
gcc social_network.c -o social_network
./social_network
```

To run with the included sample input:

```bash
./social_network < test_input.txt
```

To render the exported `.dot` graph as an image (requires [Graphviz](https://graphviz.org/)):

```bash
dot -Tpng network.dot -o network.png
```
