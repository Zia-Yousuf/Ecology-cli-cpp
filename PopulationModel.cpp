#include "PopulationModel.h" // connects this file to the .h header blueprint so the compiler knows where predictLogistic is
#include <cmath>

double PopulationModel::predictLogistic(const Species& sp, int targetYear) {
    double N0 = sp.getInitialPopulation();
    double K = sp.getCarryingCapacity();
    double r = sp.getGrowthRate();
    int baseYear = sp.getYearRecorded();


    if (N0 <= 0.0 || K <= 0.0) return 0.0; // the || means OR we divide by N0 in the formula if N0 were 0 the computer will divide by zero and output inf if either N0 or K is zero or negative this lines return 0.0

    int t = targetYear - baseYear;

    if (t <= 0) return N0; // if user asks for a year in the past or the one of the last time checked it returns the starting population

    double exponent = -r * t; // calculates the power
    double denominator = 1.0 + ((K - N0) / N0) * std::exp(exponent); // calculates the bottom half of the fraction it measures how much room left to grow and compares it to the starting population and then calculates

    return K / denominator;
}