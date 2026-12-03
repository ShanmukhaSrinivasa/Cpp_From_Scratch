#include <iostream>

int add(int a, int b)
{
    return a + b;
}

void sayHello();

int sign(int x)
{
    if(x > 1)
    {
        return 1;
    }
    else
    {
        return -1;
    }
}

int main()
{
    sayHello();
    
    add(2, 3);

    std::cout << sign(5) << "\n";
    std::cout << sign(-5) << "\n";
    std::cout << sign(0) << "\n";
    
    return 0;
}

void sayHello()
{
    std::cout << "Hello" << "\n";
}