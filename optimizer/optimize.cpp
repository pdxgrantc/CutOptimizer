#pragma once

#include "optimize.h"

#include <string>
#include <fstream>
#include <iostream>
#include <iomanip>

Optimize::Optimize(const std::string& filePath)
{
    // Validate file and open for reading
    std::ifstream csv(filePath.c_str());

    if (!csv.is_open())
    {
        throw std::runtime_error(
            "Could not open file: " + filePath
        );
    }

    // Read data from csv
    std::string s;
    while (std::getline(csv, s))
    {
        processLine(s);
    }

    csv.close();
}

std::string Optimize::getName()
{
    return name;
}

void Optimize::addPart(panel& data)
{
    data.area = data.length * data.width;
    parts.push_back(data);
}

void Optimize::addStock(panel& data)
{
    data.area = data.length * data.width;
    stocks.push_back(data);
}

std::vector<panel> Optimize::getStocks() const
{
    return stocks;
}

std::vector<panel> Optimize::getParts() const
{
    return parts;
}

void Optimize::setProgress(int newProgress)
{
    if ((newProgress >= 0) && (newProgress <= 100))
    {
        progress = newProgress;
    }
}

int Optimize::getProgress() const
{
    return progress;
}

static void printItem(const panel& data)
{
    std::cout << std::left
        << std::setw(25) << data.label
        << "length: " << std::setw(10) << data.length
        << "width: " << std::setw(10) << data.width
        << "area: " << std::setw(10) << data.area
        << "grain direction: " << data.grainDirection
        << '\n';
}

void Optimize::print() const
{
    std::cout << "Stock count: " << stocks.size() << '\n';
    for (const auto& stock : stocks)
    {
        printItem(stock);
    }
    std::cout << "\nPart count: " << parts.size() << '\n';
    for (const auto& part : parts)
    {
        printItem(part);
    }
}
