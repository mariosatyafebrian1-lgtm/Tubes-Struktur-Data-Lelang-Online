#include <iostream>
#include "BST.h"

using namespace std;

static void destroyBSTNode(adrBST P) {
    if (P != nullptr) {
        destroyBSTNode(P->left);
        destroyBSTNode(P->right);
        delete P;
    }
}

void createBST(BST &T){
    destroyBSTNode(T.root);
    T.root = nullptr;
}

void destroyBST(BST &T) {
    destroyBSTNode(T.root);
    T.root = nullptr;
}

bool isEmpty(BST T){
    return T.root == nullptr;
}
adrBST createNodeBST(adrRelasi R){
    adrBST P;
    if (R == nullptr){
        return nullptr;
    }
    P = new elmBST;
    P->key = R->info.nominal;
    P->bid = R;
    P->left = nullptr;
    P->right = nullptr;

    return P;
}
void insertBST(BST &T, adrRelasi R){
    adrBST P = createNodeBST(R);
    adrBST Q, Parent;

    if (P != nullptr){
        if (isEmpty(T)){
            T.root = P;
        }else{
            Q = T.root;
            Parent = nullptr;

            while (Q != nullptr){
                Parent = Q;
                if (P->key < Q->key){
                    Q = Q->left;
                }else{
                    Q = Q->right;
                }
            }
            if (P->key < Parent->key){
                Parent->left = P;
            }else{
                Parent->right = P;
            }
        }
    }
}

adrBST searchBST(BST T, long long key){
    adrBST P = T.root;

    while (P != nullptr && P->key != key){
        if (key < P->key){
            P = P->left;
        }else{
            P = P->right;
        }
    }
    return P;
}

adrBST deleteNodeBST(adrBST P, long long key, adrRelasi R) {
    if (P == nullptr) {
        return nullptr;
    }

    if (key < P->key) {
        P->left = deleteNodeBST(P->left, key, R);
    } else if (key > P->key) {
        P->right = deleteNodeBST(P->right, key, R);
    } else {
        if (P->bid != R) {
            P->right = deleteNodeBST(P->right, key, R);
        } else {
            if (P->left == nullptr && P->right == nullptr) {
                delete P;
                return nullptr;
            } else if (P->left == nullptr) {
                adrBST temp = P->right;
                delete P;
                return temp;
            } else if (P->right == nullptr) {
                adrBST temp = P->left;
                delete P;
                return temp;
            } else {
                adrBST successor = findMin(P->right);

                P->key = successor->key;
                P->bid = successor->bid;

                P->right = deleteNodeBST(P->right, successor->key, successor->bid
                );
            }
        }
    }

    return P;
}

void deleteBST(BST &T, long long key, adrRelasi R){
    T.root = deleteNodeBST(T.root, key, R);
}

adrBST findMax(adrBST P){
    if (P == nullptr){
        return nullptr;
    }
    while (P->right != nullptr){
        P = P->right;
    }
    return P;
}

adrBST findMin(adrBST P){
    if (P == nullptr){
        return nullptr;
    }
    while (P->left != nullptr){
        P = P->left;
    }
    return P;
}

adrBST findMaxBidByBarang(adrBST P, adrBarang B) {
    if (P == nullptr) {
        return nullptr;
    }

    adrBST hasil = findMaxBidByBarang(P->right, B);
    if (hasil != nullptr) {
        return hasil;
    }

    if (P->bid != nullptr && P->bid->barang == B) {
        return P;
    }

    return findMaxBidByBarang(P->left, B);
}

void preOrder(adrBST P){
    if (P != nullptr){
        cout << P->key << " ";
        preOrder(P->left);
        preOrder(P->right);
    }
}

void inOrder(adrBST P){
    if (P != nullptr){
        inOrder(P->left);
        cout << P->key << " ";
        inOrder(P->right);
    }
}

void postOrder(adrBST P){
    if (P != nullptr){
        postOrder(P->left);
        postOrder(P->right);
        cout << P->key << " ";
    }
}

void displayDescending(adrBST P, adrBarang B){
    if (P != nullptr){
        displayDescending(P->right, B);
        if (P->bid != nullptr && P->bid->barang == B && P->bid->peserta != nullptr){
            cout << "ID Bid       : " << P->bid->info.IDBid << endl;
            cout << "Peserta      : " << P->bid->peserta->info.nama << endl;
            cout << "Nominal Bid  : Rp" << P->key << endl;
            cout << "Urutan Waktu : " << P->bid->info.urutanWaktu << endl;
            cout << "-----------------------------" << endl;
        }
        displayDescending(P->left,B);
    }
}

int countNode(adrBST P){
    if (P == nullptr){
        return 0;
    }
    return 1 + countNode(P->left) + countNode(P->right);
}

int heightBST(adrBST P){
    if (P == nullptr){
        return 0;
    }
    int tinggiKiri = heightBST(P->left);
    int tinggiKanan = heightBST(P->right);

    if (tinggiKiri > tinggiKanan){
        return tinggiKiri + 1;
    }else{
        return tinggiKanan + 1;
    }
}

void deleteBidsByBarang(BST &T, adrBarang B){
    T.root = deleteBidsByBarangNode(T.root, B);
}


adrBST deleteBidsByBarangNode(adrBST P, adrBarang B) {
    if (P == nullptr) {
        return nullptr;
    }

    P->left = deleteBidsByBarangNode(P->left, B);
    P->right = deleteBidsByBarangNode(P->right, B);

    if (P->bid != nullptr && P->bid->barang == B) {
        if (P->left == nullptr && P->right == nullptr) {
            delete P;
            return nullptr;
        } else if (P->left == nullptr) {
            adrBST temp = P->right;
            delete P;
            return temp;
        } else if (P->right == nullptr) {
            adrBST temp = P->left;
            delete P;
            return temp;
        } else {
            adrBST successor = findMin(P->right);

            P->key = successor->key;
            P->bid = successor->bid;

            P->right = deleteNodeBST(P->right, successor->key, successor->bid);
        }
    }
    return P;
}
