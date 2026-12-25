
#include <bits/stdc++.h>
using namespace std;

struct Patient {
    int token;
    string name;
    string gender;
    int age;
};

const int MINUTES_PER_PATIENT = 8;

bool shiftOpen = false;
string shiftStart, shiftEnd;
int nextToken = 1;
int currentToken = 0;
queue<Patient> q;
void saveData() {
    ofstream file("data.txt");
    file << shiftOpen << " "
         << (shiftStart.empty() ? "-" : shiftStart) << " "
         << (shiftEnd.empty() ? "-" : shiftEnd) << " "
         << nextToken << " " << currentToken << "\n";

    queue<Patient> temp = q;
    while (!temp.empty()) {
        Patient p = temp.front(); temp.pop();
        file << p.token << " " << p.name << " "
             << p.gender << " " << p.age << "\n";
    }
}

void loadData() {
    ifstream file("data.txt");
    if (!file) return;

    file >> shiftOpen >> shiftStart >> shiftEnd >> nextToken >> currentToken;
    if (shiftStart == "-") shiftStart = "";
    if (shiftEnd == "-") shiftEnd = "";

    Patient p;
    while (file >> p.token >> p.name >> p.gender >> p.age) {
        q.push(p);
    }
}

void printWait(int ahead) {
    if (ahead == 0) {
        cout << "Tumhara hi number hai, clinic aa jao.\n";
    } else {
        cout << "Approx wait: " << ahead * 6 << "-" << ahead * 10
             << " minute (1 patient = " << MINUTES_PER_PATIENT << " minute)\n";
    }
}

void doctorMenu() {
    int choice;
    while (true) {
        cout << "\n--- DOCTOR PANEL ---\n";
        if (shiftOpen)
            cout << "Shift: " << shiftStart << " to " << shiftEnd << "\n";
        else
            cout << "Shift abhi band hai.\n";

        cout << "Patients in queue: " << q.size() << "\n";
        cout << "Abhi chal raha hai: Token " << currentToken << "\n";

        if (!q.empty())
            cout << "Next patient: Token " << q.front().token
                 << " | " << q.front().name
                 << " | " << q.front().gender
                 << " | Age " << q.front().age << "\n";

        cout << "\n1. Open shift\n";
        cout << "2. View all patients\n";
        cout << "3. Done (treatment complete)\n";
        cout << "4. Close shift\n";
        cout << "5. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Shift start (example 2PM): ";
            cin >> shiftStart;
            cout << "Shift end (example 6PM): ";
            cin >> shiftEnd;
            shiftOpen = true;
            nextToken = 1;
            currentToken = 0;
            while (!q.empty()) q.pop();
            saveData();
            cout << "Shift khul gayi: " << shiftStart << " to " << shiftEnd << "\n";
        }
        else if (choice == 2) {
            if (q.empty()) cout << "No patients.\n";
            else {
                queue<Patient> temp = q;
                while (!temp.empty()) {
                    Patient p = temp.front(); temp.pop();
                    cout << "Token " << p.token << " | " << p.name
                         << " | " << p.gender << " | Age " << p.age << "\n";
                }
            }
        }
        else if (choice == 3) {
            if (q.empty()) cout << "Queue is empty.\n";
            else {
                cout << "Token " << q.front().token << " " << q.front().name
                     << " ka treatment done. Next please!\n";
                q.pop();
                currentToken = q.empty() ? 0 : q.front().token;
                saveData();
            }
        }
        else if (choice == 4) {
            shiftOpen = false;
            saveData();
            cout << "Shift band ho gayi. Naye patient nahi aayenge.\n";
        }
        else if (choice == 5) break;
        else cout << "Wrong choice.\n";
    }
}

void bookToken() {
    if (!shiftOpen) {
        cout << "\nDoctor ne abhi shift nahi kholi hai.\n";
        return;
    }

    cout << "\nAbhi line me: " << q.size() << " patient\n";
    printWait(q.size());

    Patient p;
    p.token = nextToken++;

    cout << "\n--- BOOKING ---\n";
    cout << "Enter name: ";
    cin >> p.name;
    cout << "Enter gender (Male/Female): ";
    cin >> p.gender;
    cout << "Enter age: ";
    cin >> p.age;

    int ahead = q.size();
    q.push(p);
    if (currentToken == 0) currentToken = p.token;
    saveData();

    cout << "\nBooked successfully!\n";
    cout << "Your token number: " << p.token << "\n";
    cout << "Patients before you: " << ahead << "\n";
    printWait(ahead);
}

void checkStatus() {
    int token;
    cout << "\nApna token number dalo: ";
    cin >> token;

    cout << "Shift: " << (shiftOpen ? shiftStart + " to " + shiftEnd : "Band hai") << "\n";
    cout << "Abhi chal raha hai: Token " << currentToken << "\n";
    cout << "Total patients in queue: " << q.size() << "\n";

    queue<Patient> temp = q;
    int ahead = 0;
    bool found = false;

    while (!temp.empty()) {
        if (temp.front().token == token) { found = true; break; }
        temp.pop();
        ahead++;
    }

    if (!found) {
        cout << "Ye token line me nahi hai. Ya toh number ho gaya, ya galat token hai.\n";
        return;
    }

    cout << "Tumhara token: " << token << "\n";
    cout << "Tumse aage: " << ahead << " patient\n";
    printWait(ahead);

    if (ahead == 1)
        cout << "Clinic ke liye nikal jao, tumhara number aane wala hai!\n";
}

void patientMenu() {
    int choice;
    while (true) {
        cout << "\n--- PATIENT PANEL ---\n";
        if (shiftOpen) {
            cout << "Shift: " << shiftStart << " to " << shiftEnd << "\n";
            cout << "Now in queue: " << q.size() << " patient\n";
            cout << "Currently: Token " << currentToken << "\n";
            cout << "If you book now ";
            printWait(q.size());
        } else {
            cout << "Doctor ne abhi shift nahi kholi hai.\n";
        }

        cout << "\n1. Book token\n";
        cout << "2. Check my status\n";
        cout << "3. Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) bookToken();
        else if (choice == 2) checkStatus();
        else if (choice == 3) break;
        else cout << "Wrong choice.\n";
    }
}

int main() {
    loadData();
    int choice;
    while (true) {
        cout << "\n===== CLINIC APP =====\n";
        cout << "1. Doctor\n";
        cout << "2. Patient\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) doctorMenu();
        else if (choice == 2) patientMenu();
        else if (choice == 3) break;
        else cout << "Wrong choice.\n";
    }
    return 0;
}