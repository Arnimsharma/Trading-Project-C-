#include <bits/stdc++.h>
using namespace std;

//let's create companies here only
struct Company{
	int companyId;
	string name;
	double price;
};

class User {
public:
    int userId;
    string name;
    double balance;

    User() {}

    User(int id, string n, double b) {
        userId = id;
        name = n;
        balance = b;
    }
};

// ================= ENUMS =================
enum class OrderType {
    BUY,
    SELL
};

enum class OrderStatus {
    OPEN,
    EXECUTED,
    CANCELLED
};

// ================= ORDER =================
class Order {
public:
    int orderId;
    int userId;
    string stockName;
    int quantity;
    double price;
    OrderType type;
    OrderStatus status;

    Order() {}

    Order(int oid, int uid, string s, int q, double p, OrderType t) {
        orderId = oid;
        userId = uid;
        stockName = s;
        quantity = q;
        price = p;
        type = t;
        status = OrderStatus::OPEN;
    }
};

// ================= ORDER MANAGER =================
class OrderManager {
public:
    vector<Order> orders;
    vector<Company> companies;
   	unordered_map<int, User> users;
   	    void loadCompanies() {
    companies.push_back({1, "TCS", 3500});
    companies.push_back({2, "INFOSYS", 1450});
    companies.push_back({3, "HDFC", 2700});
    companies.push_back({4, "RELIANCE", 2500});
    companies.push_back({5, "ICICI", 980});
}
	void showCompanies() {
    cout << "\nAvailable Companies:\n";
    for (auto &c : companies) {
        cout << c.companyId << ". "
             << c.name << " | Price: ₹" << c.price << endl;
    }
}
Company getCompanyById(int id, bool &found) {
    for (auto &c : companies) {
        if (c.companyId == id) {
            found = true;
            return c;
        }
    }
    found = false;
    return Company();
}

    // Add User
    void addUser(User u) {
        if (users.find(u.userId) != users.end()) {
            cout << "User already exists\n";
            return;
        }
        users[u.userId] = u;
        cout << "User added successfully\n";
    }

    // Place Order
    void placeOrder(Order o) {
        if (users.find(o.userId) == users.end()) {
            cout << "User does not exist. Order rejected.\n";
            return;
        }

        double totalCost = o.quantity * o.price;

        if (o.type == OrderType::BUY) {
            if (users[o.userId].balance < totalCost) {
                cout << "Insufficient balance\n";
                return;
            }
        }

        orders.push_back(o);
        cout << "Order placed successfully\n";
    }

    // Execute Order
    void executeOrder(int orderId) {
        for (auto &o : orders) {
            if (o.orderId == orderId) {

                if (o.status != OrderStatus::OPEN) {
                    cout << "Order already processed\n";
                    return;
                }

                double totalCost = o.quantity * o.price;
                int uid = o.userId;

                if (o.type == OrderType::BUY) {
                    if (users[uid].balance < totalCost) {
                        cout << "Insufficient balance to execute\n";
                        return;
                    }
                    users[uid].balance -= totalCost;
                } 
                else {
                    users[uid].balance += totalCost;
                }

                o.status = OrderStatus::EXECUTED;
                cout << "Order executed successfully\n";
                cout << "Updated balance: " << users[uid].balance << endl;
                return;
            }
        }
        cout << "Invalid Order ID\n";
    }

    // Cancel Order
    void cancelOrder(int orderId) {
        for (auto &o : orders) {
            if (o.orderId == orderId) {
                if (o.status == OrderStatus::EXECUTED) {
                    cout << "Executed order cannot be cancelled\n";
                    return;
                }
                if (o.status == OrderStatus::CANCELLED) {
                    cout << "Order already cancelled\n";
                    return;
                }
                o.status = OrderStatus::CANCELLED;
                cout << "Order cancelled successfully\n";
                return;
            }
        }
        cout << "Invalid Order ID\n";
    }

    // View Orders
    void viewAllOrders() {
        if (orders.empty()) {
            cout << "No orders available\n";
            return;
        }

        for (auto &o : orders) {
            cout << "---------------------\n";
            cout << "Order ID: " << o.orderId << endl;
            cout << "User ID: " << o.userId << endl;
            cout << "Stock: " << o.stockName << endl;
            cout << "Qty: " << o.quantity << endl;
            cout << "Price: " << o.price << endl;
            cout << "Type: " << (o.type == OrderType::BUY ? "BUY" : "SELL") << endl;

            cout << "Status: ";
            if (o.status == OrderStatus::OPEN) cout << "OPEN\n";
            else if (o.status == OrderStatus::EXECUTED) cout << "EXECUTED\n";
            else cout << "CANCELLED\n";
        }
    }

