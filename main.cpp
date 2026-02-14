/// @file main.cpp
/// @brief Contains main method
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5

#include "TreeNode.h"
#include "LazyBST.h"
#include "System.h"
#include "Student.h"
#include "Faculty.h"

#include <iostream>
using namespace std;

int main () {
    
    // TESTING REBALANCING BST WITH A TREE OF INTEGERS
    // LazyBST<int> tree;

    // tree.insert(6);
    // tree.insert(4);
    // tree.insert(7);
    // tree.insert(8);
    // tree.insert(9);
    // tree.insert(10);


    // if difference between depth of left subtree and depth of right subtree is greater than factor of 1.5, move tree nodes to array in order, then rebalance in new tree
    // if (tree.checkDepthCompare(tree.checkDepthLeft(), tree.checkDepthRight()) == true) {
    //     int arraySize = tree.getSize();
   
    //     int* newArray = tree.createArray(arraySize);

    //     LazyBST<int> newTree;

    //     newTree.sortArray(newArray, tree.getSize());

    //     newTree.printTreePostFix();
    // }

    System system;

    system.addStudent(1, "Peter", "Sophomore", "Data Science", 3.5, 123);
    system.addStudent(500, "Daisy", "Senior", "Musical Theatre", 4.0, 456);
    system.addStudent(200, "Saniya", "Junior", "Graphic Design", 4.5, 456);

 
    int* facultyAdviseesIDBob = new int[2] {1, 500};

  
    
    system.addFaculty(123, "Bob", "Lecturer", "Math", 2, facultyAdviseesIDBob);


    system.selectMenu();



    // tree.sortArray(newArray);
    // tree.printTreePostFix();


   
    // tree.printTreePostFix();



    return 0;
    
}