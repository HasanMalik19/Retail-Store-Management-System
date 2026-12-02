// CS2003 Semester Project: Retail Store Management & Delivery System
// Hasan Malik - 24I-5066: Inventory management
// Momina Amir - 24I-5003: Order management
// Moin Afzal - 24I-5041: Delivery management
// Eman Iftikhar - 24I-5166: Route planning and data processing

#include <iostream>
using namespace std;

const int MAX = 100;
const int V = 5;

class Product {
public:
    int id, price, stock;
    Product *left, *right;
    Product(int i, int p, int s) {
        id = i; price = p; stock = s;
        left = right = nullptr;
    }
};

Product* insert(Product* root, int id, int price, int stock) {
    if (root == nullptr) return new Product(id, price, stock);
    if (id < root->id) root->left = insert(root->left, id, price, stock);
    else if (id > root->id) root->right = insert(root->right, id, price, stock);
    else cout << "Duplicate product ID.\n";
    return root;
}

Product* search(Product* root, int id) {
    if (root == nullptr || root->id == id) return root;
    if (id < root->id) return search(root->left, id);
    return search(root->right, id);
}

void showProduct(Product* p) {
    cout << "ID: " << p->id << " | Price: Rs " << p->price
         << " | Stock: " << p->stock << endl;
}

void inorder(Product* root) {
    if (root == nullptr) return;
    inorder(root->left);
    showProduct(root);
    inorder(root->right);
}

void collect(Product* root, Product* a[], int &n) {
    if (root == nullptr) return;
    collect(root->left, a, n);
    a[n++] = root;
    collect(root->right, a, n);
}

void sortByPrice(Product* root) {
    Product* a[MAX];
    int n = 0, comparisons = 0, swaps = 0;
    collect(root, a, n);
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            comparisons++;
            if (a[j]->price > a[j+1]->price) {
                Product* temp = a[j]; a[j] = a[j+1]; a[j+1] = temp;
                swaps++;
            }
        }
    }
    for (int i = 0; i < n; i++) showProduct(a[i]);
    cout << "Comparisons: " << comparisons << " | Swaps: " << swaps << endl;
}

struct Order {
    int id, product, quantity, total, destination, priority;
};

const char* locations[V] = {"Store", "Sector A", "Sector B", "Sector C", "Sector D"};

void showOrder(Order o) {
    cout << "Order " << o.id << " | Product " << o.product
         << " | Qty " << o.quantity << " | Rs " << o.total
         << " | " << locations[o.destination] << " | Priority " << o.priority << endl;
}

class OrderNode {
public:
    Order data;
    OrderNode* next;
    OrderNode(Order o) { data = o; next = nullptr; }
};

class OrderQueue {
    OrderNode *front, *rear;
public:
    OrderQueue() { front = rear = nullptr; }
    bool empty() { return front == nullptr; }
    void enqueue(Order o) {
        OrderNode* n = new OrderNode(o);
        if (empty()) front = rear = n;
        else { rear->next = n; rear = n; }
    }
    Order dequeue() {
        OrderNode* temp = front;
        Order o = temp->data;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        return o;
    }
    void display() {
        if (empty()) cout << "No pending orders.\n";
        for (OrderNode* p = front; p != nullptr; p = p->next) showOrder(p->data);
    }
    ~OrderQueue() { while (!empty()) dequeue(); }
};

class HistoryStack {
    OrderNode* top;
public:
    HistoryStack() { top = nullptr; }
    void push(Order o) {
        OrderNode* n = new OrderNode(o);
        n->next = top; top = n;
    }
    void display() {
        if (top == nullptr) cout << "No delivered orders.\n";
        for (OrderNode* p = top; p != nullptr; p = p->next) showOrder(p->data);
    }
    ~HistoryStack() {
        while (top != nullptr) { OrderNode* temp = top; top = top->next; delete temp; }
    }
};

class DeliveryHeap {
    Order heap[MAX];
    int size;
    bool higher(Order a, Order b) {
        if (a.priority == b.priority) return a.id < b.id;
        return a.priority > b.priority;
    }
    void exchange(int i, int j) {
        Order temp = heap[i]; heap[i] = heap[j]; heap[j] = temp;
    }
public:
    DeliveryHeap() { size = 0; }
    bool empty() { return size == 0; }
    bool full() { return size == MAX; }
    void insert(Order o) {
        int i = size++;
        heap[i] = o;
        while (i > 0) {
            int parent = (i-1)/2;
            if (!higher(heap[i], heap[parent])) break;
            exchange(i, parent); i = parent;
        }
    }
    Order removeMax() {
        Order result = heap[0];
        heap[0] = heap[--size];
        int i = 0;
        while (true) {
            int left = 2*i+1, right = 2*i+2, best = i;
            if (left < size && higher(heap[left], heap[best])) best = left;
            if (right < size && higher(heap[right], heap[best])) best = right;
            if (best == i) break;
            exchange(i, best); i = best;
        }
        return result;
    }
    void display() {
        if (empty()) cout << "No prepared deliveries.\n";
        for (int i = 0; i < size; i++) showOrder(heap[i]);
    }
};

