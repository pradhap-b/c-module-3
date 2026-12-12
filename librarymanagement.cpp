
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

class Book {
public:
    int bookID;
    string title, author;
    bool available;

    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        available = true;
    }
};

class Member {
public:
    int memberID;
    string name;
    vector<int> borrowedBooks;

    Member(int id, string n) {
        memberID = id;
        name = n;
    }
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;

public:
    // Add a new book
    void addBook() {
        int id;
        string title, author;

        cout << "Enter Book ID: ";
        cin >> id;

        for (auto &b : books) {
            if (b.bookID == id) {
                cout << "Book ID already exists!\n";
                return;
            }
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        books.emplace_back(id, title, author);

        cout << "Book added successfully!\n";
    }

    // Add a new member
    void addMember() {
        int id;
        string name;

        cout << "Enter Member ID: ";
        cin >> id;

        for (auto &m : members) {
            if (m.memberID == id) {
                cout << "Member ID already exists!\n";
                return;
            }
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Member Name: ";
        getline(cin, name);

        members.emplace_back(id, name);

        cout << "Member registered successfully!\n";
    }

    // Display all books
    void displayBooks() {
        if (books.empty()) {
            cout << "No books available!\n";
            return;
        }

        cout << "\n------ BOOK LIST ------\n";

        for (auto &b : books) {
            cout << "\nBook ID: " << b.bookID;
            cout << "\nTitle: " << b.title;
            cout << "\nAuthor: " << b.author;
            cout << "\nStatus: "
                 << (b.available ? "Available" : "Issued");
            cout << "\n----------------------\n";
        }
    }

    // Display all members
    void displayMembers() {
        if (members.empty()) {
            cout << "No members registered!\n";
            return;
        }

        cout << "\n------ MEMBER LIST ------\n";

        for (auto &m : members) {
            cout << "\nMember ID: " << m.memberID;
            cout << "\nName: " << m.name;
            cout << "\nBorrowed Books: ";

            for (int id : m.borrowedBooks) {
                cout << id << " ";
            }

            cout << "\n-------------------------\n";
        }
    }

    // Issue a book
    void issueBook() {
        int bookID, memberID;

        cout << "Enter Book ID: ";
        cin >> bookID;

        cout << "Enter Member ID: ";
        cin >> memberID;

        Book* book = nullptr;
        Member* member = nullptr;

        for (auto &b : books) {
            if (b.bookID == bookID) {
                book = &b;
                break;
            }
        }

        for (auto &m : members) {
            if (m.memberID == memberID) {
                member = &m;
                break;
            }
        }

        if (book == nullptr || member == nullptr) {
            cout << "Book or Member not found!\n";
            return;
        }

        if (!book->available) {
            cout << "Book is already issued!\n";
            return;
        }

        book->available = false;
        member->borrowedBooks.push_back(bookID);

        cout << "Book issued successfully!\n";
    }

    // Return a book
    void returnBook() {
        int bookID, memberID;

        cout << "Enter Book ID: ";
        cin >> bookID;

        cout << "Enter Member ID: ";
        cin >> memberID;

        Book* book = nullptr;
        Member* member = nullptr;

        for (auto &b : books) {
            if (b.bookID == bookID) {
                book = &b;
                break;
            }
        }

        for (auto &m : members) {
            if (m.memberID == memberID) {
                member = &m;
                break;
            }
        }

        if (book == nullptr || member == nullptr) {
            cout << "Book or Member not found!\n";
            return;
        }

        if (book->available) {
            cout << "Book is not currently issued!\n";
            return;
        }

        for (auto it = member->borrowedBooks.begin();
             it != member->borrowedBooks.end(); ++it) {

            if (*it == bookID) {
                member->borrowedBooks.erase(it);
                book->available = true;
                cout << "Book returned successfully!\n";
                return;
            }
        }

        cout << "This member did not borrow this book!\n";
    }

    // Search book by title or author
    void searchBook() {
        string keyword;
        bool found = false;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Book Title or Author: ";
        getline(cin, keyword);

        for (auto &b : books) {
            if (b.title.find(keyword) != string::npos ||
                b.author.find(keyword) != string::npos) {

                cout << "\nBook Found!";
                cout << "\nBook ID: " << b.bookID;
                cout << "\nTitle: " << b.title;
                cout << "\nAuthor: " << b.author;
                cout << "\nStatus: "
                     << (b.available ? "Available" : "Issued");
                cout << "\n";

                found = true;
            }
        }

        if (!found) {
            cout << "No matching books found!\n";
        }
    }

    // Save records to file
    void saveData() {
        ofstream file("library_data.txt");

        if (!file) {
            cout << "Error saving data!\n";
            return;
        }

        file << books.size() << "\n";

        for (auto &b : books) {
            file << b.bookID << "\n";
            file << b.title << "\n";
            file << b.author << "\n";
            file << b.available << "\n";
        }

        file << members.size() << "\n";

        for (auto &m : members) {
            file << m.memberID << "\n";
            file << m.name << "\n";
            file << m.borrowedBooks.size() << "\n";

            for (int id : m.borrowedBooks) {
                file << id << "\n";
            }
        }

        file.close();
    }

    // Load saved records
    void loadData() {
        ifstream file("library_data.txt");

        if (!file) return;

        size_t count;

        if (!(file >> count)) return;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        for (size_t i = 0; i < count; i++) {
            int id;
            string title, author;
            bool available;

            if (!(file >> id)) return;
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, title) ||
                !getline(file, author) ||
                !(file >> available)) return;

            file.ignore(numeric_limits<streamsize>::max(), '\n');

            books.emplace_back(id, title, author);
            books.back().available = available;
        }

        if (!(file >> count)) return;
        file.ignore(numeric_limits<streamsize>::max(), '\n');

        for (size_t i = 0; i < count; i++) {
            int id;
            string name;
            size_t borrowedCount;

            if (!(file >> id)) return;
            file.ignore(numeric_limits<streamsize>::max(), '\n');

            if (!getline(file, name) || !(file >> borrowedCount))
                return;

            Member member(id, name);

            for (size_t j = 0; j < borrowedCount; j++) {
                int bookID;
                if (!(file >> bookID)) return;
                member.borrowedBooks.push_back(bookID);
            }

            file.ignore(numeric_limits<streamsize>::max(), '\n');
            members.push_back(member);
        }

        file.close();
    }
};

// Main function
int main() {
    Library library;

    library.loadData();

    int choice;

    do {
        cout << "\n================================\n";
        cout << "    LIBRARY MANAGEMENT SYSTEM\n";
        cout << "================================\n";
        cout << "1. Add Book\n";
        cout << "2. Add Member\n";
        cout << "3. Display Books\n";
        cout << "4. Display Members\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Search Book\n";
        cout << "8. Exit\n";
        cout << "================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice) {
            case 1:
                library.addBook();
                break;

            case 2:
                library.addMember();
                break;

            case 3:
                library.displayBooks();
                break;

            case 4:
                library.displayMembers();
                break;

            case 5:
                library.issueBook();
                break;

            case 6:
                library.returnBook();
                break;

            case 7:
                library.searchBook();
                break;

            case 8:
                library.saveData();
                cout << "Data saved successfully!\n";
                cout << "Thank you for using the system!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
}
