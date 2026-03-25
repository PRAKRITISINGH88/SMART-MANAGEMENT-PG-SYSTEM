#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>

using namespace std;

class PG {
public:
    int id;
    string name;
    string city;
    int rent;
    int totalRooms;
    int occupiedRooms;

    int availableRooms() {
        return totalRooms - occupiedRooms;
    }

    void display() {
        cout << "\nID: " << id;
        cout << "\nName: " << name;
        cout << "\nCity: " << city;
        cout << "\nRent: " << rent;
        cout << "\nTotal Rooms: " << totalRooms;
        cout << "\nOccupied Rooms: " << occupiedRooms;
        cout << "\nAvailable Rooms: " << availableRooms();
        cout << "\n----------------------\n";
    }
};

vector<PG> pgList;

// ================= FILE HANDLING =================
void saveToFile() {
    ofstream file("pg_data.txt");

    for (PG p : pgList) {
        file << p.id << endl;
        file << p.name << endl;
        file << p.city << endl;
        file << p.rent << endl;
        file << p.totalRooms << endl;
        file << p.occupiedRooms << endl;
    }

    file.close();
}

void loadFromFile() {
    ifstream file("pg_data.txt");

    if (!file) return;   // If file doesn't exist, skip loading

    pgList.clear();

    PG p;

    while (true) {

        if (!(file >> p.id)) break;
        file.ignore();

        getline(file, p.name);
        getline(file, p.city);

        file >> p.rent;
        file >> p.totalRooms;
        file >> p.occupiedRooms;

        file.ignore();

        pgList.push_back(p);
    }

    file.close();
}

// ================= ADD PG =================
void addPG() {
    PG p;

    // ===== ID =====
    cout << "Enter ID (numbers only): ";
    while (!(cin >> p.id)) {
        cout << "Invalid ID! Please enter numbers only: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    cin.ignore();

    // ===== Name =====
    cout << "Enter Name: ";
    getline(cin, p.name);

    while (p.name.empty()) {
        cout << "Name cannot be empty. Enter Name again: ";
        getline(cin, p.name);
    }

    // ===== City =====
    cout << "Enter City: ";
    getline(cin, p.city);

    while (p.city.empty()) {
        cout << "City cannot be empty. Enter City again: ";
        getline(cin, p.city);
    }

    // ===== Rent =====
    cout << "Enter Rent (numbers only): ";
    while (!(cin >> p.rent) || p.rent <= 0) {
        cout << "Invalid Rent! Enter positive number only: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    // ===== Total Rooms =====
    cout << "Enter Total Rooms: ";
    while (!(cin >> p.totalRooms) || p.totalRooms <= 0) {
        cout << "Invalid! Enter positive number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    // ===== Occupied Rooms =====
    cout << "Enter Occupied Rooms: ";
    while (!(cin >> p.occupiedRooms) ||
           p.occupiedRooms < 0 ||
           p.occupiedRooms > p.totalRooms) {
        cout << "Invalid! Occupied must be between 0 and Total Rooms: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    // NOW push into vector
    pgList.push_back(p);

    cout << "PG Added Successfully!\n";
}


// ================= VIEW PG =================

void viewPG() {

    if (pgList.empty()) {
        cout << "No PG Data Available!\n";
        return;
    }

    for (PG p : pgList) {
        p.display();
    }
}

// ================= SEARCH BY CITY =================

void searchByCity() {

    string city;
    cin.ignore();

    cout << "Enter City to Search: ";
    getline(cin, city);

    bool found = false;

    for (PG p : pgList) {
        if (p.city == city) {
            p.display();
            found = true;
        }
    }

    if (!found) {
        cout << "No PG Found in this City!\n";
    }
}


// ================= SORT BY RENT =================

void sortByRent() {

    if (pgList.empty()) {
        cout << "No PG Data Available!\n";
        return;
    }

    int choice;
    cout << "\nSort By Rent:\n";
    cout << "1. Low to High\n";
    cout << "2. High to Low\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {

        sort(pgList.begin(), pgList.end(), [](PG a, PG b) {
            return a.rent < b.rent;
        });

        cout << "\nSorted (Low to High)\n";

    } 
    else if (choice == 2) {

        sort(pgList.begin(), pgList.end(), [](PG a, PG b) {
            return a.rent > b.rent;
        });

        cout << "\nSorted (High to Low)\n";

    } 
    else {
        cout << "Invalid Choice!\n";
        return;
    }

    viewPG();
}
void recommendByBudget() {

    if (pgList.empty()) {
        cout << "No PG Data Available!\n";
        return;
    }

    int budget;
    cout << "Enter Your Budget: ";

    while (!(cin >> budget) || budget <= 0) {
        cout << "Invalid Budget! Enter positive number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }

    bool found = false;

    cout << "\nRecommended PGs Within Budget:\n";

    for (auto &p : pgList) {

        if (p.rent <= budget && p.availableRooms() > 0) {
            p.display();
            found = true;
        }
    }

    if (!found) {
        cout << "No PG Found Within Your Budget.\n";
    }
}

// ================= DELETE PG =================

void deletePG() {

    string name;
    cin.ignore();

    cout << "Enter PG Name to Delete: ";
    getline(cin, name);

    bool found = false;

    for (int i = 0; i < pgList.size(); i++) {
        if (pgList[i].name == name) {
            pgList.erase(pgList.begin() + i);
            found = true;
            cout << "PG Deleted Successfully!\n";
            saveToFile();
            break;
        }
    }

    if (!found) {
        cout << "PG Not Found!\n";
    }
}

// ================= MAIN FUNCTION =================

int main() {

    loadFromFile();

    int choice;

    do {
        cout << "\n===== SMART PG MANAGEMENT SYSTEM =====\n";
        cout << "1. Add PG\n";
        cout << "2. View All PG\n";
        cout << "3. Search by City\n";
        cout << "4. Sort by Rent\n";
        cout << "5. Delete PG\n";
        cout << "6. Budget Recommendation\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            addPG();
        }
        else if (choice == 2) {
            viewPG();
        }
        else if (choice == 3) {
            searchByCity();
        }
        else if (choice == 4) {
            sortByRent();
        }
        else if (choice == 5) {
            deletePG();
        }
        else if (choice == 6) {
            recommendByBudget();
        }
        else if (choice == 7) {
            saveToFile();
            cout << "Data Saved Successfully. Exiting...\n";
        }

        else {
            cout << "Invalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
 