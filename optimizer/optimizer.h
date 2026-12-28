//
// Created by Grant on 12/23/2026.
//

#ifndef CUTOPTIMIZER_OPTIMIZER_H
#define CUTOPTIMIZER_OPTIMIZER_H

#include <string>
#include <optional>
#include <vector>
#include "./data/data.h"

using std::string;

// Forward declarations
struct renderData;

class Optimizer
{
    Data* optimizerData;
    string projectName;
    int64_t nextPartID{};
    int64_t nextStockID{};
    float progress{};

public:
    Optimizer(const string& filePath);
    ~Optimizer();
    float getProgress() const;

    // Data Functions
    void addStock(const vector<string>& stockTokens);
    void addPart(const vector<string>& partTokens);

    // GUI Functions
    void runOptimization();
    string getName();
    Data getData() const;

private:
    // CSV File handling functions
    void readCSV(const string& filePath);
    void processLine(const string& line);
};

struct renderData
{
    vector<part> parts;
    vector<stock> stocks;
};

// File processing functions
static std::optional<float> stringToFloat(const std::string& str);
int convertTo32(float value);

#endif //CUTOPTIMIZER_OPTIMIZER_H
