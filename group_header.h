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
        cout << message << " ";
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
        cout << message << " ";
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
        cout << message << " ";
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

        cout << "Invalid input. Please enter a valid price (e.g., 110.00)." << endl;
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

string CheckBranchCode(string code) {
    if (!code.empty() && code[0] == 'b')
        code[0] = 'B';

    if (code.length() != 5 || code[0] != 'B' || code[1] != '-')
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

int intValidation(int max, int min) {
    int n;
    while (true) {
        if (cin >> n && n >= min && n <= max) {
            return n;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number (" << min
             << "-" << max << "): ";
    }
}
//receives the double and the highest number, returns double if valid, returns -1.0 for easier looping
double doubleValidation(double n, double range) {
    if (n > 0.0 && n <= range) {
        return n;
    } else {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a value greater than 0 and no more than " << range << "." << endl;
        return -1.0;
    }
}
//receives the prompt, asks for input, makes it lowercase, and then check if its either y or n, if yes, return, if not, asks again
char ynValidation(string question) {
    char yn;
    do {
        cout << question;
        cin >> yn;
        yn = static_cast<char>(tolower(static_cast<unsigned char>(yn)));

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

        // Reject empty names or names containing only whitespace
        if (name.find_first_not_of(" \t\n\r") == string::npos) {
            valid = false;
        }

        // Reject names containing numbers
        for (char c : name) {
            if (isdigit(static_cast<unsigned char>(c))) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "Invalid input. Please enter a valid name.\n";
        }
    }

    return name;
}
//receives the prompt, asks for input, check if the input starts with +63 and if its exactly 13 digits, if not, invalidate, if yes, returns the number
string phoneValidation(string question) {
    string digits;
    while (true) {
        cout << question << "+639";
        cin >> digits;

        bool valid = digits.length() == 9;
        for (char c : digits)
            valid = valid && isdigit(static_cast<unsigned char>(c));

        if (valid) return "+639" + digits;
        cout << "Invalid input. Please enter the 9 digits after +639.\n";
    }
}
//number selection menu for mode of payment, runs independent input validation
string mopchoice(string question) {
    cout << question;
    int choice = intValidation(3, 1);

    switch (choice) {
        case 1: return "Cash on Delivery";
        case 2: return "Credit Card";
        case 3: return "GCash";
    }
    return "";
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

    cout << "Available Branches:\n";
    for (size_t i = 0; i < branches.size(); i++)
        cout << " " << i + 1 << ". " << branches[i].second << " (" << branches[i].first << ")\n";

    cout << "Enter your choice (1-" << branches.size() << "): ";
    int choice = intValidation((int)branches.size(), 1);
    return branches[choice - 1].second + " [" + branches[choice - 1].first + "]";
}

string orderFilePath(int num);

struct Order {
    string id;
    string customerName;
    string branch;
    double total = 0.0;
    vector<pair<string, pair<int, double>>> items;
};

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
            cout << "New terminal. Create a new passcode: ";
            getline(cin, code);
            ofstream out("auth.txt");
            out << code;
            out.close();
        }
    }

    void login() {
        while (status.empty()) {
            cout << "==============================\n Welcome to 24 Chicken\n==============================\n";
            cout << "You are a:\n 1. Manager\n 2. Customer\n 0. Exit\n\nEnter your choice (0-2): ";
            choice = intValidation(2, 0);

            if (choice == 1) {
                cout << "Enter passcode: ";
                cin.ignore();
                getline(cin, attempt);
                passcodeAttempts++;

                while (attempt != code && passcodeAttempts < 6 && !wentBack) {
                    cout << "Incorrect passcode. Try again, or type 'back' to return to user selection: ";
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
                    cout << "Login successful as Manager." << endl;
                    status = "manager";
                }
            } else if (choice == 2) {
                cout << "Login successful as Customer." << endl;
                status = "customer";
            }
            else if (choice == 0) {
                cout << "System shutting down..." << endl;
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
    static void menu();
};

class OrderManager : public manager {
public:
    static int generateID();
    static string orderFilePath(int num);
    static void displayAllOrders();
    static vector<Order> loadOrderReportData();
    static void displayOrdersByBranch();
    static void displayOrdersByMenuItem();
    static void displayOrderTotalsByBranchAndItem();
    static void displayTotalPayments();
    static int askOrderNumber(const string& question);
    static void displayOneOrder();
    static void deleteOrder();
    static void displayRemainingStocks();
    static void orderMenu();
    static void menu();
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
            file << "+639" << contactNumber << endl;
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

        char again;
        do {
            string name, address;
            int capacity = 0, employees = 0;
            long long contact = 0;
            string type, parking;

            cout << "Branch name: ";
            getline(cin, name);
            if (nameExists(name)) {
                cout << "Invalid input. This branch already exists." << endl;
                return;
            }

            cout << "Branch address: ";
            getline(cin, address);

            cout << "Branch capacity: ";
            capacity = intValidation(numeric_limits<int>::max(), 1);

            cout << "Number of employees: ";
            employees = intValidation(numeric_limits<int>::max(), 1);

            cout << "Branch Type:" << endl
                 << "    1. Mall" << endl
                 << "    2. Standalone" << endl
                 << "Enter your choice (1-2): ";
            int selectType = intValidation(2, 1);
            type = (selectType == 1) ? "mall" : "standalone";

            if (selectType == 2) {   // parking only for standalone
                cout << "Parking Type:" << endl
                     << "    1. Branch" << endl
                     << "    2. Outside" << endl
                     << "Enter your choice (1-2): ";
                int selectParking = intValidation(2, 1);
                parking = (selectParking == 1) ? "branch" : "outside";
            }

            cout << "Contact number (+639XXXXXXXXX): +639";
            cin >> contact;
            while (contact > 999999999LL || contact < 100000000LL || cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input. Please enter the 9 digits after +639: +639";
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

        again = ynValidation("Add another branch? (y/n): ");
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } while (again == 'y');
    }

    /* Show all branches, or one branch by code */
    void showBranches() {
        cout << "1. Show All Branches" << endl
             << "2. Show One Branch" << endl
             << "Enter your choice (1-2): ";
        int option = intValidation(2, 1);

        if (option == 1) {
            cout << "1. List Format" << endl
                 << "2. Alphabetically" << endl
                 << "Enter your choice (1-2): ";
            int displayOrder = intValidation(2, 1);

            vector<pair<string, string>> branchEntries;
            ifstream branchList("branch_list.txt");
            string entry;
            while (getline(branchList, entry)) {
                if (entry.empty()) continue;
                stringstream row(entry);
                string code, branchName;
                row >> code;
                getline(row >> ws, branchName);
                if (!branchName.empty())
                    branchEntries.push_back({code, branchName});
            }
            branchList.close();

            if (displayOrder == 2) {
                sort(branchEntries.begin(), branchEntries.end(),
                     [](const auto& a, const auto& b) {
                         return ToLower(a.second) < ToLower(b.second);
                     });
            }

            cout << endl << "All Branches:" << endl;
            for (const auto& branch : branchEntries)
                cout << branch.first << " " << branch.second << endl;
        } else {
            cout << endl;
            ifstream list("branch_list.txt");
            string line;
            while (getline(list, line)) cout << line << endl;
            list.close();

            string code;
            cout << "Enter branch code (e.g., B-001): ";
            cin.ignore();
            getline(cin, code);
            code = CheckBranchCode(code);
            cout << endl;

            if (!code.empty() && idExists(code)) {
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
        ifstream list("branch_list.txt");
        while (getline(list, line)) cout << line << endl;
        list.close();

        cout << "Enter branch code to delete (e.g., B-001): ";
        getline(cin >> ws, code);
        code = CheckBranchCode(code);

        if (code.empty() || !idExists(code)) {
            cout << "Invalid input. Please enter an existing branch code (B-001 format)." << endl;
            return;
        }

        if (ynValidation("Are you sure you want to delete this branch? (y/n): ") == 'n') {
            cout << "Returning to the main menu." << endl;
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



class MenuItem {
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
    MenuItem(string id = "",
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
    static MenuItem load(string code) {
        ifstream file("menuitems/" + code + ".txt");
        if (!file)
            return MenuItem();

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

        return MenuItem(c,n,d,t,p,s,q);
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
        char again;

        do {
            int nextNum = ReadLastItemNumber() + 1;

            if (nextNum > 999) {
                cout << "No more items can be added. Maximum number of items reached." << endl;
                return;
            }

            MenuItem item;

            item.setName(Valid("Enter item name:"));
            item.setDescription(Valid("Enter item description:"));

            cout << "Item Type:" << endl;

            for (int i = 0; i < 4; i++){
                cout << i + 1 << ". " << itemTypes[i] << endl;
            }

            int typeChoice = Range("Enter item type (1-4):", 1, 4);
            item.setType(itemTypes[typeChoice - 1]);

            if (item.getType() == "Chicken"){

                cout << "Item Quantity (pieces):" << endl;

                for (int i = 0; i < 4; i++) {
                    cout << i + 1 << ". " << chickenQty[i] << "-piece" << endl;
                }

                int qtyChoice = Range("Enter item quantity (1-4):", 1, 4);
                item.setQuantity(chickenQty[qtyChoice - 1]);
            }

            item.setStock(Range("Enter item stock amount (0-99999):", 0, 99999));
            item.setPrice(stod(Price("Enter item price (e.g., 110.00):")));
            item.setId(MakeItemCode(nextNum));

            item.saveItemFile();

            ofstream listFile(listFileName, ios::app);
            listFile << item.id << " " << item.name << " "
                     << item.stock << " " << fixed << setprecision(2) << item.price << endl;
            listFile.close();

            SaveLastItemNumber(nextNum);

            cout << "Item saved." << endl;
            cout << "Item code: " << item.id << endl;

            again = ynValidation("Add another item? (y/n): ");
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

        } while (again == 'y');
    }

    static void showall() {
        string list[MAX_ITEMS][4];
        int count = LoadMenuList(list);

        if (count == 0) {
            cout << "There are no menu items yet." << endl;
            return;
        }

        cout << "1. By Menu Item List Format" << endl;
        cout << "2. Alphabetically" << endl;

        int order = Range("Enter your choice (1-2):", 1, 2);

        if (order == 2)
            SortList(list, count);

        cout << endl << "[24Chickn Menu Items]" << endl;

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
            cout << "There are no menu items to delete." << endl;
            return;
        }

        cout << "Menu Items:" << endl;
        for (int i = 0; i < count; i++)
            cout << list[i][0] << " " << list[i][1] << endl;

        string itemCode;
        cout << "Enter item code to delete (e.g., M-001): ";
        getline(cin >> ws, itemCode);

        itemCode = CheckCode(itemCode);
        if (itemCode.empty()) {
            cout << "Invalid input. Please enter an item code in M-001 format." << endl;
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

        if (ynValidation("Are you sure you want to delete this menu item? (y/n): ") == 'n') {
            cout << "Returning to the main menu." << endl;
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
        cout << "Menu item has been deleted." << endl;
    }
};


void OrderManager::displayAllOrders() {
    struct OrderEntry {
        string id;
        string customerName;
        string cost;
    };

    vector<OrderEntry> orders;
    ifstream indexFile("orderlist.txt");
    string indexLine;

    while (getline(indexFile, indexLine)) {
        if (indexLine.rfind("O-", 0) != 0) continue;

        size_t separator = indexLine.find(' ');
        if (separator == string::npos) continue;

        string id = indexLine.substr(0, separator);
        string cost = indexLine.substr(separator + 1);
        string customerName;

        ifstream orderFile(orderFilePath(stoi(id.substr(2))));
        string orderLine;
        while (getline(orderFile, orderLine)) {
            const string prefix = "Customer Name: ";
            if (orderLine.rfind(prefix, 0) == 0) {
                customerName = orderLine.substr(prefix.length());
                break;
            }
        }

        orders.push_back({id, customerName, cost});
    }

    if (orders.empty()) {
        cout << "There are no orders to display." << endl;
        return;
    }

    cout << "Show the Orders:" << endl
         << "1. List Format" << endl
         << "2. Alphabetically" << endl
         << "Enter your choice (1-2): ";
    int displayOrder = intValidation(2, 1);

    if (displayOrder == 2) {
        sort(orders.begin(), orders.end(),
             [](const OrderEntry& a, const OrderEntry& b) {
                 return ToLower(a.customerName) < ToLower(b.customerName);
             });
    }

    cout << endl << "All Orders:" << endl;
    for (const auto& order : orders)
        cout << order.id << " " << order.customerName << " " << order.cost << endl;
}

vector<Order> OrderManager::loadOrderReportData() {
    vector<Order> records;
    ifstream indexFile("orderlist.txt");
    string indexLine;

    while (getline(indexFile, indexLine)) {
        if (indexLine.rfind("O-", 0) != 0) continue;
        size_t separator = indexLine.find(' ');
        if (separator == string::npos) continue;

        Order order;
        order.id = indexLine.substr(0, separator);
        try {
            order.total = stod(indexLine.substr(separator + 1));
        } catch (...) {
            order.total = 0.0;
        }

        ifstream file(orderFilePath(stoi(order.id.substr(2))));
        string line;
        while (getline(file, line)) {
            const string customerPrefix = "Customer Name: ";
            const string branchPrefix = "Branch: ";
            const string totalPrefix = "Total Payment: PHP ";

            if (line.rfind(customerPrefix, 0) == 0) {
                order.customerName = line.substr(customerPrefix.length());
            } else if (line.rfind(branchPrefix, 0) == 0) {
                order.branch = line.substr(branchPrefix.length());
            } else if (line.rfind(totalPrefix, 0) == 0) {
                try { order.total = stod(line.substr(totalPrefix.length())); } catch (...) {}
            } else {
                size_t dot = line.find(". ");
                size_t quantityMarker = line.find(" x", dot == string::npos ? 0 : dot + 2);
                size_t priceMarker = line.find(" - PHP", quantityMarker == string::npos ? 0 : quantityMarker + 2);
                if (dot == string::npos || quantityMarker == string::npos || priceMarker == string::npos)
                    continue;

                string itemName = line.substr(dot + 2, quantityMarker - dot - 2);
                try {
                    int quantity = stoi(line.substr(quantityMarker + 2, priceMarker - quantityMarker - 2));
                    double subtotal = stod(line.substr(priceMarker + 6));
                    order.items.push_back({itemName, {quantity, subtotal}});
                } catch (...) {}
            }
        }
        records.push_back(order);
    }
    return records;
}

void OrderManager::displayOrdersByBranch() {
    vector<Order> orders = loadOrderReportData();
    vector<string> branches;
    for (const auto& order : orders) {
        if (!order.branch.empty() &&
            find(branches.begin(), branches.end(), order.branch) == branches.end())
            branches.push_back(order.branch);
    }

    if (branches.empty()) {
        cout << "There are no branch-associated orders to display." << endl;
        return;
    }

    cout << "Branches with orders:" << endl;
    for (size_t i = 0; i < branches.size(); i++)
        cout << i + 1 << ". " << branches[i] << endl;
    cout << "Enter your choice (1-" << branches.size() << "): ";
    int choice = intValidation(static_cast<int>(branches.size()), 1);
    const string selectedBranch = branches[choice - 1];

    cout << "\nOrders for " << selectedBranch << ":" << endl;
    bool found = false;
    for (const auto& order : orders) {
        if (order.branch == selectedBranch) {
            cout << order.id << " " << order.customerName << " PHP "
                 << fixed << setprecision(2) << order.total << endl;
            found = true;
        }
    }
    if (!found) cout << "No orders found for this branch." << endl;
}

void OrderManager::displayOrdersByMenuItem() {
    vector<Order> orders = loadOrderReportData();
    string menuList[MAX_ITEMS][4];
    int menuCount = LoadMenuList(menuList);

    if (menuCount == 0) {
        cout << "There are no menu items available." << endl;
        return;
    }

    cout << "Menu Items:" << endl;
    for (int i = 0; i < menuCount; i++)
        cout << i + 1 << ". " << menuList[i][1] << " (" << menuList[i][0] << ")" << endl;

    cout << "Enter your choice (1-" << menuCount << "): ";
    int choice = intValidation(menuCount, 1);
    const string selectedItem = menuList[choice - 1][1];

    cout << "\nOrders containing " << selectedItem << ":" << endl;
    bool found = false;
    for (const auto& order : orders) {
        for (const auto& item : order.items) {
            if (item.first == selectedItem) {
                cout << order.id << " " << order.customerName
                     << " - " << item.second.first << " ordered - PHP "
                     << fixed << setprecision(2) << item.second.second << endl;
                found = true;
                break;
            }
        }
    }
    if (!found) cout << "No orders contain this menu item." << endl;
}

void OrderManager::displayOrderTotalsByBranchAndItem() {
    vector<Order> orders = loadOrderReportData();

    struct BranchTotal { string name; int count = 0; double sales = 0.0; };
    struct ItemTotal { string name; int quantity = 0; int orderCount = 0; double sales = 0.0; };
    vector<BranchTotal> branchTotals;
    vector<ItemTotal> itemTotals;

    for (const auto& order : orders) {
        auto branch = find_if(branchTotals.begin(), branchTotals.end(),
            [&](const BranchTotal& entry) { return entry.name == order.branch; });
        if (branch == branchTotals.end()) {
            branchTotals.push_back({order.branch, 1, order.total});
        } else {
            branch->count++;
            branch->sales += order.total;
        }

        for (const auto& item : order.items) {
            auto entry = find_if(itemTotals.begin(), itemTotals.end(),
                [&](const ItemTotal& value) { return value.name == item.first; });
            if (entry == itemTotals.end()) {
                itemTotals.push_back({item.first, item.second.first, 1, item.second.second});
            } else {
                entry->quantity += item.second.first;
                entry->orderCount++;
                entry->sales += item.second.second;
            }
        }
    }

    cout << "\nTotal Orders and Sales per Branch:" << endl;
    if (branchTotals.empty()) cout << "No branch sales data available." << endl;
    for (const auto& entry : branchTotals)
        cout << entry.name << " | Orders: " << entry.count
             << " | Total: PHP " << fixed << setprecision(2) << entry.sales << endl;

    cout << "\nTotal Orders and Sales per Menu Item:" << endl;
    if (itemTotals.empty()) cout << "No menu item sales data available." << endl;
    for (const auto& entry : itemTotals)
        cout << entry.name << " | Orders containing item: " << entry.orderCount
             << " | Quantity sold: " << entry.quantity
             << " | Total: PHP " << fixed << setprecision(2) << entry.sales << endl;
}

void OrderManager::displayTotalPayments() {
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

int OrderManager::askOrderNumber(const string& question) {
    string orderID;
    while (true) {
        cout << question;
        getline(cin >> ws, orderID);

        if (!orderID.empty() && orderID[0] == 'o')
            orderID[0] = 'O';

        bool valid = orderID.length() == 5 &&
                     orderID[0] == 'O' && orderID[1] == '-';
        for (int i = 2; valid && i < 5; i++)
            valid = orderID[i] >= '0' && orderID[i] <= '9';

        if (valid && stoi(orderID.substr(2)) > 0)
            return stoi(orderID.substr(2));

        cout << "Invalid input. Please enter an order ID in O-001 format.\n";
    }
}


int OrderManager::generateID() {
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

string OrderManager::orderFilePath(int num) {
    return "orders/O-" + format("{:03}", num) + ".txt";
}

void OrderManager::displayOneOrder() {
    int num = askOrderNumber("Enter order ID to display (e.g., O-001): ");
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

void OrderManager::deleteOrder() {
    ifstream list("orderlist.txt");
    string line;
    bool hasOrders = false;
    while (getline(list, line)) {
        if (line.rfind("O-", 0) == 0) {
            cout << line << endl;
            hasOrders = true;
        }
    }
    list.close();

    if (!hasOrders) {
        cout << "There are no orders to delete." << endl;
        return;
    }

    string orderID;
    cout << "Enter order ID to delete (e.g., O-001): ";
    getline(cin >> ws, orderID);
    if (!orderID.empty() && orderID[0] == 'o') orderID[0] = 'O';

    bool valid = orderID.length() == 5 && orderID[0] == 'O' && orderID[1] == '-';
    for (int i = 2; valid && i < 5; i++)
        valid = orderID[i] >= '0' && orderID[i] <= '9';

    if (!valid || stoi(orderID.substr(2)) == 0) {
        cout << "Invalid input. Please enter an order ID in O-001 format." << endl;
        return;
    }

    int num = stoi(orderID.substr(2));
    string path = orderFilePath(num);
    if (!filesystem::exists(path)) {
        cout << "Order ID not found." << endl;
        return;
    }

    if (ynValidation("Are you sure you want to delete this order? (y/n): ") == 'n') {
        cout << "Returning to the main menu." << endl;
        return;
    }

    // Recover inventory for every item recorded in the order.
    string menuList[MAX_ITEMS][4];
    int menuCount = LoadMenuList(menuList);
    ifstream orderFile(path);
    string orderLine;
    int restoredItems = 0;

    while (getline(orderFile, orderLine)) {
        size_t dot = orderLine.find(". ");
        size_t quantityMarker = orderLine.find(" x", dot == string::npos ? 0 : dot + 2);
        size_t priceMarker = orderLine.find(" - PHP", quantityMarker == string::npos ? 0 : quantityMarker + 2);

        if (dot == string::npos || quantityMarker == string::npos || priceMarker == string::npos)
            continue;

        string itemName = orderLine.substr(dot + 2, quantityMarker - (dot + 2));
        string quantityText = orderLine.substr(quantityMarker + 2, priceMarker - (quantityMarker + 2));

        try {
            int quantity = stoi(quantityText);
            if (quantity <= 0) continue;

            for (int i = 0; i < menuCount; i++) {
                if (menuList[i][1] == itemName) {
                    string itemPath = "menuitems/" + menuList[i][0] + ".txt";
                    ifstream itemInput(itemPath);
                    vector<string> itemData;
                    string itemDataLine;
                    while (getline(itemInput, itemDataLine))
                        itemData.push_back(itemDataLine);
                    itemInput.close();

                    if (itemData.size() >= 6) {
                        // Chicken files include a piece-quantity line before stock.
                        size_t stockIndex = (itemData[2] == "Chicken") ? 4 : 3;
                        if (stockIndex < itemData.size()) {
                            int currentStock = stoi(itemData[stockIndex]);
                            itemData[stockIndex] = to_string(currentStock + quantity);

                            ofstream itemOutput(itemPath);
                            for (const string& value : itemData)
                                itemOutput << value << '\n';
                            itemOutput.close();

                            menuList[i][2] = itemData[stockIndex];
                            restoredItems++;
                        }
                    }
                    break;
                }
            }
        } catch (const exception&) {
            // Ignore malformed item rows rather than changing unrelated inventory.
        }
    }
    orderFile.close();
    SaveMenuList(menuList, menuCount);

    filesystem::remove(path);

    vector<string> keep;
    ifstream in("orderlist.txt");
    while (getline(in, line))
        if (line.rfind(orderID + " ", 0) != 0) keep.push_back(line);

    ofstream out("orderlist.txt");
    for (const string& entry : keep) out << entry << '\n';

    cout << "Order has been deleted." << endl;
    cout << "Stock has been restored for " << restoredItems << " menu item(s)." << endl;
}
void OrderManager::displayRemainingStocks() {
    string list[MAX_ITEMS][4];
    int count = LoadMenuList(list);
    cout << "\nRemaining Stocks\n";
    for (int i = 0; i < count; i++)
        cout << list[i][0] << " " << list[i][1] << " - " << list[i][2] << " left"
             << (stoi(list[i][2]) == 0 ? " (Sold Out)" : "") << '\n';
}

void OrderManager::menu() {
    orderMenu();
}

void OrderManager::orderMenu() {
    int choice;
    do {
        cout << "\nOrder Menu:\n"
             << "1. Show All Orders\n"
             << "2. Show One Order\n"
             << "3. Delete Order\n"
             << "4. Show Total Payments Received\n"
             << "5. Show Remaining Stocks\n"
             << "6. Show Orders by Branch\n"
             << "7. Show Orders by Menu Item\n"
             << "8. Show Total Orders per Branch and Menu Item\n"
             << "0. Back\n\nEnter your choice (0-8): ";
        choice = intValidation(8, 0);
        switch (choice) {
            case 1: displayAllOrders(); break;
            case 2: displayOneOrder(); break;
            case 3: deleteOrder(); break;
            case 4: displayTotalPayments(); break;
            case 5: displayRemainingStocks(); break;
            case 6: displayOrdersByBranch(); break;
            case 7: displayOrdersByMenuItem(); break;
            case 8: displayOrderTotalsByBranchAndItem(); break;
        }
    } while (choice != 0);
}

void DisplayItems() {
    cout << "1. Show All Menu Items" << endl;
    cout << "2. Show One Menu Item" << endl;
    cout << "0. Back" << endl;

    int choice = Range("Enter your choice (0-2):", 0, 2);

    if (choice == 1) {
        MenuItem::showall();
    }
    else if (choice == 2) {
        string code;

        cout << "Enter item code (e.g., M-001):" << endl;
        getline(cin, code);

        code = CheckCode(code);

        if (code == "") {
            cout << "Invalid input. Please enter an item code in M-001 format." << endl;
            return;
        }

        MenuItem item = MenuItem::load(code);

        if (item.getId() == "") {
            cout << "Item code not found." << endl;
            return;
        }

        item.show();
    }
}

class MenuManager : public manager {
public:
    static void addMenuItem() { MenuItem::addmenu(); }
    static void showMenuItems() { DisplayItems(); }
    static void deleteMenuItem() { MenuItem::deleteitem(); }

    void menu() {
        int action;
        do {
            cout << "\nMenu Management:\n"
                 << "1. Add Menu Item\n"
                 << "2. Show Menu Items\n"
                 << "3. Delete Menu Item\n"
                 << "0. Back\n\nEnter your choice (0-3): ";
            action = intValidation(3, 0);

            if (action == 1) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                addMenuItem();
            } else if (action == 2) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                showMenuItems();
            } else if (action == 3) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                deleteMenuItem();
            }
        } while (action != 0);
    }
};

void manager::menu() {
    int choice;
    do {
        cout << "\nLogged In as Manager:\n"
             << "1. Orders\n"
             << "2. Branches\n"
             << "3. Menu\n"
             << "0. Exit\n\nEnter your choice (0-3): ";
        choice = intValidation(3, 0);

        if (choice == 1) {
            OrderManager orderManager;
            orderManager.menu();
        } else if (choice == 2) {
            BranchManager branchManager;
            int action;
            do {
                cout << "\nBranch Menu:\n"
                     << "1. Add Branch\n"
                     << "2. Show Branches\n"
                     << "3. Delete Branch\n"
                     << "0. Back\n\nEnter your choice (0-3): ";
                action = intValidation(3, 0);
                if (action == 1) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    branchManager.addBranch();
                } else if (action == 2) {
                    branchManager.showBranches();
                } else if (action == 3) {
                    branchManager.deleteBranch();
                }
            } while (action != 0);
        } else if (choice == 3) {
            MenuManager menuManager;
            menuManager.menu();
        }
    } while (choice != 0);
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
