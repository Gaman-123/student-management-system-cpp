#include <iostream> //header to access input and output in console
#include <vector>  //headers for vectors.vectors are smart arrays 
#include <string> //allow us string datatype
#include <fstream> // for file access
#include <algorithm> //provide us tools like search and remove

using namespace std;

// 1. The Student Model the blueprint of datas stored
class Student {
public: 
    int rollNumber; 
    string name;
    float gpa;

    Student(int r, string n, float g) : rollNumber(r), name(n), gpa(g) {}
    // Student is a constructor 
    //immediately after s student is created their initial info is to set

    //display function
    void display() const {
        cout << "Roll: " << rollNumber << " | Name: " << name << " | GPA: " << gpa << endl;
    }
};

// 2. The Management System
class StudentManager {
private:
    vector<Student> students; //vector that holds student object
    const string filename = "database.txt"; //name of the file we save it to

public:
// this runs as soon as the manager is created...constructor
    StudentManager() { 
        loadFromFile(); //predefined function to load the saved data
     }

    void addStudent() {
        int r;
        string n;
        float g;
        cout << "Enter Roll Number: "; cin >> r;
        cin.ignore(); // Clear buffer so that string n doesnt count enter as a string
        cout << "Enter Name: "; getline(cin, n);
        cout << "Enter GPA: "; cin >> g;
        //creates the object and sends to the vector as a list
        students.emplace_back(r, n, g);
        cout << "Student added successfully!\n";
    }

    void displayAll() {
        if (students.empty()) {
            cout << "Database is empty.\n";
            return;
        }
        for (const auto& s : students) s.display();
    }

    void searchStudent(int roll) {
        for (const auto& s : students) {
            if (s.rollNumber == roll) {
                cout << "Record Found: ";
                s.display();
                return;
            }
        }
        cout << "Student with Roll " << roll << " not found.\n";
    }

    void deleteStudent(int roll) {
        auto it = remove_if(students.begin(), students.end(), [roll](Student& s) {
            return s.rollNumber == roll;
        });

        if (it != students.end()) {
            students.erase(it, students.end());
            cout << "Record deleted.\n";
        } else {
            cout << "Record not found.\n";
        }
    }

    // 3. Persistence (File I/O)
    void saveToFile() {
        ofstream outFile(filename);
        for (const auto& s : students) {
            outFile << s.rollNumber << "," << s.name << "," << s.gpa << endl;
        }
        outFile.close();
    }

    void loadFromFile() {
        ifstream inFile(filename);
        if (!inFile) return;

        int r; string n; float g;
        string line;
        while (inFile >> r) {
            inFile.ignore(); // skip comma
            getline(inFile, n, ',');
            inFile >> g;
            students.emplace_back(r, n, g);
        }
        inFile.close();
    }
};

int main() {
    StudentManager sm;
    int choice, roll;

    do {
        cout << "\n--- Student Database ---"
             << "\n1. Add Student\n2. Display All\n3. Search\n4. Delete\n5. Save & Exit\nChoice: ";
        cin >> choice;

        switch (choice) {
            case 1: sm.addStudent(); break;
            case 2: sm.displayAll(); break;
            case 3: 
                cout << "Enter Roll to search: "; cin >> roll;
                sm.searchStudent(roll); 
                break;
            case 4:
                cout << "Enter Roll to delete: "; cin >> roll;
                sm.deleteStudent(roll);
                break;
            case 5: sm.saveToFile(); cout << "Data saved. Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}