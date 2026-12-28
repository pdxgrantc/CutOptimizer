//
// Created by Grant on 12/28/2026.
//


#ifndef CUTOPTIMIZER_RESULTS_WIDGET_H
#define CUTOPTIMIZER_RESULTS_WIDGET_H

#include <QWidget>
#include <QPainter>

#include "../optimizer/optimizer.h"

class ResultsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ResultsWidget(QWidget* parent = nullptr);

    // Supply optimization results
    void setResults(const Optimizer* optimizer);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    const Optimizer* optimizer = nullptr;

    void drawStock(QPainter& painter) const;
    void drawCuts(QPainter& painter) const;
};

#endif
