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
    int smallestWidth;
    int smallestLength;
    bool solution{};

    void processLine(const std::string& line);
    void calculateSmallestHW();
    void sortPanelsByArea();

    // Optimizers
    int score_fewest_panels_used();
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

// Helper functions
int convertTo32(float value);
std::string print32nds(int data);

#endif // CUTOPTIMIZER_FILE_OPTIMIZE_H
