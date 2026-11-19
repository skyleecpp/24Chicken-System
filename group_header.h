#ifndef GROUP_HEADER_H
#define GROUP_HEADER_H

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <sstream>
#include <cctype>
#include <format>
#include <vector>
#include <limits>
#include <filesystem>
#include <algorithm>
#include <cstdio>

#define MAX_ITEMS 999

using namespace std;

string counterFile = "counter.txt";
string listFileName = "Menu Item List.txt";

// Valid menu item variety
string itemTypes[4] = {"Chicken", "Snacks", "Add-ons", "Drinks"};
int chickenQty[4] = {2, 3, 7, 14}; // Valid qty for chicken variety

// For valid input (not empty)
string Valid(string message) {

    string input;

    while (true){
        cout << message << endl;
        getline(cin, input);

        for (int i = 0; i < input.length(); i++){
            if (input[i] != ' ' && input[i] != '\t') {
                return input;
            }
        }
        cout << "Invalid input. Please try again." << endl;
    }
}

// Input validation for numerical values
int Range(string message, int min, int max) {

    string input;
    int number;

    while (true) {
        cout << message << endl;
        getline(cin, input);
        stringstream ss(input);

        if (ss >> number && number >= min && number <= max) {
            return number;
        }

        cout << "Invalid input. Please try again." << endl;
    }
}

// Gets the input for price of the menu type
string Price(string message) {

    string input;

    while (true){
        cout << message << endl;
        getline(cin, input);

        int point = 0;
        int decimals = 0;
        int digits = 0;
        int i;

        for (i = 0; i < input.length(); i++){

            if (input[i] == '.'){
                point++;
            }
            else if (input[i] >= '0' && input[i] <= '9'){

                digits++;

                if (point == 1) {
                    decimals++;
                }
            }
            else {
                break;
            }
        }

        if (i == input.length() && input.length() <= 9 && point <= 1
            && digits > 0 && decimals <= 2 && stod(input) > 0) {

            ostringstream priceFormat;
            priceFormat << fixed << setprecision(2) << stod(input);

            return priceFormat.str();
        }

        cout << "Invalid price. Please try again." << endl;
    }
}

// To count the number of items that are present in the menu list
int ReadLastItemNumber(){
    ifstream file(counterFile);
    int number = 0;

    if (file) {
        file >> number;
    }

    return number;
}

void SaveLastItemNumber(int number){
    ofstream file(counterFile);
    file << number << endl;
}

// Arranges a unique item code to a menu item
string MakeItemCode(int number){
    ostringstream code;
    code<< "M-" << setw(3)<< setfill('0') << number;
    return code.str();
}

// Checks the M-XXX format (accepts a lowercase m and fixes it).
// Returns the fixed code, or an empty string if the format is invalid.
string CheckCode(string code) {
    if (!code.empty() && code[0] == 'm')
        code[0] = 'M';

    if (code.length() != 5 || code[0] != 'M' || code[1] != '-')
        return "";

    for (int i = 2; i < 5; i++) {
        if (code[i] < '0' || code[i] > '9')
        return "";
    }

    return code;
}

// Loads the menu item list file into list
int LoadMenuList(string list[][4]){
    ifstream file(listFileName);
    string line;
    int count = 0;

    while (count < MAX_ITEMS && getline(file, line)) {
        if (!line.empty()) {
            stringstream ss(line);
            string parts[100];
            int total = 0;

            while (total < 100 && ss >> parts[total])
                total++;

            if (total >= 4) {
                list[count][0] = parts[0];
                list[count][1] = "";

                for (int i = 1; i < total - 2; i++) {
                    if (i > 1)
                        list[count][1] += " ";

                    list[count][1] += parts[i];
                }

                list[count][2] = parts[total - 2];
                list[count][3] = parts[total - 1];

                count++;
    }
    }
    }
    file.close();
    return count;
}

// Rewrites the whole menu item list file
void SaveMenuList(string list[][4], int count) {
    ofstream file(listFileName);

    for (int i = 0; i < count; i++) {
        file << list[i][0] << " " << list[i][1] << " "
             << list[i][2] << " " << list[i][3] << endl;
    }

    file.close();
}

// For letter formatting
string ToLower(string name) {
    for (int i = 0; i < (int)name.length(); i++) {
        if (name[i] >= 'A' && name[i] <= 'Z')
            name[i] = name[i] + ('a' - 'A');
    }

    return name;
}

