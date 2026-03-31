// Statistics.cpp - Reusable statistics functions implementation
// Operates on Vector<float>. No dependency on weather-specific types.
// author Dhruv Goswami
// student ID 35373785

#include "Statistics.h"
#include <cmath>


float mean(const Vector<float>& data)
{
    if (data.GetSize() == 0)
        return 0.0f;

    float total = 0.0f;
    for (int i = 0; i < data.GetSize(); i++)
        total += data[i];

    return total / static_cast<float>(data.GetSize());
}


float stdev(const Vector<float>& data)
{
    if (data.GetSize() < 2)
        return 0.0f;

    float avg = mean(data);
    float sumSqDiff = 0.0f;

    for (int i = 0; i < data.GetSize(); i++)
    {
        float diff = data[i] - avg;
        sumSqDiff += diff * diff;
    }

    return sqrt(sumSqDiff / static_cast<float>(data.GetSize() - 1));
}


float sum(const Vector<float>& data)
{
    float total = 0.0f;
    for (int i = 0; i < data.GetSize(); i++)
        total += data[i];

    return total;
}


float mad(const Vector<float>& data)
{
    if (data.GetSize() == 0)
        return 0.0f;

    float avg = mean(data);
    float total = 0.0f;

    for (int i = 0; i < data.GetSize(); i++)
        total += fabs(data[i] - avg);

    return total / static_cast<float>(data.GetSize());
}


float sPCC(const Vector<float>& x, const Vector<float>& y)
{
    int n = x.GetSize();
    if (n < 2 || y.GetSize() != n)
        return 0.0f;

    float xbar = mean(x);
    float ybar = mean(y);

    float numerator = 0.0f;
    float xDenom    = 0.0f;
    float yDenom    = 0.0f;

    for (int i = 0; i < n; i++)
    {
        float dx = x[i] - xbar;
        float dy = y[i] - ybar;

        numerator += dx * dy;
        xDenom    += dx * dx;
        yDenom    += dy * dy;
    }

    float denominator = sqrt(xDenom) * sqrt(yDenom);

    if (denominator == 0.0f)
        return 0.0f;

    return numerator / denominator;
}
