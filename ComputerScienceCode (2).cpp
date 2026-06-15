#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;


// Student Class

class Student {
private:
    string name;
    vector<float> grades;

public:
    Student(const string& studentName) : name(studentName) {}

    string getName() const {
        return name;
    }

    void addGrade(float g) {
        if (g >= 2.0f && g <= 5.0f) {
            grades.push_back(g);
        }
        else {
            cout << "Warning: Grade " << g << " is outside the valid range [2.0, 5.0] and was rejected.\n";
        }
    }

    float average() const {
        if (grades.empty()) return 0.0f;
        float sum = 0;
        for (float grade : grades) {
            sum += grade;
        }
        return sum / grades.size();
    }

    float highest() const {
        if (grades.empty()) return 0.0f;
        float maxGrade = grades[0];
        for (float grade : grades) {
            if (grade > maxGrade) maxGrade = grade;
        }
        return maxGrade;
    }

    float lowest() const {
        if (grades.empty()) return 0.0f;
        float minGrade = grades[0];
        for (float grade : grades) {
            if (grade < minGrade) minGrade = grade;
        }
        return minGrade;
    }

    void displayReport() const {
        cout << left << setw(15) << name
            << " | Avg: " << fixed << setprecision(2) << setw(5) << average()
            << " | High: " << setw(5) << highest()
            << " | Low: " << setw(5) << lowest() << "\n";
    }

    friend ostream& operator<<(ostream& os, const Student& student) {
        os << left << setw(15) << student.name << " | Grades: ";
        if (student.grades.empty()) {
            os << "None";
        }
        else {
            for (float g : student.grades) {
                os << fixed << setprecision(2) << g << " ";
            }
        }
        return os;
    }
};


// GradeBook Class

class GradeBook {
private:
    vector<Student> students;

public:
    void addStudent(const Student& student) {
        students.push_back(student);
    }

    Student* findStudent(const string& name) {
        for (auto& student : students) {
            if (student.getName() == name) {
                return &student;
            }
        }
        return nullptr;
    }

    void displayAll() const {
        for (const auto& student : students) {
            cout << student << "\n";
        }
    }

    const Student& topStudent() const {
        if (students.empty()) {
            throw runtime_error("Gradebook is empty.");
        }

        const Student* top = &students[0];
        for (const auto& student : students) {
            if (student.average() > top->average()) {
                top = &student;
            }
        }
        return *top;
    }

    friend ostream& operator<<(ostream& os, const GradeBook& gb) {
        os << "--- Full Grade Book ---\n";
        for (const auto& student : gb.students) {
            os << student << "\n";
        }
        os << "-----------------------\n";
        return os;
    }
};

// Main Function & Menu Loop

void displayMenu() {
    cout << "\n=== Student Grade Manager ===\n";
    cout << "1. Add student\n";
    cout << "2. Add grade to student\n";
    cout << "3. Display report for student\n";
    cout << "4. Display all\n";
    cout << "5. Show top student\n";
    cout << "6. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    GradeBook gb;
    int choice;

    do {
        displayMenu();
        if (!(cin >> choice)) {
            cin.clear();
            
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            continue;
        }
        cin.ignore();

        switch (choice) {
        case 1: {
            cout << "Enter student name: ";
            string name;
            getline(cin, name);
            if (gb.findStudent(name) != nullptr) {
                cout << "Student already exists.\n";
            }
            else {
                gb.addStudent(Student(name));
                cout << "Student added.\n";
            }
            break;
        }
        case 2: {
            cout << "Enter student name: ";
            string name;
            getline(cin, name);
            Student* s = gb.findStudent(name);
            if (s) {
                cout << "Enter grade (2.0 to 5.0): ";
                float grade;
                cin >> grade;
                s->addGrade(grade);
            }
            else {
                cout << "Student not found.\n";
            }
            break;
        }
        case 3: {
            cout << "Enter student name: ";
            string name;
            getline(cin, name);
            Student* s = gb.findStudent(name);
            if (s) {
                s->displayReport();
            }
            else {
                cout << "Student not found.\n";
            }
            break;
        }
        case 4: {
            cout << gb;
            break;
        }
        case 5: {
            try {
                const Student& top = gb.topStudent();
                cout << "Top Student:\n";
                top.displayReport();
            }
            catch (const exception& e) {
                cout << e.what() << "\n";
            }
            break;
        }
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}