void SortList(string list[][4], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (ToLower(list[j][1]) > ToLower(list[j + 1][1])) {
                for (int k = 0; k < 4; k++) {
                    string temp = list[j][k];
                    list[j][k] = list[j + 1][k];
                    list[j + 1][k] = temp;
            }
            }
    }
    }
}

void errorMessage() { cout << "Too many attempts, Force-terminating System...\n"; }
void divider() { cout << "\n------------------------------------------------------------------------------------------------------\n"; }

int intValidation(int max,int min) {
    int n;
    while (!(cin >> n) || n > max || n < min) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please only input "<< min << " - " << max << ": ";
        cin >> n;
    }
    return n;
}
//receives the double and the highest number, returns double if valid, returns -1.0 for easier looping
double doubleValidation(double n, double range) {
    if (n > 0.0 && n <= range) {
        return n;
    } else {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please only input a value between 0 up to " << range << endl;
        return -1.0;
    }
}
//receives the prompt, asks for input, makes it lowercase, and then check if its either y or n, if yes, return, if not, asks again
char ynValidation(string question) {
    char yn;
    do {
        cout << question;
        cin >> yn;
        yn = tolower(yn);

        if (yn != 'y' && yn != 'n') {
            cout << "Invalid input. Please enter 'y' or 'n'.\n";
        }
    } while (yn != 'y' && yn != 'n');
    return yn;
}
//receives the prompt, asks for input, checks if digits are present, if yes, invalidates name and resets, if no, returns the name
string nameValidation(string question) {
    string name;
    bool valid = false;
    while (!valid) {
        cout << question;
        getline(cin, name);

        valid = true;
        for (char c : name) {
            if (isdigit(c)) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Error: Name cannot contain numbers. Try again.\n";
        }
    }
    return name;
}
//receives the prompt, asks for input, check if the input starts with +63 and if its exactly 13 digits, if not, invalidate, if yes, returns the number
string phoneValidation(string question) {
    string phone;
    string error;   // empty = phone number is valid
    do {
        cout << question;
        cin >> phone;

        error.clear();
        if (phone.length() != 13) {
            error = "Error: Phone number must be exactly 13 characters.\n";
        } else if (phone.substr(0, 3) != "+63") {
            error = "Error: Phone number must start with +63.\n";
        } else {
            for (size_t i = 3; i < phone.length(); i++) {
                if (!isdigit(phone[i])) {
                    error = "Error: Phone number must contain only digits after +63.\n";
                    break;
                }
            }
        }

        if (!error.empty()) cout << error;
    } while (!error.empty());
    return phone;
}
//number selection menu for mode of payment, runs independent input validation
string mopchoice(string question) {
    int choice;
    string mop;     // stays empty until a valid choice is made
    do {
        cout << question;
        cin >> choice;
        switch (choice) {
        case 1:
            mop = "Cash on Delivery";
            break;
        case 2:
            mop = "Credit Card";
            break;
        case 3:
            mop = "Gcash";
            break;
        default:
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please only input 1 - 3, Try again.\n";
            break;
        }
    } while (mop.empty());
    return mop;
}
string branchChoice() {
    ifstream list("branch_list.txt");
    vector<pair<string, string>> branches;
    string line;

    while (getline(list, line)) {
        if (line.empty()) continue;
        size_t space = line.find(' ');
        if (space == string::npos) continue;
        string code = line.substr(0, space);
        string name = line.substr(space + 1);
        if (!name.empty()) branches.push_back({code, name});
    }

    if (branches.empty()) {
        cout << "No branches are currently available.\n";
        return "";
    }

    cout << "Please input the number of your Branch:\n";
    for (size_t i = 0; i < branches.size(); i++)
        cout << " " << i + 1 << ". " << branches[i].second << " (" << branches[i].first << ")\n";

    int choice = intValidation((int)branches.size(), 1);
    return branches[choice - 1].second + " [" + branches[choice - 1].first + "]";
}

void displayAllOrders() {
    cout << "\nAll Orders:\n";
    ifstream file("orderlist.txt");
    string line;
    while (getline(file, line)) cout << line << '\n';
}

void displayTotalPayments() {
    ifstream file("orderlist.txt");
    double total = 0;
    int count = 0;
    string line;
    while (getline(file, line)) {
        size_t pos = line.find("PHP");
        if (pos != string::npos) {
            total += stod(line.substr(pos + 3));
            count++;
        }
    }
    cout << "\nOrders on record: " << count
         << "\nTotal Payments Received: PHP " << fixed << setprecision(2) << total << endl;
}

