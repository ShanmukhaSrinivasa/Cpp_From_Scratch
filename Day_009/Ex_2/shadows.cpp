#include <iostream>

int lives = 3;

void loseLife()
{
    lives = lives - 1;
    std::cout << "loseLife: lives = " << lives << "\n";
}

int main()
{
    std::cout << "start: lives = " << lives << "\n";
    loseLife();
    std::cout << "after: lives = " << lives << "\n";

    int lives = 10;
    std::cout << "main's own: lives = " << lives << "\n";
    {
        int lives = 20;
        std::cout << "inner block: lives = " << lives << "\n";
    }
    std::cout << "end: lives = " << lives << "\n";
    return 0;
}
