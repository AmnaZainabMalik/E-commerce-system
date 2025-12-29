#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

/* =========================
   BST (Product Storage)
   ========================= */
class ProductNode {
public:
    int id;
    string name;
    double price;
    ProductNode *left, *right;

    ProductNode(int i, string n, double p) {
        id = i;
        name = n;
        price = p;
        left = right = NULL;
    }
};

class ProductBST {
public:
    ProductNode* root;
    ProductBST() { root = NULL; }

    ProductNode* insert(ProductNode* node, int id, string name, double price) {
        if (node == NULL) return new ProductNode(id, name, price);
        if (id < node->id) node->left = insert(node->left, id, name, price);
        else if (id > node->id) node->right = insert(node->right, id, name, price);
        return node;
    }

    void addProduct(int id, string name, double price) {
        root = insert(root, id, name, price);
    }

    ProductNode* getProduct(ProductNode* node, int id) {
        if (node == NULL || node->id == id) return node;
        if (id < node->id) return getProduct(node->left, id);
        return getProduct(node->right, id);
    }

    // New Function: Search by Name (Recursive Traversal)
    ProductNode* getByName(ProductNode* node, string targetName) {
        if (node == NULL) return NULL;
        if (node->name == targetName) return node;
        
        ProductNode* leftRes = getByName(node->left, targetName);
        if (leftRes != NULL) return leftRes;
        
        return getByName(node->right, targetName);
    }

    void displayCatalog(ProductNode* node) {
        if (node == NULL) return;
        displayCatalog(node->left);
        cout << left << setw(10) << node->id 
             << setw(20) << node->name 
             << "$" << fixed << setprecision(2) << node->price << endl;
        displayCatalog(node->right);
    }
};

/* =========================
   DATA STRUCTURES
   ========================= */
class UndoStack {
    int stack[10];
    int top;
public:
    UndoStack() { top = -1; }
    void push(int id) { if (top < 9) stack[++top] = id; }
    int pop() { return (top == -1) ? -1 : stack[top--]; }
    bool isEmpty() { return top == -1; }
};

class Cart {
    int items[10];
    int count;
public:
    Cart() { count = 0; }
    void add(int id) { if (count < 10) items[count++] = id; }
    void removeLast() { if (count > 0) count--; }
    int size() { return count; }
    int get(int i) { return items[i]; }
    void clear() { count = 0; }
};

class OrderQueue {
    int q[50];
    int front, rear;
public:
    OrderQueue() { front = rear = -1; }
    void enqueue(int id) {
        if (rear == 49) return;
        if (front == -1) front = 0;
        q[++rear] = id;
    }
    bool isEmpty() { return front == -1 || front > rear; }
    int dequeue() { return q[front++]; }
};

// Global Systems
ProductBST products;
Cart myCart;
UndoStack myUndo;
OrderQueue myOrders;

/* =========================
   USER PANELS
   ========================= */
void adminPanel() {
    string pass;
    cout << "\n[Admin Security] Enter Password: ";
    cin >> pass;
    if (pass != "admin123") {
        cout << ">> Error: Access Denied!\n";
        return;
    }

    int choice;
    while (true) {
        cout << "\n--- ADMIN DASHBOARD ---\n";
        cout << "1. Add New Product\n2. View Inventory\n3. Back to Login\nChoice: ";
        cin >> choice;
        if (choice == 3) break;
        
        if (choice == 1) {
            int id; string name; double price;
            cout << "Enter Product ID: "; cin >> id;
            cout << "Enter Name: "; cin.ignore(); getline(cin, name);
            cout << "Enter Price: "; cin >> price;
            products.addProduct(id, name, price);
            cout << ">> Success: Product added to System.\n";
        } else if (choice == 2) {
            cout << "\n--- SYSTEM INVENTORY (BST) ---\n";
            cout << left << setw(10) << "ID" << setw(20) << "Product Name" << "Price" << endl;
            products.displayCatalog(products.root);
        }
    }
}

