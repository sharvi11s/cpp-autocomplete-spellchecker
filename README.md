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


### Prerequisites

- A C++17-compatible compiler (g++ 7+ or clang++ 5+)

### Compile & Execute

```bash
git clone [https://github.com](https://github.com/sharvi11s/cpp-autocomplete-spellchecker.git)
cd cpp-autocomplete-spellchecker


g++ -std=c++17 -O3 src/main.cpp src/TrieEngine.cpp -Iinclude -o autocomplete
./autocomplete
```

*(On Windows PowerShell, run .\autocomplete.exe after compiling.)*

### Project Structure

```text
cpp-autocomplete-spellchecker/
├── data/
│   └── dictionary.txt      # 370,105 frequency-weighted dictionary entries
├── include/
│   └── TrieEngine.hpp      # TrieNode & TrieEngine class declarations
├── src/
│   ├── TrieEngine.cpp      # Trie traversal, Min-Heap ranking & pruned DP spell-checker
│   └── main.cpp            # Interactive CLI loop & std::chrono latency benchmarks
├── .gitignore
└── README.md
```

### Sample CLI Output

```text
Loading dictionary from data/dictionary.txt...
Loaded 370,105 words in 2.78 s.
=========================================================
Type a prefix to autocomplete (or ':q' to quit):
> app
Autocomplete suggestions (< 0.01 ms):
  1. apple
  2. application
  3. apply

> applz
No exact prefix match. Did you mean (~169 ms):
  * apply
  * apple

> :q
Exiting...
```
