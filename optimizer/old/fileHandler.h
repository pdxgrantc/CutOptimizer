/**
 * @file fileHandler.h
 * @brief manages csv file input for cut list optimizer.
 *
 * @author Grant Conklin
 * @date 2026-10-25
 */

#ifndef CUTOPTIMIZER_FILE_HANDLER_H
#define CUTOPTIMIZER_FILE_HANDLER_H

#include <string>

#include "../optimize.h"

void readLines(std::ifstream file);
rawPanel validateLine(const std::string& length, const std::string& width,
                      const std::string& quantity, const std::string& cost, const std::string& grainDirection,
                      std::string label);

#endif // CUTOPTIMIZER_FILE_HANDLER_H
