#include <iostream>
#include <string>
using namespace std;

// Product Node for BST
class ProductNode {
public:
    int productID;
    string productName;
    double price;
    int stock;
    ProductNode* left;
    ProductNode* right;
    
    ProductNode() {
        productID = 0;
        productName = "";
        price = 0.0;
        stock = 0;
        left = NULL;
        right = NULL;
    }
};

// Customer Node for Queue
class CustomerNode {
public:
    int customerID;
    string customerName;
    int productID;
    int quantity;
    CustomerNode* next;
    
    CustomerNode() {
        customerID = 0;
        customerName = "";
        productID = 0;
        quantity = 0;
        next = NULL;
    }
};

// Queue for waiting customers
class CustomerQueue {
public:
    CustomerNode* front;
    CustomerNode* rear;
    
    CustomerQueue() {
        front = NULL;
        rear = NULL;
    }
    
    // Add customer to queue
    void enqueue(int custID, string custName, int prodID, int qty) {
        CustomerNode* newNode = new CustomerNode();
        newNode->customerID = custID;
        newNode->customerName = custName;
        newNode->productID = prodID;
        newNode->quantity = qty;
        newNode->next = NULL;
        
        if (rear == NULL) {
            front = rear = newNode;
            cout << "Customer " << custName << " added to waiting queue!" << endl;
            return;
        }
        
        rear->next = newNode;
        rear = newNode;
        cout << "Customer " << custName << " added to waiting queue!" << endl;
    }
    
    // Remove customer from queue
    void dequeue() {
        if (front == NULL) {
            cout << "Queue is empty!" << endl;
            return;
        }
        
        CustomerNode* temp = front;
        cout << "\nProcessing order for: " << temp->customerName << endl;
        cout << "Customer ID: " << temp->customerID << endl;
        cout << "Product ID: " << temp->productID << endl;
        cout << "Quantity: " << temp->quantity << endl;
        
        front = front->next;
        
        if (front == NULL) {
            rear = NULL;
        }
        
        delete temp;
    }
    
    // Display queue
    void displayQueue() {
        if (front == NULL) {
            cout << "No customers in queue!" << endl;
            return;
        }
        
        CustomerNode* temp = front;
        cout << "\n--- Waiting Queue ---" << endl;
        int position = 1;
        
        while (temp != NULL) {
            cout << position << ". " << temp->customerName;
            cout << " (Customer ID: " << temp->customerID;
            cout << ", Product ID: " << temp->productID;
            cout << ", Quantity: " << temp->quantity << ")" << endl;
            temp = temp->next;
            position++;
        }
        cout << "---------------------\n" << endl;
    }
    
    // Check if queue is empty
    bool isEmpty() {
        return front == NULL;
    }
};

// Flash Sale System using BST
class FlashSaleSystem {
public:
    ProductNode* root;
    CustomerQueue waitingQueue;
    
    FlashSaleSystem() {
        root = NULL;
    }
    
    // Add product to flash sale
    void addProduct(int id, string name, double price, int stock) {
        ProductNode* newNode = new ProductNode();
        newNode->productID = id;
        newNode->productName = name;
        newNode->price = price;
        newNode->stock = stock;
        newNode->left = NULL;
        newNode->right = NULL;
        
        if (root == NULL) {
            root = newNode;
            cout << "Product " << name << " added to flash sale!" << endl;
            return;
        }
        
        ProductNode* current = root;
        ProductNode* parent = NULL;
        
        while (current != NULL) {
            parent = current;
            if (id < current->productID) {
                current = current->left;
            } else if (id > current->productID) {
                current = current->right;
            } else {
                cout << "Product ID already exists!" << endl;
                return;
            }
        }
        
        if (id < parent->productID) {
            parent->left = newNode;
        } else {
            parent->right = newNode;
        }
        
        cout << "Product " << name << " added to flash sale!" << endl;
    }
    
