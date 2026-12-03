#include <iostream>

bool isEven(int n)
{
    return n%2==0;
}

bool isInRange(int value, int min, int max)
{
    if(value < min && value > max)
    {
        return false;
    }
    
    return true;
}

bool isPrime(int n)
{
    if(n == 1 || n == 0)
    {
        return true;
    }

    int count = 0;

    for(int i=1; i<=n; i++)
    {
        if(n%i == 0)
        {
            count++;
        }
    }

    if(count == 2)
    {
        return true;
    }

    return false;

}

int main()
{
    int x = 2;

    std::cout << isEven(x) << "\n";

    std::cout << isInRange(100, 50, 150) << "\n";

    for(int i=1; i<=50; i++)
    {
        if(isPrime(i))
        {
            std::cout << i << " ";
        }
    }

    return 0;
}