int askOrderNumber(const string& question) {
    cout << question;
    int num;
    if (!(cin >> num) || num < 1) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please input a valid order number.\n";
        return -1;
    }
    return num;
}

string orderFilePath(int num) {
    return "orders/O-" + format("{:03}", num) + ".txt";
}

void displayOneOrder() {
    int num = askOrderNumber("\nInput the order number to display: ");
    if (num == -1) return;
    ifstream file(orderFilePath(num));
    if (!file) {
        cout << "Order O-" << format("{:03}", num) << " was not found.\n";
        return;
    }
    string line;
    cout << "\nOrder O-" << format("{:03}", num) << ":\n";
    while (getline(file, line)) cout << line << '\n';
}

void deleteOrder() {
    int num = askOrderNumber("\nInput the order number to delete: ");
    if (num == -1) return;

    string id = "O-" + format("{:03}", num);
    string path = orderFilePath(num);
    if (!filesystem::exists(path)) {
        cout << "Order " << id << " does not exist.\n";
        return;
    }

    if (ynValidation("Delete order " + id + "? (y/n): ") != 'y') {
        cout << "Deletion cancelled.\n";
        return;
    }

    filesystem::remove(path);
    vector<string> keep;
    ifstream in("orderlist.txt");
    string line;
    while (getline(in, line))
        if (line.rfind(id + " ", 0) != 0) keep.push_back(line);

    ofstream out("orderlist.txt");
    for (const string& entry : keep) out << entry << '\n';
    cout << "Order " << id << " has been deleted.\n";
}

void displayRemainingStocks() {
    string list[MAX_ITEMS][4];
    int count = LoadMenuList(list);
    cout << "\nRemaining Stocks\n";
    for (int i = 0; i < count; i++)
        cout << list[i][0] << " " << list[i][1] << " - " << list[i][2] << " left"
             << (stoi(list[i][2]) == 0 ? " (SOLD OUT)" : "") << '\n';
}

void orderMenu() {
    int choice;
    do {
        cout << "\nOrder Menu:\n"
             << "1. DISPLAY ALL ORDERS\n"
             << "2. DISPLAY ONE ORDER\n"
             << "3. DELETE ORDER\n"
             << "4. DISPLAY TOTAL PAYMENTS RECEIVED\n"
             << "5. DISPLAY REMAINING STOCKS\n"
             << "0. Back\n:";
        choice = intValidation(5, 0);
        switch (choice) {
            case 1: displayAllOrders(); break;
            case 2: displayOneOrder(); break;
            case 3: deleteOrder(); break;
            case 4: displayTotalPayments(); break;
            case 5: displayRemainingStocks(); break;
        }
    } while (choice != 0);
}

class User {
protected:
    bool wentBack = false;
    string status;
    string code;
    string attempt;
    int choice;
    int passcodeAttempts = 0;

public:
    User() { //as soon as User is invoked, read the authfile and set the code to the stored value, if no value is found, prompt user to enter new code.
        ifstream authFile("auth.txt");
        if (authFile.is_open()) {
            getline(authFile, code);
            authFile.close();
        }
        while (code.empty()) {
            cout << "New terminal, create new passcode: ";
            getline(cin, code);
            ofstream out("auth.txt");
            out << code;
            out.close();
        }
    }

    void login() {
        while (status.empty()) {
            cout << "==============================\n WELCOME TO 24 CHICKEN\n==============================\n";
            cout << "You are a:\n 1. Manager\n 2. Customer\n 3. Exit\n: ";
            choice = intValidation(3, 1);

            if (choice == 1) {
                cout << "Please input passcode: ";
                cin.ignore();
                getline(cin, attempt);
                passcodeAttempts++;

                while (attempt != code && passcodeAttempts < 6 && !wentBack) {
                    cout << "Wrong passcode, try again, type 'back' to go to user selection: ";
                    cin.ignore();
                    getline(cin, attempt);
                    passcodeAttempts++;
                    wentBack = (attempt == "back");
                }

                if (wentBack) {
                    // back to user selection
                } else if (attempt != code) {
                    status = "failed";
                } else {
                    cout << "Login Successful as Manager" << endl;
                    status = "manager";
                }
            } else if (choice == 2) {
                cout << "Login Successful as Customer" << endl;
                status = "customer";
            }
            else if (choice == 3) {
                cout << "System shutting off..." << endl;
                status = "exit";
            }
        }
    }

