#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// Custom exception for library-related errors.
class LibraryException : public runtime_error {
public:
    explicit LibraryException(const string& message) : runtime_error(message) {}
};

// Abstract base class: demonstrates inheritance and runtime polymorphism.
class LibraryItem {
protected:
    int id;
    string title;
    string author;

public:
    LibraryItem(int itemId, const string& itemTitle, const string& itemAuthor)
        : id(itemId), title(itemTitle), author(itemAuthor) {}

    virtual ~LibraryItem() = default;

    int getId() const { return id; }
    string getTitle() const { return title; }
    string getAuthor() const { return author; }

    virtual void display() const = 0;
};

// Book inherits LibraryItem and implements its virtual function.
class Book : public LibraryItem {
private:
    bool available;

public:
    Book(int bookId, const string& bookTitle, const string& bookAuthor,
         bool isAvailable = true)
        : LibraryItem(bookId, bookTitle, bookAuthor), available(isAvailable) {}

    bool isAvailable() const { return available; }
    void issue() { available = false; }
    void returnBook() { available = true; }

    void display() const override {
        cout << id << " | " << title << " | " << author << " | "
             << (available ? "Available" : "Issued") << '\n';
    }
};

class Library {
private:
    unordered_map<int, Book> books;
    const string filename;

    static string trim(const string& value) {
        const size_t first = value.find_first_not_of(" \t\r\n");
        if (first == string::npos) return "";
        const size_t last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    static void validateText(const string& value, const string& fieldName) {
        if (trim(value).empty())
            throw LibraryException(fieldName + " cannot be empty.");
        if (value.find('|') != string::npos ||
            value.find('\n') != string::npos ||
            value.find('\r') != string::npos)
            throw LibraryException(fieldName + " cannot contain '|', or a newline.");
    }

public:
    explicit Library(const string& file) : filename(file) {
        loadFromFile();
    }

    void addBook(int id, const string& title, const string& author) {
        if (id <= 0) throw LibraryException("Book ID must be a positive number.");
        validateText(title, "Title");
        validateText(author, "Author");

        if (books.find(id) != books.end())
            throw LibraryException("A book with this ID already exists.");

        books.emplace(id, Book(id, trim(title), trim(author), true));
        saveToFile();
        cout << "Book added successfully.\n";
    }

    void listBooks() const {
        if (books.empty()) {
            cout << "No books found in the library.\n";
            return;
        }

        vector<int> ids;
        ids.reserve(books.size());
        for (const auto& entry : books) ids.push_back(entry.first);
        sort(ids.begin(), ids.end());

        cout << "\nID | Title | Author | Status\n";
        cout << "-----------------------------------------------\n";
        for (int bookId : ids) {
            // Calling the derived class implementation through its object.
            books.at(bookId).display();
        }
    }

    void searchBook(const string& keyword) const {
        const string query = trim(keyword);
        if (query.empty()) throw LibraryException("Search text cannot be empty.");

        bool found = false;
        for (const auto& entry : books) {
            const Book& book = entry.second;
            string title = book.getTitle();
            string author = book.getAuthor();
            string q = query;

            auto lower = [](string& text) {
                transform(text.begin(), text.end(), text.begin(),
                          [](unsigned char c) { return static_cast<char>(tolower(c)); });
            };
            lower(title);
            lower(author);
            lower(q);

            if (title.find(q) != string::npos || author.find(q) != string::npos) {
                if (!found) cout << "\nMatching books:\n";
                book.display();
                found = true;
            }
        }
        if (!found) cout << "No matching book found.\n";
    }

    void issueBook(int id) {
        auto it = books.find(id);
        if (it == books.end()) throw LibraryException("Book ID not found.");
        if (!it->second.isAvailable())
            throw LibraryException("This book is already issued.");

        it->second.issue();
        saveToFile();
        cout << "Book issued successfully.\n";
    }

    void returnBook(int id) {
        auto it = books.find(id);
        if (it == books.end()) throw LibraryException("Book ID not found.");
        if (it->second.isAvailable())
            throw LibraryException("This book is not currently issued.");

        it->second.returnBook();
        saveToFile();
        cout << "Book returned successfully.\n";
    }

    void saveToFile() const {
        ofstream out(filename);
        if (!out)
            throw LibraryException("Unable to open data file for writing: " + filename);

        vector<int> ids;
        ids.reserve(books.size());
        for (const auto& entry : books) ids.push_back(entry.first);
        sort(ids.begin(), ids.end());

        for (int bookId : ids) {
            const Book& book = books.at(bookId);
            out << book.getId() << '|'
                << book.getTitle() << '|'
                << book.getAuthor() << '|'
                << (book.isAvailable() ? 1 : 0) << '\n';
        }
        if (!out) throw LibraryException("An error occurred while saving the data file.");
    }

    void loadFromFile() {
        ifstream in(filename);
        if (!in) {
            // A missing file is normal on the first run; it will be created on save.
            return;
        }

        string line;
        int lineNumber = 0;
        while (getline(in, line)) {
            ++lineNumber;
            if (trim(line).empty()) continue;

            vector<string> fields;
            size_t start = 0;
            size_t separator;
            while ((separator = line.find('|', start)) != string::npos) {
                fields.push_back(line.substr(start, separator - start));
                start = separator + 1;
            }
            fields.push_back(line.substr(start));

            if (fields.size() != 4)
                throw LibraryException("Invalid data format at line " + to_string(lineNumber) + ".");

            try {
                size_t used = 0;
                int bookId = stoi(fields[0], &used);
                if (used != fields[0].size() || bookId <= 0)
                    throw LibraryException("Invalid book ID at line " + to_string(lineNumber) + ".");

                if (fields[3] != "0" && fields[3] != "1")
                    throw LibraryException("Invalid availability value at line " + to_string(lineNumber) + ".");

                validateText(fields[1], "Title");
                validateText(fields[2], "Author");

                auto inserted = books.emplace(
                    bookId, Book(bookId, trim(fields[1]), trim(fields[2]), fields[3] == "1"));
                if (!inserted.second)
                    throw LibraryException("Duplicate book ID at line " + to_string(lineNumber) + ".");
            } catch (const invalid_argument&) {
                throw LibraryException("Invalid numeric data at line " + to_string(lineNumber) + ".");
            } catch (const out_of_range&) {
                throw LibraryException("Book ID is out of range at line " + to_string(lineNumber) + ".");
            }
        }
    }
};

int readInt(const string& prompt) {
    int value;
    cout << prompt;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw LibraryException("Please enter a valid whole number.");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

int main() {
    try {
        Library library("data/books.txt");
        cout << "====================================\n";
        cout << "       LIBRARY MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        bool running = true;
        while (running) {
            cout << "\n1. Add book\n"
                 << "2. List all books\n"
                 << "3. Search book\n"
                 << "4. Issue book\n"
                 << "5. Return book\n"
                 << "6. Save and exit\n";

            try {
                int choice = readInt("Enter your choice: ");
                switch (choice) {
                    case 1: {
                        int id = readInt("Enter book ID: ");
                        string title = readLine("Enter title: ");
                        string author = readLine("Enter author: ");
                        library.addBook(id, title, author);
                        break;
                    }
                    case 2:
                        library.listBooks();
                        break;
                    case 3: {
                        string keyword = readLine("Enter title or author to search: ");
                        library.searchBook(keyword);
                        break;
                    }
                    case 4: {
                        int id = readInt("Enter book ID to issue: ");
                        library.issueBook(id);
                        break;
                    }
                    case 5: {
                        int id = readInt("Enter book ID to return: ");
                        library.returnBook(id);
                        break;
                    }
                    case 6:
                        library.saveToFile();
                        cout << "Data saved. Thank you for using the system!\n";
                        running = false;
                        break;
                    default:
                        cout << "Invalid menu choice. Please select 1 to 6.\n";
                }
            } catch (const LibraryException& ex) {
                cout << "Error: " << ex.what() << '\n';
            }
        }
    } catch (const exception& ex) {
        cerr << "Fatal error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}
