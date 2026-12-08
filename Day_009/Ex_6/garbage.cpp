#include <iostream>

void setSecret()
{
    int secret = 1234;
    std::cout << "setSecret: secret = " << secret << "\n";
}

void readLeftover()
{
    int leftover = 0;              // NOT initialized
    std::cout << "readLeftover: leftover = " << leftover << "\n";
}

int main()
{
    setSecret();
    readLeftover();
    return 0;
}