    string getStatus() {
        return status;
    }
};

class manager: public User {
public:

private:
};

class Branch {
private:
    string code;
    string name;
    string address;
    int capacity;
    int employees;
    string branchType;     // "mall" or "standalone"
    string parkingType;   // "branch", "outside", or "" if N/A
    long long contactNumber;

public:
    Branch() : capacity(0), employees(0), contactNumber(0) {}

    // ---------- Setters ----------
    void setCode(const string& c)            { code = c; }
    void setName(const string& n)             { name = n; }
    void setAddress(const string& a)         { address = a; }
    void setCapacity(int cap)                 { capacity = cap; }
    void setEmployees(int emp)               { employees = emp; }
    void setBranchType(const string& t)      { branchType = t; }
    void setParkingType(const string& p)     { parkingType = p; }
    void setContactNumber(long long num)     { contactNumber = num; }

    // ---------- Getters ----------
    string getCode() const          { return code; }
    string getName() const          { return name; }
    string getAddress() const       { return address; }
    int getCapacity() const         { return capacity; }
    int getEmployees() const        { return employees; }
    string getBranchType() const    { return branchType; }
    string getParkingType() const   { return parkingType; }
    long long getContactNumber() const { return contactNumber; }

    /* Writes this branch's own file: <code>.txt */
    void saveToFile() const {
        ofstream file("branches/" + code + ".txt");
        if (file.is_open()) {
            file << name << endl;
            file << address << endl;
            file << capacity << endl;
            file << "Number of employees: " << employees << endl;
            file << "Branch type: " << branchType << endl;
            if (branchType == "standalone") {
                file << "Parking type: " << parkingType << endl;
            }
            file << "+63-" << contactNumber << endl;
            file << "Branch Code # " << code;
        }
        file.close();
    }

    /* One line for branch_list.txt: "B-001 Name" */
    string toListLine() const {
        return code + " " + name;
    }
};

class BranchManager : public manager {
private:
    vector<Branch> branches;   // collection of Branch objects, not arrays

    /* Loads branch_list.txt into the Branch object collection.
       Each line: "<code> <name>". A line with a code but empty
       name is a deleted branch; its object keeps the code and
       gets an empty name. */
    void loadList() {
        branches.clear();
        ifstream list("branch_list.txt");
        if (!list.is_open()) return;

        string line;
        while (getline(list, line)) {
            if (line.empty()) continue;

            Branch b;
            size_t space = line.find(' ');
            if (space == string::npos) {          // code only, no name
                b.setCode(line);
                b.setName("");
            } else {
                b.setCode(line.substr(0, space));
                b.setName(line.substr(space + 1));
            }
            branches.push_back(b);
        }
        list.close();
    }

    /* Rewrites branch_list.txt from the Branch object collection */
    void saveList() const {
        ofstream list("branch_list.txt");
        for (size_t i = 0; i < branches.size(); i++) {
            list << branches[i].getCode();
            if (branches[i].getName() != "") {
                list << " " << branches[i].getName();
            }
            list << endl;
        }
        list.close();
    }

    /* Finds a branch object by code; returns index or -1 */
    int findIndexByCode(const string& code) const {
        for (size_t i = 0; i < branches.size(); i++) {
            if (branches[i].getCode() == code) return (int)i;
        }
        return -1;
    }

    /* Creates branch_list.txt if it does not exist yet */
    void ensureListFile() const {
        ifstream test("branch_list.txt");
        if (test.is_open()) {
            test.close();
        } else {
            ofstream create("branch_list.txt");
            create.close();
        }
    }

public:
    /* True if the code is already taken (even a deleted code) */
    bool idUsed(const string& code) {
        loadList();
        return findIndexByCode(code) != -1;
    }

    /* True only if the code exists AND still has a name */
    bool idExists(const string& code) {
        loadList();
        int i = findIndexByCode(code);
        return i != -1 && branches[i].getName() != "";
    }

    /* True if a branch with this name already exists */
    bool nameExists(const string& name) {
        loadList();
        for (size_t i = 0; i < branches.size(); i++) {
            if (branches[i].getName() == name) return true;
        }
        return false;
    }

