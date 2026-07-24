# Digital Capsule Manager

A console-based **C++ application** that demonstrates the practical implementation of core **Data Structures and Algorithms (DSA)** concepts by simulating a digital time capsule management system.

The application allows users to create, organize, search, and manage digital capsules containing messages, categories, expiry levels, and optional password protection. It integrates multiple abstract data types including stacks, queues, linked lists, binary search trees, and recursion to solve real-world inspired data management problems.

## Features

* Create and manage digital capsules
* Search capsules using a Binary Search Tree (BST)
* Undo and redo operations using stacks
* Queue-based capsule expiry management
* Dynamic storage using linked lists
* Recursive menu navigation and searching
* Password-protected capsules
* Category-based capsule organization
* Import and export capsule data using text files
* Action logging for add and delete operations

## Data Structures Used

* **Linked List** — Dynamic storage and management of capsules
* **Binary Search Tree (BST)** — Efficient searching and sorted capsule display
* **Stack** — Undo and redo functionality
* **Queue** — Expiry handling based on capsule priority
* **Recursion** — Menu navigation, searching, traversal, and deletion operations

## Project Structure

```text
Time-Capsule-Manager/
│
├── DSA_PROJECT.cpp
├── Capsules.txt          # Input capsule data
├── capsuleFile.txt       # Exported capsule data
└── README.md
```

## Getting Started

### Prerequisites

* C++ compiler (GCC, Clang, or MSVC)
* Any C++ development environment:

  * Visual Studio
  * VS Code
  * Code::Blocks

### Compile

```bash
g++ main.cpp -o CapsuleManager
```

### Run

```bash
./CapsuleManager
```

## Learning Objectives

This project demonstrates:

* Practical implementation of fundamental DSA concepts
* Dynamic memory management in C++
* File handling and structured input/output
* Recursive problem-solving techniques
* Designing a complete console-based application

## Future Improvements

* Graphical user interface (GUI)
* Real-time clock integration
* Encrypted password storage
* Multi-user account support
* Database integration
* Cloud-based capsule storage

## Author

**Tnazza Sehar**

BS Computer Science Student

## License

This project is developed for educational purposes as part of a Data Structures and Algorithms course.
