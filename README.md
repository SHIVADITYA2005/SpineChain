# SpineChain: Multi-Dimensional Immutable Ledger

**SpineChain** is a high-integrity C++ implementation of a decentralized data ledger designed for secure record-keeping. Developed as a capstone module, this project explores the mechanics of **Immutability** and **Ownership Persistence** through a custom-built linked-block architecture.

## 🏗️ Architecture: The "Spine" Concept
Unlike a standard linear linked list, SpineChain utilizes a multi-dimensional pointer structure to optimize data retrieval and maintain organizational hygiene:

* **Chronological Spine:** Every block is sequentially linked via `next` and `prev` pointers to maintain a permanent, chronological "source of truth."
* **Ownership Branches:** Each block contains a `same` pointer that "sprouts" out to link only the blocks owned by a specific User ID.
* **Fast Lookups:** This architecture allows the system to traverse a specific user’s history in $O(k)$ time (where $k$ is the number of blocks owned by that user) without scanning the entire global ledger.

## 🔒 Key Security Features
* **Immutable Core:** Attributes such as `name`, `role`, and `ID` are declared `const` to prevent post-initialization tampering.
* **Access Control:** A security gatekeeper (`checker`) validates User IDs against an authorized set (`mehta`, `yadav`) and requires a specific password for access.
* **Integrity Management:** The system utilizes `const_cast` during the "mining" process to safely update chain pointers while ensuring that the historical data remains read-only.

## 📁 Project Structure
* `src/`: Contains `Lightweight-Immutable-Ledger.cpp` (The core logic).
* `.gitignore`: Configured to exclude executables and build artifacts.
* `LICENSE`: MIT License for open-source distribution.

## 🛠️ Getting Started

### Prerequisites
* A C++ compiler supporting C++17 or higher (GCC/G++ recommended).

### Compilation
Compile the project using the following command:
```bash
g++ Lightweight-Immutable-Ledger.cpp -o spinechain
