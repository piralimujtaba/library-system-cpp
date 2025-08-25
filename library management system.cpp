#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <ctime>
#include <vector>

using namespace std;

// ==================== Book Class ====================
class Book {
    string title, author, isbn;
    bool available;

public:
    Book(string t, string a, string i) : title(t), author(a), isbn(i), available(true) {}

    // Getters
    string getTitle() { return title; }
    string getAuthor() { return author; }
    string getISBN() { return isbn; }
    bool isAvailable() { return available; }

    // Setters
    void setAvailability(bool status) { available = status; }
};

// ==================== BookList Class ====================
class BookList {
    struct Node {
        Book book;
        Node* left;
        Node* right;
        Node(Book b) : book(b), left(nullptr), right(nullptr) {}
    };
    Node* root;

    Node* insertNode(Node* node, Book book) {
        if (!node) return new Node(book);
        if (book.getISBN() < node->book.getISBN())
            node->left = insertNode(node->left, book);
        else
            node->right = insertNode(node->right, book);
        return node;
    }

    Node* findNode(Node* node, string isbn) {
        if (!node || node->book.getISBN() == isbn) return node;
        if (isbn < node->book.getISBN())
            return findNode(node->left, isbn);
        return findNode(node->right, isbn);
    }

    void displayInOrder(Node* node) {
        if (node) {
            displayInOrder(node->left);
            cout << "ISBN: " << node->book.getISBN() << ", Title: " << node->book.getTitle()
                 << ", Author: " << node->book.getAuthor() << ", Available: "
                 << (node->book.isAvailable() ? "Yes" : "No") << endl;
            displayInOrder(node->right);
        }
    }

    void deleteTree(Node* node) {
        if (node) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    BookList() : root(nullptr) {}
    ~BookList() { deleteTree(root); }

    void addBook(Book book) {
        root = insertNode(root, book);
    }

    Book* findBook(string isbn) {
        Node* node = findNode(root, isbn);
        return node ? &node->book : nullptr;
    }

    void displayBooks() {
        if (!root) {
            cout << "No books available.\n";
            return;
        }
        displayInOrder(root);
    }
};

// ==================== User Class (for Authentication) ====================
class User {
    string username;
    string password;

public:
    User(string u, string p) : username(u), password(p) {}
    string getUsername() { return username; }
    bool verifyPassword(string p) { return password == p; }
};

// ==================== UserAuth Class (Simple List for Authentication) ====================
class UserAuth {
    vector<User> users;

public:
    void addUser(User user) {
        users.push_back(user);
    }

    User* authenticate(string username, string password) {
        for (auto& user : users) {
            if (user.getUsername() == username && user.verifyPassword(password))
                return &user;
        }
        return nullptr;
    }
};

// ==================== Student Class ====================
class Student {
    string name;
    int regNo;
    stack<Book*> issuedBooks;

public:
    Student(string n, int r) : name(n), regNo(r) {}

    string getName() { return name; }
    int getRegNo() { return regNo; }

    void borrowBook(Book* book) {
        if (!book->isAvailable()) {
            cout << "Book '" << book->getTitle() << "' is not available.\n";
            return;
        }
        issuedBooks.push(book);
        book->setAvailability(false);
        cout << "Book '" << book->getTitle() << "' borrowed by " << name << ".\n";
    }

    void returnBook(Book* book) {
        stack<Book*> temp;
        bool found = false;
        while (!issuedBooks.empty()) {
            Book* current = issuedBooks.top();
            issuedBooks.pop();
            if (current == book) {
                book->setAvailability(true);
                found = true;
                cout << "Book '" << book->getTitle() << "' returned by " << name << ".\n";
            } else {
                temp.push(current);
            }
        }
        while (!temp.empty()) {
            issuedBooks.push(temp.top());
            temp.pop();
        }
        if (!found) cout << "Book '" << book->getTitle() << "' not found in issued books.\n";
    }

    void displayIssuedBooks() {
        if (issuedBooks.empty()) {
            cout << name << " has no books issued.\n";
            return;
        }
        cout << "Books issued to " << name << ":\n";
        stack<Book*> temp = issuedBooks;
        while (!temp.empty()) {
            Book* book = temp.top();
            cout << "- " << book->getTitle() << " by " << book->getAuthor() << endl;
            temp.pop();
        }
    }
};

// ==================== BorrowHistoryStack Class (Stack with Access Control) ====================
struct BorrowRecord {
    Student* student;
    Book* book;
    string borrowDate;
    BorrowRecord(Student* s, Book* b, string d) : student(s), book(b), borrowDate(d) {}
};

class BorrowHistoryStack {
    stack<BorrowRecord> history;

public:
    void addRecord(Student* student, Book* book, string date) {
        history.emplace(student, book, date);
        cout << "Record added: " << student->getName() << " borrowed '" << book->getTitle() << "' on " << date << ".\n";
    }

    void displayHistory(User* authenticatedUser) {
        if (!authenticatedUser) {
            cout << "Access denied: Authentication required to view borrow history.\n";
            return;
        }
        if (history.empty()) {
            cout << "No borrow history.\n";
            return;
        }
        cout << "Borrow history:\n";
        stack<BorrowRecord> temp = history;
        while (!temp.empty()) {
            BorrowRecord record = temp.top();
            cout << "- " << record.student->getName() << " borrowed '" << record.book->getTitle()
                 << "' on " << record.borrowDate << endl;
            temp.pop();
        }
    }
};

// ==================== ReservationQueue Class (Queue) ====================
class ReservationQueue {
    struct Reservation {
        Student* student;
        Book* book;
        Reservation(Student* s, Book* b) : student(s), book(b) {}
    };
    queue<Reservation> reservations;

public:
    void addReservation(Student* student, Book* book) {
        reservations.emplace(student, book);
        cout << "Reservation added for " << student->getName() << " for '" << book->getTitle() << "'.\n";
    }

