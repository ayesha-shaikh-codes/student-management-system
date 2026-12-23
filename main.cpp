#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>

using namespace std;

#define MAX 50
#define TOTAL_MARKS 100

// Structure definition
struct Student
{
    string name;
    int roll;
    float marks;
    float percentage;
};

// Login system

// Login system
int login()
{
    string user, pass;
    string savedUser, savedPass;

    ifstream file("credentials.txt");

    if (!file)
    {
        cout << "Login configuration file not found.\n";
        return 0;
    }

    file >> savedUser >> savedPass;
    file.close();

    cout << "Username: ";
    cin >> user;

    cout << "Password: ";
    cin >> pass;

    if (user == savedUser && pass == savedPass)
        return 1;
    else
        return 0;
}

// Load students from file
void loadStudents(vector<Student>& s)
{
    ifstream file("student.txt");

    if (!file)
        return;

    Student temp;

    while (file >> quoted(temp.name)
                >> temp.roll
                >> temp.marks
                >> temp.percentage)
    {
        if (s.size() < MAX)
            s.push_back(temp);
    }

    file.close();
}

// Add students
void addStudents(vector<Student>& s)
{
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of students.\n";
        return;
    }

    if (s.size() + n > MAX)
    {
        cout << "Maximum allowed is " << MAX << endl;
        return;
    }

    for (int i = 0; i < n; i++)
    {
        Student temp;

        cout << "\nEnter details of student "
             << s.size() + 1 << endl;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Name: ";
        getline(cin, temp.name);

        cout << "Enter Roll No: ";
        cin >> temp.roll;

        cout << "Enter Marks: ";
        cin >> temp.marks;

        temp.percentage =
            (temp.marks / TOTAL_MARKS) * 100;

        s.push_back(temp);
    }
}

// Display students
void displayStudents(const vector<Student>& s)
{
    if (s.empty())
    {
        cout << "No student to display.\n";
        return;
    }

    cout << "\n--- Student Details ---\n";

    for (int i = 0; i < s.size(); i++)
    {
        cout << "\nName       : " << s[i].name;
        cout << "\nRoll No    : " << s[i].roll;
        cout << "\nMarks      : " << fixed
             << setprecision(2) << s[i].marks;
        cout << "\nPercentage : " << s[i].percentage
             << "%\n";
    }
}

// Search student
void searchStudents(const vector<Student>& s)
{
    int searchroll;
    bool found = false;

    if (s.empty())
    {
        cout << "No student to search.\n";
        return;
    }

    cout << "Enter Roll No to search: ";
    cin >> searchroll;

    for (int i = 0; i < s.size(); i++)
    {
        if (s[i].roll == searchroll)
        {
            cout << "\n===== Student Found =====\n";
            cout << "Name       : " << s[i].name << endl;
            cout << "Roll No    : " << s[i].roll << endl;
            cout << "Marks      : " << s[i].marks << endl;
            cout << "Percentage : " << s[i].percentage << "%\n";

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Student with roll no "
             << searchroll << " not found.\n";
    }
}

// Update student marks
void updateStudents(vector<Student>& s)
{
    int roll;
    float newmarks;
    bool found = false;

    if (s.empty())
    {
        cout << "No student available to update.\n";
        return;
    }

    cout << "Enter roll no to update marks: ";
    cin >> roll;

    for (int i = 0; i < s.size(); i++)
    {
        if (s[i].roll == roll)
        {
            cout << "Student Name: " << s[i].name;
            cout << "\nCurrent Marks: " << s[i].marks << endl;

            cout << "Enter new marks: ";
            cin >> newmarks;

            s[i].marks = newmarks;

            s[i].percentage =
                (newmarks / TOTAL_MARKS) * 100;

            cout << "Marks updated successfully!\n";

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Student with roll no "
             << roll << " not found.\n";
    }
}

// Delete student
void deleteStudents(vector<Student>& s)
{
    int roll;
    bool found = false;

    if (s.empty())
    {
        cout << "No student details to delete.\n";
        return;
    }

    cout << "Enter roll no to delete: ";
    cin >> roll;

    for (int i = 0; i < s.size(); i++)
    {
        if (s[i].roll == roll)
        {
            s.erase(s.begin() + i);

            cout << "Student deleted successfully!\n";

            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Student with roll no "
             << roll << " not found.\n";
    }
}

// Save students to file
void saveStudents(const vector<Student>& s)
{
    ofstream file("student.txt");

    if (!file)
    {
        cout << "Unable to save student records.\n";
        return;
    }

    for (int i = 0; i < s.size(); i++)
    {
        file << quoted(s[i].name) << " "
             << s[i].roll << " "
             << s[i].marks << " "
             << s[i].percentage << endl;
    }

    file.close();

    cout << "Student records saved successfully!\n";
}

// Main function
int main()
{
    vector<Student> s;
    int choice;

    if (!login())
    {
        cout << "Access Denied. Invalid credentials.\n";
        return 0;
    }

    loadStudents(s);

    do
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Students\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student by Roll No\n";
        cout << "4. Update Student Marks\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addStudents(s);
                break;

            case 2:
                displayStudents(s);
                break;

            case 3:
                searchStudents(s);
                break;

            case 4:
                updateStudents(s);
                break;

            case 5:
                deleteStudents(s);
                break;

            case 6:
                cout << "Exiting program...\n";
                saveStudents(s);
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 6);

    return 0;
}