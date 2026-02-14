/// @file System.h
/// @brief Header file for the Systemclass
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5

#ifndef SYSTEM_H
#define SYSTEM_H

#include <cstdlib>
#include <string>
#include <iostream>
#include <fstream>



#include "LazyBST.h"
#include "Student.h"
#include "Faculty.h"

using namespace std;

class System {
    public:
        System();
        virtual ~System();
        void printStudents();
        void printFaculty();
        void addStudent(int studentID, string studentName, string studentLevel, string studentMajor, double studentGPA, int studentAdvisorID);
        void addFaculty(int facultyID, string facultyName, string facultyLevel, string facultyDepartment, int numFacultyAdvisees, int* facultyAdviseesID);
        void displayMenu();
        int selectMenu();
        void displayStudent(int studentID);
        void displayFaculty(int facultyID);
        void deleteStudent(int studentID);
        void deleteFaculty(int facultyID);

        void rebuildStudents();
        void rebuildFaculty();

        void changeStudentAdvisor(int studentID);

        int userInput;

        
    private:
        // LazyBST<Student> *studentRecords = new LazyBST<Student>; // tree of students
        LazyBST<Student> studentRecords;
        LazyBST<Faculty> facultyRecords;
        // LazyBST<Faculty> *facultyRecords = new LazyBST<Faculty>; // tree of faculty
            
};

#endif