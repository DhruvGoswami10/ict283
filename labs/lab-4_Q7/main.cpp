// main.cpp - Lab 4 Exercise 7
// Reads N floating-point values from data.txt into a dynamic array.
// Calculates and prints the mean and sample standard deviation.
// author Dhruv

#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;


float calculateMean(const float* dataArray, int N)
{
    float sum = 0;
    for (int i = 0; i < N; i++)
        sum += dataArray[i];

    return sum / N;
}


float calculateStdDev(const float* dataArray, int N, float mean)
{
    float sumSquaredDiff = 0;
    for (int i = 0; i < N; i++)
    {
        float diff = dataArray[i] - mean;
        sumSquaredDiff += diff * diff;
    }

    return sqrt(sumSquaredDiff / (N - 1));
}


int main()
{
    ifstream infile("data.txt");
    if (!infile)
    {
        cout << "Error: could not open data.txt" << endl;
        return -1;
    }

    int N;
    infile >> N;

    float* dataArray = new float[N];

    for (int i = 0; i < N; i++)
        infile >> dataArray[i];

    infile.close();

    float mean = calculateMean(dataArray, N);
    float stddev = calculateStdDev(dataArray, N, mean);

    cout << "Number of values (N): " << N << endl;
    cout << "Mean: " << mean << endl;
    cout << "Sample standard deviation (s): " << stddev << endl;

    delete[] dataArray;
    dataArray = nullptr;

    return 0;
}
