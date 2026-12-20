#ifndef CUTOPTIMIZER_OPTIMIZE_SETUP_CPP
#define CUTOPTIMIZER_OPTIMIZE_SETUP_CPP

#include "optimize.h"

#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cmath>

using std::cout;
using std::endl;
using std::ranges::sort;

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
    std::cout << std::left << "ID: " << std::setw(3) << data.id
        << "length: " << std::setw(8) << print32nds(data.length)
        << "width: " << std::setw(8) << print32nds(data.width) << '\n';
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
    std::cout << "Stocks:" << std::endl;
    for (const auto& stock : stocks)
    {
        printItem(stock);
    }
    std::cout << "Parts:" << std::endl;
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

/*
 Finds and saves the smallest height and width of any part in the optimizer.
 */
void Optimize::calculateSmallestHW()
{
    if (parts.empty()) return;

    // set part width to first index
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

void Optimize::sortPanelsByArea()
{
    // Sort arrays by area
    sort(parts.begin(), parts.end(), [](const panel& a, const panel& b)
    {
        return a.area > b.area;
    });

    sort(stocks.begin(), stocks.end(), [](const panel& a, const panel& b)
    {
        return a.area > b.area;
    });
}

#endif // CUTOPTIMIZER_OPTIMIZE_SETUP_CPP
