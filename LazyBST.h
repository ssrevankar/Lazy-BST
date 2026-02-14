/// @file LazyBST.h
/// @brief Template class that implements a lazy BST
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5

#ifndef LAZYBST_H
#define LAZYBST_H

#include "TreeNode.h"
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <algorithm> 
using namespace std;

template <typename T>
class LazyBST{
    public:
        LazyBST();
        virtual ~LazyBST();
        int size();
        void insert(T data);
        bool contains(T data);
        void remove(T data);
        void printTreeInOrder();
        void printTreePostFix();
        T search(T data);

        // unique to LB-BSTs
        double checkDepthLeft();
        double checkDepthRight();
        bool checkDepthCompare(double leftDepth, double rightDepth);
        void rebuildTree();
        void sortArray(T testarray[], int sizeArray);
        T* createArray(int arraySize);
        int getSize();
        void printTreeToFileInOrder(string fileName);


    private:
        TreeNode<T>* m_root;
        int m_size;
        bool containsHelper(TreeNode<T>* currNode, T data);
        void insertHelper(TreeNode<T>*& currNode, TreeNode<T>* newNode);
        void printIOHelper(TreeNode<T>* currNode);
        void printPostHelper(TreeNode<T>* currNode);
        void findTarget(T key, TreeNode<T>*& target, TreeNode<T>*& parent);
        TreeNode<T>* getSuccessor(TreeNode<T>* child);
        T searchHelper(TreeNode<T>* currNode, T data);

        // unique to LB-BSTs
        double checkDepthHelper(TreeNode<T>* currNode);
        TreeNode<T>* sortArrayHelper(T array[], int low, int high);
        T* createArrayHelper(TreeNode<T>* currNode, T* array);
        void printIOToFileHelper(TreeNode<T>* currNode, string fileName);
};

template <typename T>
LazyBST<T>::LazyBST(){
    m_root = NULL;
    m_size = 0;
}

template <typename T>
LazyBST<T>::~LazyBST(){
    //free memory
}

template <typename T>
int LazyBST<T>::size(){
    return m_size;
}

/*
template <typename T> // ITERATIVE
bool BST<T>::contains(T data){ //no repeated values
    if(m_root == NULL){
        return false;
    }
    if(m_root == data){
        return true;
    }
    bool found = false;
    TreeNode<T>* current = m_root;
    while(!found){
        if(data > current->m_data){
            current = current->m_right;
        }else{
            current = current->m_left;
        }
        if(current == NULL){
            found = false;
            break;
        }
        if(current->m_data == data){
            found = true;
        }
    }
    return found;
}
*/

template <typename T> //RECURSIVE
bool LazyBST<T>::contains(T data){ //no repeated values
    return containsHelper(m_root, data);
}

template <typename T>
bool LazyBST<T>::containsHelper(TreeNode<T>* currNode, T data){
    if(currNode == NULL){
        return false;
    }else if(data < currNode->getData()){
        return containsHelper(currNode->m_left, data);
    }else if(data > currNode->getData()){
        return containsHelper(currNode->m_right, data);
    }else{
        return true;
    }
}

template <typename T>
void LazyBST<T>::insert(T data){
    TreeNode<T>* newNode = new TreeNode<T>(data);
    insertHelper(m_root, newNode);
    ++m_size;
}

template <typename T>
void LazyBST<T>::insertHelper(TreeNode<T>*& currNode, TreeNode<T>* newNode){
    if(currNode == NULL){
        currNode = newNode; //pointer update is happening 
    }else if(newNode->getData() < currNode->getData()){
        insertHelper(currNode->m_left, newNode);
    }else if(newNode->getData() > currNode->getData()){
        insertHelper(currNode->m_right, newNode);
    }
}

template <typename T>
void LazyBST<T>::printTreeInOrder(){
    printIOHelper(m_root);
}

template <typename T>
void LazyBST<T>::printIOHelper(TreeNode<T>* currNode){
    if(currNode != NULL){
        printIOHelper(currNode->m_left);
        // cout << currNode -> getData() << endl;
        currNode->getData().print();
        printIOHelper(currNode -> m_right);
    }
}

template <typename T>
void LazyBST<T>::printTreePostFix(){
    printPostHelper(m_root);
}

template <typename T>
void LazyBST<T>::printPostHelper(TreeNode<T>* currNode){
    if(currNode != NULL){
        printPostHelper(currNode->m_left);
        printPostHelper(currNode->m_right);
        currNode->getData().print();
    }
}

template <typename T>
TreeNode<T>* LazyBST<T>::getSuccessor(TreeNode<T>* child){
    while(child -> m_left != NULL){
        child = child->m_left;
    }
    return child;
}

