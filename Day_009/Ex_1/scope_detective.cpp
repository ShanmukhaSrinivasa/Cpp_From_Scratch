#include <iostream>

int gold = 50;

void shop()
{
    int price = 20;
    gold = gold - price;
    std::cout << "Bought a sword. Gold: " << gold << "\n";
}

int main()
{
    int level = 3;
    shop();

    if (level > 2)
    {
        int reward = 100;
        gold = gold + reward;
    }

    for (int day = 1; day <= 2; day++)
    {
        int rent = 5;
        gold = gold - rent;
    }

    std::cout << "Gold: " << gold << "\n";    // line A
    std::cout << "Level: " << level << "\n";  // line B
    // std::cout << "Price: " << price << "\n";  // line C
    // std::cout << "Reward: " << reward << "\n";// line D
    // std::cout << "Day: " << day << "\n";      // line E
    // std::cout << "Rent: " << rent << "\n";    // line F
    return 0;
}