    /* Generates the next free B-001 ... B-999 code */
    string generateID() {
        for (int i = 1; i <= 999; i++) {
            string id = to_string(i);
            if (i < 10)      id = "00" + id;
            else if (i < 100) id = "0" + id;

            string code = "B-" + id;
            if (!idUsed(code)) return code;
        }
        return "";   // out of IDs
    }

    /* Interactive add: asks all inputs, validates, saves files */
    void addBranch() {
        ensureListFile();

        string name, address;
        int capacity = 0, employees = 0;
        long long contact = 0;
        string type, parking;

        cout << "Name: ";
        getline(cin, name);
        if (nameExists(name)) {
            cout << "Error. Branch already exist." << endl;
            return;
        }

        cout << "Address: ";
        getline(cin, address);

        cout << "Capacity: ";
        cin >> capacity;
        while (capacity < 1 || cin.fail()) {
            cout << "Error. Enter a valid number: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> capacity;
        }

        cout << "Number of Employees: ";
        cin >> employees;
        while (employees < 1 || cin.fail()) {
            cout << "Error. Enter a valid number: ";
            cin.clear();
            cin.ignore(1000, '\n');
            cin >> employees;
        }

        cout << "Type of Branch " << endl
             << "    1. mall" << endl
             << "    2. standalone" << endl
             << "Branch Type: ";
        int selectType = 0;
        cin >> selectType;
        while (selectType != 1 && selectType != 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error. Input a valid branch type: ";
            cin >> selectType;
        }
        type = (selectType == 1) ? "mall" : "standalone";

        if (selectType == 2) {   // parking only for standalone
            cout << "Type of Parking " << endl
                 << "    1. branch" << endl
                 << "    2. outside" << endl
                 << "Parking Type: ";
            int selectParking = 0;
            cin >> selectParking;
            while (selectParking != 1 && selectParking != 2) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Error. Input a valid parking type: ";
                cin >> selectParking;
            }
            parking = (selectParking == 1) ? "branch" : "outside";
        }

        cout << "Contact Number: +63-";
        cin >> contact;
        while (contact > 9999999999LL || contact < 1000000000LL || cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid phone number. Try again: ";
            cin >> contact;
        }

        string code = generateID();
        if (code == "") {
            cout << "Branch code limit reached." << endl;
            exit(0);
        }
        cout << "Your branch code is: " << code << endl;

        // Build the Branch object and let it save itself
        Branch b;
        b.setCode(code);
        b.setName(name);
        b.setAddress(address);
        b.setCapacity(capacity);
        b.setEmployees(employees);
        b.setBranchType(type);
        b.setParkingType(parking);
        b.setContactNumber(contact);
        b.saveToFile();

        // Append to branch_list.txt
        fstream list("branch_list.txt", ios::app);
        if (list.is_open()) list << b.toListLine() << endl;
        list.close();
    }

    /* Show all branches, or one branch by code */
    void showBranches() {
        int option = 0;
        cout << "1. Show all branches" << endl
             << "2. Show one branch" << endl
             << "Action: ";
        cin >> option;
        while (option != 1 && option != 2) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Error. Input input please try again: ";
            cin >> option;
        }

        if (option == 1) {
            cout << endl;
            ifstream list("branch_list.txt");
            string line;
            while (getline(list, line)) cout << line << endl;
            list.close();
        } else {
            cout << endl;
            ifstream list("branch_list.txt");
            string line;
            while (getline(list, line)) cout << line << endl;
            list.close();

            string code;
            cout << "Enter branch code: ";
            cin.ignore();
            getline(cin, code);
            cout << endl;

            if (idExists(code)) {
                ifstream file("branches/" + code + ".txt");
                while (getline(file, line)) cout << line << endl;
                file.close();
            } else {
                cout << "Branch code not found.";
            }
        }
    }

    /* Delete a branch: removes its file and blanks its name
       in branch_list.txt, keeping the code reserved. */
    void deleteBranch() {
        string line, code;
        char decision;

        ifstream list("branch_list.txt");
        while (getline(list, line)) cout << line << endl;
        list.close();

        cout << "Enter branch code that you want to delete: ";
        cin.ignore();
        getline(cin, code);

        if (!idExists(code)) {
            cout << "Branch code doesn't exist. " << endl;
            return;
        }

        cout << "This file exists. Are you sure you want to delete this branch? y/n: ";
        cin >> decision;
        while (decision != 'y' && decision != 'n') {
            cin.ignore(1000, '\n');
            cout << "Error. Please try again: ";
            cin >> decision;
        }

        if (decision == 'n') {
            cout << "You will be returned to the main menu." << endl;
            return;
        }

        cin.ignore(1000, '\n');
        cout << endl;

        remove(("branches/" + code + ".txt").c_str());   // delete the branch file

        // Find the Branch OBJECT and clear its name
        loadList();
        int index = findIndexByCode(code);
        if (index == -1) {
            cout << "Code not found in Branch list." << endl;
        } else {
            branches[index].setName("");   // keep code, remove name
            saveList();
            cout << "Branch has been deleted." << endl;
        }
    }
};

