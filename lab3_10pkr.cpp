#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <string>

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
};

// --- ПІДПРОГРАМИ ---

//Виділення пам'яті та ініціалізація нового вузла
Node* createNode(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

// Додавання елемента у дерево
Node* insertNode(Node* root, int value) {
    if (root == nullptr) return createNode(value);
    if (value < root->data)
        root->left = insertNode(root->left, value);
    else if (value > root->data)
        root->right = insertNode(root->right, value);
    return root;
}

//  Пошук вузла за значенням (Повертає вказівник на вузол або nullptr)
Node* findNode(Node* root, int key) {
    if (root == nullptr || root->data == key) return root;
    if (key < root->data) return findNode(root->left, key);
    return findNode(root->right, key);
}

//  Пошук мінімального елемента (допоміжна для видалення)
Node* findMin(Node* root) {
    while (root && root->left != nullptr) root = root->left;
    return root;
}

//  Видалення вузла за значенням
Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return root;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    }
    else {
        // Вузол з одним або нулем дітей
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // Вузол з двома дітьми
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

// --- ПІДПРОГРАМИ: РОБОТА З ФАЙЛАМИ ТА МОДИФІКАЦІЯ (ВАРІАНТ 12) ---

// Роль: Зчитування значень з текстового файлу та побудова дерева
Node* buildTreeFromFile(string filename) {
    ifstream file(filename);
    Node* root = nullptr;
    int value;
    if (file.is_open()) {
        while (file >> value) {
            root = insertNode(root, value);
        }
        file.close();
    }
    return root;
}


void transformTree(Node* root) {
    if (root == nullptr) return;

    // Рекурсивний обхід 
    transformTree(root->left);
    transformTree(root->right);

    //  Якщо вузол має два дочірніх вузла -> міняю їх значення місцями
    if (root->left != nullptr && root->right != nullptr) {
        int temp = root->left->data;
        root->left->data = root->right->data;
        root->right->data = temp;
    }
    //  Якщо вузол має тільки одного нащадка -> створюю другого з випадковим числом
    else if (root->left != nullptr && root->right == nullptr) {
        root->right = createNode(rand() % 100);
    }
    else if (root->left == nullptr && root->right != nullptr) {
        root->left = createNode(rand() % 100);
    }
}

// --- ПІДПРОГРАМИ ---

// Візуалізація дерева в консолі
void printTree(Node* root, int space) {
    if (root == nullptr) return;
    space += 6;
    printTree(root->right, space);
    cout << endl;
    for (int i = 6; i < space; i++) cout << " ";
    cout << root->data << "\n";
    printTree(root->left, space);
}

// Рекурсивне звільнення пам'яті
void clearMemory(Node*& root) {
    if (root == nullptr) return;
    clearMemory(root->left);
    clearMemory(root->right);
    delete root;
    root = nullptr;
}

// --- Меню---

int main() {
    srand(static_cast<unsigned int>(time(0)));
    Node* root = nullptr;
    int choice, val;
    string filename = "data.txt"; 

    do {
        cout << "\n==============================\n";
        cout << "   BINARY TREE - VARIANT 12\n";
        cout << "==============================\n";
        cout << "1. Load Tree from file\n";
        cout << "2. Display Tree\n";
        cout << "3. Add node manually\n";
        cout << "4. Search node\n";
        cout << "5. Delete node\n";
        cout << "6. TRANSFORM TREE (Swap/Random)\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            root = buildTreeFromFile(filename);
            cout << "Operation complete.\n";
            break;
        case 2:
            if (root) printTree(root, 0);
            else cout << "Tree is empty.\n";
            break;
        case 3:
            cout << "Enter value: "; cin >> val;
            root = insertNode(root, val);
            break;
        case 4:
            cout << "Value to find: "; cin >> val;
            if (findNode(root, val)) cout << "Result: Node found.\n";
            else cout << "Result: Node NOT found.\n";
            break;
        case 5:
            cout << "Value to delete: "; cin >> val;
            root = deleteNode(root, val);
            break;
        case 6:
            transformTree(root);
            cout << "Transformation executed.\n";
            break;
        }
    } while (choice != 0);

    clearMemory(root);
    return 0;
}