void customerPanel() {
    int choice;
    while (true) {
        cout << "\n--- CUSTOMER SHOPPING MENU ---\n";
        cout << "1. View Available Products (Catalog)\n";
        cout << "2. Add Item to Cart (By Name)\n";
        cout << "3. Undo (Remove Last Added)\n";
        cout << "4. View My Cart & Total\n";
        cout << "5. Confirm Order & Checkout\n";
        cout << "6. Logout\n";
        cout << "Selection: ";
        cin >> choice;
        if (choice == 6) break;

        switch (choice) {
            case 1:
                cout << "\n--- PRODUCT CATALOG ---\n";
                cout << left << setw(10) << "ID" << setw(20) << "Name" << "Price" << endl;
                cout << "------------------------------------------\n";
                if (products.root == NULL) cout << "No products available in the shop yet.\n";
                else products.displayCatalog(products.root);
                break;

            case 2: {
                string searchName;
                cout << "Enter the NAME of the product to buy: "; cin.ignore(); getline(cin, searchName);
                ProductNode* p = products.getByName(products.root, searchName);
                if (p) {
                    myCart.add(p->id);
                    myUndo.push(p->id);
                    cout << ">> " << p->name << " added to your cart successfully!\n";
                } else cout << ">> Error: Product name not found in catalog!\n";
                break;
            }

            case 3:
                if (!myUndo.isEmpty()) {
                    myUndo.pop();
                    myCart.removeLast();
                    cout << ">> Removed most recent item from cart.\n";
                } else cout << ">> Nothing to undo.\n";
                break;

            case 4: {
                if (myCart.size() == 0) { cout << ">> Your cart is currently empty.\n"; break; }
                double total = 0;
                cout << "\n--- YOUR SHOPPING CART ---\n";
                cout << left << setw(10) << "ID" << setw(20) << "Name" << "Price" << endl;
                for (int i = 0; i < myCart.size(); i++) {
                    ProductNode* p = products.getProduct(products.root, myCart.get(i));
                    cout << left << setw(10) << p->id << setw(20) << p->name << "$" << p->price << endl;
                    total += p->price;
                }
                cout << "------------------------------------------\n";
                cout << "SUBTOTAL: $" << fixed << setprecision(2) << total << endl;
                break;
            }

            case 5: {
                if (myCart.size() == 0) { cout << ">> Add some items before checking out!\n"; break; }
                for (int i = 0; i < myCart.size(); i++) myOrders.enqueue(myCart.get(i));
                
                double grandTotal = 0;
                cout << "\n========================================\n";
                cout << "        OFFICIAL PRODUCT RECEIPT        \n";
                cout << "========================================\n";
                while (!myOrders.isEmpty()) {
                    ProductNode* p = products.getProduct(products.root, myOrders.dequeue());
                    cout << "Purchased: " << left << setw(15) << p->name << " | Price: $" << p->price << endl;
                    grandTotal += p->price;
                }
                cout << "----------------------------------------\n";
                cout << "GRAND TOTAL: $" << fixed << setprecision(2) << grandTotal << endl;
                cout << "========================================\n";
                cout << "Thank you for shopping with us!\n";
                myCart.clear();
                break;
            }
        }
    }
}

int main() {
    // Starting Inventory
    products.addProduct(101, "Gaming Laptop", 1250.00);
    products.addProduct(102, "Wireless Mouse", 25.99);
    products.addProduct(103, "Mech Keyboard", 75.50);
    products.addProduct(104, "4K Monitor", 350.00);

    int mode;
    while (true) {
        cout << "\n####################################\n";
        cout << "     E-COMMERCE SYSTEM  CS B 2024     \n";
        cout << "####################################\n";
        cout << "1. Administrator Access\n";
        cout << "2. Customer Access\n";
        cout << "3. Close Program\n";
        cout << "Select Status: ";
        
        if (!(cin >> mode)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (mode == 3) break;
        if (mode == 1) adminPanel();
        else if (mode == 2) customerPanel();
        else cout << "Selection invalid. Try again.\n";
    }
    cout << "\nSystem shutdown... thanyou for shopping\n";
    return 0;

}