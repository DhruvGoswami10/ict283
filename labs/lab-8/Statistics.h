/**
 * @file Statistics.h
 * @brief Reusable statistical functions operating on Vector<float>.
 * @author Dhruv
 * @version 02
 * @date 28/03/2026
 */

#ifndef STATISTICS_H
#define STATISTICS_H

#include "Vector.h"

	/**
	 * @brief Computes the arithmetic mean of a Vector of floats
	 *
	 * Returns 0 if the Vector is empty.
	 *
	 * @param data - the data values
	 * @return float - the mean value
	 */
float mean(const Vector<float>& data);

	/**
	 * @brief Computes the sample standard deviation (n-1 denominator)
	 *
	 * Returns 0 if fewer than 2 values.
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

#endif // STATISTICS_H
