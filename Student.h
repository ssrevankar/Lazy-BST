/// @file Student.h
/// @brief Header file for the Student class
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5

#ifndef STUDENT_H
#define STUDENT_H

#include <cstdlib>
#include <string>
#include <iostream>
#include <fstream>

#include "LazyBST.h"

using namespace std;

class Student {
    public:
        Student();
        Student(int studentID);
        Student(int studentID, string studentName, string studentLevel, string studentMajor, double studentGPA, int studentAdvisorID);
        virtual ~Student();

        void print();
        void printToFile(string fileName);
        int getStudentID();

        // overloaded operators
        bool operator<(Student otherStudent);
        bool operator>(Student otherStudent);
        bool operator==(Student otherStudent);
        bool operator!=(Student otherStudent);

        int getAdvisorID();
        void changeAdvisorID(int newAdvisorID);
        
    private:
        int m_studentID;
        string m_studentName;
        string m_studentLevel;
        string m_studentMajor;
        double m_studentGPA;
        int m_studentAdvisorID;
            
};

#endif

