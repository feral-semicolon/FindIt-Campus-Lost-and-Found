#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_ITEMS = 100;
const string DATA_FILE = "findit_records.txt";

struct Item {
    int id;
    string name, description, category, location, dateFound;
    string status, claimantName, claimantRegNo, claimantDepartment;
};

void showMenu();
void loadRecords(Item items[], int &count);
void saveRecords(const Item items[], int count);
void registerItem(Item items[], int &count);
void listItems(const Item items[], int count);
void searchItem(const Item items[], int count);
void checkStatus(const Item items[], int count);
void claimItem(Item items[], int count);
void returnItem(Item items[], int count);
void sortItems(Item items[], int count);
void showSummary(const Item items[], int count);
int findById(const Item items[], int count, int id);
string lowerText(string value);
bool hasVisibleText(const string &value);
bool digitsOnly(const string &value);
bool lettersOnly(const string &value);
void printItem(const Item &item);
void updateStatus(Item *item, const string &newStatus);

int main() {
    Item items[MAX_ITEMS];
    int count = 0;
    int choice = 0;

    loadRecords(items, count);
    cout << "FINDIT - CAMPUS LOST AND FOUND SYSTEM\n";
    cout << count << " record(s) loaded.\n";

    do {
        showMenu();
        cout << "Enter choice: ";
        string input;
        getline(cin, input);
        stringstream check(input);

        if (!(check >> choice) || !(check.eof()) || choice < 1 || choice > 9) {
            cout << "Invalid choice. Enter a number from 1 to 9.\n";
            choice = 0;
            continue;
        }

        switch (choice) {
            case 1: registerItem(items, count); saveRecords(items, count); break;
            case 2: listItems(items, count); break;
            case 3: searchItem(items, count); break;
            case 4: checkStatus(items, count); break;
            case 5: claimItem(items, count); saveRecords(items, count); break;
            case 6: returnItem(items, count); saveRecords(items, count); break;
            case 7: sortItems(items, count); saveRecords(items, count); break;
            case 8: showSummary(items, count); break;
            case 9: saveRecords(items, count); cout << "Records saved. Goodbye.\n"; break;
        }
    } while (choice != 9);

    return 0;
}

void showMenu() {
    cout << "\n========== FINDIT MENU ==========\n"
         << "1. Register found item\n"
         << "2. View all records\n"
         << "3. Search item\n"
         << "4. Check item status\n"
         << "5. Claim item\n"
         << "6. Mark item as returned\n"
         << "7. Sort records by item name\n"
         << "8. View record summary\n"
         << "9. Save and exit\n";
}

bool hasVisibleText(const string &value) {
    for (int i = 0; i < (int)value.length(); i++)
        if (value[i] != ' ' && value[i] != '\t') return true;
    return false;
}

bool digitsOnly(const string &value) {
    if (value.empty()) return false;
    for (int i = 0; i < (int)value.length(); i++)
        if (value[i] < '0' || value[i] > '9') return false;
    return true;
}

bool lettersOnly(const string &value) {
    if (value.empty()) return false;
    for (int i = 0; i < (int)value.length(); i++) {
        char c = value[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) return false;
    }
    return true;
}

string lowerText(string value) {
    for (int i = 0; i < (int)value.length(); i++)
        if (value[i] >= 'A' && value[i] <= 'Z') value[i] = value[i] + ('a' - 'A');
    return value;
}

int findById(const Item items[], int count, int id) {
    for (int i = 0; i < count; i++)
        if (items[i].id == id) return i;
    return -1;
}

void registerItem(Item items[], int &count) {
    if (count >= MAX_ITEMS) {
        cout << "Record limit reached. No more items can be added.\n";
        return;
    }

    Item item;
    item.id = 1;
    for (int i = 0; i < count; i++)
        if (items[i].id >= item.id) item.id = items[i].id + 1;
    cout << "Item name: "; getline(cin, item.name);
    if (!hasVisibleText(item.name)) { cout << "Name is required.\n"; return; }

    cout << "Description: "; getline(cin, item.description);
    if (!hasVisibleText(item.description)) item.description = "Not provided";

    cout << "Category (Electronics/Documents/Other): "; getline(cin, item.category);
    if (!hasVisibleText(item.category)) item.category = "Other";

    cout << "Found location: "; getline(cin, item.location);
    if (!hasVisibleText(item.location)) { cout << "Location is required.\n"; return; }

    cout << "Date found: "; getline(cin, item.dateFound);
    if (!hasVisibleText(item.dateFound)) { cout << "Date is required.\n"; return; }

    item.status = "Available";
    item.claimantName = "";
    item.claimantRegNo = "";
    item.claimantDepartment = "";
    items[count] = item;
    count++;
    cout << "Record added. Item ID: " << item.id << "\n";
}

void printItem(const Item &item) {
    cout << "\nID: " << item.id << "\nName: " << item.name
         << "\nDescription: " << item.description << "\nCategory: " << item.category
         << "\nLocation: " << item.location << "\nDate: " << item.dateFound
         << "\nStatus: " << item.status << "\n";
    if (item.status != "Available")
        cout << "Claimant: " << item.claimantName << " | Reg: " << item.claimantRegNo
             << " | Department: " << item.claimantDepartment << "\n";
}

