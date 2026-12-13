# Bus and Railway Reservation Management System

A console-based reservation management system developed using the C programming language. The project provides basic bus and railway search, user management, ticket booking, and cancellation features using text-file storage.

# Features

- User registration and login
- View available buses
- Search buses by ID
- View available trains
- Search trains by ID
- Book bus and train tickets
- Cancel booked tickets
- View booking details
- View user details
- Automatic seat availability updates
- File handling for storing users, transport details, and bookings

# Technologies Used

- **Language:** C
- **Compiler:** GCC
- **IDE:** Visual Studio Code / Dev-C++
- **Storage:** Text files
- **Version Control:** Git and GitHub

# Project Structure

```text
bus-and-railways/
│
├── include/
│   ├── common.h
│   ├── bus.h
│   ├── railway.h
│   ├── user.h
│   └── booking.h
│
├── src/
│   ├── main.c
│   ├── bus.c
│   ├── railway.c
│   ├── user.c
│   └── booking.c
│
├── data/
│   ├── buses.txt
│   ├── trains.txt
│   ├── users.txt
│   └── bookings.txt
│
├── docs/
└── README.md
```

# How to Compile and Run

# Using GCC

1. Clone or download this repository.
2. Open the project folder in VS Code.
3. Open the terminal in the project root directory.
4. Compile the program:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/main.c src/bus.c src/railway.c src/user.c src/booking.c -o reservation.exe
```

5. Run the program in Windows PowerShell:

```powershell
.\reservation.exe
```

# Using Dev-C++

1. Create a C Console Project.
2. Add all five `.c` files from the `src` folder.
3. Add the `include` folder to the project's Include Directories.
4. Make sure only `src/main.c` contains a `main()` function.
5. Compile and run the project.

# Data Storage

The system uses text files to store information.

| File | Purpose |
|---|---|
| `buses.txt` | Bus information and seat availability |
| `trains.txt` | Train information and seat availability |
| `users.txt` | Registered user information |
| `bookings.txt` | Ticket booking records |

# Sample Bus Record

```text
101|Express Bus|Mumbai|Pune|09:00|450|40|40
```

# Sample Train Record

```text
201|Deccan Express|Mumbai|Pune|08:00|300|100|100
```

The records use the following format:

- Bus/Train: `ID|Name|Source|Destination|Time|Fare|TotalSeats|AvailableSeats`

Keep the data files inside the `data` folder and run the program from the project root directory.

# Important Notes

- This is an educational project developed for learning C programming, functions, structures, file handling, and modular programming.
- The application uses local text files rather than a database.
- Passwords are stored as plain text in this prototype. Use only dummy credentials; do not use real or reused passwords.
- Bus and train sample records can be added to their respective text files for testing.
- This project is intended as a basic single-user, local demonstration, not a production reservation service.

# Future Improvements

- Admin login and transport management
- Add, update, and delete bus and train records through the menu
- Improved password security
- Database integration
- Better input validation and error handling
- Graphical user interface

## License

This project is available for educational and learning purposes.
