//
// Created by Grant on 12/28/2026.
//

#ifndef CUTOPTIMIZER_OPTIMIZATIONWORKER_H
#define CUTOPTIMIZER_OPTIMIZATIONWORKER_H


#include "../optimizer/optimizer.h"

#include <QObject>

class OptimizationWorker : public QObject
{
    Q_OBJECT

public:
    explicit OptimizationWorker(Optimizer* optimizer);

public slots:
    void run();

signals:
    void progressUpdated(int value);
    void finished();

private:
    Optimizer* optimizer;
};


#endif //CUTOPTIMIZER_OPTIMIZATIONWORKER_H
