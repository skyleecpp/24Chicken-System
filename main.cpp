#include "group_header.h"

void customerOrder() {
    Orderblock:
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    customer activeCustomer;
    cout << "\n";
    activeCustomer.set("name", nameValidation("Name: "));
    activeCustomer.set("city", nameValidation("City/Municipality: "));
    activeCustomer.set("brgy", nameValidation("Barangay: "));
    activeCustomer.set("phone", phoneValidation("Phone number (e.g. +639770737791): "));
    activeCustomer.set("mop", mopchoice("Select your Mode of Payment:\n1. Cash on Delivery\n2. Credit Card\n3. Gcash\n: "));

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    activeCustomer.set("branch", branchChoice());
    if (activeCustomer.get("branch").empty()) return;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string menuList[MAX_ITEMS][4];
    int menuCount = LoadMenuList(menuList);
    if (menuCount == 0) {
        cout << "There are no menu items available.\n";
        return;
    }

    vector<menuitem> items;
    for (int i = 0; i < menuCount; i++)
        items.push_back(menuitem::load(menuList[i][0]));

    vector<pair<menuitem, int>> cart;
    int choice;
    do {
        cout << "\nOur Menu:\n";
        for (size_t i = 0; i < items.size(); i++) {
            cout << i + 1 << ". " << items[i].getName()
                 << " - PHP " << fixed << setprecision(2) << items[i].getPrice()
                 << " | Stock: " << items[i].getStock() << '\n';
        }
        cout << "0. Checkout\n";
        choice = intValidation((int)items.size(), 0);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 0) break;

        menuitem selected = items[choice - 1];
        int quantity = Range("Quantity:", 1, 99999);
        int found = -1;
        for (size_t i = 0; i < cart.size(); i++)
            if (cart[i].first.getId() == selected.getId()) found = (int)i;

        int alreadyOrdered = found == -1 ? 0 : cart[found].second;
        if (alreadyOrdered + quantity > selected.getStock()) {
            cout << "Not enough stock for " << selected.getName()
                 << " (available: " << selected.getStock() - alreadyOrdered << ").\n";
                 goto Orderblock;
        } else if (found == -1) {
            cart.push_back({selected, quantity});
        } else {
            cart[found].second += quantity;
        }
    } while (true);

    if (cart.empty()) {
        cout << "No items were added to the order.\n";
        return;
    }

    double total = 0;
    cout << "\nYour order:\n";
    for (size_t i = 0; i < cart.size(); i++) {
        double subtotal = cart[i].first.getPrice() * cart[i].second;
        total += subtotal;
        cout << i + 1 << ". " << cart[i].first.getName()
             << " x" << cart[i].second << " - PHP "
             << fixed << setprecision(2) << subtotal << '\n';
    }
    cout << "Total Payment: PHP " << fixed << setprecision(2) << total << '\n';

    orders orderManager;
    int orderNumber = orderManager.generateID();
    string orderID = "O-" + format("{:03}", orderNumber);
    filesystem::create_directories("orders");

    ofstream record(orderFilePath(orderNumber));
    record << "Customer name: " << activeCustomer.get("name") << '\n'
           << "Delivery Address: " << activeCustomer.get("brgy") << ", "
           << activeCustomer.get("city") << '\n'
           << activeCustomer.get("phone") << '\n'
           << "Type of payment: " << activeCustomer.get("mop") << '\n';

    for (size_t i = 0; i < cart.size(); i++) {
        record << i + 1 << ". " << cart[i].first.getName()
               << " x" << cart[i].second << " - PHP "
               << fixed << setprecision(2)
               << cart[i].first.getPrice() * cart[i].second << '\n';
    }
    record << "Branch: " << activeCustomer.get("branch") << '\n'
           << orderID << '\n'
           << "Total Payment: PHP " << fixed << setprecision(2) << total << '\n';
    record.close();

    ofstream orderList("orderlist.txt", ios::app);
    orderList << orderID << " PHP" << fixed << setprecision(2) << total << '\n';
    orderList.close();

    for (auto& entry : cart)
        entry.first.buy(entry.second);

    cout << "\nOrder " << orderID << " placed. Thank you!\n";
}
void managerMenu() {
    int choice;
    do {
        cout << "\nLogged in as Manager:\n"
             << "1. ORDERS\n"
             << "2. BRANCHES\n"
             << "3. MENU\n"
             << "0. Exit\n:";
        choice = intValidation(3, 0);

        if (choice == 1) {
            orderMenu();
        } else if (choice == 2) {
            BranchManager branches;
            int action;
            do {
                cout << "\nBranch Menu:\n"
                     << "1. Add Branch\n"
                     << "2. Show Branches\n"
                     << "3. Delete Branch\n"
                     << "0. Back\nAction: ";
                action = intValidation(3, 0);
                if (action == 1) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    branches.addBranch();
                } else if (action == 2) {
                    branches.showBranches();
                } else if (action == 3) {
                    branches.deleteBranch();
                }
            } while (action != 0);
        } else if (choice == 3) {
            int action;
            do {
                cout << "\nMenu Management:\n"
                     << "1. Add Menu Item\n"
                     << "2. Show/Display Menu Items\n"
                     << "3. Delete Menu Item\n"
                     << "0. Back\nAction: ";
                action = intValidation(3, 0);

                if (action == 1) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    menuitem::addmenu();
                } else if (action == 2) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    DisplayItems();
                } else if (action == 3) {
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    menuitem::deleteitem();
                }
            } while (action != 0);
        }
    } while (choice != 0);
}

int main() {
    filesystem::create_directories("orders");
    filesystem::create_directories("menuitems");
    filesystem::create_directories("branches");
    logo();
    start:
    ofstream orderList("orderlist.txt", ios::app);
    orderList.close();

    User activeUser;

    activeUser.login();

    if (activeUser.getStatus() == "manager") {
        managerMenu();
        goto start;
    } else if (activeUser.getStatus() == "customer") {
        if (ynValidation("Start Order (y/n): ") == 'y')
            customerOrder();
            goto start;
    } else if (activeUser.getStatus() != "exit"){
        errorMessage();
    }

    return 0;
}
