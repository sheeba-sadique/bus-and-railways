# Bus and Railway Reservation Management System

A console-based reservation management application developed using **C Programming** to manage passenger information, seat availability, ticket bookings, cancellations, fare calculations, and reservation records.

---

## Overview

The **Bus and Railway Reservation Management System** is designed to simplify and organize the reservation process for bus and railway transportation. The application provides essential reservation functionalities through a menu-driven interface while maintaining passenger and booking information.

The project focuses on applying core C programming concepts to a practical, real-world management system. It uses structured data management, modular programming, pointers, and file handling to perform reservation-related operations efficiently.

## Key Features

- **Seat Availability Management** – Displays available and reserved seats.
- **Ticket Reservation** – Allows passengers to book available seats.
- **Ticket Cancellation** – Supports cancellation of existing reservations.
- **Fare Calculation** – Calculates ticket fares based on the reservation details.
- **Passenger Management** – Maintains passenger identification and personal information.
- **Reservation Records** – Stores booking and cancellation information.
- **Reservation Reports** – Generates passenger and booking reports.
- **File Persistence** – Maintains records using file handling.

## Technologies & Concepts

| Category | Technology / Concept |
|---|---|
| Programming Language | C |
| Compiler | GCC |
| Programming Paradigm | Procedural Programming |
| Interface | Command-Line Interface (CLI) |
| Data Management | Arrays and Structures |
| Memory Access | Pointers |
| Data Organization | Unions |
| Data Persistence | File Handling |
| Program Organization | User-Defined Functions |

## C Programming Concepts Implemented

This project demonstrates the following mandatory C programming concepts:

| Concept | Application |
|---|---|
| **Arrays** | Maintain seat availability and passenger reservation records. |
| **Functions** | Implement modular operations such as `displaySeats()`, `bookTicket()`, `cancelTicket()`, and `calculateFare()`. |
| **Pointers** | Pass passenger and seat information to reservation functions. |
| **Structures** | Define `Passenger`, `Seat`, and `Reservation` structures. |
| **Union** | Store alternative passenger identification information, such as passport references or other permitted IDs. |
| **File Pointers** | Maintain passenger, booking, and cancellation records using file operations. |
| **Static Storage Class** | Maintain the booking count throughout program execution. |
| **Register Storage Class** | Support frequently accessed seat-search variables. |
| **Auto Storage Class** | Manage local variables used in fare calculations. |
| **Extern Storage Class** | Access shared reservation settings across multiple source files. |

## System Modules

### 1. Seat Availability
Displays the current seat status and allows users to identify available seats before making a reservation.

### 2. Ticket Booking
Collects passenger details, checks seat availability, calculates the fare, and records the reservation.

### 3. Ticket Cancellation
Processes existing reservation cancellations and updates the corresponding seat availability and records.

### 4. Fare Calculation
Calculates the applicable fare based on the reservation details.

### 5. Passenger Management
Maintains passenger information, including identification details and reservation-related data.

### 6. Reservation Reports
Displays passenger reservation information and maintains booking and cancellation records.

## Project Structure

```text
Bus-Railway-Reservation-System/
│
├── src/
│   ├── main.c
│   ├── reservation.c
│   └── reservation.h
│
├── data/
│   ├── passengers.dat
│   ├── bookings.dat
│   └── cancellations.dat
│
├── screenshots/
│
└── README.md
```

*The above structure is a suggested organization. Adjust it according to the actual files in your repository.*

## Prerequisites

Before running the application, ensure that you have:

- A C compiler (GCC recommended).
- A terminal or command prompt.
- A code editor such as Visual Studio Code (optional).

## Installation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/your-username/Bus-Railway-Reservation-System.git
```

### Step 2: Navigate to the Project Directory

```bash
cd Bus-Railway-Reservation-System
```

### Step 3: Compile the Program

For a single-file implementation:

```bash
gcc main.c -o reservation
```

For a multi-file implementation:

```bash
gcc src/main.c src/reservation.c -o reservation
```

### Step 4: Execute the Application

**Windows:**

```bash
reservation.exe
```

**Linux / macOS:**

```bash
./reservation
```

## Application Workflow

```text
          START
            |
            v
      Display Main Menu
            |
            v
     Select an Operation
            |
     +------+------+
     |      |      |
     v      v      v
   Book   Cancel  Display
  Ticket  Ticket   Seats
     |      |      |
     v      v      v
 Update  Update  Show Seat
 Records Records Availability
     |      |      |
     +------+------+
            |
            v
     Generate Reports
            |
            v
       Exit Program
```

## Data Management

The application uses file handling to maintain reservation information.

| File | Purpose |

| `passengers.dat` | Stores passenger information. |
| `bookings.dat` | Stores ticket reservation records. |
| `cancellations.dat` | Stores ticket cancellation records. |

The actual file formats and persistence behavior depend on the implementation.

## Future Enhancements

- Graphical user interface for improved usability.
- Passenger and administrator authentication.
- Real-time seat availability management.
- Online payment integration.
- Printable tickets and booking receipts.
- Advanced search and reservation filtering.
- Improved input validation and error handling.

## Learning Outcomes

Through this project, the following programming skills are demonstrated:

- Understanding and applying fundamental C programming concepts.
- Designing modular applications using functions.
- Managing related data using structures and unions.
- Working with pointers and memory addresses.
- Implementing file operations for persistent record management.
- Applying storage classes in practical programming scenarios.
- Developing a menu-driven management application.

## Project Information

| Detail | Description |

| Project Name | Bus and Railway Reservation Management System |
| Language | C |
| Project Type | Console-Based Application |
| Domain | Reservation Management |
| Purpose | Academic / Educational Project |

## Author

SHEEBA S

- GitHub:https://github.com/sheeba-sadique

---

## License

This project is developed for educational purposes. You may modify and extend it for learning and academic use.
