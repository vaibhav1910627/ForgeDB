# ForgeDB

**ForgeDB** is a database engine built from scratch in C++17, with the goal of understanding and implementing the fundamental components of a relational database system.

The project is being developed incrementally, starting with SQL processing and gradually moving towards query execution and data storage.

## Current Features

### SQL Tokenizer
- Recognizes SQL keywords and identifiers.
- Supports integer and decimal number literals.
- Handles string literals.
- Recognizes arithmetic and comparison operators.
- Supports SQL punctuation.
- Handles single-line (`--`) and multi-line (`/* */`) comments.
- Tracks line and column positions.
- Reports errors for invalid characters and unterminated literals or comments.

## Tech Stack

- **Language:** C++17
- **Build System:** CMake
- **Version Control:** Git

## Project Structure

```text
ForgeDB/
├── include/
│   └── tokenizer/
│       └── tokenizer.h
├── src/
│   ├── main.cpp
│   └── tokenizer/
│       └── tokenizer.cpp
├── CMakeLists.txt
└── README.md
```

## Build and Run

```bash
git clone <your-repository-url>
cd ForgeDB

cmake -S . -B build
cmake --build build

./build/forgedb
```

## Development Roadmap

- [x] SQL tokenizer
- [ ] SQL parser and Abstract Syntax Tree (AST)
- [ ] Query execution engine
- [ ] Data storage and persistence
- [ ] Basic SQL query support

## Motivation

The objective of ForgeDB is to explore how database systems work internally, from lexical analysis and query parsing to execution and storage, while developing a deeper understanding of C++ and systems programming.