    void processReservations() {
        if (reservations.empty()) {
            cout << "No reservations to process.\n";
            return;
        }
        Reservation res = reservations.front();
        reservations.pop();
        cout << "Processing reservation for " << res.student->getName() << ".\n";
        if (res.book->isAvailable()) {
            res.student->borrowBook(res.book);
        } else {
            cout << "Book '" << res.book->getTitle() << "' is not available.\n";
        }
    }

    void displayReservations() {
        if (reservations.empty()) {
            cout << "No reservations.\n";
            return;
        }
        cout << "Pending reservations:\n";
        queue<Reservation> temp = reservations;
        while (!temp.empty()) {
            Reservation res = temp.front();
            cout << "- " << res.student->getName() << " reserved '" << res.book->getTitle() << "'.\n";
            temp.pop();
        }
    }
};

// ==================== Utility Functions ====================
string getCurrentDate() {
    time_t now = time(0);
    tm* localTime = localtime(&now);
    string date = to_string(1900 + localTime->tm_year) + "-" +
                  (localTime->tm_mon + 1 < 10 ? "0" : "") + to_string(localTime->tm_mon + 1) + "-" +
                  (localTime->tm_mday < 10 ? "0" : "") + to_string(localTime->tm_mday);
    return date;
}

string getValidString(string prompt) {
    string input;
    cout << prompt;
    getline(cin >> ws, input);
    while (input.empty()) {
        cout << "Input cannot be empty. " << prompt;
        getline(cin, input);
    }
    return input;
}

int getValidInt(string prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cout << "Invalid input. " << prompt;
        cin.clear();
        cin.ignore(10000, '\n');
    }
    cin.ignore(10000, '\n');
    return value;
}

// ==================== Main Program Functions ====================
void librarianView(BookList& bookList, ReservationQueue& reservationQueue, UserAuth& auth, BorrowHistoryStack& borrowHistory) {
    string username = getValidString("Enter librarian username: ");
    string password = getValidString("Enter password: ");
    User* user = auth.authenticate(username, password);
    if (!user) {
        cout << "Authentication failed.\n";
        return;
    }

    while (true) {
        cout << "\n--- Librarian Menu ---\n1. Add Book\n2. View Books\n3. View Reservations\n4. Process Reservation\n5. View Borrow History\n6. Back\n";
        int choice = getValidInt("Enter choice: ");
        switch (choice) {
            case 1: {
                string title = getValidString("Enter book title: ");
                string author = getValidString("Enter author name: ");
                string isbn = getValidString("Enter ISBN: ");
                bookList.addBook(Book(title, author, isbn));
                break;
            }
            case 2:
                bookList.displayBooks();
                break;
            case 3:
                reservationQueue.displayReservations();
                break;
            case 4:
                reservationQueue.processReservations();
                break;
            case 5:
                borrowHistory.displayHistory(user);
                break;
            case 6:
                return;
            default:
                cout << "Invalid choice.\n";
        }
    }
}

void studentView(BookList& bookList, ReservationQueue& reservationQueue, BorrowHistoryStack& borrowHistory) {
    string name = getValidString("Enter your name: ");
    int regNo = getValidInt("Enter your registration number: ");
    Student* student = new Student(name, regNo);

    while (true) {
        cout << "\n--- Student Menu ---\n1. View Books\n2. Borrow Book\n3. Return Book\n4. View Issued Books\n5. Back\n";
        int choice = getValidInt("Enter choice: ");
        switch (choice) {
            case 1:
                bookList.displayBooks();
                break;
            case 2: {
                string isbn = getValidString("Enter ISBN to borrow: ");
                Book* book = bookList.findBook(isbn);
                if (book) {
                    reservationQueue.addReservation(student, book);
                    borrowHistory.addRecord(student, book, getCurrentDate());
                } else {
                    cout << "Book not found.\n";
                }
                break;
            }
            case 3: {
                string isbn = getValidString("Enter ISBN to return: ");
                Book* book = bookList.findBook(isbn);
                if (book) {
                    student->returnBook(book);
                } else {
                    cout << "Book not found.\n";
                }
                break;
            }
            case 4:
                student->displayIssuedBooks();
                break;
            case 5:
                delete student;
                return;
            default:
                cout << "Invalid choice.\n";
        }
    }
}

// ==================== Main Function ====================
int main() {
    BookList bookList;
    bookList.addBook(Book("The Great Gatsby", "F. Scott Fitzgerald", "9780743273565"));
    bookList.addBook(Book("1984", "George Orwell", "9780451524935"));
    bookList.addBook(Book("To Kill a Mockingbird", "Harper Lee", "9780061120084"));

    ReservationQueue reservationQueue;
    BorrowHistoryStack borrowHistory;
    UserAuth auth;
    auth.addUser(User("admin", "securepass123"));

    while (true) {
        cout << "\n----- Secure Library System -----\n1. Librarian\n2. Student\n3. Exit\n";
        int choice = getValidInt("Enter choice: ");
        switch (choice) {
            case 1:
                librarianView(bookList, reservationQueue, auth, borrowHistory);
                break;
            case 2:
                studentView(bookList, reservationQueue, borrowHistory);
                break;
            case 3:
                cout << "Goodbye!\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}