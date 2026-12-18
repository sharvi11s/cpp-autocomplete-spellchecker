# Trie-Based Autocomplete & Spell Checker

A low-latency command-line autocomplete and spell-checking engine built using **C++17** and **Data Structures & Algorithms**.

The project uses a Trie (Prefix Tree) to efficiently retrieve word suggestions based on user input. It also includes a spell-checking module that identifies possible corrections for misspelled words using Levenshtein Edit Distance.

## ✨ Features

- **Prefix-Based Autocomplete:** Generates word suggestions based on the prefix entered by the user.
- **Frequency-Based Ranking:** Ranks autocomplete suggestions using word frequency to prioritize commonly used words.
- **Spell Checking:** Suggests possible corrections when no matching autocomplete prefix is found.
- **Edit Distance Matching:** Uses Levenshtein Edit Distance to identify words within a maximum edit distance of 2.
- **Top-K Suggestions:** Returns a limited number of relevant suggestions using a Min-Heap.
- **Case-Insensitive Search:** Converts input words to lowercase for consistent matching.
- **Dictionary Loading:** Loads a dictionary containing 370,000+ words along with their frequencies.
- **Performance Measurement:** Measures dictionary loading, autocomplete lookup and spell-checking execution time.

## 🧠 Data Structures & Algorithms

| Concept | Application |
|---|---|
| Trie (Prefix Tree) | Efficient prefix-based word retrieval |
| Hash Map (`unordered_map`) | Stores character-to-child-node mappings |
| DFS (Depth-First Search) | Collects words sharing a given prefix |
| Min-Heap (`priority_queue`) | Selects Top-K autocomplete suggestions |
| Dynamic Programming | Computes Levenshtein Edit Distance |
| Smart Pointers | Manages Trie node memory using `unique_ptr` |
| Sorting | Ranks spell-checking candidates |

## ⚙️ How It Works

### 1. Dictionary Loading

The engine loads words and their frequencies from `data/dictionary.txt` and inserts them into the Trie.

Each Trie node maintains:
- Child nodes.
- An `isEndOfWord` flag.
- Word frequency.

### 2. Autocomplete

When a user enters a prefix:

1. The Trie is traversed to locate the prefix.
2. DFS collects all complete words starting with that prefix.
3. A Min-Heap selects the Top-K suggestions based on word frequency.
4. The suggestions are displayed in ranked order.

### 3. Spell Checking

If no autocomplete suggestions are found:

1. The input is compared against dictionary words.
2. Levenshtein Edit Distance is calculated using Dynamic Programming.
3. Words with an edit distance of 2 or less are considered possible corrections.
4. Suggestions are ranked by edit distance and then word frequency.

## 🛠️ Tech Stack

- **Language:** C++17
- **Core Concepts:** Data Structures, Algorithms, Dynamic Programming
- **Memory Management:** C++ Smart Pointers (`std::unique_ptr`)

## 📊 Performance

Tested with a dictionary containing 370,000+ words.

| Operation | Observed Performance |
|---|---|
| Autocomplete prefix lookup | Less than 0.01 ms |
| Spell-checking suggestions | Approximately 169 ms |

*Execution times are based on the tested environment and may vary depending on hardware and dictionary size.*

## 🚀 Getting Started

### Prerequisites

- C++ compiler supporting C++17 (GCC recommended).
- A dictionary file containing words and their frequencies.

### Clone the Repository

```bash
git clone <your-repository-url>
cd <your-project-folder>
```

### Compile

Assuming the source files are organized into `src/` and `include/`:

```bash
g++ -std=c++17 -O2 src/main.cpp src/TrieEngine.cpp -o autocomplete
```

### Run

Run the executable from the project root directory:

```bash
./autocomplete
```

On Windows:

```powershell
.\autocomplete.exe
```

Make sure `data/dictionary.txt` exists before running the program.

## 📁 Dictionary Format

The dictionary file contains one word per line, optionally followed by its frequency.

Example:

```text
apple 1200
application 850
apply 600
banana 950
```

If a frequency is not provided, the engine assigns a default frequency of 1.

## 💻 Sample Interaction

```text
Loading dictionary from data/dictionary.txt...
Loaded 370000 words in XX.XX ms.

=========================================================
Type a prefix to autocomplete (or ':q' to quit):

> app

Autocomplete suggestions (0.005 ms):
  1. apple
  2. application
  3. apply

> applz

No exact prefix match. Did you mean (169.000 ms):
  * apply
  * apple

> :q

Exiting...
```

*Sample output is illustrative; actual suggestions and timings depend on the dictionary and execution environment.*

## 🎯 Learning Outcomes

Through this project, I explored:

- Implementing a Trie from scratch.
- Working with nested hash maps and dynamically allocated nodes.
- Using DFS for prefix-based searching.
- Applying Min-Heaps for Top-K selection.
- Implementing Dynamic Programming for edit-distance calculations.
- Managing memory safely using C++ smart pointers.
- Measuring and evaluating algorithm performance.

---

**Built with C++17 | Exploring efficient searching, ranking and text-processing algorithms.**
