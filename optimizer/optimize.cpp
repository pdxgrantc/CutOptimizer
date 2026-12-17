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

Optimize::Optimize(const std::string &filePath)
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

    // Sort arrays by area
    std::sort(parts.begin(), parts.end(), [](const panel &a, const panel &b)
              { return a.area > b.area; });
    std::sort(stocks.begin(), stocks.end(), [](const panel &a, const panel &b)
              { return a.area > b.area; });
}

std::string Optimize::getName() { return name; }

void Optimize::addPart(std::string label, const float length, const float width,
                       const char grainDirection, const int count)
{
    // Define struct values
    panel newPanel;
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
                        const int count)
{
    // Define struct values
    panel newPanel;
    newPanel.label = std::move(label);
    newPanel.length = convertTo32(length);
    newPanel.width = convertTo32(width);
    newPanel.grainDirection = grainDirection;
    newPanel.area = newPanel.length * newPanel.width;
    // Push for number of parts
    for (int i = 0; i < count; i++)
    {
        newPanel.id = nextPartID;
        stocks.push_back(newPanel);
        nextPartID = nextPartID + 1;
    }
}

std::vector<panel> Optimize::getStocks() const { return stocks; }

std::vector<panel> Optimize::getParts() const { return parts; }

void Optimize::setProgress(int newProgress)
{
    if ((newProgress >= 0) && (newProgress <= 100))
    {
        progress = newProgress;
    }
}

int Optimize::getProgress() const { return progress; }

static void printItem(const panel &data)
{
    std::cout << std::left << "ID: " << std::setw(4) << data.id << std::setw(25) << data.label
              << "length: " << std::setw(12) << print32nds(data.length)
              << "width: " << std::setw(12)
              << print32nds(data.width)
              //<< "area: " << std::setw(10) << data.area
              << "grain direction: " << data.grainDirection << '\n';
}

std::string print32nds(int data)
{
    int fractionalComponent = data % 32;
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
    std::cout << "Stock count: " << stocks.size() << '\n';
    for (const auto &stock : stocks)
    {
        printItem(stock);
    }
    std::cout << "\nPart count: " << parts.size() << '\n';
    for (const auto &part : parts)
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

#endif // CUTOPTIMIZER_FILE_OPTIMIZE_CPP
