    #include "CFM_header.h"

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
        manager::menu();
        goto start;
    } else if (activeUser.getStatus() == "customer") {
        if (ynValidation("Start Order (y/n): ") == 'y') {
Orderblock:
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    customer activeCustomer;
    cout << "\n";
    activeCustomer.set("name", nameValidation("Name: "));
    activeCustomer.set("city", nameValidation("City/Municipality: "));
    activeCustomer.set("brgy", nameValidation("Barangay: "));
    activeCustomer.set("phone", phoneValidation("Phone number (e.g., +639770737791): "));
    activeCustomer.set("mop", mopchoice("Select your mode of payment:\n1. Cash on Delivery\n2. Credit Card\n3. GCash\n\nEnter your choice (1-3): "));

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    activeCustomer.set("branch", branchChoice());
    if (activeCustomer.get("branch").empty()) goto start;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string menuList[MAX_ITEMS][4];
    int menuCount = LoadMenuList(menuList);
    if (menuCount == 0) {
        cout << "There are no menu items available.\n";
        goto start;
    }

    vector<MenuItem> items;
    for (int i = 0; i < menuCount; i++)
        items.push_back(MenuItem::load(menuList[i][0]));

    vector<pair<MenuItem, int>> cart;
    int choice;
    do {
        cout << "\nOur Menu:\n";
        for (size_t i = 0; i < items.size(); i++) {
            cout << i + 1 << ". " << items[i].getName()
                 << " - PHP " << fixed << setprecision(2) << items[i].getPrice() << '\n';
        }
        cout << "0. Checkout\n";
        choice = intValidation((int)items.size(), 0);
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (choice == 0) break;

        // Pointer to the selected menu item; it refers to the existing vector element.
        MenuItem* selected = &items[choice - 1];
        int quantity = Range("Enter quantity:", 1, 99999);
        int found = -1;
        for (size_t i = 0; i < cart.size(); i++)
            if (cart[i].first.getId() == selected->getId()) found = (int)i;

        int alreadyOrdered = found == -1 ? 0 : cart[found].second;
        if (alreadyOrdered + quantity > selected->getStock()) {
            cout << "Sorry, the requested quantity for " << selected->getName()
                 << " is not available. Please enter a lower quantity.\n";
                 goto Orderblock;
        } else if (found == -1) {
            cart.push_back({*selected, quantity});
        } else {
            cart[found].second += quantity;
        }
    } while (true);

    if (cart.empty()) {
        cout << "No items were added to the order.\n";
        goto start;
    }

    double total = 0;
    cout << "\nYour Order:\n";
    for (size_t i = 0; i < cart.size(); i++) {
        double subtotal = cart[i].first.getPrice() * cart[i].second;
        total += subtotal;
        cout << i + 1 << ". " << cart[i].first.getName()
             << " x" << cart[i].second << " - PHP "
             << fixed << setprecision(2) << subtotal << '\n';
    }
    cout << "Total Payment: PHP " << fixed << setprecision(2) << total << '\n';

    int orderNumber = OrderManager::generateID();
    string orderID = "O-" + format("{:03}", orderNumber);
    filesystem::create_directories("orders");

    ofstream record(OrderManager::orderFilePath(orderNumber));
    record << "Customer Name: " << activeCustomer.get("name") << '\n'
           << "Delivery Address: " << activeCustomer.get("brgy") << ", "
           << activeCustomer.get("city") << '\n'
           << activeCustomer.get("phone") << '\n'
           << "Payment Method: " << activeCustomer.get("mop") << '\n';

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
        goto start;
    } else if (activeUser.getStatus() != "exit"){
        errorMessage();
    }

    return 0;
}
