#include "ParcelBST.h"

ParcelBST::ParcelBST() {
    root = nullptr;
}

ParcelBST::~ParcelBST() {
    destroyTree(root);
}

void ParcelBST::destroyTree(TreeNode* node) {
    if (node == nullptr) return;
    destroyTree(node->left);
    destroyTree(node->right);
    delete node;
}

TreeNode* ParcelBST::insertHelper(TreeNode* node, string id, Parcel* p) {
    if (node == nullptr) {
        return new TreeNode(id, p);
    }
    if (id < node->parcelID) {
        node->left = insertHelper(node->left, id, p);
    } else if (id > node->parcelID) {
        node->right = insertHelper(node->right, id, p);
    }
    return node;
}

bool ParcelBST::insert(string id, Parcel* p) {
    if (searchHelper(root, id) != nullptr) {
        cout << "Error: Duplicate Parcel ID " << id << " in BST." << endl;
        return false;
    }
    root = insertHelper(root, id, p);
    return true;
}

TreeNode* ParcelBST::searchHelper(TreeNode* node, string id) {
    if (node == nullptr) return nullptr;
    if (id == node->parcelID) return node;
    if (id < node->parcelID) return searchHelper(node->left, id);
    return searchHelper(node->right, id);
}

Parcel* ParcelBST::search(string id) {
    TreeNode* result = searchHelper(root, id);
    if (result != nullptr) {
        return result->parcelPtr;
    }
    return nullptr;
}

TreeNode* ParcelBST::findMin(TreeNode* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

TreeNode* ParcelBST::deleteHelper(TreeNode* node, string id) {
    if (node == nullptr) return nullptr;

    if (id < node->parcelID) {
        node->left = deleteHelper(node->left, id);
    } else if (id > node->parcelID) {
        node->right = deleteHelper(node->right, id);
    } else {
        if (node->left == nullptr && node->right == nullptr) {
            delete node;
            return nullptr;
        }
        else if (node->left == nullptr) {
            TreeNode* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            TreeNode* temp = node->left;
            delete node;
            return temp;
        }
        else {
            TreeNode* temp = findMin(node->right);
            node->parcelID = temp->parcelID;
            node->parcelPtr = temp->parcelPtr;
            node->right = deleteHelper(node->right, temp->parcelID);
        }
    }
    return node;
}

bool ParcelBST::remove(string id) {
    if (searchHelper(root, id) == nullptr) {
        cout << "Error: Parcel " << id << " not found in BST." << endl;
        return false;
    }
    root = deleteHelper(root, id);
    return true;
}

void ParcelBST::inorderHelper(TreeNode* node) {
    if (node == nullptr) return;
    inorderHelper(node->left);
    if (node->parcelPtr != nullptr) {
        cout << "ID: " << node->parcelPtr->parcelID
             << " | Name: " << node->parcelPtr->recipientName
             << " | Type: " << node->parcelPtr->parcelType
             << " | Status: " << node->parcelPtr->status << endl;
    }
    inorderHelper(node->right);
}

void ParcelBST::displayAll() {
    if (root == nullptr) {
        cout << "BST is empty." << endl;
        return;
    }
    inorderHelper(root);
}

bool ParcelBST::isEmpty() {
    return root == nullptr;
}

void ParcelBST::runMenu(Parcel* parcelListHead) {
    int subChoice;
    cout << "\n--- Task 5: Parcel Category Organisation ---" << endl;
    cout << "1. Sync all parcels from linked list to BST" << endl;
    cout << "2. Search parcel by ID" << endl;
    cout << "3. Display all parcels in BST (sorted by ID)" << endl;
    cout << "4. Update parcel status via BST" << endl;
    cout << "5. Remove parcel from BST" << endl;
    cout << "Enter choice: ";
    cin >> subChoice;

    if (subChoice == 1) {
        Parcel* curr = parcelListHead;
        int count = 0;
        while (curr != nullptr) {
            if (insert(curr->parcelID, curr)) {
                count++;
            }
            curr = curr->next;
        }
        cout << count << " parcels synced to BST." << endl;
    }
    else if (subChoice == 2) {
        cin.ignore();
        string id;
        cout << "Enter Parcel ID to search: ";
        getline(cin, id);
        if (id.empty()) {
            cout << "Error: Invalid Parcel ID." << endl;
            return;
        }
        Parcel* p = search(id);
        if (p != nullptr) {
            cout << "Found: " << p->parcelID << " | " << p->recipientName
                 << " | " << p->status << endl;
        } else {
            cout << "Parcel not found." << endl;
        }
    }
    else if (subChoice == 3) {
        displayAll();
    }
    else if (subChoice == 4) {
        cin.ignore();
        string id, newStatus;
        cout << "Enter Parcel ID: ";
        getline(cin, id);
        if (id.empty()) {
            cout << "Error: Invalid Parcel ID." << endl;
            return;
        }
        Parcel* p = search(id);
        if (p != nullptr) {
            cout << "Enter new status: ";
            getline(cin, newStatus);
            if (newStatus.empty()) {
                cout << "Error: Status cannot be empty." << endl;
            } else {
                p->status = newStatus;
                cout << "Status updated." << endl;
            }
        } else {
            cout << "Parcel not found." << endl;
        }
    }
    else if (subChoice == 5) {
        cin.ignore();
        string id;
        cout << "Enter Parcel ID to remove: ";
        getline(cin, id);
        if (id.empty()) {
            cout << "Error: Invalid Parcel ID." << endl;
            return;
        }
        remove(id);
    }
}