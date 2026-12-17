#ifndef CUTOPTIMIZER_FILE_OPTIMIZE_CPP
#define CUTOPTIMIZER_FILE_OPTIMIZE_CPP

#include "optimize.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <cmath>

static int convertTo32(float value);
static std::string print32nds(int data);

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

    // Set the shortest values
    recalculateSmallestValues();

    print();

    sortPanelsByArea();

    // Sum areas in the stocks and parts and save value

    /*
    for (const auto& stock : stocks)
    {
        totalStockArea = totalStockArea + (stock.length * stock.width);
    }

    for (const auto& part : parts)
    {
        totalStockArea = totalStockArea + (part.length * part.width);
    }
    */

    // Run optimization
    runOptimization();
}

void Optimize::runOptimization()
{
    findFirstFit();
    findFirstFit();
    {
    }
    print();

    /*
    if (parts.empty())
    {
        std::cout << "Solution found" << std::endl;
    }
    else
    {
        std::cout << "No Solution Found" << std::endl;
    }
    */
}

std::string Optimize::getName() { return name; }

void Optimize::addPart(std::string label, const float length, const float width,
                       const char grainDirection, const int count)
{
    // Define struct values
    part newPanel;
    newPanel.label = std::move(label);
    newPanel.length = convertTo32(length);
    newPanel.width = convertTo32(width);
    newPanel.grainDirection = grainDirection;
    newPanel.area = newPanel.length * newPanel.width;
    // Push for number of parts
    for (int i = 0; i < count; i++)
    {
        newPanel.id = nextPartID;
        parts.push_back(newPanel);
        nextPartID = nextPartID + 1;
    }
}

void Optimize::addStock(std::string label, const float length,
                        const float width, const char grainDirection,
                        const int count, const bool original)
{
    // Define struct values
    stock newPanel;
    newPanel.label = std::move(label);
    newPanel.length = convertTo32(length);
    newPanel.width = convertTo32(width);
    newPanel.grainDirection = grainDirection;
    newPanel.area = newPanel.length * newPanel.width;
    newPanel.original = original;
    // Push for number of parts
    for (int i = 0; i < count; i++)
    {
        newPanel.id = nextPartID;
        stocks.push_back(newPanel);
        nextPartID = nextPartID + 1;
    }
}

void Optimize::addStock(std::string label, const int length,
                        const int width, const char grainDirection,
                        const int count, const bool original)
{
    // Define struct values
    stock newPanel;
    newPanel.label = std::move(label);
    newPanel.length = length;
    newPanel.width = width;
    newPanel.grainDirection = grainDirection;
    newPanel.area = newPanel.length * newPanel.width;
    newPanel.original = original;
    // Push for number of parts
    for (int i = 0; i < count; i++)
    {
        newPanel.id = nextPartID;
        stocks.push_back(newPanel);
        nextPartID = nextPartID + 1;
    }
}

std::vector<stock> Optimize::getStocks() const { return stocks; }

std::vector<part> Optimize::getParts() const { return parts; }

void Optimize::setProgress(const int newProgress)
{
    if ((newProgress >= 0) && (newProgress <= 100))
    {
        progress = newProgress;
    }
}

int Optimize::getProgress() const { return progress; }

static void printItem(const panel& data)
{
    std::cout << std::left << "ID: " << std::setw(4) << data.id << std::setw(25) << data.label
        << "length: " << std::setw(12) << print32nds(data.length)
        << "width: " << std::setw(12)
        << print32nds(data.width)
        << "grain direction: " << data.grainDirection << '\n';
}

std::string print32nds(const int data)
{
    const int fractionalComponent = data % 32;
    const int wholeComponent = (data - fractionalComponent) / 32;

    if (fractionalComponent != 0)
    {
        return std::to_string(wholeComponent) + " " +
            std::to_string(fractionalComponent) + "/32";
    }
    return std::to_string(wholeComponent);
}

void Optimize::print() const
{
    std::cout << "\nCurrent Values:" << std::endl;
    std::cout << "Stock count: " << stocks.size() << '\n';
    for (const auto& stock : stocks)
    {
        printItem(stock);
    }
    std::cout << "\nPart count: " << parts.size() << '\n';
    for (const auto& part : parts)
    {
        printItem(part);
    }
}

// Helper Functions
// Takes a float and converts it to number of 1/32 rounding up
int convertTo32(const float value)
{
    // Round up to the nearest 32nd of an inch
    return static_cast<int>(std::ceil(value * 32.0f));
}

bool Optimize::findFirstFit()
{
    // Gets the first unused panel and then the first unused stock and checks them
    for (int j = 0; j < parts.size(); j++) // stocks array
    {
        std::cout << "Part: " << j << std::endl;
        std::cout << "Parts left: " << parts.size() << std::endl;
        for (int i = 0; i < parts.at(j).id; i++)
        {
            std::cout << "Stock: " << stocks.at(i).id << std::endl;
            if (canFit(i, j))
            {
                // cache part and stock
                stock s = stocks.at(i);
                part p = parts.at(j);

                // cut out stock and save new parts
                stock stock1, stock2;

                /*
                 * stock 1, stock 1
                 * part   , stock 2
                 *
                 * height is width
                 */

                // add stock1
                // confirm width is larger than the smallest known
                if ((s.width - p.width - kerf) >= smallestWidth)
                {
                    const std::string newStockLabel = s.label + "1";
                    addStock(newStockLabel, s.length, s.width - p.width - kerf, s.grainDirection, 1,
                             false);
                }

                // Add stock 2
                if (((s.width - p.width - kerf) >= smallestWidth) && ((s.length - p.length - kerf) >= smallestLength))
                {
                    const std::string newStockLabel = s.label + "2";
                    addStock(newStockLabel, s.length - p.length - kerf, s.width - p.width - kerf, s.grainDirection, 1,
                             false);
                }

                // Move stock to used array
                usedStocks.push_back(s);
                stocks.erase(stocks.begin() + j);

                // Move part to used array
                usedParts.push_back(p);
                parts.erase(parts.begin() + j);

                // find the smallest values
                recalculateSmallestValues();
                // Sort arrays
                sortPanelsByArea();

                return true;
            }
        }
    }
    return false;
}

bool Optimize::canFit(const int partIndex, const int stockIndex) const
{
    // Check if the part at the given indexes have a valid fit
    if ((parts.at(partIndex).length <= stocks.at(stockIndex).length) && (parts.at(partIndex).width <= stocks.
        at(stockIndex).width))
    {
        // Part fits
        return true;
    }
    // Can't fit
    return false;
}

void Optimize::recalculateSmallestValues()
{
    // set part width to first index
    smallestLength = parts.at(0).length;
    smallestWidth = parts.at(0).width;
    for (auto& part : parts)
    {
        std::cout << "Part length: " << part.length / 32 << std::endl;
        std::cout << "Part width: " << part.width / 32 << std::endl;
        if (part.length < smallestLength)
        {
            smallestLength = part.length;
        }
        if (part.width < smallestWidth)
        {
            smallestWidth = part.width;
        }
    }
    std::cout << "Small Width: " << smallestWidth / 32 << " Small Length: " << smallestLength / 32 << std::endl;
}

void Optimize::sortPanelsByArea()
{
    // Sort arrays by area
    std::sort(parts.begin(), parts.end(), [](const panel& a, const panel& b)
    {
        return a.area > b.area;
    });
    std::sort(stocks.begin(), stocks.end(), [](const panel& a, const panel& b)
    {
        return a.area > b.area;
    });
}

#endif // CUTOPTIMIZER_FILE_OPTIMIZE_CPP
