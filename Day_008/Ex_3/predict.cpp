#include <iostream>

int addTen(int x)
{
    x = x + 10;
    return x;
}

int triple(int x)
{
    std::cout << "[triple " << x << "] ";
    return x * 3;
}

void resetScore(int score)
{
    score = 0;
}

int main()
{
    int a = 5;
    addTen(a);
    std::cout << "A: " << a << "\n";

    a = addTen(a);
    std::cout << "B: " << a << "\n";

    int score = 99;
    resetScore(score);
    std::cout << "C: " << score << "\n";

    std::cout << "D: " << triple(addTen(1)) << "\n";

    int b = addTen(triple(2));
    std::cout << "E: " << b << "\n";
    return 0;
}
