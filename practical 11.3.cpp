#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <limits>

using namespace std;

const char *LINE = "--------------------------------------------";

struct Student
{
    string enrollment;
    string name;
    string branch;
    int semester;
    double percentage;
    string grade;
};

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string &prompt, int minValue, int maxValue)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= minValue && value <= maxValue)
        {
            clearInput();
            return value;
        }
        cout << "Error : Invalid input. Please try again." << endl;
        clearInput();
    }
}

double readPercentage(const string &prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= 0 && value <= 100)
        {
            clearInput();
            return value;
        }
        cout << "Error : Invalid input. Please try again." << endl;
        clearInput();
    }
}

string readText(const string &prompt)
{
    string text;
    while (true)
    {
        cout << prompt;
        getline(cin, text);
        if (!text.empty())
        {
            return text;
        }
        cout << "Error : Input cannot be empty." << endl;
    }
}

Student readStudent(int number)
{
    Student s;
    cout << "Student " << number << endl;
    s.enrollment = readText("Enrollment Number : ");
    s.name = readText("Student Name : ");
    s.branch = readText("Branch : ");
    s.semester = readInt("Semester : ", 1, 8);
    s.percentage = readPercentage("Percentage : ");
    s.grade = readText("Grade : ");
    cout << LINE << endl;
    return s;
}

void writeStudent(ofstream &file, const Student &s)
{
    file << s.enrollment << "|"
         << s.name << "|"
         << s.branch << "|"
         << s.semester << "|"
         << fixed << setprecision(2) << s.percentage << "|"
         << s.grade << endl;
}

bool parseStudent(const string &record, Student &s)
{
    stringstream ss(record);
    string semesterText, percentageText;

    if (!getline(ss, s.enrollment, '|')) return false;
    if (!getline(ss, s.name, '|')) return false;
    if (!getline(ss, s.branch, '|')) return false;
    if (!getline(ss, semesterText, '|')) return false;
    if (!getline(ss, percentageText, '|')) return false;
    if (!getline(ss, s.grade)) return false;

    try
    {
        s.semester = stoi(semesterText);
        s.percentage = stod(percentageText);
    }
    catch (...)
    {
        return false;
    }
    return true;
}

bool createAndStoreRecords()
{
    ofstream outFile("StudentRecords.txt");
    if (!outFile.is_open())
    {
        cout << "Error : Unable to create StudentRecords.txt" << endl;
        return false;
    }
    cout << "StudentRecords.txt Created Successfully" << endl;
    cout << LINE << endl;

    int count = readInt("Enter Number of Students : ", 1, 1000);
    cout << LINE << endl;

    for (int i = 1; i <= count; i++)
    {
        Student s = readStudent(i);
        writeStudent(outFile, s);
        if (!outFile)
        {
            cout << "Error : Failed to write to StudentRecords.txt" << endl;
            outFile.close();
            return false;
        }
    }
    outFile.close();

    cout << "Student Records Stored Successfully" << endl;
    cout << LINE << endl;
    return true;
}

bool readAndDisplayRecords()
{
    ifstream inFile("StudentRecords.txt");
    if (!inFile.is_open())
    {
        cout << "Error : Unable to open StudentRecords.txt for reading" << endl;
        return false;
    }

    cout << "Reading StudentRecords.txt" << endl;
    string record;
    Student s;
    while (getline(inFile, record))
    {
        if (record.empty())
        {
            continue;
        }
        if (!parseStudent(record, s))
        {
            cout << "Error : Corrupted record found in StudentRecords.txt" << endl;
            inFile.close();
            return false;
        }
        cout << "Enrollment : " << s.enrollment << endl;
        cout << "Name : " << s.name << endl;
        cout << "Branch : " << s.branch << endl;
        cout << "Semester : " << s.semester << endl;
        cout << "Percentage : " << fixed << setprecision(2) << s.percentage << endl;
        cout << "Grade : " << s.grade << endl;
        cout << LINE << endl;
    }

    if (inFile.eof())
    {
        cout << "End of File Reached Successfully" << endl;
    }
    inFile.close();
    cout << LINE << endl;
    return true;
}

bool backupRecords()
{
    ifstream source("StudentRecords.txt");
    if (!source.is_open())
    {
        cout << "Error : Unable to open StudentRecords.txt for backup" << endl;
        return false;
    }

    ofstream backup("BackupStudentRecords.txt");
    if (!backup.is_open())
    {
        cout << "Error : Unable to create BackupStudentRecords.txt" << endl;
        source.close();
        return false;
    }

    cout << "Creating BackupStudentRecords.txt" << endl;
    char ch;
    while (source.get(ch))
    {
        backup.put(ch);
    }

    if (!backup)
    {
        cout << "Error : Failed to write to BackupStudentRecords.txt" << endl;
        source.close();
        backup.close();
        return false;
    }

    source.close();
    backup.close();
    cout << "Backup Completed Successfully" << endl;
    cout << LINE << endl;
    return true;
}

int main()
{
    cout << "********************************************" << endl;
    cout << "STUDENT RECORD MANAGEMENT SYSTEM" << endl;
    cout << "********************************************" << endl;

    if (!createAndStoreRecords())
    {
        cout << "Program Terminated Due to File Error" << endl;
        return 1;
    }
    if (!readAndDisplayRecords())
    {
        cout << "Program Terminated Due to File Error" << endl;
        return 1;
    }
    if (!backupRecords())
    {
        cout << "Program Terminated Due to File Error" << endl;
        return 1;
    }

    cout << "Program Executed Successfully" << endl;
    cout << LINE << endl;
    return 0;
}
