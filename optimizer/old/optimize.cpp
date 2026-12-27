#ifndef CUTOPTIMIZER_FILE_OPTIMIZE_CPP
#define CUTOPTIMIZER_FILE_OPTIMIZE_CPP

#include "../optimize.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <string>

Optimize::Optimize(const std::string& filePath)
{
    // Validate file and open for reading
    std::ifstream csv(filePath.c_str());

    if (!csv.is_open())
    {
        throw std::runtime_error("Could not open file: " + filePath);
    }

    // Read data from csv
    std::string s;
    while (std::getline(csv, s))
    {
        processLine(s);
    }

    csv.close();

    // Find the shortest part height and width
    calculateSmallestHW();

    sortPanelsByArea();

    // Sum areas in the stocks and parts and save value
    for (const auto& stock : stocks)
    {
        totalStockArea = totalStockArea + (stock.length * stock.width);
    }

    for (const auto& part : parts)
    {
        totalPartArea = totalPartArea + (part.length * part.width);
    }

    // define smallest part length and width
    if (!parts.empty())
    {
        smallestLength = parts.at(0).length;
        smallestWidth = parts.at(0).width;
        for (auto& part : parts)
        {
            if (part.length < smallestLength)
            {
                smallestLength = part.length;
            }
            if (part.width < smallestWidth)
            {
                smallestWidth = part.width;
            }
        }
    }

    // Run optimization
    //runOptimization();
}

void Optimize::runOptimization() const
{
    print();

    if (solution)
    {
        std::cout << "Solution found" << std::endl;
    }
    else
    {
        std::cout << "No Solution Found" << std::endl;
    }
}

#endif // CUTOPTIMIZER_FILE_OPTIMIZE_CPP
