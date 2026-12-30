# Karate Club Community Detection

**English** | [Türkçe](README.tr.md)

Four community detection algorithms written from scratch in C and compared on Zachary's Karate Club network (34 members, 78 friendships). Two are well-known methods, Fast Greedy and Louvain. The other two, Friendship and Popularity, are my own.

I wrote this project for my Data Structures and Algorithms course. It uses only the C standard library.

## Results

The algorithms are compared by modularity (Q), which measures how much denser the connections inside communities are than expected by chance. Higher is better.

| Algorithm | Q | Communities |
|---|---|---|
| Louvain | 0.4188 | 4 |
| **Popularity** (my own) | 0.4156 | 4 |
| Fast Greedy | 0.3807 | 3 |
| **Friendship** (my own) | 0.3672 | 5 |

On this network, Popularity scores higher than Fast Greedy and comes close to Louvain. This is a single small graph, so the ranking may differ on other networks.

Communities found by Louvain:

```
[ 1 2 3 4 8 10 12 13 14 18 20 22 ]
[ 5 6 7 11 17 ]
[ 9 15 16 19 21 23 27 30 31 33 34 ]
[ 24 25 26 28 29 32 ]
```

## Algorithms

### Fast Greedy
Every node starts in its own community. At each step, the pair of communities whose merge gives the highest Q is merged. The best partition seen along the way is kept.

### Louvain
1. Each node moves to the neighboring community that increases Q the most, until no move helps.
2. Each community is collapsed into a single super node, and the process repeats on the smaller graph.

On this network the graph shrinks from 34 nodes to 6, then to 4. The final communities are mapped back to the original members.

### Friendship
Scores each edge by how much the two people's social circles overlap:

```
score = (common neighbors + 1) / min(degree(u), degree(v))
```

At each step, the communities joined by the highest-scoring edge are merged. Ties go to the pair with the larger total degree. The partition with the best Q is kept.

### Popularity
Scores each edge once and sorts the edges from highest to lowest:

```
priority = 1000 * (common neighbors + 1) / (degree(u) + degree(v) + 1)
```

Edges are then processed in order, and a merge is accepted only if it increases Q. Dividing by the total degree stops highly connected members from dominating, so edges with a strong shared circle come first.

## Build and run

Run these from the project root, because the program reads `data/graph_data.txt` by relative path.

```sh
gcc -Iinclude src/*.c -o karate
./karate
```

On Windows, run `.\karate.exe` instead. If you have `make`, you can build with `make`.

## Project structure

```
├── data/graph_data.txt   edge list, one "u v" pair per line
├── include/              header files
└── src/
    ├── main.c            runs all four algorithms
    ├── graph.c           adjacency list graph and file reading
    ├── community.c       modularity and community printing
    ├── fast_greedy.c
    ├── louvain.c
    ├── friendship.c
    └── popularity.c
```

The program prints its output in Turkish.

## Dataset

W. W. Zachary, "An Information Flow Model for Conflict and Fission in Small Groups," *Journal of Anthropological Research*, 33(4), 452–473, 1977.

## Author

Arda Bayrak
