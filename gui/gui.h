#ifndef CUTOPTIMIZER_FILE_GUI_H
#define CUTOPTIMIZER_FILE_GUI_H

#include "../optimizer/optimizer.h"
#include <QProgressBar>
#include <QPushButton>
#include <QStyleOptionButton>
#include <QLabel>

class QLabel;

class GUI : public QWidget
{
public:
    explicit GUI(QWidget* parent = nullptr);
    ~GUI() override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    Optimizer* optimizer = nullptr;
    QString filename; // used to save the csv filepath upon import
    QLabel* progressLabel = nullptr;

    // Visible elements
    QPushButton* importCSVButton = nullptr;
    QPushButton* startOptimizationButton = nullptr;
    QProgressBar* progressBar = nullptr;

    void findCSV();
    void optimizerButtonHandler();
    void importData(const QString&);
    void drawSolution(QPainter& painter) const;
    void setProgress() const;
    void setupProgressBar();
};

#endif // CUTOPTIMIZER_FILE_GUI_H
