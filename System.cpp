/// @file System.cpp
/// @brief Contains the database system that contains faculty and student tables in memory and presents a menu for user to manipulate the database.
/// @author Lisa Hisamura hisamura@chapman.edu
/// CPSC350-01 PA5


#include "System.h"

using namespace std; 

System::System() {
    userInput = 0;
}

System::~System() {
    string del = "deleted";
}

void System::addStudent(int studentID, string studentName, string studentLevel, string studentMajor, double studentGPA, int studentAdvisorID) {
    Student newStudent (studentID, studentName, studentLevel, studentMajor, studentGPA, studentAdvisorID);
    studentRecords.insert(newStudent);
    // rebuildStudents();
}

void System::addFaculty(int facultyID, string facultyName, string facultyLevel, string facultyDepartment, int numFacultyAdvisees, int* facultyAdviseesID) {
    Faculty newFaculty (facultyID, facultyName, facultyLevel, facultyDepartment, numFacultyAdvisees, facultyAdviseesID);


    for (int i = 0; i < numFacultyAdvisees; i++) {

        Student *tempStudent = new Student(facultyAdviseesID[i]);

    
        Student newStudent = studentRecords.search(*tempStudent);
     
        studentRecords.remove(studentRecords.search(*tempStudent));

        newStudent.changeAdvisorID(facultyID);

        studentRecords.insert(newStudent);

    
        delete tempStudent;
    }


    facultyRecords.insert(newFaculty);


    // rebuildFaculty();
}

void System::printStudents() {
    studentRecords.printTreeInOrder();
}

void System::printFaculty() {
    facultyRecords.printTreeInOrder();
}

void System::displayStudent(int studentID) {
    Student *tempStudent = new Student(studentID);
    if ((studentRecords.contains(*tempStudent)) == true) {
        studentRecords.search(*tempStudent).print();
    } else {
        cout << "Could not find a student with given student ID." << endl;
    }
    delete tempStudent;
}

void System::displayFaculty(int facultyID) {
    Faculty *tempFaculty = new Faculty(facultyID);
    if ((facultyRecords.contains(*tempFaculty)) == true) {
        facultyRecords.search(*tempFaculty).print();
    } else {
        cout << "Could not find a faculty member with given faculty ID." << endl;
    }
    delete tempFaculty;
}

void System::deleteStudent(int studentID) {
    // TODO: delete student associated with id
    // TODO: find their advisor and remove student's id from their list of advisees
    Student *tempStudent = new Student(studentID);
    if ((studentRecords.contains(*tempStudent)) == true) {
        int tempAdvisorID = studentRecords.search(*tempStudent).getAdvisorID();
        Faculty *tempFaculty = new Faculty(tempAdvisorID);
        facultyRecords.search(*tempFaculty).removeAdvisee(studentID); // returns the faculty
        studentRecords.remove(studentRecords.search(*tempStudent));
    } else {
        cout << "Could not find a student with given student ID." << endl;
    }

    delete tempStudent;

    // rebuildStudents();
}

void System::deleteFaculty(int facultyID) {
    // TODO: delete faculty member associated with id
    // TODO: go thru each student in list of advisees and change their advisor
    
    Faculty *tempFaculty = new Faculty(facultyID);
    if ((facultyRecords.contains(*tempFaculty)) == true) {
        
        int tempNumOfAdvisees = facultyRecords.search(*tempFaculty).getNumAdvisees();
        // int* tempfacultyAdviseesID = facultyRecords.search(*tempFaculty).getFacultyAdvisees();
        
        // for (int i = 0; i < tempNumOfAdvisees; i++) {
        //     facultyRecords.search(*tempFaculty).getFacultyAdvisees()[i] = tempfacultyAdviseesID[i];
        // }

        // TODO: Right now it's printing each student in the advisee list. Need to access each student and change their advisor
        int newAdvisorID;
        for (int i = 0; i < tempNumOfAdvisees; i++) {
             Student *tempStudent = new Student(facultyRecords.search(*tempFaculty).getFacultyAdvisees()[i]);
            if ((studentRecords.contains(*tempStudent)) == true) {
                cout << "What is the advisor ID of the new advisor you want to assign the student to?" << endl;
                cin >> newAdvisorID;
                
                Faculty *tempFaculty = new Faculty(newAdvisorID);
                if ((facultyRecords.contains(*tempFaculty)) == true) {
                    studentRecords.search(*tempStudent).changeAdvisorID(newAdvisorID);
                    facultyRecords.search(*tempFaculty).addAdvisee(facultyRecords.search(*tempFaculty).getFacultyAdvisees()[i]);
                } else {
                    cout << "Could not find a faculty member with given faculty ID." << endl;
                }
                delete tempFaculty;
                
                
            } else {
                cout << "Could not find a student with given student ID." << endl;
            }
            delete tempStudent;
        }
        facultyRecords.remove(facultyRecords.search(*tempFaculty));
        
        // rebuildFaculty();
    } else {
        cout << "Could not find a student with given student ID." << endl;
    }
}

