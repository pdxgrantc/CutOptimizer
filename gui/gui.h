#ifndef CUTOPTIMIZER_FILE_GUI_H
#define CUTOPTIMIZER_FILE_GUI_H

#include "../optimizer/optimizer.h"
#include "ResultsWidget.h"

#include <QWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QLabel>
#include <QThread>

class GUI : public QWidget
{
    Q_OBJECT

public:
    explicit GUI(QWidget* parent = nullptr);
    ~GUI() override;

protected:
    void paintEvent(QPaintEvent* event) override;

private slots:
    void findCSV();
    void optimizerButtonHandler();

    // Called when the worker reports progress
    void updateProgress(int value);

    // Called when optimization finishes
    void optimizationFinished();

private:
    Optimizer* optimizer = nullptr;
    QThread* optimizationThread = nullptr;
    ResultsWidget* resultsWidget = nullptr;
    QString filename;

    // Visible elements
    QPushButton* importCSVButton = nullptr;
    QPushButton* startOptimizationButton = nullptr;

    QProgressBar* progressBar = nullptr;
    QLabel* progressLabel = nullptr;

    // GUI setup
    void setupProgressBar();
    void importData(const QString& filePath);

    void setProgress() const;

    // Drawing
    void drawSolution(QPainter& painter) const;
};

#endif
