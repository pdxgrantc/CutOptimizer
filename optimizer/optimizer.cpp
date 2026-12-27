//
// Created by Grant on 12/23/2026.
//


#include <string>
#include <vector>
#include <fstream>
#include "optimizer.h"

#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <utility>

using std::string;
using std::vector;

Optimizer::Optimizer(const string& filePath)
{
    optimizerData = new Data();

    std::cout << "test" << std::endl;

    readCSV(filePath);
    optimizerData->printToConsole();
}

Optimizer::~Optimizer()
{
    delete optimizerData;
}

string Optimizer::getName()
{
    return projectName;
}

float Optimizer::getProgress() const
{
    return progress;
}

renderData* Optimizer::getRenderData() const
{
    auto* data = new renderData;
    data->parts = optimizerData->placedParts;
    data->stocks = optimizerData->usedStocks;
    return data;
}

void Optimizer::addStock(const vector<string>& stockTokens)
{
    stock newStock{};

    // convert to float and use .value() in if statement for assignment
    const auto height = stringToFloat(stockTokens.at(1));
    const auto width = stringToFloat(stockTokens.at(2));
    const auto cost = stringToFloat(stockTokens.at(4));
    int count;

    // Convert the count to an integer
    try
    {
        count = std::stoi(stockTokens.at(3));
    }
    catch ([[maybe_unused]] const std::invalid_argument& e)
    {
        std::cerr << "Error: Invalid count in " << stockTokens.at(6) << "." << std::endl;
        return;
    }
    catch ([[maybe_unused]] const std::out_of_range& e)
    {
        std::cerr << "Error: Invalid count in " << stockTokens.at(6) << "." << std::endl;
        return;
    }

    // if either height or width are undefined return due to invalid data
    if (!height || !width)
    {
        return;
    }
    newStock.height = convertTo32(height.value());
    newStock.width = convertTo32(width.value());
    newStock.area = newStock.height * newStock.width;

    // If no cost set its value to 0
    if (!cost)
    {
        newStock.cost = 0.0f;
    }
    newStock.cost = cost.value();

    // If no grain direction default to v
    if (stockTokens.at(5).empty())
    {
        newStock.grainDirection = 'v';
    }
    else
    {
        newStock.grainDirection = stockTokens.at(5)[0];
    }

    newStock.humanName = stockTokens.at(6);

    for (int i = 0; i < count; i++)
    {
        newStock.id = nextStockID;
        optimizerData->unusedStocks.push_back(newStock);
        nextStockID = nextStockID + 1;
    }
}

void Optimizer::addPart(const vector<string>& partTokens)
{
    part newPart{};

    // convert to float and use .value() in if statement for assignment
    const auto height = stringToFloat(partTokens.at(1));
    const auto width = stringToFloat(partTokens.at(2));
    int count;

    // Convert the count to an integer
    try
    {
        count = std::stoi(partTokens.at(3));
    }
    catch ([[maybe_unused]] const std::invalid_argument& e)
    {
        std::cerr << "Error: Invalid count in " << partTokens.at(6) << "." << std::endl;
        return;
    }
    catch ([[maybe_unused]] const std::out_of_range& e)
    {
        std::cerr << "Error: Invalid count in " << partTokens.at(6) << "." << std::endl;
        return;
    }

    // if either height or width are undefined return due to invalid data
    if (!height || !width)
    {
        return;
    }
    newPart.height = convertTo32(height.value());
    newPart.width = convertTo32(width.value());
    newPart.area = newPart.height * newPart.width;

    // If no grain direction default to v
    if (partTokens.at(5).empty())
    {
        newPart.grainDirection = 'v';
    }
    else
    {
        newPart.grainDirection = partTokens.at(5)[0];
    }

    newPart.humanName = partTokens.at(6);

    for (int i = 0; i < count; i++)
    {
        newPart.id = nextPartID;
        optimizerData->unplacedParts.push_back(newPart);
        nextPartID = nextPartID + 1;
    }
}

/* CSV Processing */
void Optimizer::readCSV(const string& filePath)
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
}

// Reads each csv line and tokenizes it
void Optimizer::processLine(const string& line)
{
    std::vector<std::string> tokens;
    std::string token;

    std::stringstream ss(line);
    while (std::getline(ss, token, ','))
    {
        tokens.push_back(token);
    }

    // Conditional logic
    if (tokens.at(0) == "N") // Name in position 1
    {
        projectName = tokens.at(1);
    }
    else if (tokens.at(0) == "P") // Part Line
    {
        addPart(tokens);
    }
    else if (tokens.at(0) == "S") // Stock Line
    {
        addStock(tokens);
    }
    else if (tokens.at(0) == "K") // Kerf
    {
        optimizerData->kerf = convertTo32(stringToFloat(tokens.at(1)).value_or(0.0));
    }
    // If anything else do nothing handles comment case and other nonconforming lines
}

/*
 * @brief converts a std string to a float
 * @return will return std::nullopt if the result is invalid
 */
std::optional<float> stringToFloat(const std::string& str)
{
    try
    {
        size_t pos = 0;
        const float f = std::stof(str, &pos);

        if (pos != str.length() || f < 0)
            return std::nullopt;

        return f;
    }
    catch (const std::invalid_argument&)
    {
        return std::nullopt;
    }
    catch (const std::out_of_range&)
    {
        return std::nullopt;
    }
}

// Takes a float and converts it to number of 1/32 rounding up
int convertTo32(const float value)
{
    // Round up to the nearest 32nd of an inch
    return static_cast<int>(std::ceil(value * 32.0f));
}
