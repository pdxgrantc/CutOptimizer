//
// Created by Grant on 12/20/2026.
//

#include "optimizer/optimize.h"

#include <vector>
#include <xtree>

int numUsableOffcuts()
{
    // length to length


    // width to width
}

// Will take a stock and part and solve for the number of usable off cuts
int Optimize::usableOffCuts(int stockID, int partID)
{
    // Need to check both orientations then check the smallest
    int stockIndex = getStockByID(stockID);
    int partIndex = getPartByID(partID);

    if (stockIndex < 0 || partIndex < 0)
    {
        // Error state where indexes aren't valid for some reason.
        return -1;
    }

    stock st = stocks[stockIndex];
    part part = parts[partIndex];

    return 0;
}
