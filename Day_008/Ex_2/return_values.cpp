#include <iostream>

int square(int x)
{
    return x * x;
}

int maxOf(int a, int b)
{
    int num;
    if(a > b)
    {
        num = a;
    }
    else
    {
        num = b;
    }

    return num;
}

int clamp(int value, int min, int max)
{
    if(value > max)
    {
        value = max;
    }
    else if(value < min)
    {
        value = min;
    }

    return value;
}

int main()
{
    std::cout << "Square of 7 is: " << square(7) << "\n";

    std::cout << "Max of 3 and 8 is: " << maxOf(3,8) << "\n";
    std::cout << "Max of 8 and 3 is: " << maxOf(8,3) << "\n";
    std::cout << "Max of 5 and 5 is: " << maxOf(5,5) << "\n";

    int health = 80;
    std::cout << "Health : " << health << "\n";
    std::cout << "Applied a health Potion +50 Health" << health << "\n";
    health += 50;
    clamp(health, 0, 100);
    std::cout << "Health : " << clamp(health, 0, 100) << "\n";

    std::cout << "Enemy attacked you for -200 Damage" << health << "\n";
    health -= 200;
    clamp(health, 0, 100);
    std::cout << "Health : " << clamp(health, 0, 100) << "\n";

    return 0;
}