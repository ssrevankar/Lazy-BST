/// @file Student.cpp
/// @brief Contains variables and methods of Student object
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5


#include "Student.h"

using namespace std; 

Student::Student() {
    m_studentID = 0;
    m_studentName = "";
    m_studentLevel = "";
    m_studentMajor = "";
    m_studentGPA = 0;
    m_studentAdvisorID = 0;
}

Student::Student(int studentID) {
    m_studentID = studentID;
    m_studentName = "";
    m_studentLevel = "";
    m_studentMajor = "";
    m_studentGPA = 0;
    m_studentAdvisorID = 0;
}

Student::Student(int studentID, string studentName, string studentLevel, string studentMajor, double studentGPA, int studentAdvisorID) {
    m_studentID = studentID;
    m_studentName = studentName;
    m_studentLevel = studentLevel;
    m_studentMajor = studentMajor;
    m_studentGPA = studentGPA;
    m_studentAdvisorID = studentAdvisorID;
}

Student::~Student() {
    string del = "deleted";
}

void Student::print() {
    cout << "The student's ID is " << m_studentID << endl;
    cout << "The student's name is " << m_studentName << endl;
    cout << "The student's grade level is " << m_studentLevel << endl;
    cout << "The student's major is " << m_studentMajor << endl;
    cout << "The student's GPA is " << m_studentGPA << endl;
    if (m_studentAdvisorID != 0) {
        cout << "The student's advisor's ID is " << m_studentAdvisorID << endl;
    } else {
        cout << "The student does not have an advisor. Choose 9 on the menu to set their advisor." << endl;
    }
    
}

void Student::printToFile(string fileName) {
    ofstream outputFile;
    outputFile.open(fileName, ios_base::app);
    outputFile << "The student's ID is " << m_studentID << endl;
    outputFile << "The student's name is " << m_studentName << endl;
    outputFile << "The student's grade level is " << m_studentLevel << endl;
    outputFile << "The student's major is " << m_studentMajor << endl;
    outputFile << "The student's GPA is " << m_studentGPA << endl;
    if (m_studentAdvisorID != 0) {
        outputFile << "The student's advisor's ID is " << m_studentAdvisorID << endl;
    } else {
        outputFile << "The student does not have an advisor. Choose 9 on the menu to set their advisor." << endl;
    }

    outputFile.close();
}

int Student::getStudentID() {
    return m_studentID;
}

int Student::getAdvisorID() {
    return m_studentAdvisorID;
}

void Student::changeAdvisorID(int newAdvisorID) {
    m_studentAdvisorID = newAdvisorID;
}

// overloaded < operator
bool Student::operator<(Student otherStudent) {
    if(m_studentID < otherStudent.getStudentID()) {
        return true;
    }    
    return false;
}

// overloaded > operator
bool Student::operator>(Student otherStudent) {
    if(m_studentID > otherStudent.getStudentID()) {
        return true;
    }    
    return false;
}

// overloaded == operator
bool Student::operator==(Student otherStudent) {
    if(m_studentID == otherStudent.getStudentID()) {
        return true;
    }    
    return false;
}

// overloaded != operator
bool Student::operator!=(Student otherStudent) {
    if(m_studentID != otherStudent.getStudentID()) {
        return true;
    }    
    return false;
}