//
// Created by Grant on 12/23/2026.
//

#include "data.h"

#include <iomanip>
#include <iostream>

using std::cout;
using std::endl;

static string print32nds(const int64_t data)
{
    const int64_t fractionalComponent = data % 32;
    const int64_t wholeComponent = (data - fractionalComponent) / 32;

    if (fractionalComponent != 0)
    {
        return std::to_string(wholeComponent) + " " +
            std::to_string(fractionalComponent) + "/32";
    }
    return std::to_string(wholeComponent);
}

static void printStock(const stock& data)
{
    cout << std::left << "ID: " << std::setw(3) << data.id
        << "length: " << std::setw(8) << print32nds(data.height)
        << "width: " << std::setw(8) << print32nds(data.width)
        << "cost: " << std::setw(8) << data.cost << '\n';
}

static void printPart(const panel& data)
{
    cout << std::left << "ID: " << std::setw(3) << data.id
        << "length: " << std::setw(8) << print32nds(data.height)
        << "width: " << std::setw(8) << print32nds(data.width) << '\n';
}

void Data::printToConsole() const
{
    cout << "Unused Stocks:" << endl;
    for (const auto& s : unusedStocks)
    {
        printStock(s);
    }

    cout << "Unplaced Parts:" << endl;
    for (const auto& p : unplacedParts)
    {
        printPart(p);
    }
}
