#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Course {
public:
    string code;
    string title;
    int credits;
    string instructor;
    int capacity;
    int seatsFilled;

    Course() {} 

    Course(string c, string t, int cr, string ins, int cap) {
        code = c;
        title = t;
        credits = cr;
        instructor = ins;
        capacity = cap;
        seatsFilled = 0;
    }

    void display() {
        cout << code << " | " << title << " | " << credits << " cr | "
             << instructor << " | seats: " << seatsFilled << "/" << capacity << endl;
    }
};

class Student {
public:
    int roll;
    string name;
    string dept;
    vector<string> enrolled; 

    Student() {}

    Student(int r, string n, string d) {
        roll = r;
        name = n;
        dept = d;
    }

    void display() {
        cout << roll << " | " << name << " | " << dept << endl;
    }

    bool hasCourse(string code) {
        for (int i = 0; i < (int)enrolled.size(); i++) {
            if (enrolled[i] == code) return true;
        }
        return false;
    }
};


vector<Course> courses;
vector<Student> students;

void loadSamples() {
    courses.push_back(Course("CS101", "Intro to Programming", 4, "Dr. Rao", 3));
    courses.push_back(Course("MA102", "Calculus I", 3, "Dr. Iyer", 2));
    courses.push_back(Course("PH103", "Physics I", 3, "Dr. Kumar", 2));
    courses.push_back(Course("EN104", "English Comm", 2, "Ms. Das", 3));

    students.push_back(Student(1, "Abhilash", "CSE"));
    students.push_back(Student(2, "Vivaan", "CSE"));
}

int findCourse(string code) {
    for (int i = 0; i < (int)courses.size(); i++) {
        if (courses[i].code == code) return i;
    }
    return -1;
}

int findStudent(int roll) {
    for (int i = 0; i < (int)students.size(); i++) {
        if (students[i].roll == roll) return i;
    }
    return -1;
}

void addCourse() {
    string code, title, ins;
    int cr, cap;
    cout << "Course code: "; cin >> code;
    cin.ignore();
    cout << "Title: "; getline(cin, title);
    cout << "Credits: "; cin >> cr;
    cin.ignore();
    cout << "Instructor: "; getline(cin, ins);
    cout << "Capacity: "; cin >> cap;

  
    if (findCourse(code) != -1) {
        cout << "Course already exists.\n";
        return;
    }
    courses.push_back(Course(code, title, cr, ins, cap));
    cout << "Course added.\n";
}

void addStudent() {
    int roll;
    string name, dept;
    cout << "Roll number: "; cin >> roll;
    cin.ignore();
    cout << "Name: "; getline(cin, name);
    cout << "Department: "; getline(cin, dept);

    if (findStudent(roll) != -1) {
        cout << "Roll number already exists.\n";
        return;
    }
    students.push_back(Student(roll, name, dept));
    cout << "Student added.\n";
}

void showCourses() {
    if (courses.empty()) { cout << "No courses.\n"; return; }
    cout << "\n--- Courses ---\n";
    for (int i = 0; i < (int)courses.size(); i++) courses[i].display();
}

void showStudents() {
    if (students.empty()) { cout << "No students.\n"; return; }
    cout << "\n--- Students ---\n";
    for (int i = 0; i < (int)students.size(); i++) students[i].display();
}

void registerCourse() {
    int roll;
    string code;
    cout << "Roll number: "; cin >> roll;
    cout << "Course code: "; cin >> code;

    int si = findStudent(roll);
    int ci = findCourse(code);
    if (si == -1) { cout << "Student not found.\n"; return; }
    if (ci == -1) { cout << "Course not found.\n"; return; }

    
    if (students[si].hasCourse(code)) {
        cout << "Already registered for this course.\n";
        return;
    }
    
    if (courses[ci].seatsFilled >= courses[ci].capacity) {
        cout << "Course is full.\n";
        return;
    }

    students[si].enrolled.push_back(code);
    courses[ci].seatsFilled++;
    cout << "Registered successfully.\n";
}

void dropCourse() {
    int roll;
    string code;
    cout << "Roll number: "; cin >> roll;
    cout << "Course code: "; cin >> code;

    int si = findStudent(roll);
    int ci = findCourse(code);
    if (si == -1 || ci == -1) { cout << "Invalid roll or course.\n"; return; }

        vector<string>& list = students[si].enrolled;
    for (int i = 0; i < (int)list.size(); i++) {
        if (list[i] == code) {
            list.erase(list.begin() + i);
            courses[ci].seatsFilled--;
            cout << "Course dropped.\n";
            return;
        }
    }
    cout << "Student was not registered for this course.\n";
}

void viewStudentCourses() {
    int roll;
    cout << "Roll number: "; cin >> roll;
    int si = findStudent(roll);
    if (si == -1) { cout << "Student not found.\n"; return; }

    Student s = students[si];
    cout << "\n" << s.name << " (" << s.roll << ") - " << s.dept << endl;
    if (s.enrolled.empty()) {
        cout << "No courses registered.\n";
        return;
    }
  
    int totalCr = 0;
    for (int i = 0; i < (int)s.enrolled.size(); i++) {
        int ci = findCourse(s.enrolled[i]);
        if (ci != -1) {
            courses[ci].display();
            totalCr += courses[ci].credits;
        }
    }
    cout << "Total credits: " << totalCr << endl;
}

void showMenu() {
    cout << "\n===== Course Registration =====\n";
    cout << "1. Add course\n";
    cout << "2. Add student\n";
    cout << "3. Show all courses\n";
    cout << "4. Show all students\n";
    cout << "5. Register student for course\n";
    cout << "6. Drop course\n";
    cout << "7. View student's courses\n";
    cout << "0. Exit\n";
    cout << "Choice: ";
}

int main() {
    loadSamples(); 
    int choice;
       while (true) {
        showMenu();
        cin >> choice;

        if (choice == 0) { cout << "Bye!\n"; break; }
        else if (choice == 1) addCourse();
        else if (choice == 2) addStudent();
        else if (choice == 3) showCourses();
        else if (choice == 4) showStudents();
        else if (choice == 5) registerCourse();
        else if (choice == 6) dropCourse();
        else if (choice == 7) viewStudentCourses();
        else cout << "Invalid choice.\n";
    }
    return 0;
}
