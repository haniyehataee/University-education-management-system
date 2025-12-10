#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

// ================== Person Class ==================
class Person {
protected:
    string firstName;
    string lastName;
    long long nationalID;
public:
    Person() : firstName(""), lastName(""), nationalID(0) {}
    ~Person() {}

    void setFirstName(string f) { firstName = f; }
    void setLastName(string l) { lastName = l; }
    void setNationalID(long long id) { nationalID = id; }

    string getFirstName() { return firstName; }
    string getLastName() { return lastName; }
    long long getNationalID() { return nationalID; }

    void print() {
        cout << "First Name: " << firstName
             << " | Last Name: " << lastName
             << " | National ID: " << nationalID << endl;
    }
};

class Student : public Person {
private:
    string studentID;
    string major;
    int term;
    double GPA;
    vector<string> courses;
public:
    Student() : Person(), studentID(""), major(""), term(1), GPA(0.0) {}
    ~Student() {}

    void setStudentID(string id) { studentID = id; }
    void setMajor(string m) { major = m; }
    void setTerm(int t) { term = t; }
    void setGPA(double g) { GPA = g; }

    string getStudentID() { return studentID; }
    string getMajor() { return major; }
    int getTerm() { return term; }
    double getGPA() { return GPA; }

    void addCourse(string c) { courses.push_back(c); }
    void removeCourse(string c) {
        for (auto it = courses.begin(); it != courses.end(); it++) {
            if (*it == c) { courses.erase(it); break; }
        }
    }

    vector<string>& getCourses() { return courses; }

    void print() {
        Person::print();
        cout << "Student ID: " << studentID
             << " | Major: " << major
             << " | Term: " << term
             << " | GPA: " << GPA << endl;
        cout << "Enrolled Courses: ";
        if (courses.empty()) cout << "None";
        else for (auto &c : courses) cout << c << " ";
        cout << endl;
    }

    friend ostream& operator<<(ostream &out, Student &s) {
        out << "First Name: " << s.getFirstName() << " " << s.getLastName()
            << " | Student ID: " << s.getStudentID()
            << " | Major: " << s.getMajor()
            << " | Term: " << s.getTerm()
            << " | GPA: " << s.getGPA() << endl;
        return out;
    }

    friend istream& operator>>(istream &in, Student &s) {
        string f, l, m, id;
        long long nid; int t; double g;
        cout << "First Name: "; in >> f;
        cout << "Last Name: "; in >> l;
        cout << "National ID: "; in >> nid;
        cout << "Student ID: "; in >> id;
        cout << "Major: "; in >> m;
        cout << "Term: "; in >> t;
        cout << "GPA: "; in >> g;
        s.setFirstName(f); s.setLastName(l); s.setNationalID(nid);
        s.setStudentID(id); s.setMajor(m); s.setTerm(t); s.setGPA(g);
        return in;
    }
};

class Course {
private:
    string code;
    string name;
    int units;
    string teacher;
    int capacity;
    int registered;
public:
    Course() : code(""), name(""), units(0), teacher(""), capacity(0), registered(0) {}
    ~Course() {}

    void setCode(string c) { code = c; }
    void setName(string n) { name = n; }
    void setUnits(int u) { units = u; }
    void setTeacher(string t) { teacher = t; }
    void setCapacity(int c) { capacity = c; }
    void setRegistered(int r) { registered = r; }

    string getCode() { return code; }
    string getName() { return name; }
    int getUnits() { return units; }
    string getTeacher() { return teacher; }
    int getCapacity() { return capacity; }
    int getRegistered() { return registered; }

    bool isFull() { return registered >= capacity; }

    void print() {
        cout << "Code: " << code
             << " | Name: " << name
             << " | Units: " << units
             << " | Teacher: " << teacher
             << " | Capacity: " << registered << "/" << capacity
             << endl;
    }