template <typename T>
void LazyBST<T>::findTarget(T key, TreeNode<T>*& target, TreeNode<T>*& parent){
    while(target != NULL && target->m_data != key){
        parent = target;
        if(key < target -> m_data){
            target = target -> m_left;
        }else{
            target = target -> m_right;
        }
    }
}

template <typename T>
void LazyBST<T>::remove(T data){
    //check if empty
    TreeNode<T>* target = NULL;
    TreeNode<T>* parent = NULL;
    target = m_root;
    findTarget(data, target, parent);
    if(target == NULL){ //value wasn't in the tree, nothing to do
        return;
    }
    //case 1 - check if leaf (including the root)
    if(target->m_left == NULL && target->m_right == NULL){ //no children
        if(target == m_root){
            m_root = NULL;
        }else{ //it's not the root
            if(target == parent->m_left){
                parent->m_left = NULL;
            }else{
                parent->m_right = NULL;
            }
        }
        delete target; //free memory
    }else if(target->m_left != NULL && target->m_right != NULL){ //case 2 - 2 children case
        TreeNode<T>* suc = getSuccessor(target->m_right);
        T value = suc->m_data;
        remove(value);
        target->m_data = value;
        
    }else{ //case 3 - 1 child
        TreeNode<T>* child;
        if(target->m_left != NULL){
            child = target->m_left;
        }else{
            child = target->m_right;
        }
        if(target == m_root){
            m_root = child;
        }else{
            if(target == parent->m_left){
                parent->m_left = child;
            }else{
                parent->m_right = child;
            }
        }
        delete target; //free memory
    }
    --m_size;
}

// unique to LB-BSTs

template <typename T>
double LazyBST<T>::checkDepthLeft() {
    return checkDepthHelper(m_root->m_left) + 1;
}

template <typename T>
double LazyBST<T>::checkDepthRight() {
    return checkDepthHelper(m_root->m_right) + 1;
}

template <typename T>
bool LazyBST<T>::checkDepthCompare(double leftDepth, double rightDepth) {
    if (leftDepth > rightDepth) {
        if ((leftDepth / rightDepth) > 1.5) {
            return true;
        }
    } else if (leftDepth < rightDepth) {
        if ((rightDepth / leftDepth) > 1.5) {
            return true;
        }
    }
    return false;
}

template <typename T>
double LazyBST<T>::checkDepthHelper(TreeNode<T>* currNode) {
    if (currNode == NULL) {
        return 0;
    }
    
    double leftDepth = checkDepthHelper(currNode->m_left);
    double rightDepth = checkDepthHelper(currNode->m_right);

    return max(leftDepth, rightDepth) + 1;

    return false;
}

template <typename T>
T* LazyBST<T>::createArray(int arraySize){
    T* treeArray = new T[arraySize];
    createArrayHelper(m_root, treeArray);

    return treeArray;
}

template <typename T>
T* LazyBST<T>::createArrayHelper(TreeNode<T>* currNode, T* array){
    if(currNode != NULL){
        static int i = 0;
        createArrayHelper(currNode->m_left, array);
        array[i++] = currNode->getData();
        createArrayHelper(currNode->m_right, array);
    }
    return array;


}


template <typename T>
void LazyBST<T>::sortArray(T testarray[], int sizeArray) {
    m_root = sortArrayHelper(testarray, 0, sizeArray - 1);
}

template <typename T>
TreeNode<T>* LazyBST<T>::sortArrayHelper(T array[], int low, int high) {
    if (low > high) {
        return NULL;
    }
    int median = (low + high) / 2;
    TreeNode<T>* newNode = new TreeNode<T>(array[median]);
    newNode->m_left = sortArrayHelper(array, low, median - 1);
    newNode->m_right = sortArrayHelper(array, median + 1, high);
    return newNode;
    
}


template <typename T>
int LazyBST<T>::getSize() {
    return m_size;
}


template <typename T> //RECURSIVE
T LazyBST<T>::search(T data){ //no repeated values
    return searchHelper(m_root, data);
}

template <typename T>
T LazyBST<T>::searchHelper(TreeNode<T>* currNode, T data){
    if(currNode != NULL) {
        if (data == currNode->getData()) {
            // currNode->getData().print();
            return currNode->getData();
        } else if(data < currNode->getData()){
            return searchHelper(currNode->m_left, data);
        } else if(data > currNode->getData()){
            return searchHelper(currNode->m_right, data);
        }
    }
}

template <typename T>
void LazyBST<T>::printTreeToFileInOrder(string fileName){
    printIOToFileHelper(m_root, fileName);
}

template <typename T>
void LazyBST<T>::printIOToFileHelper(TreeNode<T>* currNode, string fileName){
    if(currNode != NULL){
        printIOToFileHelper(currNode->m_left, fileName);
        // cout << currNode -> getData() << endl;
        currNode->getData().printToFile(fileName);
        printIOToFileHelper(currNode -> m_right, fileName);
    }
}



#endif