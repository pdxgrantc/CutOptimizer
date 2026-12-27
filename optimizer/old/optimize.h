#ifndef CUTOPTIMIZER_FILE_OPTIMIZE_H
#define CUTOPTIMIZER_FILE_OPTIMIZE_H

#include <string>
#include <vector>
#include <cstdint>
#include <optional>

#include "optimize.h"

// Custom data structures
struct stock;
struct part;
struct panel; // used to hold values both stocks and parts have (height, width ext...)

// Forward std declarations
using std::vector;
using std::string;

class Data
{
private:
    // Stock vectors
    // Stocks which haven't had any parts placed
    vector<stock> unusedStocks;
    // Stocks which have parts associated with them
    vector<stock> usedStocks;

    // Part vectors
    // Parts which have been placed on a stock panel
    vector<part> unplacedParts;
    // Parts that have been placed
    vector<part> placedParts;

public:
    Data(string filePath);
    void addStock();
    void addPart();
};

struct panel
{
    int64_t id{};
    int64_t height{};
    int64_t width{};
    int64_t area{};
    string humanName;
};

struct part : panel

{
    // Placement values
    int64_t stockID{};
    int64_t x;
    int64_t y;
    bool placed{};
};

struct stock : part
{
    float cost{};
    int64_t parentStock{};
    vector<int64_t> placedPartIDs; // stores a list of the parts for a given panel
};

/*
// Forward Declarations
struct panel;
struct part;
struct stock;
struct rawPanel;

// Aliases for increased readability
using PartID = std::uint32_t;

// using std declarations
using std::string;

class Optimize
{
public:
    explicit Optimize(const std::string& filePath);
    std::string getName();
    void runOptimization() const;
    void addStock(std::string label, float length, float width, float cost,
                  char grainDirection, int count, bool original);
    void addStock(std::string label, int length, int width,
                  char grainDirection, int count, bool original);
    // parts
    void addPart(std::string label, float length, float width,
                 char grainDirection, int count);
    void print() const;
    [[nodiscard]] int getProgress() const;
    void setProgress(int);
    [[nodiscard]] std::vector<stock> getStocks() const;
    [[nodiscard]] std::vector<part> getParts() const;

private:
    std::string name;
    int kerf{};
    int progress{0};
    std::vector<stock> stocks;
    std::vector<part> parts;
    std::vector<stock> usedStocks;
    std::vector<part> usedParts;

    PartID nextStockID = 1;
    PartID nextPartID = 1;
    int totalPartArea;
    int totalStockArea;
    float utilization{};
    bool solution{};

    int smallestWidth{};
    int smallestLength{};
    int smallestArea{};
    int largestArea{};
    //int smallestPartByWidth; // Stores the ID of the smallest part by width
    //int smallestPartByLength; // Stores the ID of the smallest part by length

    void updateStockVariables();

    void processLine(const std::string& line);
    void sortPanelsByArea();

    // Optimize Utility Function - Defined in utils.cpp
    // Returns the index of a part based on an id. -1 will be error state
    [[nodiscard]] int getPartIndexByID(int) const;
    // Returns the index of a stock based on an id. -1 will be error state
    [[nodiscard]] int getStockIndexByID(int) const;
    // Returns the part based on an id. null will be error state
    [[nodiscard]] std::optional<part> getPartByID(int) const;
    // Returns the stock based on an id. null will be error state
    [[nodiscard]] std::optional<stock> getStockByID(int) const;

    // Optimizers
    int usableOffCuts(int stockID, int partID);
    int score_lowest_cost();
};

// holds validated data for a part to be cut or a stock sheet to use
// height and widths will now be defined as the number of 32nds in order for
// them to be an int
struct panel
{
    PartID id;
    std::string label; // Human-readable name/label
    int length;
    int width;
    char grainDirection;
    int area;
};

struct part : panel
{
    bool isUsed{}; // value to show weather the part/stock has been used
};

struct stock : panel
{
    bool original{};
    bool isUsed{};
    float cost{};
};

struct rawPanel
{
    std::string label;
    float length;
    float width;
    int count;
    char grainDirection;
    float cost{};
    bool isValid;
};

// File specific helper functions
int convertTo32(float value);
std::string print32nds(int data);


// new data structures

*/
#endif // CUTOPTIMIZER_FILE_OPTIMIZE_H