class customer: public User {
public:
    void set(string variableName, string value) {
        if (variableName == "name") name = value;
        else if (variableName == "city") city = value;
        else if (variableName == "brgy") brgy = value;
        else if (variableName == "phone") phone = value;
        else if (variableName == "mop") mop = value;
        else if (variableName == "branch") branch = value;
    }

    string get(string variableName) {
        if (variableName == "name") return name;
        else if (variableName == "city") return city;
        else if (variableName == "brgy") return brgy;
        else if (variableName == "phone") return phone;
        else if (variableName == "mop") return mop;
        else if (variableName == "branch") return branch;

        return "";
    }

private:
    string name, city, brgy, phone, mop, branch;
};

class orders {
public:
    int generateID() const {
        string line;
        int latestID = 1;
        ifstream file("orderlist.txt");
        while (getline(file, line)) {
            if (line.rfind("O-", 0) == 0) {
                size_t end = line.find(' ');
                latestID = max(latestID, stoi(line.substr(2, end - 2)) + 1);
            }
        }
        return latestID;
    }
};

class menuitem {
private:
    string id;           // item code
    string name;
    string description;
    string type;         // chicken, snacks, Add-ons, Drinks
    double price;
    int stock;           // units available
    int quantity;        // pieces per order (Chicken only: 2, 3, 7, 14 or 0)

    void saveItemFile() const {
        ofstream file("menuitems/" + id + ".txt");

        file << name << endl;
        file << description << endl;
        file << type << endl;

        if (type == "Chicken") {
            file << quantity << endl;
        }

        file << stock << endl;
        file << fixed << setprecision(2) << price << endl;
        file << id << endl;

        file.close();
    }

public:
    menuitem(string id = "",
             string name = "",
             string description = "",
             string type = "",
             double price = 0.0,
             int stock = 0,
             int quantity = 0):
                 id(id),
                 name(name),
                 description(description),
                 type(type),
                 price(price),
                 stock(stock),
                 quantity(quantity) {}

    string getId() const {
        return id;
        }
    string getName() const {
        return name;
        }
    string getDescription() const {
        return description;
        }
    string getType() const {
        return type;
        }

    double getPrice() const {
         return price;
         }

    int getStock() const  {
        return stock;
        }
    int getQuantity() const {
        return quantity;
        }

    void setId(string v) {
        id = v;
        }
    void setName(string v) {
         name = v;
         }
    void setDescription(string v) {
        description = v;
        }
    void setType(string v) {
        type = v;
        }
    void setPrice(double v) {
        price = v;
        }
    void setStock(int v) { stock = v;
    }
    void setQuantity(int v) { quantity = v;
    }

    // Loads one item from txt file
    static menuitem load(string code) {
        ifstream file("menuitems/" + code + ".txt");
        if (!file)
            return menuitem();

        string n, d, t, line, c;
        int q = 0, s = 0;
        double p = 0;
        getline(file, n);
        getline(file, d);
        getline(file, t);

        if (t == "Chicken"){
            getline(file, line);
            q = stoi(line);
        }

        getline(file, line);
        s = stoi(line);
        getline(file, line);
        p = stod(line);
        getline(file, c);

        return menuitem(c,n,d,t,p,s,q);
    }
    void show() const {
        cout << endl;
        cout << name << endl;
        cout << description << endl;
        cout << type << endl;

        if (type == "Chicken")
            cout << quantity << endl;

        cout << stock << endl;
        cout << fixed << setprecision(2) << price << endl;
        cout << id << endl;
    }
    void setStockAndSave(int amount) {
        stock = amount;
        saveItemFile();

        string list[MAX_ITEMS][4];
        int count = LoadMenuList(list);
        for (int i = 0; i < count; i++) {
            if (list[i][0] == id) {
                list[i][2] = to_string(stock);
                break;
            }
        }
        SaveMenuList(list, count);
    }