void System::changeStudentAdvisor(int studentID) {
    Student *tempStudent = new Student(studentID);
    int newAdvisorID;
    int oldAdvisorID;
    if ((studentRecords.contains(*tempStudent)) == true) {
        cout << "What is the faculty ID of the new advisor you would like the student to have?" << endl;
        cin >> newAdvisorID;
        // changing student's advisor to new advisor ID
        Student newStudent = studentRecords.search(*tempStudent);
        oldAdvisorID = studentRecords.search(*tempStudent).getAdvisorID();
        studentRecords.remove(studentRecords.search(*tempStudent));
        newStudent.changeAdvisorID(newAdvisorID);
        studentRecords.insert(newStudent);

        // removing student id from old advisor's array
        if (oldAdvisorID != 0) {
            Faculty *tempOldFaculty = new Faculty(oldAdvisorID);
            Faculty oldFaculty = facultyRecords.search(*tempOldFaculty);
            facultyRecords.remove(facultyRecords.search(*tempOldFaculty));
            oldFaculty.removeAdvisee(studentID);
            facultyRecords.insert(oldFaculty);
            delete tempOldFaculty;
        }
        

        // add student id to new advisor's array
        Faculty *tempNewFaculty = new Faculty(newAdvisorID);
        Faculty newFaculty = facultyRecords.search(*tempNewFaculty);
        facultyRecords.remove(facultyRecords.search(*tempNewFaculty));
        newFaculty.addAdvisee(studentID);
        facultyRecords.insert(newFaculty);
        delete tempNewFaculty;

    } else {
        cout << "Could not find a student with given student ID." << endl;
    }
    delete tempStudent;
}



void System::rebuildStudents() {
    // if difference between depth of left subtree and depth of right subtree is greater than factor of 1.5, move tree nodes to array in order, then rebalance in new tree
    if (studentRecords.checkDepthCompare(studentRecords.checkDepthLeft(), studentRecords.checkDepthRight()) == true) {
        cout << "checking left and right" << endl;
        cout << studentRecords.checkDepthLeft() << endl;
        cout << studentRecords.checkDepthRight() << endl;
        int arraySize = studentRecords.getSize();
   
        Student* newArray = studentRecords.createArray(arraySize);

        // studentRecords.sortArray(newArray, studentRecords.getSize());

        // studentRecords.printTreePostFix();

    }
}

void System::rebuildFaculty() {
    // if difference between depth of left subtree and depth of right subtree is greater than factor of 1.5, move tree nodes to array in order, then rebalance in new tree
    if (facultyRecords.checkDepthCompare(facultyRecords.checkDepthLeft(), facultyRecords.checkDepthRight()) == true) {
        
        int arraySize = facultyRecords.getSize();
   
        Faculty* newArray = facultyRecords.createArray(arraySize);

        facultyRecords.sortArray(newArray, facultyRecords.getSize());

        // studentRecords.printTreePostFix();

    }    
}


void System::displayMenu() {
    cout << "1.	Print all students and their information (sorted by ascending id #)." << endl;
    cout << "2.	Print all faculty and their information (sorted by ascending id #)" << endl;
    cout << "3.	Find and display student information given the student id" << endl;
    cout << "4.	Find and display faculty information given the faculty id" << endl;
    cout << "5.	Add a new student" << endl;
    cout << "6.	Delete a student given the id" << endl;
    cout << "7.	Add a new faculty member" << endl;
    cout << "8.	Delete a faculty member given the id." << endl;
    cout << "9.	Change a student’s advisor given the student id and the new faculty id." << endl;
    cout << "10. Remove an advisee from a faculty member given the ids" << endl;
    cout << "11. Exit" << endl;
}

