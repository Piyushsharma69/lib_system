#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream> // For parsing
using namespace std;

// Book Class
class Book {
public:
    int bookID;
    string title;
    string author;
    float price;
    int availableCopies;

    // Constructor
    Book(int bID = 0, string t = "", string a = "", float p = 0.0, int copies = 0) {
        bookID = bID;
        title = t;
        author = a;
        price = p;
        availableCopies = copies;
    }

    // Display Book Details
    void displayDetails() const {
        cout << "Book ID: " << bookID << "\nTitle: " << title
             << "\nAuthor: " << author << "\nPrice: $" << price
             << "\nAvailable Copies: " << availableCopies << "\n";
        cout << "--------------------------------------\n";
    }
};

// Student Class
class Student {
public:
    int studentID;
    string name;
    string course;
    int mobile_no;

    // Constructor
    Student(int sID = 0, string n = "", string c = "", int  m =0) {
        studentID = sID;
        name = n;
        course = c;
        mobile_no=m;
    }

    // Display Student Details
    void displayDetails() const {
        cout << "Student ID: " << studentID << "\nName: " << name
             << "\nCourse: " << course << "\n";
        cout << "--------------------------------------\n";
    }
};

// Library Class
class Library {
private:
    vector<Book> books;
    vector<Student> students;

    // Helper function to load books from file
    vector<Book> loadBooksFromFile() {
        vector<Book> books;
        ifstream inFile("books.txt");
        if (inFile.is_open()) {
            string line;
            while (getline(inFile, line)) {
                stringstream ss(line);
                int bID, copies;
                float price;
                string title, author, temp;

                getline(ss, temp, ',');
                bID = stoi(temp);
                getline(ss, title, ',');
                getline(ss, author, ',');
                getline(ss, temp, ',');
                price = stof(temp);
                getline(ss, temp, ',');
                copies = stoi(temp);

                books.push_back(Book(bID, title, author, price, copies));
            }
            inFile.close();
        } else {
            cout << "No books found. File missing or empty.\n";
        }
        return books;
    }

    // Helper function to load students from file
    vector<Student> loadStudentsFromFile() {
        vector<Student> students;
        ifstream inFile("students.txt");
        if (inFile.is_open()) {
            string line;
            while (getline(inFile, line)) {
                stringstream ss(line);
                int sID;
                string name, course, temp;

                getline(ss, temp, ',');
                sID = stoi(temp);
                getline(ss, name, ',');
                getline(ss, course, ',');

                students.push_back(Student(sID, name, course));
            }
            inFile.close();
        } else {
            cout << "No students found. File missing or empty.\n";
        }
        return students;
    }

    // Save books to file
    void saveBooksToFile() {
        ofstream outFile("books.txt", ios::trunc);
        if (outFile.is_open()) {
            for (const auto &book : books) {
                outFile << book.bookID << "," << book.title << "," << book.author
                        << "," << book.price << "," << book.availableCopies << "\n";
            }
            outFile.close();
        } else {
            cerr << "Error opening file for saving books!\n";
        }
    }

    // Save students to file
    void saveStudentsToFile() {
        ofstream outFile("students.txt", ios::trunc);
        if (outFile.is_open()) {
            for (const auto &student : students) {
                outFile << student.studentID << "," << student.name << "," << student.course << "\n";
            }
            outFile.close();
        } else {
            cerr << "Error opening file for saving students!\n";
        }
    }

    // Save issued book details
    void saveIssuedBook(int studentID, const Book &book) {
        ofstream outFile("issued_books.txt", ios::app);
        if (outFile.is_open()) {
            outFile << studentID << "," << book.bookID << "," << book.title << "," << book.author << "\n";
            outFile.close();
        } else {
            cerr << "Error opening file for saving issued book details!\n";
        }
    }

