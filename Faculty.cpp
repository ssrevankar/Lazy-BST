/// @file Faculty.cpp
/// @brief Contains variables and methods of Faculty object
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5


#include "Faculty.h"

using namespace std;

Faculty::Faculty() {
    m_facultyID = 0;
    m_facultyName = "";
    m_facultyLevel = "";
    m_facultyDepartment = "";
    m_numOfAdvisees = 0;
    m_facultyAdvisees = new int [m_numOfAdvisees]; // linked list of advisees' IDs
}

Faculty::Faculty(int facultyID) {
    m_facultyID = facultyID;
    m_facultyName = "";
    m_facultyLevel = "";
    m_facultyDepartment = "";
    m_numOfAdvisees = 0;
}

Faculty::Faculty(int facultyID, string facultyName, string facultyLevel, string facultyDepartment, int numAdvisees, int* facultyAdvisees) {
    m_facultyID = facultyID;
    m_facultyName = facultyName;
    m_facultyLevel = facultyLevel;
    m_facultyDepartment = facultyDepartment;
    m_numOfAdvisees = numAdvisees;

    m_facultyAdvisees = new int [m_numOfAdvisees]; // linked list of advisees' IDs
    
    // for (int i = 0; i < numAdvisees; i++) {
    //     cout << facultyAdvisees[i];
    // }
    for (int i = 0; i < m_numOfAdvisees; i++) {
        m_facultyAdvisees[i] = facultyAdvisees[i];
    }
}

Faculty::~Faculty() {
    string del = "deleted";
}

void Faculty::addAdvisee(int adviseeID) {
    // m_facultyAdvisees.push_back(adviseeID);
    // m_numOfAdvisees++;
    m_numOfAdvisees++;
    int* newFacultyAdvisees = new int[m_numOfAdvisees];
    
    memcpy(newFacultyAdvisees, m_facultyAdvisees, m_numOfAdvisees * sizeof(int));

    delete [] m_facultyAdvisees;

    newFacultyAdvisees[m_numOfAdvisees-1] = adviseeID;
    m_facultyAdvisees = newFacultyAdvisees;

}

void Faculty::print() {
    cout << "The faculty member's ID is " << m_facultyID << endl;
    cout << "The faculty member's name is " << m_facultyName << endl;
    cout << "The faculty member's level is " << m_facultyLevel << endl;
    cout << "The faculty member's department is " << m_facultyDepartment << endl;
    
    cout << "The faculty members' advisees' IDs are ";
    for (int i = 0; i < m_numOfAdvisees; i++) {
        cout << "Advisee #" << (i + 1) << "'s ID: " << m_facultyAdvisees[i] << endl;
    }
    
}

void Faculty::printToFile(string fileName) {
    ofstream outputFile;
    outputFile.open(fileName, ios_base::app);

    outputFile << "The faculty member's ID is " << m_facultyID << endl;
    outputFile << "The faculty member's name is " << m_facultyName << endl;
    outputFile << "The faculty member's level is " << m_facultyLevel << endl;
    outputFile << "The faculty member's department is " << m_facultyDepartment << endl;
    
    outputFile << "The faculty members' advisees' IDs are ";
    for (int i = 0; i < m_numOfAdvisees; i++) {
        outputFile << "Advisee #" << (i + 1) << "'s ID: " << m_facultyAdvisees[i] << endl;
    }

    outputFile.close();

}

int Faculty::getFacultyID() {
    return m_facultyID;
}

int* Faculty::getFacultyAdvisees() {
    return m_facultyAdvisees;
}

int Faculty::getNumAdvisees() {
    return m_numOfAdvisees;
}




void Faculty::removeAdvisee(int adviseeID) {
    // list<int>::iterator itr = m_facultyAdvisees.begin();
    // bool isFound = false;
    // while (isFound == false) {
    //     if (itr == adviseeID) {
    //         m_facultyAdvisees.erase(itr)
    //         isFound = true;
    //     } else {
    //         advance(it, 1);
    //     }
    // }
    // list<int> tempFacultyAdvisees; 
    // bool isFound = false;
    // while (isFound == false) {
    //     int tempAdviseeID = m_facultyAdvisees.front();
    //     if (tempAdviseeID == adviseeID) {
    //         m_facultyAdvisees.pop_front();
    //         isFound = true;
    //     } else {
    //         tempFacultyAdvisees.push_back(adviseeID);
    //     }
    // }
    // while (!tempFacultyAdvisees.empty()) {
    //     m_facultyAdvisees.push_back(tempFacultyAdvisees.front());
    //     tempFacultyAdvisees.pop_front();
    // }
    // // delete tempFacultyAdvisees;

    for (int i = 0; i < m_numOfAdvisees; i++) {
        if (m_facultyAdvisees[i] == adviseeID) {
            m_facultyAdvisees[i] = -1;
        }
    }
    m_numOfAdvisees--;
}


// overloaded < operator
bool Faculty::operator<(Faculty otherFaculty) {
    if(m_facultyID < otherFaculty.getFacultyID()) {
        return true;
    }    
    return false;
}

// overloaded > operator
bool Faculty::operator>(Faculty otherFaculty) {
    if(m_facultyID > otherFaculty.getFacultyID()) {
        return true;
    }    
    return false;
}

// overloaded == operator
bool Faculty::operator==(Faculty otherFaculty) {
    if(m_facultyID == otherFaculty.getFacultyID()) {
        return true;
    }    
    return false;
}

// overloaded != operator
bool Faculty::operator!=(Faculty otherFaculty) {
    if(m_facultyID != otherFaculty.getFacultyID()) {
        return true;
    }    
    return false;
}