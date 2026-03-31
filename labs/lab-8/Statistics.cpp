// Statistics.cpp - Reusable statistics functions implementation
// These functions operate on Vector<float> and are completely
// decoupled from any application-specific data types.
// author Dhruv

#include "Statistics.h"

#include <cmath>

float mean(const Vector<float>& data)
{
    if (data.GetSize() == 0)
        return 0;

    float total = 0;
    for (int i = 0; i < data.GetSize(); i++)
        total += data[i];

    return total / data.GetSize();
}

float stdev(const Vector<float>& data)
{
    if (data.GetSize() < 2)
        return 0;

    float avg = mean(data);
    float sumSqDiff = 0;

    for (int i = 0; i < data.GetSize(); i++)
    {
        float diff = data[i] - avg;
        sumSqDiff += diff * diff;
    }

    return sqrt(sumSqDiff / (data.GetSize() - 1));
}

float sum(const Vector<float>& data)
{
    float total = 0;
    for (int i = 0; i < data.GetSize(); i++)
        total += data[i];

    return total;
}
