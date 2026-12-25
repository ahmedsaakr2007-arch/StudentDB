#error "gate proof: this line must stop the build"
// StudentDB - student records system in C++
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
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

void save() {
    ofstream out("studentdb.db");
    for (auto& s : students) {
        out << s.id << '|' << s.name << '|';
        for (size_t i = 0; i < s.grades.size(); i++) {
            if (i) out << ',';
            out << s.grades[i];
        }
        out << '\n';
    }
}

void load() {
    ifstream in("studentdb.db");
    if (!in) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, name, grades;
        getline(ss, id, '|');
        getline(ss, name, '|');
        getline(ss, grades, '|');
        if (id.empty() || name.empty()) continue;
        Student s;
        s.id = stoi(id);
        s.name = name;
        stringstream gs(grades);
        string g;
        while (getline(gs, g, ',')) if (!g.empty()) s.grades.push_back(stod(g));
        students.push_back(s);
    }
}

Student* findById(int id) {
    for (auto& s : students)
        if (s.id == id) return &s;
    return nullptr;
}

bool addStudent(int id, const string& name, vector<double> grades) {
    if (findById(id)) return false;
    students.push_back({id, name, grades});
    return true;
}

bool removeStudent(int id) {
    auto it = remove_if(students.begin(), students.end(),
                        [id](const Student& s) { return s.id == id; });
    if (it == students.end()) return false;
    students.erase(it, students.end());
    return true;
}

string gradeList(const vector<double>& g) {
    string s;
    for (size_t i = 0; i < g.size(); i++) {
        if (i) s += ' ';
        ostringstream o;
        o << fixed << setprecision(0) << g[i];
        s += o.str();
    }
    return s;
}

void report() {
    if (students.empty()) { cout << "No students yet.\n"; return; }
    cout << left << setw(6) << "ID" << setw(20) << "Name" << setw(14) << "Grades"
         << right << setw(6) << "GPA" << "\n";
    cout << "--------------------------------------------------\n";
    double sum = 0;
    for (auto& s : students) {
        cout << left << setw(6) << s.id << setw(20) << s.name << setw(14) << gradeList(s.grades)
             << right << setw(6) << fixed << setprecision(2) << s.gpa() << "\n";
        sum += s.gpa();
    }
    cout << "--------------------------------------------------\n";
    cout << "Students: " << students.size() << "   Class average: "
         << fixed << setprecision(2) << sum / students.size() << "\n";
}

void help() {
    cout << "StudentDB - student records\n"
         << "Usage: ./studentdb <command> [arguments]\n\n"
         << "  add <id> <name> <grades>      add a student, grades comma separated (90,85,95)\n"
         << "  list                          the whole class as a table\n"
         << "  search <id>                   one student\n"
         << "  update <id> <name> <grades>   change a student's name and grades\n"
         << "  remove <id>                   remove a student\n"
         << "  help                          this text\n\n"
         << "Records are keyed by student id: a second add with an existing id is refused.\n"
         << "Data is kept in studentdb.db.\n";
}

int main(int argc, char** argv) {
    load();
    if (argc < 2) { help(); return 0; }
    string cmd = argv[1];
    if (cmd == "help") { help(); return 0; }
    if (cmd == "add") {
        if (argc < 5) { cout << "Usage: add <id> <name> <grades>\n"; return 1; }
        vector<double> g;
        stringstream gs(argv[4]);
        string part;
        while (getline(gs, part, ',')) if (!part.empty()) g.push_back(stod(part));
        if (!addStudent(stoi(argv[2]), argv[3], g))
            cout << "Refused: id " << argv[2] << " already exists\n";
        else
            cout << "Added [" << argv[2] << "] " << argv[3] << "\n";
    } else if (cmd == "list") {
        report();
    } else if (cmd == "search") {
        if (argc < 3) { cout << "Usage: search <id>\n"; return 1; }
        Student* s = findById(stoi(argv[2]));
        if (!s) cout << "No student with id " << argv[2] << "\n";
        else cout << "[" << s->id << "] " << s->name << "  grades: " << gradeList(s->grades)
                  << "  GPA: " << fixed << setprecision(2) << s->gpa() << "\n";
    } else if (cmd == "update") {
        if (argc < 5) { cout << "Usage: update <id> <name> <grades>\n"; return 1; }
        Student* s = findById(stoi(argv[2]));
        if (!s) { cout << "No student with id " << argv[2] << "\n"; return 1; }
        vector<double> g;
        stringstream gs(argv[4]);
        string part;
        while (getline(gs, part, ',')) if (!part.empty()) g.push_back(stod(part));
        s->name = argv[3];
        s->grades = g;
        cout << "Updated [" << s->id << "] " << s->name << "  grades: " << gradeList(s->grades)
             << "  GPA: " << fixed << setprecision(2) << s->gpa() << "\n";
    } else if (cmd == "remove") {
        if (argc < 3) { cout << "Usage: remove <id>\n"; return 1; }
        if (removeStudent(stoi(argv[2]))) cout << "Removed [" << argv[2] << "]\n";
        else cout << "No student with id " << argv[2] << "\n";
    } else {
        cout << "Unknown command: " << cmd << "\n";
        help();
        return 1;
    }
    save();
    return 0;
}
