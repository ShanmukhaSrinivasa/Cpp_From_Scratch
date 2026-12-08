#include <iostream>

void level4()
{
    int d = 4;
    std::cout << "level4: d lives at " << &d << "\n";
}

void level3()
{
    int c = 3;
    std::cout << "level3: c lives at " << &c << "\n";
    level4();
}

void level2()
{
    int b = 2;
    std::cout << "level2: b lives at " << &b << "\n";
    level3();
}

int main()
{
    int a = 1;
    std::cout << "main:   a lives at " << &a << "\n";
    level2();
    level3();
    level4();
    return 0;
}
