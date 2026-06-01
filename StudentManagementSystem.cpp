#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Student
{
    int id;
    char name[50];
    char branch[30];
    float marks;
};

void addStudent()
{
    Student s;
    ofstream file("students.dat", ios::app | ios::binary);

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    cin.ignore();

    cout << "Enter Name: ";
    cin.getline(s.name, 50);

    cout << "Enter Branch: ";
    cin.getline(s.branch, 30);

    cout << "Enter Marks: ";
    cin >> s.marks;

    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents()
{
    Student s;
    ifstream file("students.dat", ios::binary);

    cout << "\n===== Student Records =====\n";

    while(file.read((char*)&s, sizeof(s)))
    {
        cout << "\nID     : " << s.id;
        cout << "\nName   : " << s.name;
        cout << "\nBranch : " << s.branch;
        cout << "\nMarks  : " << s.marks;
        cout << "\n----------------------";
    }

    file.close();
}

void updateStudent()
{
    int id;
    bool found = false;

    cout << "\nEnter Student ID to Update: ";
    cin >> id;

    fstream file("students.dat", ios::in | ios::out | ios::binary);
    Student s;

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id == id)
        {
            found = true;

            cout << "\nEnter New Name: ";
            cin.ignore();
            cin.getline(s.name, 50);

            cout << "Enter New Branch: ";
            cin.getline(s.branch, 30);

            cout << "Enter New Marks: ";
            cin >> s.marks;

            file.seekp(-sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));

            cout << "\nRecord Updated Successfully!\n";
            break;
        }
    }

    if(!found)
        cout << "\nStudent Not Found!\n";

    file.close();
}

void deleteStudent()
{
    int id;
    bool found = false;

    cout << "\nEnter Student ID to Delete: ";
    cin >> id;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    Student s;

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id == id)
        {
            found = true;
            continue;
        }
        temp.write((char*)&s, sizeof(s));
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if(found)
        cout << "\nRecord Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n\n===== STUDENT MANAGEMENT SYSTEM =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Update Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                updateStudent();
                break;

            case 4:
                deleteStudent();
                break;

            case 5:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while(choice != 5);

    return 0;
}
