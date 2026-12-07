#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <array>
#include <cstdlib>

std::filesystem::path input = "/home/jacob/Documents/aoc-2026/day-01/big_input.txt";

struct identifier
{
    size_t id;
    int count;
};


std::vector<int> getRawNumbers()
{
    std::fstream file(input, std::ios::in);

    std::vector<int> numbers;

    std::array<char, 8> str;

    while(file.getline(str.data(), 8))
    {
        int number = std::atoi(str.data());
        numbers.push_back(number);
    }

    file.close();

    return numbers;
}

void bubbleInsertLarger(identifier insert, std::vector<identifier> *largest)
{
    int shuffleDown = 0;
    for (int j = 0; j < largest->size(); j++)
    {
        if (largest->data()[j].count == 0 || insert.count > largest->data()[j].count)
        {
            shuffleDown++;
        }
        else
        {
            break;
        }
    }

    if (shuffleDown > 0)
    {
        for (int j = 0; j < shuffleDown -1; j++)
        {
            largest->data()[j] = largest->data()[j+1];
        }
        largest->data()[shuffleDown-1] = insert;
    }
}

void bubbleInsertSmaller(identifier insert, std::vector<identifier> *smallest)
{
    int shuffleDown = 0;
    for (int j = 0; j < smallest->size(); j++)
    {
        if (smallest->data()[j].count == 0 || insert.count < smallest->data()[j].count)
        {
            shuffleDown++;
        }
        else
        {
            break;
        }
    }

    if (shuffleDown > 0)
    {
        for (int j = 0; j < shuffleDown -1; j++)
        {
            smallest->data()[j] = smallest->data()[j+1];
        }
        smallest->data()[shuffleDown-1] = insert;
    }
}


int main (void)
{
    std::vector<int> numbers = getRawNumbers();

    std::array<int, 1000> count{};

    // count up how many of each number there is
    for(int i : numbers)
    {
        // std::cout << i << "\n";
        count[i]++;
    }

    std::vector<identifier> largest;
    largest.resize(3, {.id = 0, .count = 0});

    std::vector<identifier> smallest;
    smallest.resize(3, {.id = 0, .count = 0});

    // Go through all the possible numbers and find the three with the largest and smallest count
    for(int i = 0; i < count.size(); i++)
    {
        if (count[i] > 0)
        {
            bubbleInsertLarger({.id = i, .count = count[i]}, &largest);
            bubbleInsertSmaller({.id = i, .count = count[i]}, &smallest);

            // std::cout << i << " apears " << count[i] << " times\n";
        }
    }

    std::cout << "\nLarge IDs\n";

    int largeProduct = 1;

    for (identifier i : largest)
    {
        std::cout << "ID: " << i.id << " Count:" << i.count <<"\n";
        largeProduct = largeProduct * (int)i.id;
    }

    std::cout << largeProduct << "\n";


    std::cout << "\nSmall IDs\n";

    int smallProduct = 1;

    for (identifier i : smallest)
    {
        std::cout << "ID: " << i.id << " Count:" << i.count <<"\n";
        smallProduct = smallProduct * (int)i.id;
    }

    std::cout << smallProduct << "\n";


    return 0;
}