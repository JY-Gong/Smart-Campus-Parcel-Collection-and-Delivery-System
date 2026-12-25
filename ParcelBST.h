#ifndef PARCELBST_H
#define PARCELBST_H

#include <iostream>
#include <string>
#include "Parcel.h"
using namespace std;

struct TreeNode {
    string parcelID;
    Parcel* parcelPtr;
    TreeNode* left;
    TreeNode* right;

    TreeNode(string id, Parcel* p) {
        parcelID = id;
        parcelPtr = p;
        left = nullptr;
        right = nullptr;
    }
};

class ParcelBST {
private:
    TreeNode* root;

    TreeNode* insertHelper(TreeNode* node, string id, Parcel* p);
    TreeNode* searchHelper(TreeNode* node, string id);
    TreeNode* findMin(TreeNode* node);
    TreeNode* deleteHelper(TreeNode* node, string id);
    void inorderHelper(TreeNode* node);
    void destroyTree(TreeNode* node);

public:
    ParcelBST();
    ~ParcelBST();

    bool insert(string id, Parcel* p);
    Parcel* search(string id);
    bool remove(string id);
    void displayAll();
    bool isEmpty();
    void runMenu(Parcel* parcelListHead);
};

#endif