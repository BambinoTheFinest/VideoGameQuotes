#include <atomic>
#include <chrono>
#include <fstream>
#include <iostream>
#include <thread>

#include "Quote.h"

std::ostream& operator<<(std::ostream& os, const Quote& entry)
{
    os << "\"" << entry.quote << "\" - " << entry.author << " (" << entry.media << ")";
    return os;
}

std::vector<Quote> createList(std::string& filepath)
{
    // Setup for storing from file
    std::vector<Quote> myList;
    std::string line;

    // Opens file and checks for errors (empty lines, or wrong filepath)
    std::ifstream theFile(filepath);

    if (!theFile.is_open())
    {
        std::cerr << "Error with filepath!";
        return {};
    }

    while (std::getline(theFile, line)) {
        if (line.empty()) {
            continue;
        }

        // Start of logic to filter out "", -, (), etc.
        size_t openBracket = line.rfind(" (");
        size_t closeBracket = line.rfind(')');
        size_t dashPosition = line.rfind(" - ", openBracket);

        // Massive if check
        if (dashPosition != std::string::npos &&
            openBracket != std::string::npos &&
            closeBracket != std::string::npos &&
            closeBracket > openBracket) {

            std::string quote = line.substr(0, dashPosition);

            // Removes quotes from quote, silly
            if (quote.size() >= 2 && quote.front() == '"' && quote.back() == '"') 
            {
                quote = quote.substr(1, quote.size() - 2);
            }

            std::string author = line.substr(dashPosition + 3, openBracket - (dashPosition + 3));

            std::string media = line.substr(openBracket + 2, closeBracket - (openBracket + 2));

            myList.push_back({ quote, author, media });
        }
    }

    return myList;
}

void memoryGame(Quote& selection)
{
    std::string userAuthor{};
    std::string userGame{};

    std::cout << "\n" << selection.quote << std::endl;
    std::cout << "Who is the Author?: ";
    // Works far better for multiple words (names) than standard cin
    std::getline(std::cin >> std::ws, userAuthor);

    std::cout << "Which game is the quote from?: ";
    std::getline(std::cin >> std::ws, userGame);

    // Checks for accuracy
    if (userAuthor == selection.author && userGame == selection.media)
    {
        std::cout << "\nPerfect, nicely done!" << std::endl;
    }
    else if (userAuthor == selection.author && userGame != selection.media)
    {
        std::cout << "\nAuthor is correct, game was wrong" << std::endl;
    }
    else if (userAuthor != selection.author && userGame == selection.media)
    {
        std::cout << "\nAuthor is wrong, game was correct" << std::endl;
    }
    else
    {
        std::cout << "\nBetter luck next time chump" << std::endl;
    }

    std::cout << "\n\nQuote    : \"" << selection.quote << "\"" << std::endl;
    std::cout << "Correct  : " << selection.author << " (" << selection.media << ")" << std::endl;
    std::cout << "You wrote: " << userAuthor << " (" << userGame << ")" << std::endl;
}

void typeTest(Quote& selection)
{
    // Splits into threads with atomic
    std::atomic<int> seconds{ 0 };
    std::atomic<bool> inputReceived{ false };

    // Start the timer in a separate thread (CRAZY)
    std::thread timer([&]() {
        while (!inputReceived) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            if (!inputReceived) {
                seconds++;
            }
        }
    });

    std::string userInput;

    // Gives quote if you want to type along
    std::cout << "\n\nTry to type (or not): " << std::endl;
    std::cout << selection.quote << std::endl;
    std::getline(std::cin >> std::ws, userInput); 

    // Cancels other thread
    inputReceived = true;
    // Clean up so the timer thread ends officially
    timer.join();

    std::cout << "\nYou entered: " << userInput;
    std::cout << "\nTime elapsed: " << seconds << " seconds" << std::endl;

    // Basic check for if you typed along
    if (userInput == selection.quote)
    {
        std::cout << "100 percent accuracy!" << std::endl;
    }
}