int System::selectMenu() {
    int studentIDInput;
    int facultyIDInput;
    string studentNameInput;
    string studentLevelInput;
    string studentMajorInput;
    double studentGPAInput;
    int studentAdvisorIDInput;

    string facultyNameInput;
    string facultyLevelInput;
    string facultyDepartmentInput;
    // int facultyAdviseeIDInput;
    int numFacultyAdviseesInput;

    int tempFacultyAdviseesIDInput;


    string confirmationInput;

    while (userInput != 11) {
        displayMenu();
        cin >> userInput;
        if (userInput == 1) {
            printStudents();

        } else if (userInput == 2) {
            printFaculty();

        } else if (userInput == 3) {
            cout << "What is the student ID of the student you would like to display?" << endl;
            cin >> studentIDInput;
            displayStudent(studentIDInput);

        } else if (userInput == 4) {
            cout << "What is the faculty ID of the faculty member you would like to display?" << endl;
            cin >> facultyIDInput;
            displayFaculty(facultyIDInput);

        } else if (userInput == 5) {
            cout << "What is the student ID of the student you would like to add to the records?" << endl;
            cin >> studentIDInput;
            cout << "What is their name?" << endl;
            cin >> studentNameInput;
            cout << "What is their grade level? " << endl;
            cin >> studentLevelInput;
            cout << "What is their major? " << endl;
            cin >> studentMajorInput;
            cout << "What is their GPA?" << endl;
            cin >> studentGPAInput;
            cout << "What is their advisor's ID? If still unknown, print 0" << endl;
            cin >> studentAdvisorIDInput;
            if (studentAdvisorIDInput != 0) {
                Faculty *tempFaculty = new Faculty(studentAdvisorIDInput);
                if (facultyRecords.contains(*tempFaculty)) {
                    addStudent(studentIDInput, studentNameInput, studentLevelInput, studentMajorInput, studentGPAInput, studentAdvisorIDInput);
                    delete tempFaculty;
                    continue;
                } else {
                    cout << "Could not find a faculty member with given faculty ID." << endl;
                    break;
                }
            } else {
                addStudent(studentIDInput, studentNameInput, studentLevelInput, studentMajorInput, studentGPAInput, studentAdvisorIDInput);
            }
            
            
            
        } else if (userInput == 6) {
            cout << "What is the student ID of the student you would like to delete?" << endl;
            cin >> studentIDInput;
            cout << "Are you sure you want to delete this student? Type Yes to continue, No to stop." << endl;
            cin >> confirmationInput;
            if (confirmationInput == "Yes" || confirmationInput == "yes") {
                deleteStudent(studentIDInput);
                continue;
            }
            else if (confirmationInput == "No") {
                break;
            }

        } else if (userInput == 7) {
            Faculty newFaculty = Faculty();
            cout << "What is the faculty ID of the faculty member you would like to add to the records?" << endl;
            cin >> facultyIDInput;
            cout << "What is their name?" << endl;
            cin >> facultyNameInput;
            cout << "What is their faculty level?" << endl;
            cin >> facultyLevelInput;
            cout << "What is their department?" << endl;
            cin >> facultyDepartmentInput;
            cout << "How many advisees does the faculty member have?" << endl;
            cin >> numFacultyAdviseesInput;
            int* facultyAdviseesIDInput = new int[numFacultyAdviseesInput];
            for (int i = 0; i < numFacultyAdviseesInput; i++) {
                cout << "What is advisee #" << (i + 1) << "'s ID?" << endl;
                cin >> tempFacultyAdviseesIDInput;
                
                // TODO: search and see if that student exists
                Student *tempStudent = new Student(tempFacultyAdviseesIDInput);
                if ((studentRecords.contains(*tempStudent)) == true) {
                    facultyAdviseesIDInput[i] = tempFacultyAdviseesIDInput;
                } else {
                    cout << "Could not find a student with given student ID." << endl;
                    break;
                }
                delete tempStudent;
            }


            addFaculty(facultyIDInput, facultyNameInput, facultyLevelInput, facultyDepartmentInput, numFacultyAdviseesInput, facultyAdviseesIDInput);
            continue;
            // TODO: need to create temporary list to add advisees' IDs, then add each id to actual list in advisor object
       
        } else if (userInput == 8) {
            cout << "What is the faculty ID of the faculty member you would like to delete?" << endl;
            cin >> facultyIDInput;
            cout << "Are you sure you want to delete this faculty member? Type Yes to continue, No to stop." << endl;
            cin >> confirmationInput;
            if (confirmationInput == "Yes" || confirmationInput == "yes") {
                // TODO: delete faculty member associated with id
                // TODO: go thru each student in list of advisees and change their advisor
               
                deleteFaculty(facultyIDInput);
                continue;
            }
            else if (confirmationInput == "No") {
                break;
            }


        
        } else if (userInput == 9) {
            // Change student's advisor given student ID and new faculty ID
            cout << "What is the student ID of the student you would like to change their advisor?" << endl;
            cin >> studentIDInput;
            changeStudentAdvisor(studentIDInput);

        } else if (userInput == 10) {
            // same thing as 9
            cout << "What is the student ID of the student you would like to remove as an advisee?" << endl;
            cin >> studentIDInput;
            changeStudentAdvisor(studentIDInput);

        } else {
            break;
        }  
        
    }
    cout << "What is the name of the external file?" << endl;
        string outputFileName;
        cin >> outputFileName;
        studentRecords.printTreeToFileInOrder(outputFileName);
        facultyRecords.printTreeToFileInOrder(outputFileName);

}