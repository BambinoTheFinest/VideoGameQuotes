#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "Quote.h"


int main() {

    // Setup random generator
    static std::random_device rd;

    static std::mt19937 gen(rd());

    std::string filepath = "vquotes.txt";

    // Uses struct as datatype
    std::vector<Quote> myList = createList(filepath);

    // Done after myList is defined
    std::uniform_int_distribution<size_t> dist(0, myList.size() - 1);


    int choice = 0;

    while (choice != 6) {
        std::cout << "\n1. Random Quote" << std::endl;
        std::cout << "2. Memory Game" << std::endl;
        std::cout << "3. Typing Game" << std::endl;
        std::cout << "4. Show All" << std::endl;
        std::cout << "5. Clear" << std::endl;
        std::cout << "6. Exit" << std::endl;
        std::cout << "Selection: ";

        std::cin >> choice;

        if (choice == 1) {
            // Random number generation
            std::size_t index = dist(gen);

            std::cout << "\n" << myList[index] << std::endl;
        }
        else if (choice == 2) {
            std::size_t index = dist(gen);

            Quote selection = myList[index];

            memoryGame(selection);
        }
        else if (choice == 3) {
            std::size_t index = dist(gen);

            Quote selection = myList[index];

            typeTest(selection);
        }
        else if (choice == 4) {
            // Displays full vector with loop
            for (int i = 0; i < (int)myList.size(); i++) {
                std::cout << "\n" << i + 1 << ". " << myList[i] << std::endl;
            }
        }
        else if (choice == 5) {
            // Windows only clear screen command
            system("cls");
        }
    }

    std::cout << "Done. See you around champ!" << std::endl;

    return 0;
}