#ifndef CUTOPTIMIZER_FILE_HANDLER_CPP
#define CUTOPTIMIZER_FILE_HANDLER_CPP

#include <iostream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "../fileHandler.h"
#include "../optimize.h"

// Helper functions
static std::optional<float> stringToFloat(const std::string& str);

void Optimize::processLine(const std::string& line)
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
        name = tokens.at(1);
    }
    else if (tokens.at(0) == "P") // Part Line
    {
        rawPanel data = validateLine(tokens.at(1), tokens.at(2), tokens.at(3),
                                     tokens.at(4), tokens.at(5), tokens.at(6));
        if (data.isValid)
        {
            addPart(data.label, data.length, data.width, data.grainDirection,
                    data.count);
        }
    }
    else if (tokens.at(0) == "S") // Stock Line
    {
        rawPanel data = validateLine(tokens.at(1), tokens.at(2), tokens.at(3),
                                     tokens.at(4), tokens.at(5), tokens.at(6));

        if (data.isValid)
        {
            addStock(data.label, data.length, data.width, data.cost, data.grainDirection,
                     data.count, true);
        }
    }
    else if (tokens.at(0) == "K") // Kerf
    {
        kerf = convertTo32(stringToFloat(tokens.at(1)).value_or(0.0));
    }
    // If nothing else do nothing
}

// takes panel input parameters and then returns a struct with processed data.
// Value isValid within the struct will signify if there are input errors or
// invalid values telling
rawPanel validateLine(const std::string& length, const std::string& width,
                      const std::string& quantity, const std::string& cost, const std::string& grainDirection,
                      std::string label)
{
    rawPanel data;
    // convert to float and use .value() in if statement for assignment
    const auto l = stringToFloat(length);
    const auto w = stringToFloat(width);
    const auto c = stringToFloat(cost);

    if (!l || !w)
    {
        goto invalidRawPanelData;
    }
    // We have valid length and width
    data.length = l.value();
    data.width = w.value();

    // If no cost set to 0
    if (c)
    {
        data.cost = c.value();
    }
    else
    {
        data.cost = 0.0;
    }

    // If no grain direction default to v
    if (grainDirection.empty())
    {
        data.grainDirection = 'v';
    }
    else
    {
        data.grainDirection = grainDirection[0];
    }

    // Set label
    data.label = std::move(label);

    // Convert the count to an integer
    try
    {
        data.count = std::stoi(quantity);
    }
    catch ([[maybe_unused]] const std::invalid_argument& e)
    {
        std::cerr << "Error: Invalid count in " << label << "." << std::endl;
        goto invalidRawPanelData;
    }
    catch ([[maybe_unused]] const std::out_of_range& e)
    {
        std::cerr << "Error: Invalid count in " << label << "." << std::endl;
        goto invalidRawPanelData;
    }

    // All other cases mean the data is valid
    data.isValid = true;
    goto rawPanelDataReturn;

invalidRawPanelData:
    data.length = 0;
    data.width = 0;
    data.count = 0;
    data.grainDirection = ' ';
    data.label = "";
    data.isValid = false;

rawPanelDataReturn:
    return data;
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

#endif // CUTOPTIMIZER_FILE_HANDLER_CPP
