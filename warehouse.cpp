#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <iomanip>
using namespace std;

struct Item {
    int id;
    string name;
    string category;
    int stock;
    double price;
};

struct TransactionNode {
    string transaction;
    TransactionNode* next;
};

struct BSTNode {
    Item data;
    BSTNode* left;
    BSTNode* right;
};

vector<Item> warehouse;
queue<string> stockRequestQueue;
stack<string> updateHistory;
TransactionNode* transactionHead = NULL;
BSTNode* root = NULL;

void addTransaction(string text) {
    TransactionNode* newNode = new TransactionNode();
    newNode->transaction = text;
    newNode->next = NULL;

    if (transactionHead == NULL) {
        transactionHead = newNode;
    } else {
        TransactionNode* temp = transactionHead;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

BSTNode* insertBST(BSTNode* node, Item item) {
    if (node == NULL) {
        BSTNode* newNode = new BSTNode();
        newNode->data = item;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }

    if (item.id < node->data.id) {
        node->left = insertBST(node->left, item);
    } else if (item.id > node->data.id) {
        node->right = insertBST(node->right, item);
    }

    return node;
}

BSTNode* searchBST(BSTNode* node, int id) {
    if (node == NULL || node->data.id == id) {
        return node;
    }

    if (id < node->data.id) {
        return searchBST(node->left, id);
    }

    return searchBST(node->right, id);
}

void rebuildBST() {
    root = NULL;
    for (int i = 0; i < warehouse.size(); i++) {
        root = insertBST(root, warehouse[i]);
    }
}

int findItemIndex(int id) {
    for (int i = 0; i < warehouse.size(); i++) {
        if (warehouse[i].id == id) {
            return i;
        }
    }
    return -1;
}

void addDefaultItems() {
    warehouse.push_back({101, "Rice", "Food", 50, 15000});
    warehouse.push_back({102, "Sugar", "Food", 30, 12000});
    warehouse.push_back({103, "Cooking Oil", "Food", 25, 18000});
    warehouse.push_back({104, "Soap", "Hygiene", 40, 5000});
    warehouse.push_back({105, "Shampoo", "Hygiene", 20, 15000});

    rebuildBST();
}

void viewAllItems() {
    if (warehouse.empty()) {
        cout << "\nWarehouse is empty.\n";
        return;
    }

    cout << "\n================ WAREHOUSE ITEMS ================\n";
    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(15) << "Category"
         << setw(10) << "Stock"
         << setw(15) << "Price" << endl;

    cout << "-------------------------------------------------\n";

    for (int i = 0; i < warehouse.size(); i++) {
        cout << left << setw(10) << warehouse[i].id
             << setw(20) << warehouse[i].name
             << setw(15) << warehouse[i].category
             << setw(10) << warehouse[i].stock
             << setw(15) << warehouse[i].price << endl;
    }
}

void addItem() {
    Item item;

    cout << "\nEnter Item ID: ";
    cin >> item.id;
    cin.ignore();

    if (findItemIndex(item.id) != -1) {
        cout << "Item ID already exists.\n";
        return;
    }

    cout << "Enter Item Name: ";
    getline(cin, item.name);

    cout << "Enter Category: ";
    getline(cin, item.category);

    cout << "Enter Stock: ";
    cin >> item.stock;

    cout << "Enter Price: ";
    cin >> item.price;

    warehouse.push_back(item);
    rebuildBST();

    addTransaction("Added item: " + item.name);
    cout << "Item added successfully.\n";
}

void searchItem() {
    int id;
    cout << "\nEnter Item ID to search: ";
    cin >> id;

    BSTNode* result = searchBST(root, id);

    if (result == NULL) {
        cout << "Item not found.\n";
    } else {
        cout << "\nItem Found:\n";
        cout << "ID       : " << result->data.id << endl;
        cout << "Name     : " << result->data.name << endl;
        cout << "Category : " << result->data.category << endl;
        cout << "Stock    : " << result->data.stock << endl;
        cout << "Price    : " << result->data.price << endl;
    }
}

void updateItem() {
    int id;
    cout << "\nEnter Item ID to update: ";
    cin >> id;

    int index = findItemIndex(id);

    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    cin.ignore();

    string oldName = warehouse[index].name;

    cout << "Enter New Name: ";
    getline(cin, warehouse[index].name);

    cout << "Enter New Category: ";
    getline(cin, warehouse[index].category);

    cout << "Enter New Stock: ";
    cin >> warehouse[index].stock;

    cout << "Enter New Price: ";
    cin >> warehouse[index].price;

    rebuildBST();

    string log = "Updated item ID " + to_string(id) + " (" + oldName + ")";
    updateHistory.push(log);
    addTransaction(log);

    cout << "Item updated successfully.\n";
}

void deleteItem() {
    int id;
    cout << "\nEnter Item ID to delete: ";
    cin >> id;

    int index = findItemIndex(id);

    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    string deletedName = warehouse[index].name;
    warehouse.erase(warehouse.begin() + index);

    rebuildBST();

    addTransaction("Deleted item: " + deletedName);
    cout << "Item deleted successfully.\n";
}

void stockIn() {
    int id, amount;
    cout << "\nEnter Item ID: ";
    cin >> id;

    int index = findItemIndex(id);

    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    cout << "Enter stock amount to add: ";
    cin >> amount;

    warehouse[index].stock += amount;
    rebuildBST();

    addTransaction("Stock In: " + warehouse[index].name + " +" + to_string(amount));
    cout << "Stock added successfully.\n";
}

void stockOut() {
    int id, amount;
    cout << "\nEnter Item ID: ";
    cin >> id;

    int index = findItemIndex(id);

    if (index == -1) {
        cout << "Item not found.\n";
        return;
    }

    cout << "Enter stock amount to remove: ";
    cin >> amount;

    if (amount > warehouse[index].stock) {
        cout << "Not enough stock.\n";
        return;
    }

    warehouse[index].stock -= amount;
    rebuildBST();

    addTransaction("Stock Out: " + warehouse[index].name + " -" + to_string(amount));
    cout << "Stock removed successfully.\n";
}

void addStockRequest() {
    cin.ignore();

    string request;
    cout << "\nEnter stock request description: ";
    getline(cin, request);

    stockRequestQueue.push(request);
    addTransaction("Added stock request: " + request);

    cout << "Stock request added to queue.\n";
}

void processStockRequest() {
    if (stockRequestQueue.empty()) {
        cout << "\nNo stock request in queue.\n";
        return;
    }

    cout << "\nProcessed stock request: " << stockRequestQueue.front() << endl;
    addTransaction("Processed stock request: " + stockRequestQueue.front());
    stockRequestQueue.pop();
}

void showUpdateHistory() {
    if (updateHistory.empty()) {
        cout << "\nNo update history.\n";
        return;
    }

    stack<string> temp = updateHistory;

    cout << "\n========== UPDATE HISTORY ==========\n";
    while (!temp.empty()) {
        cout << "- " << temp.top() << endl;
        temp.pop();
    }
}

void showTransactionHistory() {
    if (transactionHead == NULL) {
        cout << "\nNo transaction history.\n";
        return;
    }

    TransactionNode* temp = transactionHead;

    cout << "\n========== TRANSACTION HISTORY ==========\n";
    while (temp != NULL) {
        cout << "- " << temp->transaction << endl;
        temp = temp->next;
    }
}

void menu() {
    cout << "\n========================================\n";
    cout << "     WAREHOUSE MANAGEMENT SYSTEM\n";
    cout << "========================================\n";
    cout << "1. Add Item\n";
    cout << "2. View All Items\n";
    cout << "3. Search Item\n";
    cout << "4. Update Item\n";
    cout << "5. Delete Item\n";
    cout << "6. Stock In\n";
    cout << "7. Stock Out\n";
    cout << "8. Add Stock Request Queue\n";
    cout << "9. Process Stock Request Queue\n";
    cout << "10. Show Update History Stack\n";
    cout << "11. Show Transaction History Linked List\n";
    cout << "12. Exit\n";
    cout << "Choose menu: ";
}

int main() {
    int choice;

    addDefaultItems();

    do {
        menu();
        cin >> choice;

        switch (choice) {
            case 1:
                addItem();
                break;
            case 2:
                viewAllItems();
                break;
            case 3:
                searchItem();
                break;
            case 4:
                updateItem();
                break;
            case 5:
                deleteItem();
                break;
            case 6:
                stockIn();
                break;
            case 7:
                stockOut();
                break;
            case 8:
                addStockRequest();
                break;
            case 9:
                processStockRequest();
                break;
            case 10:
                showUpdateHistory();
                break;
            case 11:
                showTransactionHistory();
                break;
            case 12:
                cout << "\nThank you for using Warehouse Management System.\n";
                break;
            default:
                cout << "\nInvalid menu choice.\n";
        }

    } while (choice != 12);

    return 0;
}