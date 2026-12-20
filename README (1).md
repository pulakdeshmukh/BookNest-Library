# Library Management System (C++)

A console-based mini project for Practical 12. It demonstrates OOP, STL, exception handling, file handling, and Git-based development.

## 1. Problem statement

A small library needs a simple way to maintain book records and track whether each book is available or issued. This application lets a librarian add, search, list, issue, and return books. Records are stored in a text file so they remain available after the program closes.

## 2. Users

- **Librarian:** maintains the book catalogue and records issue/return operations.
- **Library staff:** searches and checks the availability of books.

## 3. Features

- Add a book with a unique positive ID, title, and author.
- List all books in ascending ID order.
- Search by part of a title or author name (case-insensitive).
- Issue only an available book.
- Return only a currently issued book.
- Automatically load data at startup and save after changes.
- Display clear messages for invalid IDs, duplicate IDs, invalid input, and invalid operations.

## 4. OOP and STL concepts used

| Concept | Implementation |
|---|---|
| Encapsulation | `Book` keeps availability private; data is accessed through methods. |
| Inheritance | `Book` inherits from the abstract `LibraryItem` class. |
| Polymorphism | `LibraryItem::display()` is virtual and `Book` overrides it. |
| Constructors | `LibraryItem` and `Book` initialize object data. |
| STL | `unordered_map<int, Book>` stores records; `vector<int>` and `sort()` order IDs. |
| Exception handling | `LibraryException` reports invalid operations and file errors; `try/catch` handles them. |
| File handling | `ifstream` loads `data/books.txt`; `ofstream` saves it. |

## 5. Project structure

```text
Library_Management_System/
├── main.cpp
├── README.md
├── UML.md
├── .gitignore
├── sample_output.txt
└── data/
    └── books.txt
```

## 6. Data file format

Each line in `data/books.txt` contains:

```text
book_id|title|author|availability
```

Availability is `1` for available and `0` for issued. The `|` character is reserved as a separator and must not be used in titles or author names.

## 7. Compile and run

You need a C++ compiler that supports C++17 (for example, g++).

### Linux / macOS

Open a terminal in the project directory:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o library_app
./library_app
```

### Windows (MinGW)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o library_app.exe
library_app.exe
```

Run the program from the project root folder so the relative path `data/books.txt` is found. If the data file does not exist, the program starts with an empty catalogue and creates the file when a record is saved.

## 8. Sample demonstration

The repository includes sample records in `data/books.txt` and a sample interaction in `sample_output.txt`. Try these demonstrations:

1. List all books.
2. Search for `programming`.
3. Issue book ID `102`.
4. Try issuing ID `102` again (error case).
5. Return book ID `102`.
6. Try returning ID `102` again (error case).
7. Exit and restart to confirm that data is retained.

## 9. Git and GitHub workflow

Create a new GitHub repository named `Library-Management-System` (do not initialize it with a README if you already have this project folder).

Run these commands from the project directory:

```bash
git init
git add .
git commit -m "Create library management project structure"

git add main.cpp
git commit -m "Implement book classes and library operations"

git add data/books.txt
git commit -m "Add sample library records and file persistence"

git add README.md UML.md sample_output.txt .gitignore
git commit -m "Add documentation UML and demonstration output"

git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/Library-Management-System.git
git push -u origin main
```

Replace `YOUR-USERNAME` with your GitHub username. If the remote is already configured, do not add it again; use `git remote -v` to check.

## 10. Testing checklist

- [ ] Add a book using a new positive ID.
- [ ] Try adding a duplicate ID.
- [ ] List and search for a book.
- [ ] Issue an available book.
- [ ] Try issuing the same book again.
- [ ] Return an issued book.
- [ ] Try returning a book that is already available.
- [ ] Try an unknown book ID.
- [ ] Enter text when a menu number is requested.
- [ ] Exit and restart to confirm saved records reload.

## 11. Limitations / future scope

This mini project stores a single catalogue on one computer. It does not maintain member accounts, due dates, fines, or multiple simultaneous users. These can be added in a future version.

## 12. Result

The Library Management System was implemented successfully using C++17. It applies classes, inheritance, polymorphism, STL containers, custom exception handling, and file input/output to manage book records in a console-based application.
