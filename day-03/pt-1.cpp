#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>


struct pair
{
    int first;
    int last;
};



int main(int argc, char* argv[])
{
    std::filesystem::path input;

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

    std::fstream file(input, std::ios::in);
    std::vector<std::string> lines;
    while(!file.eof())
    {
        std::string line;
        std::getline(file, line);
        if (line.length() > 0)
        {
            lines.push_back(line);
        }
    }
    file.close();


    int squares = 0;

    for(int y = 0; y < lines.size(); y++)
    {
        std::string line = lines[y];

        std::vector<int> indices;
        for (int x = 0; x < line.length(); x++)
        {
            if (line[x] == '#')
            {
                indices.push_back(x);
            }
        }

        std::vector<pair> pairs;

        for (int i = 0; i < indices.size(); i++)
        {
            for (int j = i+1; j < indices.size(); j++)
            {
                pairs.push_back({.first = indices[i], .last = indices[j]});
            }
        }

        for (pair p : pairs)
        {
            // Now we know the distance between the points of one side
            // Then we just need to check if the other two points exist
            int distance = p.last - p.first;

            int newY = y + distance;

            if (newY >= lines.size())
            {
                continue;
            }

            std::string otherLine = lines[newY];
            if (otherLine[p.first] == '#' && otherLine[p.last] == '#')
            {
                std::cout <<
                "(" << y << "," << p.first << ") - " <<
                "(" << y << "," << p.last << ") - " <<
                "(" << newY << "," << p.first << ") - " <<
                "(" << newY << "," << p.last << ")\n";

                squares++;
            }

        }
    }

    std::cout << "Total amount of squares: " << squares << "\n";

}