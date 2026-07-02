
#include <bits/stdc++.h>
using namespace std;

struct Student {
	int id;
	string lastName;
	string firstName;
	int age;
	string group;
	vector<int> grades;

	double average() const {
		if (grades.empty()) return 0.0;
		double s = 0;
		for (int g : grades) s += g;
		return s / grades.size();
	}

	string serialize() const {
		ostringstream oss;
		oss << id << '|' << lastName << '|' << firstName << '|' << age << '|' << group << '|';
		for (size_t i = 0; i < grades.size(); ++i) {
			if (i) oss << ',';
			oss << grades[i];
		}
		return oss.str();
	}

	static Student deserialize(const string &line) {
		Student s{};
		vector<string> parts;
		string cur;
		istringstream iss(line);
		while (getline(iss, cur, '|')) parts.push_back(cur);
		if (parts.size() >= 6) {
			s.id = stoi(parts[0]);
			s.lastName = parts[1];
			s.firstName = parts[2];
			s.age = stoi(parts[3]);
			s.group = parts[4];
			string gradesPart = parts[5];
			s.grades.clear();
			if (!gradesPart.empty()) {
				istringstream gss(gradesPart);
				string g;
				while (getline(gss, g, ',')) {
					try { s.grades.push_back(stoi(g)); } catch(...) {}
				}
			}
		}
		return s;
	}
};

vector<Student> loadStudents(const string &filename) {
	vector<Student> students;
	ifstream ifs(filename);
	if (!ifs) return students;
	string line;
	while (getline(ifs, line)) {
		if (line.empty()) continue;
		students.push_back(Student::deserialize(line));
	}
	return students;
}

void saveStudents(const string &filename, const vector<Student> &students) {
	ofstream ofs(filename);
	for (const auto &s : students) ofs << s.serialize() << '\n';
}

int nextId(const vector<Student> &students) {
	int m = 0;
	for (auto &s : students) m = max(m, s.id);
	return m + 1;
}

void printHeader() {
	cout << left << setw(4) << "ID" << " | "
		 << setw(15) << "Last Name" << " | "
		 << setw(12) << "First Name" << " | "
		 << setw(3) << "Age" << " | "
		 << setw(8) << "Group" << " | "
		 << setw(7) << "Average" << " | Grades" << '\n';
	cout << string(80, '-') << '\n';
}

void printStudent(const Student &s) {
	cout << left << setw(4) << s.id << " | "
		 << setw(15) << s.lastName << " | "
		 << setw(12) << s.firstName << " | "
		 << setw(3) << s.age << " | "
		 << setw(8) << s.group << " | "
		 << fixed << setprecision(2) << setw(7) << s.average() << " | ";
	for (size_t i = 0; i < s.grades.size(); ++i) {
		if (i) cout << ','.
; cout << s.grades[i];
	}
	cout << '\n';
}

vector<int> readGradesFromInput(const string &prompt) {
	cout << prompt;
	string line;
	getline(cin, line);
	vector<int> grades;
	istringstream iss(line);
	string token;
	while (getline(iss, token, ',')) {
		try {
			int g = stoi(token);
			grades.push_back(g);
		} catch(...) { }
	}
	return grades;
}

void addStudent(vector<Student> &students) {
	Student s;
	s.id = nextId(students);
	cout << "Enter last name: "; getline(cin, s.lastName);
	cout << "Enter first name: "; getline(cin, s.firstName);
	cout << "Enter age: "; string tmp; getline(cin, tmp); s.age = stoi(tmp.empty()?"0":tmp);
	cout << "Enter group: "; getline(cin, s.group);
	cout << "Enter grades (comma separated, e.g. 12,11,10) or empty: ";
	s.grades = readGradesFromInput("");
	students.push_back(s);
	cout << "Student added with ID " << s.id << '\n';
}

int findIndexById(const vector<Student> &students, int id) {
	for (size_t i = 0; i < students.size(); ++i) if (students[i].id == id) return (int)i;
	return -1;
}

void deleteStudent(vector<Student> &students) {
	cout << "Enter student ID to delete: "; string tmp; getline(cin, tmp);
	int id = stoi(tmp.empty()?"0":tmp);
	int idx = findIndexById(students, id);
	if (idx == -1) { cout << "No student with ID " << id << '\n'; return; }
	students.erase(students.begin() + idx);
	cout << "Deleted student ID " << id << '\n';
}