    void buy(int amount) {
        if (amount <= 0 || amount > stock) {
            cout << "Not enough stock for " << name << " (available: " << stock << ")." << endl;
            return;
        }

        stock -= amount;
        saveItemFile();


        string list[MAX_ITEMS][4];
        int count = LoadMenuList(list);

        for (int i = 0; i < count; i++) {
            if (list[i][0] == id) {
                list[i][2] = to_string(stock);
                break;
            }
        }

        SaveMenuList(list, count);
    }
    static void addmenu() {
        int again;

        do {
            int nextNum = ReadLastItemNumber() + 1;

            if (nextNum > 999) {
                cout << "No more items can be added. MAX NO. OF ITEMS REACHED" << endl;
                return;
            }

            menuitem item;

            item.setName(Valid("Enter ITEM NAME:"));
            item.setDescription(Valid("Enter ITEM DESCRIPTION:"));

            cout << "ITEM TYPE:" << endl;

            for (int i = 0; i < 4; i++){
                cout << i + 1 << " - " << itemTypes[i] << endl;
            }

            int typeChoice = Range("Enter ITEM TYPE (1-4):", 1, 4);
            item.setType(itemTypes[typeChoice - 1]);

            if (item.getType() == "Chicken"){

                cout << "ITEM QUANTITY (pieces):" << endl;

                for (int i = 0; i < 4; i++) {
                    cout << i + 1 << " - " << chickenQty[i] << "-piece" << endl;
                }

                int qtyChoice = Range("Enter ITEM QUANTITY (1-4):", 1, 4);
                item.setQuantity(chickenQty[qtyChoice - 1]);
            }

            item.setStock(Range("Enter ITEM STOCK AMOUNT (0-99999):", 0, 99999));
            item.setPrice(stod(Price("Enter ITEM PRICE (e.g. 110.00):")));
            item.setId(MakeItemCode(nextNum));

            item.saveItemFile();

            ofstream listFile(listFileName, ios::app);
            listFile << item.id << " " << item.name << " "
                     << item.stock << " " << fixed << setprecision(2) << item.price << endl;
            listFile.close();

            SaveLastItemNumber(nextNum);

            cout << "Item saved." << endl;
            cout << "Item code: " << item.id << endl;

            again = Range("Add another item? (1 = Yes, 2 = No):", 1, 2);

        } while (again == 1);
    }

    static void showall() {
        string list[MAX_ITEMS][4];
        int count = LoadMenuList(list);

        if (count == 0) {
            cout << "There are no menu items yet." << endl;
            return;
        }

        cout << "Display the list:" << endl;
        cout << "1 - By menu item list format" << endl;
        cout << "2 - Alphabetically" << endl;

        int order = Range("Enter your choice (1-2):", 1, 2);

        if (order == 2)
            SortList(list, count);

        cout << endl << "[24CHICKN MENU ITEMS]" << endl;

        for (int i = 0; i < count; i++) {
            cout << list[i][0] << " "
                 << list[i][1] << " "
                 << list[i][2] << " "
                 << list[i][3] << endl;
        }
    }

    static void deleteitem() {
        string list[MAX_ITEMS][4];
        int count = LoadMenuList(list);

        if (count == 0) {
            cout << "There are no menu items to delete [INVALID]." << endl;
            return;
        }

        string itemCode;
        cout << "Enter the ITEM CODE you want to delete (See 1.2 for the list of menu items)," << endl;
        cout << "Enter 0 to cancel:" << endl;
        getline(cin, itemCode);

        if (itemCode == "0") {
            cout << "Delete cancelled." << endl;
            return;
        }

        itemCode = CheckCode(itemCode);

        if (itemCode == "") {
            cout << "Invalid item code. The format is M-XXX (M-001)." << endl;
            return;
        }

        int found = -1;

        for (int i = 0; i < count; i++) {
            if (list[i][0] == itemCode) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            cout << "Item code not found." << endl;
            return;
        }

        cout << "Deleting " << list[found][0] << " " << list[found][1] << endl;
        int confirm = Range("Please confirm? (1 = Yes, 2 = No):", 1, 2);

        if (confirm == 2) {
            cout << "Delete not pushed through." << endl;
            return;
        }

        if (remove(("menuitems/" + itemCode + ".txt").c_str()) != 0) {
            cout << "Unable to delete file." << endl;
            return;
        }

        for (int i = found; i < count - 1; i++) {
            for (int k = 0; k < 4; k++)
                list[i][k] = list[i + 1][k];
        }

        count--;
        SaveMenuList(list, count);

        cout << "This item has now been removed from the list." << endl;
    }
};

