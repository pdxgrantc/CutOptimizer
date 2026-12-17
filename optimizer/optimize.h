#ifndef CUTOPTIMIZER_FILE_OPTIMIZE_H
#define CUTOPTIMIZER_FILE_OPTIMIZE_H

#include <string>
#include <vector>
#include <cstdint>

// Forward Declarations
struct panel;
struct rawPanelData;

// Aliases for increased readability
using PartID = std::uint32_t;

class Optimize
{
public:
    explicit Optimize(const std::string &filePath);
    std::string getName();

    // panel operations
    // stocks
    void addStock(std::string label, float length, float width,
                  char grainDirection, int count);
    // parts
    void addPart(std::string label, float length, float width,
                 char grainDirection, int count);
    void print() const;
    [[nodiscard]] int getProgress() const;
    void setProgress(int);
    [[nodiscard]] std::vector<panel> getStocks() const;
    [[nodiscard]] std::vector<panel> getParts() const;

private:
    std::string name;
    float kerf{};
    int progress{0};
    std::vector<panel> stocks;
    std::vector<panel> parts;
    void processLine(const std::string &line);
    PartID nextStockID = 1;
    PartID nextPartID = 1;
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

struct rawPanelData
{
    std::string label;
    float length;
    float width;
    int count;
    char grainDirection;
    bool isValid;
};

#endif // CUTOPTIMIZER_FILE_OPTIMIZE_H
