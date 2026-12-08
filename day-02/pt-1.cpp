#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>

const std::string pattern("roygbv");

std::filesystem::path input;

int lenBetweenChars(char start, char end)
{
    size_t startIdx = pattern.find(start);
    size_t endIdx = pattern.find(end);

    if (endIdx > startIdx)
    {
        return (int)(endIdx - startIdx);
    }

    return (int)(endIdx + pattern.length() - startIdx);
}


int main(int argc, char* argv[])
{
    if (argc == 2)
    {
        input = argv[1];
        if (!std::filesystem::is_regular_file(input))
        {
            std::cerr << "Input must be a file\n";
            return 1;
        }
    }
    else
    {
        std::cerr << "You must supply 1 argument\n";
        return 1;
    }

    int sum = 0;
    char current = 'r';

    std::fstream file(argv[1], std::ios::in);
    
    char goal;
    while(file.read(&goal, 1))
    {
        int len = lenBetweenChars(current, goal);
        current = goal;
        sum += len;
    }

    file.close();

    std::cout << "\nTotal distance travelled: " << sum << "\n";

    return 0;
}