void DisplayItems() {
    cout << "1 - Show all menu items" << endl;
    cout << "2 - Show one menu item" << endl;
    cout << "3 - Back" << endl;

    int choice = Range("Enter your choice (1-3):", 1, 3);

    if (choice == 1) {
        menuitem::showall();
    }
    else if (choice == 2) {
        string code;

        cout << "Enter the ITEM CODE (e.g., M-001):" << endl;
        getline(cin, code);

        code = CheckCode(code);

        if (code == "") {
            cout << "Invalid item code. The format is M-XXX (e.g., M-001)." << endl;
            return;
        }

        menuitem item = menuitem::load(code);

        if (item.getId() == "") {
            cout << "Item code not found." << endl;
            return;
        }

        item.show();
    }
}
void logo() {
        cout << R"(                           pu|||/z
                       /#xtvUJXn/))n  ..
           ....        Y(jJ0QUnt|)}rzjY$\
          //..\`      u)(nXXn/)11{}[?_]zO/
        .//B%@`\      Q1}|ft({}[[[]]?-_+]j....
       `/.BB@$$\\...../Y[-[]?]???............\\...
      ./`@$@@$$$\.&%$BB$$\.......$$$$$$@$$$@%8...\\
     `/.$$$$$$$$@h..][}th$$$$$$$B..0O..$$cB$$$%@ou|)((||((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((..(n
     `\@$$$$$$$//_?i<%Ufx...rt/....z\+.\$$$$$$#|/Mz()((|||(((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((((|Zw(|
      \\B$$$$B&t<++]{]>`>??((rf]  "-<_~/$$$$$Bt|wz((((/cXYcr|(((((/uvvvu/||||||||||||||||||(||||||||||||||||||||||||||||||||||||||||||||||||||||||(/a|((
       \\.@@B%%@....}u'   .}t/)1..[-..//$$$$$/(c*|(||do***o**z(|jkohm***r||((\/$$$$$$%v$$.\)/$$$\/$$0|/B$$$$$$t8$$\(//$$O(/$$$$$$8v$$$$\jU$$$j||||(hz((
        .\\BdLb&$$$$$mOxz8$d}?C%......$@BBB%k|(at||||||fd***L(fbo*U/o**q((||C$$$Y(||||h$$$$$$$$kZ$$$U$$$o(()((L$$$$$$$$djd$$$ZfxX/*$$%$$d*$$*(((||\u((\
     )~``^{mW#bXzu\[~I"`. ':+/Q&@$$$$$$$$$$$x(d0(||||Lo**hv||Uoo****o***ot|(O$$$azuXO\$$$Qfm$$$U@$$Wz$$$BCuvOXB$$Bt\$$$Xj@$$$ujjfj$$$Lm$$$$$`||((|C|(j
         `0*bkbp0c0ka*.....oo**dmW@$$$$$$$B/(nW\|||joooo***at((|((/***q\((||||\&$$$8Qp$$%j\o$$MX@$/f((.*$$$$az@$.v((\$$$C8$$$$$$qC@$8fjB$$$//||||/\(\
         `#hW%WkhaZxcJpM&&#j{?_[/C#o*8W*bmQ||*j|(|((((((((((((|||(((((((||||(||||||||||||||((|||||||||||||||||||||||||||||||||(||||||||||||||||(/\((x
        /$(XpqOcxvYmbka**#MM####**oakdpqwmJ)(xqbbbbbbbbbbddbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb0vxrt|((\/
  t/\r..ccu(_]rrfJJOwpdbkhhaaaahhkbdpqmZO0QUYcrxU0mQj}`I-.............\\...........................................................//......
}+]fzC00Jv)?rCU/f/1uYYC0OOZZZmZZOOQLJUYXXzvj||\fft(}/rf+,-             .............................................................
^"i<_l+uUJzUXt-_]{))))1}{[]]]]?-_+..[----???[{[-:<|XXXYr><
`l!+!{XL{}/\l< f{]_____-___-]?}1}           ].;>;<(vXvn);-
 ^I!I}rccj-I?                                   l^l<-_I,+
   'l"",:l]                                     llI"l_                                                                                                       )";
cout << endl;
}
#endif
