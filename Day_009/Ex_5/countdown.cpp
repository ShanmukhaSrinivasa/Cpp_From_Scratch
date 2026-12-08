#include <iostream>

void countdown(int n)
{
    std::cout << "countdown(" << n << ") starts\n";
    if (n > 0)
    {
        countdown(n - 1);
    }
    std::cout << "countdown(" << n << ") ends\n";
}

int sumTo(int n)
{
    if(n <= 0)
    {
        return 0;
    }

    return n + sumTo(n-1);
}

int main()
{
    sumTo(4);
    return 0;
}
