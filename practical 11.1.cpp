#include <iostream>
#include <fstream>
#include <limits>

using namespace std;

int globalVar = 100;

void memoryObservation()
{
    int localVar = 200;
    int *dynamicVar = new int(300);

    cout << "Compile-time and Run-time Memory" << endl;
    cout << "Global Variable Value : " << globalVar << endl;
    cout << "Local Variable Value : " << localVar << endl;
    cout << "Dynamic Memory Value : " << *dynamicVar << endl;

    delete dynamicVar;
    dynamicVar = nullptr;
}

void arithmeticOverflow()
{
    unsigned int maxValue = numeric_limits<unsigned int>::max();
    unsigned int result = maxValue + 1;

    cout << "Low-level Error Demonstration" << endl;
    if (result < maxValue)
    {
        cout << "Arithmetic Overflow Observed" << endl;
    }
}

void pointerAliasing()
{
    int value = 50;
    int *ptr1 = &value;
    int *ptr2 = ptr1;

    cout << "Pointer Aliasing" << endl;
    cout << "Original Value : " << *ptr1 << endl;

    *ptr2 = 75;

    cout << "Updated Value : " << *ptr1 << endl;

    if (ptr1 == ptr2)
    {
        cout << "Both Address Variables Refer to the Same Memory Location" << endl;
    }
}

void memoryLeakDemo()
{
    cout << "Memory Leak Demonstration" << endl;

    int *data = new int(10);
    cout << "Dynamic Memory Allocated" << endl;

    delete data;
    data = nullptr;
    cout << "Memory Released Successfully" << endl;
}

void divisionOperation()
{
    double dividend, divisor;

    cout << "Arithmetic Operation" << endl;

    cout << "Enter Dividend : ";
    if (!(cin >> dividend))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error : Invalid Numerical Input." << endl;
        return;
    }

    cout << "Enter Divisor : ";
    if (!(cin >> divisor))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Error : Invalid Numerical Input." << endl;
        return;
    }

    if (divisor == 0)
    {
        cout << "Error : Division by Zero is not Allowed." << endl;
        return;
    }

    cout << "Result : " << dividend / divisor << endl;
}

void fileOperation()
{
    cout << "File Operation" << endl;

    ifstream file("nonexistent_file.txt");
    if (!file.is_open())
    {
        cout << "Unable to Open File." << endl;
        return;
    }

    cout << "File Opened Successfully." << endl;
    file.close();
}

int main()
{
    const char *line = "--------------------------------------------";

    cout << "********************************************" << endl;
    cout << "PROGRAM EXECUTION & ERROR HANDLING ANALYZER" << endl;
    cout << "********************************************" << endl;

    memoryObservation();
    cout << line << endl;

    arithmeticOverflow();
    cout << line << endl;

    pointerAliasing();
    cout << line << endl;

    memoryLeakDemo();
    cout << line << endl;

    divisionOperation();
    cout << line << endl;

    fileOperation();
    cout << line << endl;

    cout << "Program Executed Successfully" << endl;
    cout << line << endl;

    return 0;
}
