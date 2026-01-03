# Smart Car Parking Management System (C)

A console-based Smart Car Parking Management System written in C.  
The system manages parking slots across multiple blocks, supports vehicle entry/exit, billing, searching, and real-time statistics.

This project is designed with clarity, portability, and extensibility in mind.

---

## Features

- Multi-block parking structure
- Slot-based vehicle management
- Vehicle entry and exit with billing
- Search vehicle by license plate
- Real-time occupancy statistics
- Nearest available slot detection
- ANSI-colored console output (optional)
- Cross-platform support (Windows / Linux)

---

## Tech Stack

- **Language:** C (C99 standard)
- **Compiler:** GCC / MinGW
- **Platform:** Console-based
- **IDE:** VS Code (recommended)

---

## Project Structure

├── parking.c
├── README.md
├── requirements.txt
├── LICENSE
└── .gitignore


---

## Installation & Setup

### Prerequisites

- GCC compiler (C99 compatible)
- A terminal or command prompt
- (Optional) VS Code for development

---

## Build Instructions

### Compile the program

```bash
gcc parking.c -o parking.exe -std=c99

## Requirements

The required toolchain for building this project is listed in `requirements.txt`.

- GCC compiler (C99 compatible)

## License

This project is licensed under the MIT License.  
See the `LICENSE` file for details.
