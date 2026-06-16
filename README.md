# 🔍 Smart Search Engine — C++ + AI Autocomplete

A high-performance autocomplete system built in C++ using a **Trie data structure**, enhanced with **AI-powered suggestions** via the Claude API.

## Features
- ⚡ O(m) prefix lookup using custom Trie
- 📊 Frequency-ranked suggestions
- 🤖 AI-powered suggestions via Claude API
- 🧹 Clean architecture with separated headers and implementation

## Architecture
```
smart-search/
├── include/
│   ├── Trie.h
│   └── AISuggester.h
├── src/
│   ├── Trie.cpp
│   ├── AISuggester.cpp
│   └── main.cpp
├── data/
│   └── dictionary.txt
└── CMakeLists.txt
```

## Build & Run
```bash
mkdir build && cd build
cmake ..
make
export ANTHROPIC_API_KEY=your_key
./smart-search
```

## Complexity
| Operation | Time | Space |
|-----------|------|-------|
| insert | O(m) | O(m) |
| search | O(m) | O(1) |
| autocomplete | O(m+n) | O(n) |