    // Helper function to remove an issued book record from the issued_books.txt file
    void removeIssuedBook(int studentID, int bookID) {
        ifstream inFile("issued_books.txt");
        ofstream outFile("temp.txt");
        string line;

        bool found = false;

        // Copy all lines except the one that matches the studentID and bookID
        while (getline(inFile, line)) {
            stringstream ss(line);
            int tempStudentID, tempBookID;
            string title, author;

            getline(ss, title, ',');
            getline(ss, author, ',');
            getline(ss, title, ',');  // Skip the title and author
            tempStudentID = stoi(line.substr(0, line.find(',')));
            tempBookID = stoi(line.substr(line.find(',') + 1, line.find(',', line.find(',') + 1)));

            if (!(tempStudentID == studentID && tempBookID == bookID)) {
                outFile << line << "\n";  // Keep the record if it doesn't match
            } else {
                found = true;  // We found and removed the issued book record
            }
        }

        inFile.close();
        outFile.close();

        // Replace the old file with the new one
        if (found) {
            remove("issued_books.txt");
            rename("temp.txt", "issued_books.txt");
        } else {
            cout << "No issued book record found for this student and book.\n";
            remove("temp.txt");
        }
    }

public:
    Library() {
        books = loadBooksFromFile();
        students = loadStudentsFromFile();
    }

    // Add a new book
    void addBook() {
        int id, copies;
        string title, author;
        float price;

        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);
        cout << "Enter Price: ";
        cin >> price;
        cout << "Enter Available Copies: ";
        cin >> copies;

        books.push_back(Book(id, title, author, price, copies));
        saveBooksToFile();
        cout << "Book added successfully.\n";
    }

    // Display all books
    void displayBooks() {
        if (books.empty()) {
            cout << "No books available.\n";
        } else {
            for (const auto &book : books) {
                book.displayDetails();
            }
        }
    }

    // Issue a book
    void issueBook() {
        int bookID, studentID;
        cout << "Enter Student ID: ";
        cin >> studentID;

        // Check if the student exists
        bool studentExists = false;
        for (const auto &student : students) {
            if (student.studentID == studentID) {
                studentExists = true;
                break;
            }
        }

        if (!studentExists) {
            cout << "Student ID not found.\n";
            return;
        }

        cout << "Enter Book ID to issue: ";
        cin >> bookID;

        bool bookFound = false;
        for (auto &book : books) {
            if (book.bookID == bookID) {
                bookFound = true;
                if (book.availableCopies > 0) {
                    book.availableCopies--;
                    saveIssuedBook(studentID, book);
                    saveBooksToFile();
                    cout << "Book issued successfully.\n";
                } else {
                    cout << "Book not available.\n";
                }
                break;
            }
        }

        if (!bookFound) {
            cout << "Book ID not found.\n";
        }
    }

    // Return a book
    void returnBook() {
        int bookID, studentID;
        cout << "Enter Student ID: ";
        cin >> studentID;

        // Check if the student exists
        bool studentExists = false;
        for (const auto &student : students) {
            if (student.studentID == studentID) {
                studentExists = true;
                break;
            }
        }

        if (!studentExists) {
            cout << "Student ID not found.\n";
            return;
        }

        cout << "Enter Book ID to return: ";
        cin >> bookID;

        bool bookFound = false;
        for (auto &book : books) {
            if (book.bookID == bookID) {
                bookFound = true;
                book.availableCopies++; // Increase available copies since the book is returned
                saveBooksToFile();
                cout << "Book returned successfully.\n";

                // Remove the issued book entry from the file
                removeIssuedBook(studentID, bookID);
                break;
            }
        }

        if (!bookFound) {
            cout << "Book ID not found.\n";
        }
    }

    // Add a new student
    void addStudent() {
        int id;
        string name, course ;
        int mobile_no;

        cout << "Enter Student ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Course: ";
        getline(cin, course);
        cout << "Enter Mobile Number: ";
        cin >> mobile_no;

        students.push_back(Student(id, name, course, mobile_no));
        saveStudentsToFile();
        cout << "Student added successfully.\n";
    }

    // Display all students
    void displayStudents() {
        if (students.empty()) {
            cout << "No students available.\n";
        } else {
            for (const auto &student : students) {
                student.displayDetails();
            }
        }
    }
};

// Main Function
int main() {
    Library library;
    int choice;

    do {
        cout << "\nLibrary Management System\n";
        cout << "1. Add a new book\n";
        cout << "2. Display all books\n";
        cout << "3. Issue a book\n";
        cout << "4. Add a new student\n";
        cout << "5. Display all students\n";
        cout << "6. Return a book\n"; // Added option to return a book
        cout << "7. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                library.addBook();
                break;
            case 2:
                library.displayBooks();
                break;
            case 3:
                library.issueBook();
                break;
            case 4:
                library.addStudent();
                break;
            case 5:
                library.displayStudents();
                break;
            case 6:
                library.returnBook(); // Call the returnBook method
                break;
            case 7:
                cout << "Exiting the program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 7);

    return 0;
}
