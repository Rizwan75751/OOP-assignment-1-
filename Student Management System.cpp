// Student Management System - OOP Assignment
// Uploaded by [Rizwan Abbas] on GitHub

#include <iostream>
#include <string>
#include <limits>

using namespace std;

// ----------------- Course Class -----------------
class Course {
private:
    string courseName;
    int creditHours;
public:
    // constructors
    Course() : courseName("None"), creditHours(0) {}
    Course(const string &name, int credits) : courseName(name), creditHours(credits) {}

    // copy constructor
    Course(const Course &other) : courseName(other.courseName), creditHours(other.creditHours) {}

    // getters / setters
    void setCourseName(const string &name) { courseName = name; }
    void setCreditHours(int c) { creditHours = c; }

    string getCourseName() const { return courseName; }
    int getCreditHours() const { return creditHours; }

    // display
    void display() const {
        cout << "Course: " << courseName << ", Credits: " << creditHours;
    }
};

// ----------------- Student Class -----------------
class Student {
private:
    int roll;
    string name;
    int age;
    Course *course; // pointer to demonstrate dynamic allocation, deep copy, destructor

public:
    // Default constructor
    Student() : roll(0), name(""), age(0), course(nullptr) {}

    // Parameterized constructor
    Student(int r, const string &n, int a, const Course &c)
        : roll(r), name(n), age(a), course(new Course(c)) {}

    // Copy constructor (deep copy)
    Student(const Student &other)
        : roll(other.roll), name(other.name), age(other.age)
    {
        if (other.course) course = new Course(*other.course);
        else course = nullptr;
    }

    // Assignment operator (deep copy)
    Student& operator=(const Student &other) {
        if (this == &other) return *this;
        roll = other.roll;
        name = other.name;
        age = other.age;

        // delete existing course
        delete course;
        if (other.course) course = new Course(*other.course);
        else course = nullptr;

        return *this;
    }

    // Destructor
    ~Student() {
        delete course;
        course = nullptr;
    }

    // Getters / Setters
    void setRoll(int r) { roll = r; }
    void setName(const string &n) { name = n; }
    void setAge(int a) { age = a; }
    void setCourse(const Course &c) {
        delete course;
        course = new Course(c);
    }

    int getRoll() const { return roll; }
    string getName() const { return name; }
    int getAge() const { return age; }
    Course* getCoursePtr() const { return course; }

    // operator overloads
    // equality: same roll number
    bool operator==(const Student &other) const {
        return roll == other.roll;
    }

    // greater-than: compare by roll (could be by any other meaningful metric)
    bool operator>(const Student &other) const {
        return roll > other.roll;
    }

    // display
    void display() const {
        cout << "Roll: " << roll << ", Name: " << name << ", Age: " << age << ", ";
        if (course) course->display();
        else cout << "Course: None";
        cout << "\n";
    }
};

// ----------------- Manager: dynamic array of Student pointers -----------------
// We'll keep students in a dynamic array (Student*) to meet new/delete requirements.
// The manager will resize the array when needed.
class StudentManager {
private:
    Student * *arr;   // array of Student* (pointers to dynamically allocated Student)
    int capacity;
    int count;

    void resize(int newCap) {
        Student* *newArr = new Student*[newCap];
        for (int i = 0; i < count; ++i) newArr[i] = arr[i];
        for (int i = count; i < newCap; ++i) newArr[i] = nullptr;
        delete [] arr;
        arr = newArr;
        capacity = newCap;
    }

public:
    StudentManager(int initCap = 2) : capacity(initCap), count(0) {
        arr = new Student*[capacity];
        for (int i = 0; i < capacity; ++i) arr[i] = nullptr;
    }

    ~StudentManager() {
        // delete each Student
        for (int i = 0; i < count; ++i) {
            delete arr[i];
            arr[i] = nullptr;
        }
        delete [] arr;
        arr = nullptr;
    }

    void addStudent(const Student &s) {
        if (count >= capacity) resize(capacity * 2);
        arr[count++] = new Student(s); // uses copy constructor
    }

    void displayAll() const {
        if (count == 0) {
            cout << "No students available.\n";
            return;
        }
        for (int i = 0; i < count; ++i) {
            cout << "[" << i+1 << "] ";
            arr[i]->display();
        }
    }