    // Search product by ID
    ProductNode* searchProduct(int id) {
        ProductNode* current = root;
        
        while (current != NULL) {
            if (id == current->productID) {
                return current;
            } else if (id < current->productID) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
        
        return NULL;
    }
    
    // Display product details
    void displayProduct(int id) {
        ProductNode* product = searchProduct(id);
        
        if (product != NULL) {
            cout << "\n--- Product Details ---" << endl;
            cout << "Product ID: " << product->productID << endl;
            cout << "Product Name: " << product->productName << endl;
            cout << "Price: Rs." << product->price << endl;
            cout << "Stock Available: " << product->stock << endl;
            cout << "-----------------------\n" << endl;
        } else {
            cout << "Product not found!" << endl;
        }
    }
    
    // Display all products (In-order traversal)
    void displayAllProducts(ProductNode* node) {
        if (node == NULL) {
            return;
        }
        
        displayAllProducts(node->left);
        
        cout << "ID: " << node->productID;
        cout << " | Name: " << node->productName;
        cout << " | Price: Rs." << node->price;
        cout << " | Stock: " << node->stock << endl;
        
        displayAllProducts(node->right);
    }
    
    // Join waiting queue
    void joinQueue(int custID, string custName, int prodID, int qty) {
        ProductNode* product = searchProduct(prodID);
        
        if (product == NULL) {
            cout << "Product not found!" << endl;
            return;
        }
        
        waitingQueue.enqueue(custID, custName, prodID, qty);
    }
    
    // Process flash sale order
    void processOrder() {
        if (waitingQueue.isEmpty()) {
            cout << "No customers in queue!" << endl;
            return;
        }
        
        CustomerNode* customer = waitingQueue.front;
        ProductNode* product = searchProduct(customer->productID);
        
        if (product == NULL) {
            cout << "Product not found!" << endl;
            waitingQueue.dequeue();
            return;
        }
        
        if (product->stock >= customer->quantity) {
            product->stock -= customer->quantity;
            cout << "\n*** ORDER SUCCESSFUL ***" << endl;
            cout << "Customer: " << customer->customerName << endl;
            cout << "Product: " << product->productName << endl;
            cout << "Quantity: " << customer->quantity << endl;
            cout << "Total Amount: Rs." << (product->price * customer->quantity) << endl;
            cout << "Remaining Stock: " << product->stock << endl;
            cout << "************************\n" << endl;
            waitingQueue.dequeue();
        } else {
            cout << "\n*** OUT OF STOCK ***" << endl;
            cout << "Sorry! Only " << product->stock << " items available." << endl;
            cout << "Customer " << customer->customerName << " order cannot be fulfilled!" << endl;
            cout << "********************\n" << endl;
            waitingQueue.dequeue();
        }
    }
    
    // Update stock
    void updateStock(int id, int newStock) {
        ProductNode* product = searchProduct(id);
        
        if (product != NULL) {
            product->stock = newStock;
            cout << "Stock updated successfully!" << endl;
            cout << "New stock for " << product->productName << ": " << newStock << endl;
        } else {
            cout << "Product not found!" << endl;
        }
    }
};

int main() {
    FlashSaleSystem flashSale;
    int choice, id, custID, qty, stock;
    string name, custName;
    double price;
    
    while (true) {
        cout << "\n========================================" << endl;
        cout << "    FLASH SALE SYSTEM    " << endl;
        cout << "========================================" << endl;
        cout << "1. Add Product to Flash Sale" << endl;
        cout << "2. Display All Products" << endl;
        cout << "3. Search Product by ID" << endl;
        cout << "4. Join Waiting Queue (Place Order)" << endl;
        cout << "5. Process Next Order" << endl;
        cout << "6. View Waiting Queue" << endl;
        cout << "7. Update Product Stock" << endl;
        cout << "8. Exit" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        
        if (choice == 1) {
            cout << "\nEnter Product ID: ";
            cin >> id;
            cout << "Enter Product Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter Price: Rs.";
            cin >> price;
            cout << "Enter Stock Quantity: ";
            cin >> stock;
            flashSale.addProduct(id, name, price, stock);
        }
        else if (choice == 2) {
            cout << "\n--- All Flash Sale Products ---" << endl;
            if (flashSale.root == NULL) {
                cout << "No products available!" << endl;
            } else {
                flashSale.displayAllProducts(flashSale.root);
            }
            cout << "--------------------------------\n" << endl;
        }
        else if (choice == 3) {
            cout << "\nEnter Product ID: ";
            cin >> id;
            flashSale.displayProduct(id);
        }
        else if (choice == 4) {
            cout << "\nEnter Customer ID: ";
            cin >> custID;
            cout << "Enter Customer Name: ";
            cin.ignore();
            getline(cin, custName);
            cout << "Enter Product ID: ";
            cin >> id;
            cout << "Enter Quantity: ";
            cin >> qty;
            flashSale.joinQueue(custID, custName, id, qty);
        }
        else if (choice == 5) {
            flashSale.processOrder();
        }
        else if (choice == 6) {
            flashSale.waitingQueue.displayQueue();
        }
        else if (choice == 7) {
            cout << "\nEnter Product ID: ";
            cin >> id;
            cout << "Enter New Stock Quantity: ";
            cin >> stock;
            flashSale.updateStock(id, stock);
        }
        else if (choice == 8) {
            cout << "\nThank you for using Flash Sale System!" << endl;
            cout << "Exiting..." << endl;
            break;
        }
        else {
            cout << "\nInvalid choice! Please try again." << endl;
        }
    }
    
    return 0;
}