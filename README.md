# 📚 Library Management System (C++)

![Language](https://img.shields.io/badge/Language-C%2B%2B11-blue)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

A console-based Library Management System built in C++ (object-oriented, multi-file), developed as a college project for Purbanchal University (BIT). It is the C++ version of our earlier C project.

## Author

- Krishna Subedi

**Institution:** Lumbini Adarsha Degree College, Kawasoti, Nawalpur
**Supervisor:** Mr. Suraj Bhattarai

## Overview

This system manages student and teacher records, book inventory (with individual copy-level tracking), the book issue/return/renew process, fines, a waiting queue and an order list — all through a menu-driven console interface with persistent file-based storage.

## Features

- 🔐 **Secure login system** with password masking and attempt tracking. The default login must be changed at the first login.
- 🔢 **4-digit PIN** asked at the end of every issue, return and renew. The default PIN must be changed at the first transaction.
- 🧭 **Multi-level menu navigation** using a call-stack pattern (Intro → Login → Main Menu → Sub-menus)
- 🎓 **Student management** — auto-generated IDs, add/edit/delete, list by faculty, batch or A-Z, search by ID or name, ID card printing
- 👩‍🏫 **Teacher management** — works like the student menu, with a department instead of faculty and semester
- 📖 **Book management** — auto-generated book IDs, per-copy tracking (each copy is AVAILABLE or ISSUED), search by author, ID or name, recent issues and returns log
- 🔄 **Issue / return / renew** — return many books at once with comma-separated IDs (e.g. 1,5,12), books-held table for each member
- 📏 **Borrowing limits** — 10 books for students, 15 for teachers
- 💰 **Late fine** for students — after one month from the issue date, Rs 1 per day; it must be paid before a return or renew
- ⏳ **Waiting queue** for books whose copies are all issued, with tokens like `BID002-001`
- 📝 **Order list** and a letter to the administration
- 🗓️ **Account & Security** — change login, change PIN, new semester, new year, undo the last change
- 💾 **Persistent storage** using pipe-delimited `.txt` files — no external database required
- ✨ Animated console feedback for a smoother user experience

## Tech Stack

- **Language:** C++11
- **Compiler/IDE:** Dev-C++ 5.11 (TDM-GCC 4.9.2)
- **Libraries:** `<iostream>`, `<fstream>`, `<string>`, `<vector>`, `<map>`, `<set>`, `<algorithm>`, `<sstream>`, `<iomanip>`, `<ctime>`, `<cstdio>`, `<cstdlib>`, `conio.h`, `windows.h`, `direct.h`
- **Storage:** Pipe-delimited text files inside a `data` folder (`student.txt`, `teacher.txt`, `bk_table.txt`, per-book files like `bk_XXX.txt`, `admin.txt` and others)

## How to Run

1. Clone or download this repository
2. Open Dev-C++ and create a new Console Application project (C++)
3. Add all the `.cpp` and `.h` files to the project
4. Make sure the compiler option for C++11 is on (`-std=c++11`)
5. Compile and run (or via terminal):

```
g++ -std=c++11 *.cpp -o lms.exe
lms.exe

```

6. The program creates a `data` folder next to the `.exe` on first run. The real data is not part of this repository, so add students, teachers and books from the menus.

## Screenshots

intro_page() - Welcome Page
 ![welcome](screenshots/welcome_menu.png)
unlocked_menu_page() - Main Menu
 ![main_menu](screenshots/main_menu.png)
menu_1_student_menu()
 ![student](screenshots/stu_menu.png)
menu_2_book_list_menu()
 ![books](screenshots/bk_menu.png)
menu_3_issue_return_menu()
 ![issue](screenshots/issue_return.png)

## Project Structure

```
├── main.cpp
├── student.h / student.cpp
├── teacher.h / teacher.cpp
├── book.h / book.cpp
├── admin.h / admin.cpp
├── fine.h / fine.cpp
├── activity.h / activity.cpp
├── waiting.h / waiting.cpp
├── order.h / order.cpp
├── term.h / term.cpp
├── date.h / date.cpp
├── utils.h / utils.cpp
├── screenshots/
└── README.md
```

## Known Limitations

- Single-user, single-terminal (no networking/multi-user support)
- Windows-only (uses `conio.h`, `windows.h` and `direct.h`)
- Notification sending and printing/mailing of the order letter are demonstrations only (future work)
- The login, password and PIN are stored as hashes in `admin.txt`, which only hides them from someone who opens the file. It is not strong security.
- Text-file storage (no indexing or query optimization)

## License

All rights reserved (academic use). See [LICENSE](LICENSE) for details.

---

**Academic project — please do not submit as your own work. This is our original project work. Thank you.**
