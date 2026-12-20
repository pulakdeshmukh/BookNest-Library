
# UML Class Diagram

```mermaid
classDiagram

    class LibraryItem {
        <<abstract>>
        #int id
        #string title
        #string author
        +LibraryItem(int, string, string)
        +getId() int
        +getTitle() string
        +getAuthor() string
        +display() void
    }

    class Book {
        -bool available
        +Book(int, string, string, bool)
        +isAvailable() bool
        +issue() void
        +returnBook() void
        +display() void
    }

    class Library {
        -unordered_map books
        -string filename
        +Library(string)
        +addBook(int, string, string) void
        +listBooks() void
        +searchBook(string) void
        +issueBook(int) void
        +returnBook(int) void
        +saveToFile() void
        +loadFromFile() void
    }

    LibraryItem <|-- Book : inherits
    Library *-- Book : manages
```

## Relationship Explanation

1. **Inheritance:** Book inherits from LibraryItem.
2. **Composition:** Library manages Book objects using an unordered_map.
3. **Polymorphism:** The display() function is virtual in LibraryItem and overridden in Book.
4. **Encapsulation:** Book stores availability as a private data member.