    Student* searchByRoll(int roll) const {
        for (int i = 0; i < count; ++i) {
            if (arr[i]->getRoll() == roll) return arr[i];
        }
        return nullptr;
    }

    int size() const { return count; }

    // Get raw pointer to student at index (0-based) - used for comparing
    Student* getAtIndex(int idx) const {
        if (idx < 0 || idx >= count) return nullptr;
        return arr[idx];
    }
};

// ----------------- Helper functions for input -----------------
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string &prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            clearInput();
            return x;
        } else {
            cout << "Invalid integer. Try again.\n";
            clearInput();
        }
    }
}

string readString(const string &prompt) {
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

// ----------------- Demonstration of Stage 2 (dynamic array of Student objects using new/delete) -----------------
// This simple function demonstrates Stage 2 instructions separately (not used by main manager).
void stage2_demo_dynamic_array() {
    cout << "\n-- Stage 2 Demo: dynamic array of Student objects with new/delete --\n";
    int n = readInt("Enter number of students for demo: ");
    // allocate array of Student objects dynamically
    Student *students = new Student[n]; // students[0..n-1]
    for (int i = 0; i < n; ++i) {
        cout << "Student #" << i+1 << " input:\n";
        int r = readInt("  Roll: ");
        string name = readString("  Name: ");
        int age = readInt("  Age: ");
        string cname = readString("  Course name: ");
        int credits = readInt("  Credit hours: ");
        Course c(cname, credits);
        students[i].setRoll(r);
        students[i].setName(name);
        students[i].setAge(age);
        students[i].setCourse(c);
    }

    cout << "\nDisplaying demo students:\n";
    for (int i = 0; i < n; ++i) students[i].display();

    delete [] students;
    cout << "-- End of Stage 2 Demo --\n\n";
}

// ----------------- Menu-driven application (Stage 5) -----------------
void menuLoop() {
    StudentManager mgr(4);

    while (true) {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student by Roll\n";
        cout << "4. Compare Two Students (== or >)\n";
        cout << "5. Stage 2 Demo (dynamic array with new/delete)\n";
        cout << "6. Exit\n";
        int choice = readInt("Enter your choice: ");

        if (choice == 1) {
            cout << "\n-- Add Student --\n";
            int r = readInt("Roll: ");
            string n = readString("Name: ");
            int a = readInt("Age: ");
            string cname = readString("Course name: ");
            int credits = readInt("Credit hours: ");
            Course c(cname, credits);
            Student s(r, n, a, c);
            mgr.addStudent(s);
            cout << "Student added successfully.\n";
        }
        else if (choice == 2) {
            cout << "\n-- All Students --\n";
            mgr.displayAll();
        }
        else if (choice == 3) {
            int r = readInt("Enter roll number to search: ");
            Student* s = mgr.searchByRoll(r);
            if (s) {
                cout << "Student found: ";
                s->display();
            } else cout << "No student with roll " << r << " found.\n";
        }
        else if (choice == 4) {
            if (mgr.size() < 2) {
                cout << "Need at least two students to compare. Add more students first.\n";
                continue;
            }
            cout << "List of students:\n";
            mgr.displayAll();
            int i1 = readInt("Enter index of first student (1-based): ") - 1;
            int i2 = readInt("Enter index of second student (1-based): ") - 1;
            Student* s1 = mgr.getAtIndex(i1);
            Student* s2 = mgr.getAtIndex(i2);
            if (!s1 || !s2) {
                cout << "Invalid indices.\n";
                continue;
            }
            cout << "Comparing:\n";
            cout << "S1: "; s1->display();
            cout << "S2: "; s2->display();

            cout << "\nResults:\n";
            cout << "Equal (==)? " << ( (*s1 == *s2) ? "Yes" : "No") << "\n";
            cout << "S1 > S2? " << ( (*s1 > *s2) ? "Yes" : "No") << "\n";
        }
        else if (choice == 5) {
            stage2_demo_dynamic_array();
        }
        else if (choice == 6) {
            cout << "Exiting... cleaning up memory.\n";
            break;
        }
        else {
            cout << "Invalid option. Try again.\n";
        }
    }
}

// ----------------- main -----------------
int main() {
    cout << "Welcome to the Student Management System (OOP Assignment)\n";
    menuLoop();
    cout << "Goodbye!\n";
    return 0;
}