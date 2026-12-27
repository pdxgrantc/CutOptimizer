//
// Created by Grant on 12/23/2026.
//

#ifndef CUTOPTIMIZER_DATA_H
#define CUTOPTIMIZER_DATA_H

#include <string>
#include <vector>
#include <cstdint>

// std declarations
using std::vector;
using std::string;

// Forward data structure declarations
struct stock;
struct part;
struct panel; // used to hold values both stocks and parts have (height, width ext...)

class Data
{
public:
    // number of 32nds of an inch rounded up
    int kerf{};
    // Stock vector
    // Stocks which haven't had any parts placed
    vector<stock> unusedStocks;
    // Stocks which have parts associated with them
    vector<stock> usedStocks;

    // Part vector
    // Parts which have been placed on a stock panel
    vector<part> unplacedParts;
    // Parts that have been placed
    vector<part> placedParts;
    
    void addStock();
    void addPart();
    void printToConsole() const;
};

struct panel
{
    int64_t id{};
    int64_t height{};
    int64_t width{};
    int64_t area{};
    string humanName;
    char grainDirection;
};

struct part : panel

{
    // Placement values
    int64_t x;
    int64_t y;
    bool placed{};
};

struct stock : panel
{
    float cost{};
    int64_t parentStock{}; // Stores the ID of the stock this was cut out of if it is a result of a cut
    vector<int64_t> placedPartIDs; // stores a list of the parts for a given panel
};


#endif //CUTOPTIMIZER_DATA_H
