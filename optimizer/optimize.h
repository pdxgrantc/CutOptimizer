#ifndef CUTOPTIMIZER_FILE_OPTIMIZE_H
#define CUTOPTIMIZER_FILE_OPTIMIZE_H

#include <string>
#include <vector>
#include <cstdint>

// Forward Declarations
struct panel;
struct part;
struct stock;
struct rawPanel;

// Aliases for increased readability
using PartID = std::uint32_t;

class Optimize
{
public:
    explicit Optimize(const std::string& filePath);
    std::string getName();

    // panel operations
    // stocks
    void addStock(std::string label, float length, float width,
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
    void processLine(const std::string& line);
    [[nodiscard]] bool canFit(int partIndex, int stockIndex) const;
    bool findFirstFit();
    void recalculateSmallestValues();
    void sortPanelsByArea();
    void runOptimization();
    PartID nextStockID = 1;
    PartID nextPartID = 1;
    int totalPartArea;
    int totalStockArea;
    int smallestWidth;
    int smallestLength;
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
    bool isUsed{}; // value to show weather the pary/stock has been used
};

struct stock : panel
{
    bool original{};
    bool isUsed{};
};

struct rawPanel
{
    std::string label;
    float length;
    float width;
    int count;
    char grainDirection;
    bool isValid;
};

#endif // CUTOPTIMIZER_FILE_OPTIMIZE_H