int graph[V][V] = {
    {0,4,8,0,0}, {4,0,2,5,0}, {8,2,0,1,7},
    {0,5,1,0,3}, {0,0,7,3,0}
};

void printPath(int parent[], int v) {
    if (parent[v] != -1) { printPath(parent, parent[v]); cout << " -> "; }
    cout << locations[v];
}

void shortestPath(int destination) {
    int distance[V], parent[V];
    bool visited[V];
    for (int i = 0; i < V; i++) {
        distance[i] = 999999; parent[i] = -1; visited[i] = false;
    }
    distance[0] = 0;
    for (int count = 0; count < V; count++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!visited[i] && (u == -1 || distance[i] < distance[u])) u = i;
        if (u == -1 || distance[u] == 999999) break;
        visited[u] = true;
        for (int v = 0; v < V; v++) {
            if (!visited[v] && graph[u][v] > 0 && distance[u]+graph[u][v] < distance[v]) {
                distance[v] = distance[u]+graph[u][v]; parent[v] = u;
            }
        }
    }
    if (distance[destination] == 999999) { cout << "No route.\n"; return; }
    printPath(parent, destination);
    cout << " | Distance: " << distance[destination] << " km\n";
}

void clearTree(Product* root) {
    if (root == nullptr) return;
    clearTree(root->left); clearTree(root->right); delete root;
}

int main() {
    Product* root = nullptr;
    root = insert(root, 500, 250, 30);
    root = insert(root, 250, 120, 20);
    root = insert(root, 750, 450, 15);
    root = insert(root, 125, 80, 40);
    root = insert(root, 375, 200, 25);
    int products = 5, orderCount = 0, choice;
    Order records[MAX];
    OrderQueue pending;
    DeliveryHeap deliveries;
    HistoryStack history;

    while (true) {
        cout << "\n===== RETAIL STORE AND DELIVERY =====\n"
             << "1. Add product\n2. Search product\n3. Display inventory\n"
             << "4. Sort products by price\n5. Place order\n6. Show pending orders\n"
             << "7. Prepare next order\n8. Show delivery heap\n9. Dispatch highest priority\n"
             << "10. Delivery history\n11. Search order\n12. Find shortest route\n0. Exit\nChoice: ";
        if (!(cin >> choice) || choice == 0) break;
        if (choice == 1) {
            int id, price, stock;
            cout << "Product ID, price, stock: ";
            if (!(cin >> id >> price >> stock)) break;
            if (id <= 0 || price <= 0 || price > 1000000 || stock < 0 || products == MAX || search(root,id))
                cout << "Invalid input, duplicate ID or inventory full.\n";
            else { root = insert(root,id,price,stock); products++; cout << "Product added.\n"; }
        } else if (choice == 2) {
            int id; cout << "Product ID: "; if (!(cin >> id)) break;
            Product* p = search(root,id);
            if (p) showProduct(p); else cout << "Not found.\n";
        } else if (choice == 3) inorder(root);
        else if (choice == 4) sortByPrice(root);
        else if (choice == 5) {
            Order o;
            cout << "Product ID and quantity: "; if (!(cin >> o.product >> o.quantity)) break;
            Product* p = search(root,o.product);
            if (!p || o.quantity <= 0 || o.quantity > 1000 || o.quantity > p->stock || orderCount == MAX) {
                cout << "Invalid order, insufficient stock or order limit reached.\n"; continue;
            }
            cout << "Destination (1=A, 2=B, 3=C, 4=D) and priority (1-5): ";
            if (!(cin >> o.destination >> o.priority)) break;
            if (o.destination < 1 || o.destination >= V || o.priority < 1 || o.priority > 5) {
                cout << "Invalid destination or priority.\n"; continue;
            }
            o.id = orderCount+1; o.total = p->price*o.quantity;
            p->stock -= o.quantity;
            records[orderCount++] = o; pending.enqueue(o);
            cout << "Order placed: "; showOrder(o);
        } else if (choice == 6) pending.display();
        else if (choice == 7) {
            if (pending.empty() || deliveries.full()) cout << "No pending order or heap full.\n";
            else { Order o = pending.dequeue(); deliveries.insert(o); cout << "Prepared: "; showOrder(o); }
        } else if (choice == 8) deliveries.display();
        else if (choice == 9) {
            if (deliveries.empty()) cout << "No prepared deliveries.\n";
            else { Order o = deliveries.removeMax(); cout << "Dispatched (simulated delivery): "; showOrder(o); shortestPath(o.destination); history.push(o); }
        } else if (choice == 10) history.display();
        else if (choice == 11) {
            int id; bool found = false; cout << "Order ID: "; if (!(cin >> id)) break;
            for (int i = 0; i < orderCount; i++) if (records[i].id == id) { showOrder(records[i]); found = true; break; }
            if (!found) cout << "Order not found.\n";
        } else if (choice == 12) {
            int d; cout << "Destination (1=A, 2=B, 3=C, 4=D): "; if (!(cin >> d)) break;
            if (d > 0 && d < V) shortestPath(d); else cout << "Invalid destination.\n";
        } else cout << "Invalid choice.\n";
    }
    clearTree(root);
    return 0;
}
