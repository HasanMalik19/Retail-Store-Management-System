# Retail Store Management & Delivery System
CS2003 Data Structures & Business Applications Capstone

## Overview
A console-based prototype managing inventory, order preparation and simulated delivery. All data is in memory; routes, prices and initial inventory are illustrative. Maximum 100 products and 100 orders per session.

## Architecture
- Inventory: BST keyed by product ID, recursive insert/search/inorder traversal.
- Order preparation: singly linked FIFO queue; stock reserved when order is placed.
- Dispatch: array-based max heap, higher priority first, lower order ID breaks ties.
- History: linked LIFO stack, newest simulated delivery first.
- Delivery network: weighted undirected adjacency matrix; Dijkstra finds shortest paths from the store.
- Reporting: linear search of order records; bubble sort of product pointers by price, counts comparisons and swaps (operation counts, not runtime).

## Run
Compile with `g++ -std=c++11 main.cpp -o retail` and run `./retail` (Windows: `retail.exe`).

## Group credits
- Hasan Malik (24I-5066) — Inventory management (BST and recursion)
- Momina Amir (24I-5003) — Order management (linked queue and stack)
- Moin Afzal (24I-5041) — Delivery management (max heap and dispatch)
- Eman Iftikhar (24I-5166) — Route planning and data processing (Dijkstra, bubble sort, linear search)

## Design tradeoffs
BST is sufficient for a small catalogue but may become skewed; AVL would improve worst-case search. B-trees are more useful for disk-backed systems. Dijkstra is appropriate because distances are nonnegative; Bellman-Ford is unnecessary. MST connects a whole network cheaply rather than finding a shortest route for one order. BFS/DFS alone do not solve weighted shortest paths. Bubble sort is easy to trace but inefficient for large inventories. Fixed arrays keep the demo simple but impose a capacity limit. Dispatch is treated as immediate simulated delivery, not live tracking.