void listItems(const Item items[], int count) {
    if (count == 0) { cout << "No records available.\n"; return; }
    for (int i = 0; i < count; i++) printItem(items[i]);
}

void searchItem(const Item items[], int count) {
    if (count == 0) { cout << "No records available.\n"; return; }
    string query;
    cout << "Enter item name or part of name: "; getline(cin, query);
    if (!hasVisibleText(query)) { cout << "Search text is required.\n"; return; }

    int matches = 0;
    for (int i = 0; i < count; i++) {
        if (lowerText(items[i].name).find(lowerText(query)) != string::npos) {
            printItem(items[i]);
            matches++;
        }
    }
    if (matches == 0) cout << "No matching item found.\n";
}

void checkStatus(const Item items[], int count) {
    int id;
    cout << "Enter item ID: ";
    string input; getline(cin, input); stringstream ss(input);
    if (!(ss >> id) || !ss.eof()) { cout << "Invalid ID.\n"; return; }
    int index = findById(items, count, id);
    if (index == -1) cout << "Record not found.\n";
    else printItem(items[index]);
}

void updateStatus(Item *item, const string &newStatus) {
    if (item != NULL) item->status = newStatus;
}

void claimItem(Item items[], int count) {
    int id;
    cout << "Enter item ID to claim: ";
    string input; getline(cin, input); stringstream ss(input);
    if (!(ss >> id) || !ss.eof()) { cout << "Invalid ID.\n"; return; }
    int index = findById(items, count, id);
    if (index == -1) { cout << "Record not found.\n"; return; }
    if (items[index].status != "Available") { cout << "Only available items can be claimed.\n"; return; }

    string name, reg, dept;
    cout << "Student name: "; getline(cin, name);
    cout << "Registration number (digits only): "; getline(cin, reg);
    cout << "Department code (letters only): "; getline(cin, dept);
    if (!hasVisibleText(name) || !digitsOnly(reg) || !lettersOnly(dept)) {
        cout << "Invalid claimant details. Claim not recorded.\n";
        return;
    }
    items[index].claimantName = name;
    items[index].claimantRegNo = reg;
    items[index].claimantDepartment = dept;
    updateStatus(&items[index], "Claimed");
    cout << "Claim recorded. Staff must verify ownership before return.\n";
}

void returnItem(Item items[], int count) {
    int id;
    cout << "Enter item ID to return: ";
    string input; getline(cin, input); stringstream ss(input);
    if (!(ss >> id) || !ss.eof()) { cout << "Invalid ID.\n"; return; }
    int index = findById(items, count, id);
    if (index == -1) { cout << "Record not found.\n"; return; }
    if (items[index].status != "Claimed") {
        cout << "Only a claimed item can be marked as returned.\n";
        return;
    }
    updateStatus(&items[index], "Returned");
    cout << "Item marked as returned to " << items[index].claimantName << ".\n";
}

void sortItems(Item items[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (lowerText(items[j].name) > lowerText(items[j + 1].name)) {
                Item temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
    cout << "Records sorted alphabetically by item name.\n";
}

void showSummary(const Item items[], int count) {
    // Rows: category (Electronics, Documents, Other); columns: Available, Claimed, Returned.
    int summary[3][3] = {};
    for (int i = 0; i < count; i++) {
        int row = 2;
        string category = lowerText(items[i].category);
        if (category == "electronics") row = 0;
        else if (category == "documents") row = 1;

        int col = 0;
        if (items[i].status == "Claimed") col = 1;
        else if (items[i].status == "Returned") col = 2;
        summary[row][col]++;
    }

    cout << "\nCategory       Available  Claimed  Returned\n";
    string names[3] = {"Electronics", "Documents", "Other"};
    for (int r = 0; r < 3; r++)
        cout << left << setw(15) << names[r] << setw(11) << summary[r][0]
             << setw(9) << summary[r][1] << summary[r][2] << "\n";
    cout << "Total records: " << count << "\n";
}

void saveRecords(const Item items[], int count) {
    ofstream file(DATA_FILE.c_str());
    if (!file) { cout << "Could not open data file for saving.\n"; return; }
    for (int i = 0; i < count; i++) {
        file << items[i].id << '\n' << items[i].name << '\n' << items[i].description << '\n'
             << items[i].category << '\n' << items[i].location << '\n' << items[i].dateFound << '\n'
             << items[i].status << '\n' << items[i].claimantName << '\n'
             << items[i].claimantRegNo << '\n' << items[i].claimantDepartment << '\n';
    }
    file.close();
}

void loadRecords(Item items[], int &count) {
    ifstream file(DATA_FILE.c_str());
    if (!file) return;
    Item item;
    while (count < MAX_ITEMS && (file >> item.id)) {
        file.ignore(10000, '\n');
        if (!getline(file, item.name)) break;
        if (!getline(file, item.description)) break;
        if (!getline(file, item.category)) break;
        if (!getline(file, item.location)) break;
        if (!getline(file, item.dateFound)) break;
        if (!getline(file, item.status)) break;
        if (!getline(file, item.claimantName)) break;
        if (!getline(file, item.claimantRegNo)) break;
        if (!getline(file, item.claimantDepartment)) break;
        items[count] = item;
        count++;
    }
    file.close();
}
