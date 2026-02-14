/// @file Faculty.h
/// @brief Header file for the Faculty class
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5

#ifndef FACULTY_H
#define FACULTY_H

#include <cstdlib>
#include <string>
#include <iostream>
#include <cstring>
#include <fstream>
// #include <list>

#include "LazyBST.h"

using namespace std;

class Faculty {
    public:
        Faculty();
        Faculty(int facultyID);
        Faculty(int facultyID, string facultyName, string facultyLevel, string facultyDepartment, int numAdvisees, int* facultyAdvisees);
        virtual ~Faculty();
        void addAdvisee(int adviseeID);
        
        void print();
        int getFacultyID();
        int* getFacultyAdvisees();
        int getNumAdvisees();
        void removeAdvisee(int adviseeID);

        // overloaded operators
        bool operator<(Faculty otherFaculty);
        bool operator>(Faculty otherFaculty);
        bool operator==(Faculty otherFaculty);
        bool operator!=(Faculty otherFaculty);

        void printToFile(string fileName);
        
    private:
        int m_facultyID;
        string m_facultyName;
        string m_facultyLevel;
        string m_facultyDepartment;
        int m_numOfAdvisees;
        int* m_facultyAdvisees;
            
};

#endif