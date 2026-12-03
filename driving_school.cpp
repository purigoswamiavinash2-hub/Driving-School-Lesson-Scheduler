// P269 - Driving School Lesson Scheduler
#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <cstdlib>
using namespace std;

const int DAYS = 6;      // Monday to Saturday
const int SLOTS = 4;
const int MAX_INS = 3;
const int MAX_LEARNERS = 10;
const int MAX_LESSONS = MAX_INS * DAYS * SLOTS;

const string dayName[DAYS] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
const string slotName[SLOTS] = {"9-10", "10-11", "2-3", "3-4"};

// structure for lesson details
struct Lesson {
    int learner;      // index in learner array
    int instructor;   // index in instructor array
    int day;
    int slot;
};

class Instructor {
    string name;
    bool busy[DAYS][SLOTS];
public:
    Instructor() {
        name = "";
        for (int d = 0; d < DAYS; d++)
            for (int s = 0; s < SLOTS; s++)
                busy[d][s] = false;
    }
    void setName(string n) { name = n; }
    string getName() const { return name; }
    bool isFree(int d, int s) const { return !busy[d][s]; }
    void book(int d, int s) { busy[d][s] = true; }
};

class Learner {
    string name;
public:
    Learner() { name = ""; }
    void setName(string n) { name = n; }
    string getName() const { return name; }
};

class DrivingSchool {
    Instructor ins[MAX_INS];          // array of objects
    Learner learners[MAX_LEARNERS];   // array of objects
    Lesson lessons[MAX_LESSONS];
    int learnerCount;
    int lessonCount;

    void checkLearner(int l) const {
        if (l < 0 || l >= learnerCount)
            throw out_of_range("Invalid learner number");
    }

    bool learnerFree(int l, int d, int s) const {
        for (int i = 0; i < lessonCount; i++)
            if (lessons[i].learner == l && lessons[i].day == d && lessons[i].slot == s)
                return false;
        return true;
    }

    void addLesson(int l, int i, int d, int s) {
        Lesson x = {l, i, d, s};
        lessons[lessonCount++] = x;
        ins[i].book(d, s);
        cout << "Booked: " << learners[l].getName() << " with " << ins[i].getName()
             << " on " << dayName[d] << " " << slotName[s] << endl;
    }

public:
    DrivingSchool() {
        learnerCount = 0;
        lessonCount = 0;
        ins[0].setName("Sharma");
        ins[1].setName("Verma");
        ins[2].setName("Khan");
    }

    void addLearner(string n) {
        if (learnerCount == MAX_LEARNERS)
            throw runtime_error("Learner list is full");
        if (n.empty())
            throw invalid_argument("Name cannot be empty");
        learners[learnerCount++].setName(n);
    }

    // 1. by learner and slot
    void schedule(int l, int d, int s) {
        checkLearner(l);
        if (d < 0 || d >= DAYS || s < 0 || s >= SLOTS)
            throw out_of_range("Invalid day or slot");
        if (!learnerFree(l, d, s))
            throw runtime_error("Clash: learner already has a lesson at this time");
        for (int i = 0; i < MAX_INS; i++) {
            if (ins[i].isFree(d, s)) {
                addLesson(l, i, d, s);
                return;
            }
        }
        throw runtime_error("Clash: all instructors are busy in this slot");
    }

    // 2. by learner and preferred instructor
    void schedule(int l, string insName) {
        checkLearner(l);
        int i = 0;
        while (i < MAX_INS && ins[i].getName() != insName)
            i++;
        if (i == MAX_INS)
            throw invalid_argument("Instructor not found");
        for (int d = 0; d < DAYS; d++)
            for (int s = 0; s < SLOTS; s++)
                if (ins[i].isFree(d, s) && learnerFree(l, d, s)) {
                    addLesson(l, i, d, s);
                    return;
                }
        throw runtime_error("Clash: no common free slot with this instructor");
    }

    // 3. by learner only (first free instructor)
    void schedule(int l) {
        checkLearner(l);
        for (int d = 0; d < DAYS; d++)
            for (int s = 0; s < SLOTS; s++) {
                if (!learnerFree(l, d, s))
                    continue;
                for (int i = 0; i < MAX_INS; i++)
                    if (ins[i].isFree(d, s)) {
                        addLesson(l, i, d, s);
                        return;
                    }
            }
        throw runtime_error("Clash: no free slot left this week");
    }

    void showLearners() const {
        if (learnerCount == 0)
            cout << "No learners added yet" << endl;
        for (int i = 0; i < learnerCount; i++)
            cout << i + 1 << ". " << learners[i].getName() << endl;
    }

    void showInstructors() const {
        for (int i = 0; i < MAX_INS; i++)
            cout << "- " << ins[i].getName() << endl;
    }

    void printTimetable() const {
        cout << "\n========== WEEKLY TIMETABLE ==========" << endl;
        for (int d = 0; d < DAYS; d++) {
            cout << "\n" << dayName[d] << endl;
            bool found = false;
            for (int s = 0; s < SLOTS; s++)
                for (int i = 0; i < lessonCount; i++)
                    if (lessons[i].day == d && lessons[i].slot == s) {
                        cout << "  " << left << setw(8) << slotName[s]
                             << setw(15) << learners[lessons[i].learner].getName()
                             << ins[lessons[i].instructor].getName() << endl;
                        found = true;
                    }
            if (!found)
                cout << "  No lessons" << endl;
        }
    }
};

int readInt(string msg) {
    string text;
    cout << msg;
    if (!getline(cin, text))
        exit(0);
    try {
        return stoi(text);
    } catch (exception &) {
        throw invalid_argument("Please enter a number");
    }
}

int main() {
    DrivingSchool school;
    int choice = -1;

    while (choice != 0) {
        cout << "\n--- Driving School ---\n"
             << "1. Add learner\n"
             << "2. Book by day and slot\n"
             << "3. Book with preferred instructor\n"
             << "4. Book first free instructor\n"
             << "5. Print weekly timetable\n"
             << "0. Exit\n";
        try {
            choice = readInt("Enter choice: ");
            if (choice == 1) {
                string n;
                cout << "Learner name: ";
                getline(cin, n);
                school.addLearner(n);
                cout << "Learner added" << endl;
            } else if (choice >= 2 && choice <= 4) {
                school.showLearners();
                int l = readInt("Learner number: ") - 1;
                if (choice == 2) {
                    int d = readInt("Day (1=Mon ... 6=Sat): ") - 1;
                    int s = readInt("Slot (1=9-10, 2=10-11, 3=2-3, 4=3-4): ") - 1;
                    school.schedule(l, d, s);
                } else if (choice == 3) {
                    school.showInstructors();
                    string n;
                    cout << "Instructor name: ";
                    getline(cin, n);
                    school.schedule(l, n);
                } else {
                    school.schedule(l);
                }
            } else if (choice == 5) {
                school.printTimetable();
            } else if (choice != 0) {
                cout << "Wrong choice" << endl;
            }
        } catch (exception &e) {
            cout << "Error: " << e.what() << endl;
        }
    }
    return 0;
}

