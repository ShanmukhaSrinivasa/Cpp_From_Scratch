#include <iostream>

int toalHits = 0;

void hit()
{
    int hitsThisCall = 0;

    hitsThisCall++;
    toalHits++;

    std::cout << hitsThisCall << "\n";
    std::cout << toalHits << "\n";
}

int main()
{
    hit();
    hit();
    hit();

    return 0;
}