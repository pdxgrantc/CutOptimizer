//
// Created by Grant on 12/23/2026.
//

#include "optimize.h"
#include <optional>

int Optimize::getPartIndexByID(const int partID) const
{
    for (int i = 0; i < parts.size(); i++)
    {
        if (parts.at(i).id == partID)
        {
            return i;
        }
    }
    return -1;
}

int Optimize::getStockIndexByID(const int stockID) const
{
    for (int i = 0; i < stocks.size(); i++)
    {
        if (stocks.at(i).id == stockID)
        {
            return i;
        }
    }
    return -1;
}

std::optional<stock> Optimize::getStockByID(const int stockID) const
{
    for (const auto& stock : stocks)
    {
        if (stock.id == stockID)
        {
            return stock;
        }
    }
    return std::nullopt;
}

std::optional<part> Optimize::getPartByID(const int partID) const
{
    for (int i = 0; i < stocks.size(); i++)
    {
        if (stocks.at(i).id == partID)
        {
            return parts.at(i);
        }
    }
    return std::nullopt;
}

void Optimize::updateStockVariables()
{
    for (auto& part : parts)
    {
        // Updates smallest variables
        if (part.width < smallestWidth)
        {
            smallestWidth = part.width;
        }
        if (part.length < smallestLength)
        {
            smallestLength = part.length;
        }

        // Updates areas
        if (smallestArea > (part.width * part.length))
        {
            smallestArea = part.width * part.length;
        }
        if (largestArea < (part.width * part.length))
        {
            smallestArea = part.width * part.length;
        }
    }
}
