#include <iostream>
#include <random>
#include <limits>

int readNumbers(int min, int max)
{
    while (true)
    {
        int value = 0;
        std::cin >> value;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Numbers only, please: ";
            continue;
        }
        if (value < min || value > max)
        {
            std::cout << "Between " << min << " and " << max << ", please: ";
            continue;
        }
        return value;      // a good number: leave the loop AND the function
    }
}

int playRound(int secret, int maxNumber, int maxTries)
{
    int guess = 0;
    int tries = 1;

    while(tries <= maxTries)
    {
        std::cout << "Guess " << tries << "/" << maxTries << ": ";
        
        guess = readNumbers(1, maxNumber);

        if(guess > secret)
        {
            // FIX: in this branch the GUESS is the bigger number, so the gap is guess - secret.
            // (secret - guess was always negative here, and every negative number is <= 5,
            //  so it said "very close" every time. Example: 42 - 90 = -48, and -48 <= 5 is true.)
            if(guess - secret <= 5)
            {
                std::cout << "Too high! (very close!)" << "\n";
            }
            else
            {
                std::cout << "Too high!" << "\n";
            }
            tries++;
        }
        else if(guess < secret)
        {
            if(secret - guess <= 5)
            {
                std::cout << "Too low! (very close!)" << "\n";
            }
            else
            {
                std::cout << "Too low!" << "\n";
            }

            tries++;
        }
        else if(guess == secret)
        {
            return tries;
        }
    }

    if(tries > maxTries)
    {
        std::cout << "You lost! The secret number was " << secret << "\n";
    }
    return 0;   // reached only if the player ran out of tries
}

void printMenu()
{
    std::cout << "=== GUESS THE NUMBER ===" << "\n" << "\n";
    std::cout << "Choose Difficulty:" << "\n";
    std::cout << "1. Easy   (1-50,  10 tries)" << "\n";
    std::cout << "2. Normal (1-100,  7 tries)" << "\n";
    std::cout << "3. Hard   (1-500,  9 tries)" << "\n";
    std::cout << "Choose: ";
}

int main()
{
    int secret = 0;
    char playAgain;

    // Settings
    int difficulty = 0;
    int maxNumber = 0;
    int maxTries = 0;

    // Session Stats
    int gamesPlayed = 0;
    int wins  = 0;
    int bestGuesses = 11;
    
    std::random_device seed;
    std::mt19937 generator(seed());

    do
    {
        printMenu();
        difficulty = readNumbers(1, 3);

        switch(difficulty)
        {
            case 1:
                maxNumber = 50;
                maxTries = 10;
                break;
            
            case 2:
                maxNumber = 100;
                maxTries = 7;
                break;
                
            case 3:
                maxNumber = 500;
                maxTries = 9;
                break;
        }

        std::cout << "I'm thinking of a number from 1 to " << maxNumber << ". You have " << maxTries << " tries." << "\n";

        std::uniform_int_distribution<int> range(1, maxNumber);
        secret = range(generator);

        gamesPlayed++;

        int result = playRound(secret, maxNumber, maxTries);

        if(result > 0)
        {
            std::cout << "You got it in " << result << " guesses!" << "\n";
            wins++;

            if(result < bestGuesses)
            {
                bestGuesses = result;
                std::cout << "New best!" << "\n";
            }
        }

        std::cout << "Play again? (y/n): ";
        std::cin >> playAgain;

    }while(playAgain == 'y' || playAgain == 'Y');


    std::cout << "Games: " << gamesPlayed << ", wins: " << wins;

    if(wins > 0)
    {
        std::cout << ", best: " << bestGuesses << " guesses";
    }

    std::cout << "\n";
    std::cout << "Thanks for playing!" << "\n";

    return 0;
}