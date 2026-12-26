
#include <iostream>
#include <unordered_map>
#include <set>
#include <queue>
#include <string>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
};

int main() {
    // Three data structures
    unordered_map<int, Book> library;
    set<string> titles;
    priority_queue<pair<int, int> > requests;

    int choice;

    do {
        cout << "\nLIBRARY MANAGEMENT SYSTEM\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book\n";
        cout << "3. Display All Titles\n";
        cout << "4. Add Borrow Request\n";
        cout << "5. Process Borrow Request\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Book b;

            cout << "Enter book ID: ";
            cin >> b.id;

            if (library.count(b.id)) {
                cout << "Book ID already exists.\n";
                continue;
            }

            cin.ignore();

            cout << "Enter title: ";
            getline(cin, b.title);

            cout << "Enter author: ";
            getline(cin, b.author);

            library[b.id] = b;
            titles.insert(b.title);

            cout << "Book added successfully.\n";
        }

        else if (choice == 2) {
            int id;

            cout << "Enter book ID: ";
            cin >> id;

            if (library.count(id)) {
                cout << "Book found!\n";
                cout << "Title: " << library[id].title << endl;
                cout << "Author: " << library[id].author << endl;
            } else {
                cout << "Book not found.\n";
            }
        }

        else if (choice == 3) {
            cout << "BOOK TITLES\n";

            for (set<string>::iterator it = titles.begin();
                 it != titles.end(); it++) {
                cout << *it << endl;
            }
        }

        else if (choice == 4) {
            int id, priority;

            cout << "Enter book ID: ";
            cin >> id;

            if (!library.count(id)) {
                cout << "Book does not exist.\n";
                continue;
            }

            cout << "Enter request priority: ";
            cin >> priority;

            requests.push(make_pair(priority, id));

            cout << "Borrow request added.\n";
        }

        else if (choice == 5) {
            if (requests.empty()) {
                cout << "No pending requests.\n";
            } else {
                int priority = requests.top().first;
                int id = requests.top().second;
                requests.pop();

                cout << "Processing request:\n";
                cout << "Book: " << library[id].title << endl;
                cout << "Priority: " << priority << endl;
            }
        }

    } while (choice != 6);

    cout << "Program closed.\n";

    return 0;
}




