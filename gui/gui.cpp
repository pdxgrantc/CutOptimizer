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
#include <QFileDialog>
#include <iostream>
#include <QPainter>
#include <QWidget>
#include <string>

#include "../optimizer/optimizer.h"
#include "OptimizationWorker.h"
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

    // Setup the results display widget
    resultsWidget = new ResultsWidget(this);
    resultsWidget->hide();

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

    // 2. Enable anti-aliasing for smoother edges
    painter.setRenderHint(QPainter::Antialiasing);

    // Draw solution
    drawSolution(painter);
}

/*
 * @function findCSV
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
    startOptimizationButton->hide();

    progressBar->setValue(0);

    progressBar->show();
    progressLabel->show();

    optimizationThread = new QThread(this);

    auto* worker = new OptimizationWorker(optimizer);

    worker->moveToThread(optimizationThread);

    connect(optimizationThread, &QThread::started,
            worker, &OptimizationWorker::run);

    connect(worker, &OptimizationWorker::progressUpdated,
            this, &GUI::updateProgress);

    connect(worker, &OptimizationWorker::finished,
            this, &GUI::optimizationFinished);

    connect(worker, &OptimizationWorker::finished,
            optimizationThread, &QThread::quit);

    connect(worker, &OptimizationWorker::finished,
            worker, &QObject::deleteLater);

    connect(optimizationThread, &QThread::finished,
            optimizationThread, &QObject::deleteLater);

    optimizationThread->start();
}

void GUI::updateProgress(int value)
{
    progressBar->setValue(value);
}

void GUI::optimizationFinished()
{
    progressLabel->setText("Optimization complete!");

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
    // Should return a copy of then data class once a solution has been found
    const renderData* data = optimizer->getData()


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

void renderUnplacedUnused(int64_t startingY, int64_t startingX)
{
    int64_t currentY = startingY;
    int64_t ySpacing = 10;
    // Unused stock
    painter.setPen(Qt::black);
    painter.setPen(Qt::green);

    // Unplaced parts
}

void GUI::optimizationFinished()
{
    progressLabel->setText("Optimization complete!");

    progressBar->hide();

    resultsWidget->setResults(optimizer);

    resultsWidget->show();
}

#endif // CUTOPTIMIZER_FILE_GUI_CPP