    friend ostream& operator<<(ostream &out, Course &c) {
        out << "Code: " << c.getCode() << " | Name: " << c.getName()
            << " | Units: " << c.getUnits() << " | Teacher: " << c.getTeacher()
            << " | Capacity: " << c.getRegistered() << "/" << c.getCapacity() << endl;
        return out;
    }

    friend istream& operator>>(istream &in, Course &c) {
        string code, name, teacher;
        int units, cap;
        cout << "Course Code: "; in >> code;
        cout << "Course Name: "; in.ignore(); getline(in, name);
        cout << "Units: "; in >> units;
        cout << "Teacher Name: "; in.ignore(); getline(in, teacher);
        cout << "Capacity: "; in >> cap;
        c.setCode(code); c.setName(name); c.setUnits(units);
        c.setTeacher(teacher); c.setCapacity(cap); c.setRegistered(0);
        return in;
    }
};

class UniversitySystem {
private:
    vector<Student> students;
    vector<Course> courses;

public:
    ~UniversitySystem() { saveToFile(); }

    void addStudent(Student s) { students.push_back(s); saveToFile(); }
    void removeStudent(string id) {
        for (auto it = students.begin(); it != students.end(); it++)
            if (it->getStudentID() == id) { students.erase(it); break; }
        saveToFile();
    }

    void addCourse(Course c) { courses.push_back(c); saveToFile(); }
    void removeCourse(string code) {
        for (auto it = courses.begin(); it != courses.end(); it++)
            if (it->getCode() == code) { courses.erase(it); break; }
        saveToFile();
    }

    void displayAllCourses() { for (auto &c : courses) c.print(); }
    void displayAllStudents() { for (auto &s : students) s.print(); }

    Student* findStudent(string id) {
        for (auto &s : students)
            if (s.getStudentID() == id) return &s;
        return nullptr;
    }

    Course* findCourse(string code) {
        for (auto &c : courses)
            if (c.getCode() == code) return &c;
        return nullptr;
    }

    // ===== Save & Load with stringstream =====
    void saveToFile() {
        ofstream sf("students.txt");
        for (auto &s : students) {
            sf << s.getFirstName() << "," << s.getLastName() << "," << s.getNationalID()
               << "," << s.getStudentID() << "," << s.getMajor() << "," << s.getTerm() << "," << s.getGPA() << endl;
        }
        sf.close();

        ofstream cf("courses.txt");
        for (auto &c : courses)
            cf << c.getCode() << "," << c.getName() << "," << c.getUnits()
               << "," << c.getTeacher() << "," << c.getCapacity() << "," << c.getRegistered() << endl;
        cf.close();

        ofstream sel("selection.txt");
        for (auto &s : students) {
            sel << s.getStudentID();
            for (auto &code : s.getCourses()) sel << "," << code;
            sel << endl;
        }
        sel.close();
    }

    void loadFromFile() {
        students.clear(); courses.clear();
        string line;

        ifstream sf("students.txt");
        while (getline(sf, line)) {
            stringstream ss(line);
            string f,l,sid,m; long long nid; int t; double g;
            char comma;
            getline(ss,f,','); getline(ss,l,','); ss >> nid >> comma;
            getline(ss,sid,','); getline(ss,m,','); ss >> t >> comma >> g;
            Student s; s.setFirstName(f); s.setLastName(l); s.setNationalID(nid);
            s.setStudentID(sid); s.setMajor(m); s.setTerm(t); s.setGPA(g);
            students.push_back(s);
        }
        sf.close();

        ifstream cf("courses.txt");
        while (getline(cf, line)) {
            stringstream ss(line);
            string code,name,teacher; int units,cap,reg; char comma;
            getline(ss,code,','); getline(ss,name,','); ss >> units >> comma;
            getline(ss,teacher,','); ss >> cap >> comma >> reg;
            Course c; c.setCode(code); c.setName(name); c.setUnits(units); c.setTeacher(teacher);
            c.setCapacity(cap); c.setRegistered(reg);
            courses.push_back(c);
        }
        cf.close();

        ifstream sel("selection.txt");
        while (getline(sel, line)) {
            stringstream ss(line);
            string sid, code;
            getline(ss, sid, ',');
            Student* s = findStudent(sid);
            if(s){
                while(getline(ss, code, ',')) s->addCourse(code);
            }
        }
        sel.close();
    }

