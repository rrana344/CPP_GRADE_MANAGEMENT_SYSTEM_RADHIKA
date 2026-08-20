#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Student {
private:
    string name;
    vector<int> marks;
    int total;
    double average;
    char grade;
    int rank;

public:
    Student(string n, vector<int> m) : name(n), marks(m), total(0), average(0.0), grade('F'), rank(0) {
        for (int mark : marks) {
            total += mark;
        }

        if (!marks.empty()) {
            average = total / static_cast<double>(marks.size());
        }

        if (average >= 90) {
            grade = 'A';
        } else if (average >= 80) {
            grade = 'B';
        } else if (average >= 60) {
            grade = 'C';
        } else if (average >= 40) {
            grade = 'D';
        } else {
            grade = 'F';
        }
    }

    string getName() const { return name; }
    int getTotal() const { return total; }
    double getAverage() const { return average; }
    char getGrade() const { return grade; }
    int getRank() const { return rank; }
    void setRank(int r) { rank = r; }

    friend ostream& operator<<(ostream& out, const Student& student);
};

ostream& operator<<(ostream& out, const Student& student) {
    out << left << setw(12) << student.name
        << setw(6) << student.rank
        << setw(8) << student.total
        << setw(10) << fixed << setprecision(2) << student.average
        << setw(6) << student.grade;
    return out;
}

class Course {
private:
    vector<Student> students;

public:
    void addStudent(const Student& student) {
        students.push_back(student);
    }

    void sortByRank() {
        sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
            return a.getTotal() > b.getTotal();
        });

        for (size_t i = 0; i < students.size(); ++i) {
            students[i].setRank(static_cast<int>(i + 1));
        }
    }

    vector<Student> getTopN(int n) const {
        vector<Student> topStudents;
        int count = min(n, static_cast<int>(students.size()));
        for (int i = 0; i < count; ++i) {
            topStudents.push_back(students[i]);
        }
        return topStudents;
    }

    friend ostream& operator<<(ostream& out, const Course& course);
};

ostream& operator<<(ostream& out, const Course& course) {
    out << "=============================" << endl;
    out << "Student Result / Grade Report" << endl;
    out << "=============================" << endl;
    out << left << setw(12) << "Name"
        << setw(6) << "Rank"
        << setw(8) << "Total"
        << setw(10) << "Average"
        << "Grade" << endl;

    for (const Student& student : course.students) {
        out << student << endl;
    }

    return out;
}

int main() {
    Course course;
    int studentCount;

    cout << "Enter course name: ";
    string courseName;
    getline(cin, courseName);

    cout << "Enter number of students: ";
    cin >> studentCount;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < studentCount; ++i) {
        cout << "\nEnter student name: ";
        string name;
        getline(cin, name);

        cout << "Enter number of marks for " << name << ": ";
        int markCount;
        cin >> markCount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        vector<int> marks;
        cout << "Enter marks: ";
        for (int j = 0; j < markCount; ++j) {
            int mark;
            cin >> mark;
            marks.push_back(mark);
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        course.addStudent(Student(name, marks));
    }

    course.sortByRank();

    cout << "\n=============================" << endl;
    cout << "Course: " << courseName << endl;
    cout << "=============================" << endl;
    cout << course << endl;

    cout << "\nEnter how many top students to display: ";
    int topCount;
    cin >> topCount;

    cout << "\nTop " << topCount << " students:" << endl;
    vector<Student> topStudents = course.getTopN(topCount);
    for (const Student& student : topStudents) {
        cout << student << endl;
    }

    return 0;
}
