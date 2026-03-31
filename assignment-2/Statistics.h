// Statistics.h - Reusable statistical functions on Vector<float>
//
// All functions operate on Vector<float> and are completely decoupled
// from any weather-specific data types (Rule 5: One entity, one responsibility).
//
// author Dhruv Goswami
// student ID 35373785

#ifndef STATISTICS_H
#define STATISTICS_H

#include "Vector.h"

    /**
     * @brief Computes the arithmetic mean of a Vector of floats
     *
     * Returns 0 if the Vector is empty.
     *
     * @param data - the data values
     * @return float - the mean
     */
float mean(const Vector<float>& data);

    /**
     * @brief Computes the sample standard deviation
     *
     * Uses n-1 (Bessel's correction). Returns 0 if fewer than 2 values.
     *
     * @param data - the data values
     * @return float - the sample standard deviation
     */
float stdev(const Vector<float>& data);

    /**
     * @brief Computes the sum of all values in a Vector of floats
     *
     * Returns 0 if the Vector is empty.
     *
     * @param data - the data values
     * @return float - the sum
     */
float sum(const Vector<float>& data);

    /**
     * @brief Computes the Mean Absolute Deviation (MAD)
     *
     * MAD = (1/n) * sum(|xi - mean|)
     * Returns 0 if the Vector is empty.
     *
     * @param data - the data values
     * @return float - the mean absolute deviation
     */
float mad(const Vector<float>& data);

    /**
     * @brief Computes the sample Pearson Correlation Coefficient (sPCC)
     *
     * Measures linear correlation between two equal-length Vectors.
     * Returns 0 if either Vector has fewer than 2 elements or if
     * either Vector has zero variance.
     *
     * Formula: r = sum((xi-xbar)(yi-ybar)) / sqrt(sum((xi-xbar)^2) * sum((yi-ybar)^2))
     *
     * @param x - first data set
     * @param y - second data set (must be same size as x)
     * @return float - correlation coefficient in range [-1, 1]
     */
float sPCC(const Vector<float>& x, const Vector<float>& y);

#endif // STATISTICS_H