    void viewOrdersByStatus(OrderStatus st) {
        bool found = false;
        for (auto &o : orders) {
            if (o.status == st) {
                found = true;
                cout << "Order ID: " << o.orderId << " Stock: " << o.stockName << endl;
            }
        }
        if (!found) cout << "No orders found\n";
    }

    void viewUserDetails(int userId) {
        if (users.find(userId) == users.end()) {
            cout << "User not found\n";
            return;
        }

        User u = users[userId];
        int count = 0;
        for (auto &o : orders)
            if (o.userId == userId) count++;

        cout << "User ID: " << u.userId << endl;
        cout << "Name: " << u.name << endl;
        cout << "Balance: " << u.balance << endl;
        cout << "Total Orders: " << count << endl;
    }

};

// ================= MAIN =================
int main() {

    OrderManager manager;
    manager.loadCompanies(); 
    int choice;

    while (true) {
        cout << "\n=========================================\n";
        cout << "   TRADING ORDER MANAGEMENT SYSTEM\n";
        cout << "=========================================\n";
        cout << "1. Add User\n";
        cout << "2. Place Order\n";
        cout << "3. Execute Order\n";
        cout << "4. Cancel Order\n";
        cout << "5. View All Orders\n";
        cout << "6. View Orders By Status\n";
        cout << "7. View User Details\n";
        cout << "0. Exit\n";
        cout << "-----------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "\nThank you for using the system. Goodbye!\n";
            break;
        }

        switch (choice) {

        // ---------------- ADD USER ----------------
        case 1: {
            int userId;
            string name;
            double balance;

            cout << "\nEnter User ID: ";
            cin >> userId;

            cout << "Enter User Name: ";
            cin >> name;

            cout << "Enter Initial Balance: ";
            cin >> balance;

            User u(userId, name, balance);
            manager.addUser(u);
            break;
        }

        // ---------------- PLACE ORDER ----------------
      case 2: {
    	int orderId, userId, quantity;
    	int companyChoice;

    	cout << "\nEnter Order ID: ";
    	cin >> orderId;

    	cout << "Enter User ID: ";
    	cin >> userId;

    	// Show available companies
    	manager.showCompanies();

    	cout << "Select Company ID to BUY: ";
    	cin >> companyChoice;


bool found;
Company selected = manager.getCompanyById(companyChoice, found);

if (!found) {
    cout << "Invalid company selection\n";
    break;
}


    	if (!found) {
        	cout << "Invalid company selection\n";
        	break;
    	}

    	cout << "Enter Quantity: ";
    	cin >> quantity;

    	Order o(orderId,
            userId,
            selected.name,
            quantity,
            selected.price,
            OrderType::BUY);

    	manager.placeOrder(o);
    	break;
}


        // ---------------- EXECUTE ORDER ----------------
        case 3: {
            int orderId;

            cout << "\nEnter Order ID to execute: ";
            cin >> orderId;

            manager.executeOrder(orderId);
            break;
        }

        // ---------------- CANCEL ORDER ----------------
        case 4: {
            int orderId;

            cout << "\nEnter Order ID to cancel: ";
            cin >> orderId;

            manager.cancelOrder(orderId);
            break;
        }

        // ---------------- VIEW ALL ORDERS ----------------
        case 5:
            cout << "\nAll Orders:\n";
            manager.viewAllOrders();
            break;

        // ---------------- VIEW ORDERS BY STATUS ----------------
        case 6: {
            int statusChoice;

            cout << "\nSelect Order Status\n";
            cout << "1. OPEN\n";
            cout << "2. EXECUTED\n";
            cout << "3. CANCELLED\n";
            cout << "Enter your choice: ";
            cin >> statusChoice;

            if (statusChoice == 1)
                manager.viewOrdersByStatus(OrderStatus::OPEN);
            else if (statusChoice == 2)
                manager.viewOrdersByStatus(OrderStatus::EXECUTED);
            else if (statusChoice == 3)
                manager.viewOrdersByStatus(OrderStatus::CANCELLED);
            else
                cout << "Invalid status choice!\n";

            break;
        }

        // ---------------- VIEW USER DETAILS ----------------
        case 7: {
            int userId;

            cout << "\nEnter User ID: ";
            cin >> userId;

            manager.viewUserDetails(userId);
            break;
        }

        default:
            cout << "\nInvalid choice! Please try again.\n";
        }
    }

    return 0;
}
