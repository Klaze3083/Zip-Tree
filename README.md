# Zip Trees

Implementation of **Zip Trees** — a randomized self-balancing BST that uses rank-based zipping and unzipping instead of rotations.

Built as part of the **Data Structures (CS201)** course at **IIT Ropar**, under **Dr. Apurva Mudgal**.  
Based on the original paper: [Zip Trees — Tarjan et al. (2019)](https://arxiv.org/pdf/1806.06726)

---

## Contents

| File | Description |
|------|-------------|
| `zip_tree.cpp` | Full C++ implementation with all operations |
| `Zip_Trees.pptx` | Presentation covering theory, operations, and comparison with other BSTs |

---

## What is a Zip Tree?

A Zip Tree is a randomized BST where every node is assigned a **rank** drawn from a geometric distribution. The tree maintains the invariant that a node's rank is always greater than or equal to its children's ranks (like a max-heap), while also satisfying the standard BST key ordering.

The key insight is that **zip** and **unzip** operations replace the rotations used in AVL and Red-Black trees, making the implementation significantly simpler.

---

## Operations

| Operation | Expected Time Complexity |
|-----------|--------------------------|
| Search | O(log n) |
| Insert | O(log n) |
| Delete | O(log n) |

---

## How It Works

- **Rank** — each node gets a random rank from a geometric distribution: `P(rank = k) = (1/2)^(k+1)`. This keeps expected tree height at O(log n) without any explicit balancing.

- **Unzip** — used during insertion. Splits a subtree into two parts (keys less than and greater than the new node) to make room for the new node at the correct rank level.

- **Zip** — used during deletion. Merges the two children of a deleted node back into one valid BST by always choosing the child with the higher rank as the new root.

---

## Running the Code

```bash
g++ -o zip_tree zip_tree.cpp
./zip_tree
```

Expected output shows an inorder traversal (sorted order) with each node's rank, confirming both the BST property and rank assignments.

---

## References

- Tarjan, R. E., Levy, C., & Timmel, S. (2019). *Zip Trees*. [arXiv:1806.06726](https://arxiv.org/pdf/1806.06726)