void editStudent(vector<Student> &students) {
	cout << "Enter student ID to edit: "; string tmp; getline(cin, tmp);
	int id = stoi(tmp.empty()?"0":tmp);
	int idx = findIndexById(students, id);
	if (idx == -1) { cout << "No student with ID " << id << '\n'; return; }
	Student &s = students[idx];
	cout << "Editing student (leave empty to keep current)\n";
	cout << "Current last name: " << s.lastName << " -> "; string in; getline(cin, in); if (!in.empty()) s.lastName = in;
	cout << "Current first name: " << s.firstName << " -> "; getline(cin, in); if (!in.empty()) s.firstName = in;
	cout << "Current age: " << s.age << " -> "; getline(cin, in); if (!in.empty()) s.age = stoi(in);
	cout << "Current group: " << s.group << " -> "; getline(cin, in); if (!in.empty()) s.group = in;
	cout << "Current grades: ";
	for (size_t i = 0; i < s.grades.size(); ++i) { if (i) cout << ','; cout << s.grades[i]; } cout << " -> ";
	string gradesLine; getline(cin, gradesLine);
	if (!gradesLine.empty()) {
		s.grades.clear();
		istringstream gss(gradesLine);
		string g;
		while (getline(gss, g, ',')) try { s.grades.push_back(stoi(g)); } catch(...) {}
	}
	cout << "Student updated\n";
}

void showAll(const vector<Student> &students) {
	printHeader();
	for (const auto &s : students) printStudent(s);
}

void searchStudents(const vector<Student> &students) {
	cout << "Search by: 1) Last name 2) First name 3) Group 4) Age 5) ID\nChoose: ";
	string tmp; getline(cin, tmp);
	int choice = stoi(tmp.empty()?"0":tmp);
	vector<Student> found;
	if (choice == 1) {
		cout << "Enter last name: "; string q; getline(cin, q);
		for (auto &s : students) if (s.lastName == q) found.push_back(s);
	} else if (choice == 2) {
		cout << "Enter first name: "; string q; getline(cin, q);
		for (auto &s : students) if (s.firstName == q) found.push_back(s);
	} else if (choice == 3) {
		cout << "Enter group: "; string q; getline(cin, q);
		for (auto &s : students) if (s.group == q) found.push_back(s);
	} else if (choice == 4) {
		cout << "Enter age: "; string q; getline(cin, q); int age = stoi(q.empty()?"0":q);
		for (auto &s : students) if (s.age == age) found.push_back(s);
	} else if (choice == 5) {
		cout << "Enter ID: "; string q; getline(cin, q); int id = stoi(q.empty()?"0":q);
		for (auto &s : students) if (s.id == id) found.push_back(s);
	} else {
		cout << "Unknown choice\n"; return;
	}
	if (found.empty()) { cout << "No results\n"; return; }
	printHeader(); for (auto &s : found) printStudent(s);
}

void sortAndShow(vector<Student> students) {
	cout << "Sort by: 1) Alphabet (last,first) 2) Average descending 3) Average ascending\nChoose: ";
	string tmp; getline(cin, tmp); int c = stoi(tmp.empty()?"0":tmp);
	if (c == 1) {
		sort(students.begin(), students.end(), [](const Student &a, const Student &b){
			if (a.lastName != b.lastName) return a.lastName < b.lastName;
			return a.firstName < b.firstName;
		});
	} else if (c == 2) {
		sort(students.begin(), students.end(), [](const Student &a, const Student &b){ return a.average() > b.average(); });
	} else if (c == 3) {
		sort(students.begin(), students.end(), [](const Student &a, const Student &b){ return a.average() < b.average(); });
	} else { cout << "Unknown choice\n"; return; }
	showAll(students);
}

void showHonors(const vector<Student> &students) {
	vector<Student> good;
	for (auto &s : students) if (s.average() >= 10.0) good.push_back(s);
	if (good.empty()) { cout << "No honors students\n"; return; }
	printHeader(); for (auto &s : good) printStudent(s);
}

int main() {
	const string filename = "students.txt";
	vector<Student> students = loadStudents(filename);
	for (;;) {
		cout << "\nMenu:\n"
			 << "1 Add student\n2 Delete student\n3 Edit student\n4 Show all students\n5 Search students\n6 Show students in order\n7 Show honors (avg >= 10)\n8 Save and exit\nChoose: ";
		string choice; getline(cin, choice);
		if (choice == "1") addStudent(students);
		else if (choice == "2") deleteStudent(students);
		else if (choice == "3") editStudent(students);
		else if (choice == "4") showAll(students);
		else if (choice == "5") searchStudents(students);
		else if (choice == "6") sortAndShow(students);
		else if (choice == "7") showHonors(students);
		else if (choice == "8") { saveStudents(filename, students); cout << "Saved. Bye.\n"; break; }
		else cout << "Unknown option\n";
	}
	return 0;
}
