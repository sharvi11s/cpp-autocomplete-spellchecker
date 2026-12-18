# C++ Autocomplete & Spell-Checker Engine

A low-latency command-line autocomplete and spell-checking engine written in modern C++17. Powered by a **Trie (Prefix Tree)** for sub-millisecond prefix lookups and **2D Dynamic Programming (Levenshtein Edit Distance)** for real-time typo correction across **370,000+ English words**.

## Key Features
- **Sub-Millisecond Prefix Autocomplete:** Traverses prefix paths in O(L) time (where L is query length) regardless of dictionary size.
- **Frequency-Weighted Top-K Ranking:** Combines Depth-First Search (DFS) with a **Min-Heap (`std::priority_queue`)** to extract the top K highest-priority completions in O(M log K) time.
- **Pruned DP Spell-Checker Fallback:** Automatically triggers when a prefix has no exact match, computing **Levenshtein Edit Distance** with length-difference pruning to suggest valid corrections within an edit distance of 2.
- **Modern C++17 Memory Management:** Uses `std::unique_ptr` and `std::unordered_map` for clean, leak-free tree node ownership.

## Complexity & Benchmarks (370,105 Words)

| Operation | Data Structure / Algorithm | Time Complexity | Measured Latency |
| :--- | :--- | :--- | :--- |
| **Dictionary Load** | Hash-Map Trie Insertion | O(N · L) | ~2.78 s (370,105 words) |
| **Prefix Autocomplete** | Trie Traversal + DFS + Min-Heap | O(L + M log K) | **< 0.01 ms** |
| **Spell-Check Fallback** | Pruned 2D Dynamic Programming | O(N · L1 · L2) | **~169 ms** |

## Build & Run
