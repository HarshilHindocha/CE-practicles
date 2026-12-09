#include <iostream>
#include <iomanip>
using namespace std;

int main()
{
    const int MAX_STUDENTS = 100;
    char enrollment[MAX_STUDENTS][20];
    char name[MAX_STUDENTS][50];
    float percentage[MAX_STUDENTS];
    char grade[MAX_STUDENTS][5];
    int studentCount, position;

    cout << "********************************************\n";
    cout << "STUDENT RECORD MANAGEMENT SYSTEM\n";
    cout << "********************************************\n";
    cout << "Enter Number of Students : ";
    cin >> studentCount;

    if (studentCount < 0 || studentCount >= MAX_STUDENTS)
    {
        cout << "Number of students must be between 0 and "
             << MAX_STUDENTS - 1 << ".\n";
        return 1;
    }

    cout << "Enter Student Details\n";
    cout << "(Format: Enrollment FirstName LastName Percentage Grade)\n";
    for (int i = 0; i < studentCount; i++)
    {
        cin >> setw(20) >> enrollment[i] >> setw(25) >> name[i];

        // Add a space after the first name, then read the last name
        int len = 0;
        while (name[i][len] != '\0')
            len++;
        name[i][len] = ' ';
        cin >> setw(24) >> &name[i][len + 1];

        cin >> percentage[i] >> setw(5) >> grade[i];
    }

    // Display current records
    cout << "--------------------------------------------\n";
    cout << "Current Student Records\n";
    for (int i = 0; i < studentCount; i++)
    {
        cout << enrollment[i] << " " << name[i] << " "
             << fixed << setprecision(2) << percentage[i] << endl;
    }

    // Insert a new student
    cout << "--------------------------------------------\n";
    cout << "Insert New Student\n";
    if (studentCount >= MAX_STUDENTS)
    {
        cout << "Array is full. Cannot insert.\n";
    }
    else
    {
        cout << "Enter Position : ";
        cin >> position;

        if (position < 1 || position > studentCount + 1)
        {
            cout << "Invalid position.\n";
        }
        else
        {
            // Shift records to the right
            for (int i = studentCount; i >= position; i--)
            {
                for (int j = 0; j < 20; j++)
                    enrollment[i][j] = enrollment[i - 1][j];
                for (int j = 0; j < 50; j++)
                    name[i][j] = name[i - 1][j];
                for (int j = 0; j < 5; j++)
                    grade[i][j] = grade[i - 1][j];
                percentage[i] = percentage[i - 1];
            }

            int index = position - 1;
            cout << "Enter Enrollment Number : ";
            cin >> setw(20) >> enrollment[index];
            cout << "Enter Student Name : ";
            cin >> ws;
            cin.getline(name[index], 50);
            cout << "Enter Percentage : ";
            cin >> percentage[index];
            cout << "Enter Grade : ";
            cin >> setw(5) >> grade[index];

            studentCount++;
            cout << "Record Inserted Successfully.\n\n";
        }
    }

    // Display records after insertion
    cout << "--------------------------------------------\n";
    cout << "Updated Student Records\n";
    for (int i = 0; i < studentCount; i++)
    {
        cout << enrollment[i] << " " << name[i] << " "
             << fixed << setprecision(2) << percentage[i] << endl;
    }

    // Update a record
    cout << "--------------------------------------------\n";
    char searchEnrollment[20];
    bool found = false;
    cout << "Update Student Record\n";
    cout << "Enter Enrollment Number : ";
    cin >> setw(20) >> searchEnrollment;

    for (int i = 0; i < studentCount; i++)
    {
        // Compare character by character
        int j = 0;
        while (enrollment[i][j] != '\0' && enrollment[i][j] == searchEnrollment[j])
            j++;

        if (enrollment[i][j] == searchEnrollment[j])
        {
            cout << "Enter New Percentage : ";
            cin >> percentage[i];
            cout << "Enter New Grade : ";
            cin >> setw(5) >> grade[i];
            cout << "Record Updated Successfully.\n\n";
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Enrollment Number not found.\n\n";
    }

    // Delete a record
    cout << "--------------------------------------------\n";
    cout << "Delete Student Record\n";
    cout << "Enter Position : ";
    cin >> position;

    if (position < 1 || position > studentCount)
    {
        cout << "Invalid position.\n";
    }
    else
    {
        // Shift records to the left
        for (int i = position - 1; i < studentCount - 1; i++)
        {
            for (int j = 0; j < 20; j++)
                enrollment[i][j] = enrollment[i + 1][j];
            for (int j = 0; j < 50; j++)
                name[i][j] = name[i + 1][j];
            for (int j = 0; j < 5; j++)
                grade[i][j] = grade[i + 1][j];
            percentage[i] = percentage[i + 1];
        }
        studentCount--;
        cout << "Record Deleted Successfully.\n";
    }

    // Display final records with grade
    cout << "--------------------------------------------\n";
    cout << "Final Student Records\n";
    for (int i = 0; i < studentCount; i++)
    {
        cout << enrollment[i] << " " << name[i] << " "
             << fixed << setprecision(2) << percentage[i]
             << " " << grade[i] << endl;
    }

    return 0;
}
