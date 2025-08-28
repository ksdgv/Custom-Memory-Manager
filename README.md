# Custom Memory Manager

This project implements a **Custom Memory Manager** in C, simulating dynamic memory allocation within a fixed pool of 100 blocks. It supports allocation, deallocation, defragmentation (compaction), and saving/loading memory states.

## 📖 Project Overview
The memory manager provides an educational simulation of how memory is allocated and freed in operating systems. It demonstrates key concepts such as:
- **First-Fit Allocation Strategy**
- **Memory Deallocation**
- **Defragmentation (Compaction)**
- **Saving/Loading Memory State**

## 📂 Project Structure
- `memory.c` → Implementation of the memory manager (C program).
- `Memory Manager Document.pdf` → Project documentation & detailed explanation.
- `README.md` → Documentation for GitHub.
- `LICENSE` → Open-source license (MIT).
- `.gitignore` → Ignore unnecessary files.

## 🛠️ Features
- Allocate memory blocks dynamically.
- Free allocated memory safely.
- Compact memory to eliminate fragmentation.
- Save and load memory states using files.
- Interactive CLI with commands:
  - `alloc <block_size>`
  - `free <start_address> <size>`
  - `compact`
  - `print_map`
  - `save <file.txt>`
  - `load <file.txt>`
  - `exit`

## 🚀 How to Run
1. Clone the repository:
   ```bash
   git clone https://github.com/<your-username>/memory-manager.git
   cd memory-manager
