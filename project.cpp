#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>
#include <stack>

using namespace std;

// ==========================================
// Data Structures
// ==========================================

// 1. Doubly Linked List Node: Holds all book info, plus list pointers.
struct BookNode {
    string id;
    string title;
    string author;
    bool isAvailable;
    
    // 2. Queue: Manages reservation requests for when the book is borrowed
    queue<string> reservationQueue;
    
    // Doubly Linked List pointers
    BookNode* prev;
    BookNode* next;

    // A simple constructor to initialize data
    BookNode(string bookId, string bookTitle, string bookAuthor) {
        id = bookId;
        title = bookTitle;
        author = bookAuthor;
        isAvailable = true;
        prev = nullptr;
        next = nullptr;
    }
};

// Data structure for our Stack history
struct Action {
    string type;   // "BORROW", "RETURN", or "ADD"
    string bookId; 
    string userId; // Only used during "BORROW"
};

// ==========================================
// Library System (Features)
// ==========================================

class Library {
private:
    BookNode* head;
    BookNode* tail;

    // 3. Hash Map: Fast O(1) lookup linking Book ID -> Pointer-to-Node
    unordered_map<string, BookNode*> bookMap;

    // 4. Stack: Maintains a reversible history of actions
    stack<Action> history;

public:
    Library() {
        head = nullptr;
        tail = nullptr;
    }

    // Module 1: Add Book to Catalog
    void addBook(string id, string title, string author) {
        if (bookMap.find(id) != bookMap.end()) {
            cout << "Error: Book ID already exists!\n";
            return;
        }

        // Insert a new book node
        BookNode* newNode = new BookNode(id, title, author);

        // Put it at the end of the linked list
        if (head == nullptr) {
            // First book in the list
            head = newNode;
            tail = newNode;
        } else {
            // Add to the tail end
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }

        // Add to hash map for easy lookup later
        bookMap[id] = newNode;

        // Push action to history
        history.push({"ADD", id, ""});

        cout << "Added: " << title << "\n";
    }

    // Module 2: Borrow Book
    void borrowBook(string bookId, string userId) {
        if (bookMap.find(bookId) == bookMap.end()) {
            cout << "Error: Book not found.\n";
            return;
        }

        BookNode* book = bookMap[bookId];

        if (book->isAvailable) {
            // Mark as borrowed
            book->isAvailable = false;
            cout << "Success: " << userId << " just borrowed '" << book->title << "'\n";
            
            // Log to history stack
            history.push({"BORROW", bookId, userId});
        } else {
            // If unavailable, enqueue the user
            book->reservationQueue.push(userId);
            cout << "Notice: Book is borrowed. " << userId << " added to reservation queue.\n";
        }
    }

    // Module 3: Return Book
    void returnBook(string bookId) {
        if (bookMap.find(bookId) == bookMap.end()) {
            cout << "Error: Book not found.\n";
            return;
        }

        BookNode* book = bookMap[bookId];

        if (book->isAvailable) {
            cout << "Book is already returned and available.\n";
            return;
        }

        // Log return to stack
        history.push({"RETURN", bookId, ""});

        // Give it to the next queue waiting user, if one exists
        if (!book->reservationQueue.empty()) {
            string nextUser = book->reservationQueue.front();
            book->reservationQueue.pop();
            cout << "Success: Book returned, but instantly given to queued user: " << nextUser << "\n";
        } else {
            // Otherwise, make it fully available
            book->isAvailable = true;
            cout << "Success: '" << book->title << "' returned and is fully available.\n";
        }
    }

    // Module 4: Search Book
    void searchBook(string bookId) {
        // Checking hash map for quick O(1) lookup
        if (bookMap.find(bookId) != bookMap.end()) {
            BookNode* book = bookMap[bookId];
            cout << "\nFound -> ID:     " << book->id << "\n";
            cout << "         Title:  " << book->title << " by " << book->author << "\n";
            cout << "         Status: " << (book->isAvailable ? "Available" : "Borrowed") << "\n";
            cout << "         Queue:  " << book->reservationQueue.size() << " people waiting\n";
        } else {
            cout << "Could not find a book with ID: " << bookId << "\n";
        }
    }

    // Module 5: Borrow/Return History
    void undoAction() {
        if (history.empty()) {
            cout << "No history to undo.\n";
            return;
        }

        Action last = history.top();
        history.pop();

        if (bookMap.find(last.bookId) == bookMap.end()) return;
        BookNode* book = bookMap[last.bookId];

        if (last.type == "BORROW") {
            book->isAvailable = true;
            cout << "Undo: Book '" << book->title << "' is now available again.\n";
        } else if (last.type == "RETURN") {
            book->isAvailable = false;
            cout << "Undo: Book '" << book->title << "' is marked borrowed again.\n";
        } else if (last.type == "ADD") {
            book->isAvailable = false; // Simple undo for Add
            cout << "Undo: Book is hidden.\n";
        }
    }

    // Forward List Traversal
    void displayForward() {
        cout << "\n--- Full Catalog (Forward) ---\n";
        BookNode* curr = head;
        while (curr != nullptr) {
            cout << "ID: " << curr->id << " | Title: " << curr->title << "\n";
            curr = curr->next;
        }
        cout << "------------------------------\n";
    }

    // Backward Traversal Tracking
    void displayBackward() {
        cout << "\n--- Full Catalog (Backward) ---\n";
        BookNode* curr = tail;
        while (curr != nullptr) {
            cout << "ID: " << curr->id << " | Title: " << curr->title << "\n";
            curr = curr->prev;
        }
        cout << "------------------------------\n";
    }

    // Clean up memory
    ~Library() {
        BookNode* curr = head;
        while (curr != nullptr) {
            BookNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
    }
};

// ==========================================
// Main Application Loop
// ==========================================
int main() {
    Library library;

    // Load initial sample
    library.addBook("B1", "Learn Data Structures", "John Doe");
    library.addBook("B2", "C++ For Beginners", "Jane Smith");

    int choice;
    string id, title, author, uid;

    while (true) {
        cout << "\n===== Library System =====\n";
        cout << "1. Add Book\n";
        cout << "2. Borrow Book\n";
        cout << "3. Return Book\n";
        cout << "4. Search Book\n";
        cout << "5. Show Catalog (Forward)\n";
        cout << "6. Show Catalog (Backward)\n";
        cout << "7. Undo Last Action\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            cout << "Enter Book ID: "; cin >> id;
            cout << "Enter Title: "; cin.ignore(); getline(cin, title);
            cout << "Enter Author: "; getline(cin, author);
            library.addBook(id, title, author);
        } else if (choice == 2) {
            cout << "Enter Book ID: "; cin >> id;
            cout << "Your User ID: "; cin >> uid;
            library.borrowBook(id, uid);
        } else if (choice == 3) {
            cout << "Enter Book ID: "; cin >> id;
            library.returnBook(id);
        } else if (choice == 4) {
            cout << "Enter Book ID: "; cin >> id;
            library.searchBook(id);
        } else if (choice == 5) {
            library.displayForward();
        } else if (choice == 6) {
            library.displayBackward();
        } else if (choice == 7) {
            library.undoAction();
        } else if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}
