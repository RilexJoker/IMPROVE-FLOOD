#include<iostream>
#include<fstream>
#include<string>
#include<iomanip>

using namespace std;

struct Center {
    string name;
    int capacity;
    int current;
};

Center ppsList[100];
int totalPPS = 0;

void menu();
void victim();
void adminGateway();
void adminMenu();
bool adminLogin();
void adminRegistration();
void addpps();
void summary();
void viewVictims();
void searchVictim();

int main() {
    int choice;
    do {
        menu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
        case 1: victim(); break;
        case 2: adminGateway(); break;
        case 3: cout << "Exiting system. Stay safe!" << endl; break;
        default: cout << "Invalid option." << endl;
        }
    } while (choice != 3);

    return 0;
}

void menu() {
    cout << "\n======================================" << endl;
    cout << "     FLOOD RELOCATION SYSTEM (MELAKA)  " << endl;
    cout << "======================================" << endl;
    cout << "1. Register as Flood Victim" << endl;
    cout << "2. Administrator Login" << endl;
    cout << "3. Exit" << endl;
    cout << "Choice: ";
}

// Logic: Load file using '|' delimiter to support spaces
void victim() {
    ifstream readMaster("all_location.txt");
    if (!readMaster.is_open()) {
        cout << "No locations found." << endl;
        return;
    }

    totalPPS = 0;
    while (totalPPS < 100 && getline(readMaster, ppsList[totalPPS].name, '|')) {
        readMaster >> ppsList[totalPPS].capacity;
        readMaster >> ppsList[totalPPS].current;
        readMaster.ignore(); // Skip newline
        totalPPS++;
    }
    readMaster.close();

    if (totalPPS == 0) {
        cout << "No PPS registered yet." << endl;
        return;
    }

    cout << "\n--- Available Centers ---\n";
    for (int i = 0; i < totalPPS; i++) {
        cout << i + 1 << ". " << ppsList[i].name
            << " [" << ppsList[i].current << "/" << ppsList[i].capacity << "]";
        if (ppsList[i].current >= ppsList[i].capacity) cout << " [FULL]";
        cout << endl;
    }

    int choice;
    cout << "Select Center (0 to back): ";
    cin >> choice;
    if (choice <= 0 || choice > totalPPS) return;

    int idx = choice - 1;
    if (ppsList[idx].current >= ppsList[idx].capacity) {
        cout << "Center is full!" << endl;
        return;
    }

    string vicname, vicid;
    cout << "Full Name: ";
    cin.ignore();
    getline(cin, vicname);
    cout << "IC Number: ";
    cin >> vicid;

    ofstream ppsFile(ppsList[idx].name + ".txt", ios::app);
    ppsFile << vicid << " " << vicname << endl;
    ppsFile.close();

    ppsList[idx].current++;
    ofstream masterOut("all_location.txt");
    for (int i = 0; i < totalPPS; i++) {
        masterOut << ppsList[i].name << "|" << ppsList[i].capacity << " " << ppsList[i].current << endl;
    }
    masterOut.close();
    cout << "Successfully registered at " << ppsList[idx].name << endl;
}

void adminGateway() {
    int choice;
    bool loggedIn = false;

    do {
        cout << "\n--- ADMINISTRATOR GATEWAY ---" << endl;
        cout << "1. Login\n2. Register\n3. Back to Main Menu\nChoice: ";
        cin >> choice;

        if (choice == 1) {
            loggedIn = adminLogin(); // This calls your bool function
            if (loggedIn) {
                adminMenu(); // Go to menu if successful
                break;       // Exit this loop after logging out of adminMenu
            }
            // If loggedIn is false, the loop naturally repeats
        }
        else if (choice == 2) {
            adminRegistration();
        }
        else if (choice != 3) {
            cout << "Invalid option." << endl;
        }

    } while (choice != 3);
}

bool adminLogin() {
    string u, p, iu, ip;
    cout << "\n--- LOGIN ---" << endl;
    cout << "User ID: "; cin >> iu;
    cout << "Password: "; cin >> ip;

    ifstream read("admin_account.txt");
    while (read >> u >> p) {
        if (u == iu && p == ip) {
            return true;
        }
    }
    read.close();

    // If we reach here, it means no match was found
    cout << "\n[!] Wrong username or password. Please try again." << endl;
    return false;
}

void adminRegistration() {
    string key, user, pass;
    cout << "Passcode: "; cin >> key;
    if (key != "admin123") return;
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    ofstream write("admin_account.txt", ios::app);
    write << user << " " << pass << endl;
}

void adminMenu() {
    int choice;
    do {
        cout << "\n--- ADMIN MENU ---\n1. Add PPS\n2. Summary\n3. View Victims\n4. Search\n5. Logout\nChoice: ";
        cin >> choice;
        switch (choice) {
        case 1: addpps(); break;
        case 2: summary(); break;
        case 3: viewVictims(); break;
        case 4: searchVictim(); break;
        }
    } while (choice != 5);
}

void addpps() {
    string ppsName;
    int capacity;
    cin.ignore(1000, '\n');
    cout << "Enter PPS Name: ";
    getline(cin, ppsName);
    cout << "Enter Capacity: ";
    cin >> capacity;

    ofstream masterList("all_location.txt", ios::app);
    masterList << ppsName << "|" << capacity << " 0" << endl;
    masterList.close();

    ofstream indfile(ppsName + ".txt"); // Create victim file
    indfile.close();
    cout << "PPS Added.\n";
}

void summary() {
    ifstream master("all_location.txt");
    string name; int cap, curr;
    cout << "\n" << left << setw(25) << "Name" << setw(12) << "Occupancy" << "Status" << endl;
    // FIXED: Must use getline with '|' here too
    while (getline(master, name, '|')) {
        master >> cap >> curr;
        master.ignore();
        string occ = to_string(curr) + "/" + to_string(cap);
        cout << left << setw(25) << name << setw(12) << occ;
        cout << (curr >= cap ? "[FULL]" : "[OK]") << endl;
    }
    master.close();
}

void viewVictims() {
    ifstream readMaster("all_location.txt");
    string names[100];
    int count = 0;
    string tempName;
    // FIXED: Must use getline with '|' here too
    while (count < 100 && getline(readMaster, tempName, '|')) {
        names[count] = tempName;
        int d1, d2;
        readMaster >> d1 >> d2;
        readMaster.ignore();
        cout << count + 1 << ". " << names[count] << endl;
        count++;
    }
    readMaster.close();

    int choice;
    cout << "Select PPS: "; cin >> choice;
    if (choice > 0 && choice <= count) {
        ifstream file(names[choice - 1] + ".txt");
        string ic, vname;
        while (file >> ic >> ws && getline(file, vname)) {
            cout << ic << " | " << vname << endl;
        }
        file.close();
    }
}

void searchVictim() {
    string target;
    cout << "Search (IC/Name): "; cin >> target;
    ifstream master("all_location.txt");
    string pps; int c, cu;
    bool found = false;

    // FIXED: Must use getline with '|' here too
    while (getline(master, pps, '|')) {
        master >> c >> cu;
        master.ignore();
        ifstream file(pps + ".txt");
        string ic, vname;
        while (file >> ic >> ws && getline(file, vname)) {
            if (ic == target || vname.find(target) != string::npos) {
                cout << "Match: " << vname << " Found at " << pps << endl;
                found = true;
            }
        }
        file.close();
    }
    if (!found) cout << "Not found.\n";
}