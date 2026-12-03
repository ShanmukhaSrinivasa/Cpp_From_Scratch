#include <iostream>

void printLine(int length)
{
    if(length == 0 || length < 0)
    {
        return;
    }

    for(int i=0; i<length; i++)
    {
        std::cout << "-";
    }

    std::cout << "\n";
}

void printTitle(int level)
{
    int length = 12;

    printLine(length);
    std::cout << "LEVEL " << level << std::endl;
    printLine(length);
}

int main()
{
    // printTitle(1);

    // printTitle(2);

    // printTitle(3);

    // printLine(5);

    printLine(0);

    return 0;
}