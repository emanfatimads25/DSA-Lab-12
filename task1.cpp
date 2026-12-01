#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Node {
    int data, height;
    Node *left, *right;

    Node(int x) {
        data = x;
        height = 1;
        left = right = NULL;
    }
};

int height(Node* n) {
    return n ? n->height : 0;
}

int balance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* t = x->right;

    x->right = y;
    y->left = t;

    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* t = y->left;

    y->left = x;
    x->right = t;

    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);

    if (x < root->data)
        root->left = insert(root->left, x);
    else if (x > root->data)
        root->right = insert(root->right, x);
    else return root;

    root->height = 1 + max(height(root->left), height(root->right));

    int b = balance(root);

    if (b > 1 && x < root->left->data)
        return rightRotate(root);

    if (b < -1 && x > root->right->data)
        return leftRotate(root);

    if (b > 1 && x > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (b < -1 && x < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* minimum(Node* root) {
    while (root->left)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int x) {
    if (!root) return root;

    if (x < root->data)
        root->left = deleteNode(root->left, x);

    else if (x > root->data)
        root->right = deleteNode(root->right, x);

    else {
        if (!root->left || !root->right) {
            Node* temp = root->left ? root->left : root->right;

            if (!temp) {
                delete root;
                return NULL;
            }

            *root = *temp;
            delete temp;
        }
        else {
            Node* temp = minimum(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }
    }

    root->height = 1 + max(height(root->left), height(root->right));

    int b = balance(root);

    if (b > 1 && balance(root->left) >= 0)
        return rightRotate(root);

    if (b > 1 && balance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (b < -1 && balance(root->right) <= 0)
        return leftRotate(root);

    if (b < -1 && balance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inorder(Node* root, vector<int>& v) {
    if (!root) return;

    inorder(root->left, v);
    v.push_back(root->data);
    inorder(root->right, v);
}

void display(Node* root, int space = 0) {
    if (!root) return;

    space += 5;

    display(root->right, space);

    cout << endl;
    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->data << endl;

    display(root->left, space);
}

int main() {
    Node* root = NULL;
    int n, x, k, choice;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements:\n";

    for (int i = 0; i < n; i++) {
        cin >> x;
        root = insert(root, x);

        cout << "\nTree after inserting " << x << ":\n";
        display(root);
    }

    cout << "\n1. Maximum\n2. Minimum\nChoose: ";
    cin >> choice;

    cout << "Enter K: ";
    cin >> k;

    vector<int> v;
    inorder(root, v);

    if (k <= 0 || k > v.size() || (choice != 1 && choice != 2)) {
        cout << "Invalid input!";
        return 0;
    }

    cout << "\nTop K elements: ";

    vector<int> del;

    for (int i = 0; i < k; i++) {
        int value = (choice == 1) ? v[v.size() - 1 - i] : v[i];

        cout << value << " ";
        del.push_back(value);
    }

    cout << "\n\nDeleting elements...\n";

    for (int x : del) {
        root = deleteNode(root, x);

        cout << "\nAfter deleting " << x << ":\n";
        display(root);
    }

    cout << "\nFinal AVL Tree:\n";
    display(root);

    return 0;
}
