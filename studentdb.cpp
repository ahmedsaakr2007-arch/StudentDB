// StudentDB - student records system in C++
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Student {
    int id;
    string name;
    vector<double> grades;
    double gpa() const {
        if (grades.empty()) return 0;
        double s = 0;
        for (double g : grades) s += g;
        return s / grades.size();
    }
};

vector<Student> students;

void addStudent(int id, const string& name, vector<double> grades) {
    students.push_back({id, name, grades});
}

Student* findById(int id) {
    for (auto& s : students)
        if (s.id == id) return &s;
    return nullptr;
}

bool removeStudent(int id) {
    auto it = remove_if(students.begin(), students.end(),
                        [id](const Student& s) { return s.id == id; });
    if (it == students.end()) return false;
    students.erase(it, students.end());
    return true;
}

void report() {
    cout << "ID   Name                 GPA\n";
    cout << "-----------------------------\n";
    double sum = 0;
    for (auto& s : students) {
        cout << s.id << " " << s.name;
        cout << "  " << s.gpa() << "\n";
        sum += s.gpa();
    }
    if (!students.empty())
        cout << "Class average: " << sum / students.size() << "\n";
}

int main() {
    addStudent(1, "Ahmed Sakr", {90, 85, 95});
    addStudent(2, "Mona Ali", {78, 88, 84});
    addStudent(3, "Omar Samy", {92, 91, 89});
    report();
    cout << "\nSearch id=2: " << (findById(2) ? "found " + findById(2)->name : "not found") << "\n";
    removeStudent(3);
    cout << "After removing id=3:\n";
    report();
    ofstream out("studentdb.db");
    for (auto& s : students) out << s.id << '|' << s.name << '|' << s.gpa() << '\n';
    cout << "Saved to studentdb.db\n";
    return 0;
}
