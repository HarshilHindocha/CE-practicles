#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const char *LINE = "--------------------------------------------";

bool createAndWrite()
{
    ofstream outFile("Document.txt");
    if (!outFile.is_open())
    {
        cout << "Error : Unable to create Document.txt" << endl;
        return false;
    }
    cout << "Document.txt Created Successfully" << endl;
    cout << LINE << endl;

    cout << "Enter File Contents (press Enter on an empty line to finish)" << endl;
    string text;
    while (getline(cin, text))
    {
        if (text.empty())
        {
            break;
        }
        outFile << text << endl;
    }
    outFile.close();

    cout << LINE << endl;
    cout << "Data Written Successfully" << endl;
    cout << LINE << endl;
    return true;
}

bool readFile()
{
    ifstream inFile("Document.txt");
    if (!inFile.is_open())
    {
        cout << "Error : Unable to open Document.txt" << endl;
        return false;
    }

    cout << "Reading Document.txt" << endl;
    string text;
    while (getline(inFile, text))
    {
        cout << text << endl;
    }
    cout << LINE << endl;

    if (inFile.eof())
    {
        cout << "End of File Reached Successfully" << endl;
    }
    inFile.close();
    cout << LINE << endl;
    return true;
}

bool copyFile()
{
    ifstream source("Document.txt");
    if (!source.is_open())
    {
        cout << "Error : Unable to open Document.txt" << endl;
        return false;
    }

    ofstream backup("BackupDocument.txt");
    if (!backup.is_open())
    {
        cout << "Error : Unable to create BackupDocument.txt" << endl;
        source.close();
        return false;
    }

    cout << "Creating BackupDocument.txt" << endl;
    char ch;
    while (source.get(ch))
    {
        backup.put(ch);
    }
    source.close();
    backup.close();
    cout << "Contents Copied Successfully" << endl;

    ifstream verify("BackupDocument.txt");
    if (!verify.is_open())
    {
        cout << "Error : Backup File could not be verified" << endl;
        return false;
    }
    verify.close();
    cout << "Backup File Created Successfully" << endl;
    cout << LINE << endl;
    return true;
}

bool randomAccess()
{
    ifstream file("Document.txt");
    if (!file.is_open())
    {
        cout << "Error : Unable to open Document.txt" << endl;
        return false;
    }

    string text;
    while (getline(file, text))
    {
    }
    file.clear();
    cout << "Current File Position : " << file.tellg() << endl;

    cout << "Moving File Pointer..." << endl;
    file.seekg(0, ios::beg);
    getline(file, text);
    streampos secondLineStart = file.tellg();

    file.seekg(secondLineStart);
    cout << "Displaying Contents after Repositioning" << endl;
    if (getline(file, text))
    {
        cout << text << endl;
    }
    cout << LINE << endl;

    cout << "Resetting File Pointer" << endl;
    file.clear();
    file.seekg(0, ios::beg);
    while (getline(file, text))
    {
        cout << text << endl;
    }
    file.close();
    cout << LINE << endl;
    return true;
}

int main()
{
    cout << "********************************************" << endl;
    cout << "FILE ORGANIZATION & FILE OPERATIONS UTILITY" << endl;
    cout << "********************************************" << endl;

    if (!createAndWrite())
    {
        return 1;
    }
    if (!readFile())
    {
        return 1;
    }
    if (!copyFile())
    {
        return 1;
    }
    if (!randomAccess())
    {
        return 1;
    }

    cout << "Program Executed Successfully" << endl;
    cout << LINE << endl;
    return 0;
}
