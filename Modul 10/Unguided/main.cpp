#include "bstree.h"
#include <iostream>

using namespace std;

int main()
{
    // cout << "Hello world!" << endl;
    // address root1 = Nil;
    // insertNode(root1, 1);
    // insertNode(root1, 2);
    // insertNode(root1, 6);
    // insertNode(root1, 4);
    // insertNode(root1, 5);
    // insertNode(root1, 3);
    // insertNode(root1, 6);
    // insertNode(root1, 7);
    // printInorder(root1);

    // cout << "Hello world!" << endl;
    // address root2 = Nil;
    // insertNode(root2, 1);
    // insertNode(root2, 2);
    // insertNode(root2, 6);
    // insertNode(root2, 4);
    // insertNode(root2, 5);
    // insertNode(root2, 3);
    // insertNode(root2, 6);
    // insertNode(root2, 7);
    // printInorder(root2);
    // cout << "\n";
    // cout << "kedalaman : " << hitungKedalaman(root2, 0) << endl;
    // cout << "jumlah node : " << hitungJumlahNode(root2) << endl;
    // cout << "total : " << hitungTotalInfo(root2, 0) << endl;

    address root3 = Nil;
    insertNode(root3, 6);
    insertNode(root3, 4);
    insertNode(root3, 7);
    insertNode(root3, 2);
    insertNode(root3, 5);
    insertNode(root3, 1);
    insertNode(root3, 3);
    cout << "Pre-order  : ";
    printPreorder(root3);
    cout << endl;
    cout << "Post-order : ";
    printPostorder(root3);
    cout << endl;

    return 0;
}