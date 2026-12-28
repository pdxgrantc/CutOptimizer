//
// Created by Grant on 12/28/2026.
//

#include "OptimizationWorker.h"

OptimizationWorker::OptimizationWorker(Optimizer* optimizer)
    : optimizer(optimizer)
{
}

void OptimizationWorker::run()
{
    optimizer->runOptimization();

    emit finished();
}