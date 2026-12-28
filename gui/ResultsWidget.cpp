//
// Created by Grant on 12/28/2026.
//


#include "results_widget.h"

ResultsWidget::ResultsWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(600, 400);
}

void ResultsWidget::setResults(const Optimizer* optimizer)
{
    this->optimizer = optimizer;

    // Tell Qt that the widget needs repainting
    update();
}

void ResultsWidget::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);

    painter.setRenderHint(QPainter::Antialiasing);

    // Don't draw anything until results are available
    if (optimizer == nullptr)
        return;

    drawStock(painter);
    drawCuts(painter);
}

void ResultsWidget::drawStock(QPainter& painter) const
{
    // Draw stock material
}

void ResultsWidget::drawCuts(QPainter& painter) const
{
    // Draw individual cuts
}