    // ===== Student Menu =====
    void studentLogin() {
        string id; cout << "Enter Student ID: "; cin >> id;
        Student* s = findStudent(id);
        if (!s) { cout << "Student not found!\n"; return; }

        int ch;
        do {
            cout << "\n--- Student Menu ---\n"
                 << "1. View Profile\n"
                 << "2. Add Course\n"
                 << "3. Remove Course\n"
                 << "0. Logout\n";
            cin >> ch;
            if(ch==1) s->print();
            else if(ch==2){
                displayAllCourses();
                string code; cout << "Enter Course Code to Add: "; cin >> code;
                Course* c = findCourse(code);
                if(c && !c->isFull()){ s->addCourse(code); c->setRegistered(c->getRegistered()+1); saveToFile();}
                else cout << "Course full or does not exist!\n";
            }
            else if(ch==3){
                string code; cout << "Enter Course Code to Remove: "; cin >> code;
                Course* c = findCourse(code);
                if(c){ s->removeCourse(code); c->setRegistered(c->getRegistered()-1); saveToFile();}
            }
        }while(ch!=0);
    }

    // ===== Reports =====
    void reports() {
        int ch;
        do {
            cout << "\n--- Reports ---\n"
                 << "1. List Student Courses\n"
                 << "2. List Students in a Course\n"
                 << "3. Average GPA\n"
                 << "0. Back\n";
            cin >> ch;
            if(ch==1){
                string id; cout << "Enter Student ID: "; cin >> id;
                Student* s = findStudent(id);
                if(s){ cout << "Courses: "; for(auto &c:s->getCourses()) cout<<c<<" "; cout<<endl;}
            }
            else if(ch==2){
                string code; cout << "Enter Course Code: "; cin >> code;
                Course* c = findCourse(code);
                if(c){
                    cout << "Students in this course:\n";
                    for(auto &s:students){
                        for(auto &cc:s.getCourses()) if(cc==code) cout<<s.getStudentID()<<" ";
                    }
                    cout<<endl;
                }
            }
            else if(ch==3){
                double sum=0; int n=0;
                for(auto &s:students){ sum+=s.getGPA(); n++; }
                if(n>0) cout<<"Average GPA: "<<sum/n<<endl;
            }
        }while(ch!=0);
    }

    
    void adminLogin() {
        int ch;
        do {
            cout << "\n--- Admin Menu ---\n"
                 << "1. Add Student\n"
                 << "2. Remove Student\n"
                 << "3. Add Course\n"
                 << "4. Remove Course\n"
                 << "5. List Students\n"
                 << "6. List Courses\n"
                 << "0. Logout\n";
            cin >> ch;
            if(ch==1){ Student s; cin>>s; addStudent(s); }
            else if(ch==2){ string id; cout<<"Enter Student ID: "; cin>>id; removeStudent(id);}
            else if(ch==3){ Course c; cin>>c; addCourse(c);}
            else if(ch==4){ string code; cout<<"Enter Course Code: "; cin>>code; removeCourse(code);}
            else if(ch==5) displayAllStudents();
            else if(ch==6) displayAllCourses();
        }while(ch!=0);
    }
};

// ================== main ==================
int main() {
    UniversitySystem uni;
    uni.loadFromFile();

    int ch;
    do {
        cout << "\n--- Main Menu ---\n"
             << "1. Student Login\n"
             << "2. Course Registration\n"
             << "3. Reports\n"
             << "4. Admin Login\n"
             << "0. Exit\n";
        cin >> ch;
        switch(ch){
            case 1: uni.studentLogin(); break;
            case 2: uni.studentLogin(); break; 
            case 3: uni.reports(); break;
            case 4: uni.adminLogin(); break;
        }
    }while(ch!=0);

    return 0;
}
