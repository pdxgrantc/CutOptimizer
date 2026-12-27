#ifndef CUTOPTIMIZER_FILE_GUI_CPP
#define CUTOPTIMIZER_FILE_GUI_CPP

/**
 * @file gui.cpp
 * @brief Window management for Cut List Optimizer
 *
 * @details
 * Contains functions for arranging panels into stock material
 *
 * @author Grant Conklin
 * @date 2026-10-25
 */

#include <QApplication>
#include <QColor>
#include <QFileDialog>
#include <QLabel>
#include <iostream>
#include <vector>

#include <QPainter>
#include <QWidget>
#include <string>

#include "../optimizer/optimizer.h"
#include "gui.h"

GUI::GUI(QWidget* parent) : QWidget(parent)
{
    // QT constructor
    // Create import button
    importCSVButton = new QPushButton("Import CSV", this);
    importCSVButton->setGeometry(50, 50, 150, 40);
    // Connect button to file dialogue function
    connect(importCSVButton, &QPushButton::clicked, this, &GUI::findCSV);

    // Create optimize button
    startOptimizationButton = new QPushButton("Start Optimization", this);
    startOptimizationButton->setGeometry(50, 50, 150, 40);
    // Connect button to file dialogue function
    connect(startOptimizationButton, &QPushButton::clicked, this, &GUI::optimizerButtonHandler);
    startOptimizationButton->hide();
    setupProgressBar();
}

GUI::~GUI()
{
    delete optimizer;
    delete importCSVButton;
    delete startOptimizationButton;
}

void GUI::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    // drawStocks(painter, optimize);
}

/*
 * @brief Function to draw basic ux to allow the use to import a csv
 */
void GUI::findCSV()
{
    /* NOTE uncomment once finished to allow dialogue
    filename = QFileDialog::getOpenFileName(
        this,
        "Select File",
        QDir::homePath(),
        "All Files (*.csv)"
    );
    // Save and initialize optimizer with this file.
    setupOptimizer(filename);
    */

    importCSVButton->hide();
    startOptimizationButton->show();

    importData("../test.csv");
    update();
}

void GUI::optimizerButtonHandler()
{
    // hide call button
    startOptimizationButton->hide();

    /*
    // Run optimization
    optimizer->runOptimization();
    */

    // Show progress bar once optimize has been called
    progressBar->show();
    progressLabel->show();

    // repaint
    update();
}

void GUI::importData(const QString& filePath)
{
    // Read and process csv data
    // Try to create the optimizer with the filename
    // NOTE handle error if the csv is incorrect for some reason
    try
    {
        optimizer = new Optimizer(filePath.toStdString());
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    // Pull project name from the csv if it exists
    const std::string csvName = optimizer->getName();
    std::string windowName = "Cut Optimizer";
    if (!csvName.empty())
    {
        windowName = windowName + " - " + csvName;
    }

    // Window setup
    setWindowTitle(QString::fromStdString(windowName));

    // log data to terminal
    //optimizer->print();
}

void GUI::setupProgressBar()
{
    progressLabel = new QLabel("Optimizing...", this);
    progressLabel->setGeometry(50, 30, 300, 20);

    // Create progress bar
    progressBar = new QProgressBar(this);
    progressBar->setGeometry(50, 50, 300, 25);

    progressBar->setRange(0, 100);
    progressBar->setValue(0);

    // Hide both initially
    progressLabel->hide();
    progressBar->hide();
}

void GUI::setProgress() const
{
    progressBar->setValue(static_cast<int>(std::lround(optimizer->getProgress())));
}

void GUI::drawSolution(QPainter& painter) const
{
    /*
    const renderData* data = optimizer->getRenderData();


    int y = 50;


    for (const auto& stock : stocks)
    {
        constexpr int x = 50;
        painter.setPen(Qt::black);
        painter.setBrush(Qt::green);

        QString label = QString::fromStdString(stock.label);

        // Normalize height and width to for a 1000 length
        constexpr float normalizedLength = 1000;
        const float normalizedWidth = static_cast<float>(stock.width) * (normalizedLength / static_cast<float>(stock.
            length));

        QRectF rect(x, y, normalizedLength, normalizedWidth);
        painter.drawRect(rect);

        Qt::Alignment alignment = Qt::AlignCenter;
        painter.drawText(rect, alignment, label);

        // Move down for the next rectangle
        y += static_cast<int>(normalizedWidth) + 20;
    }
    */
}

#endif // CUTOPTIMIZER_FILE_GUI_CPP
