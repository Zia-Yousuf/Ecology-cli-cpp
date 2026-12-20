#ifndef POPULATIONMODEL_H // checks if compiler has already read this file so it does not load it twice
#define POPULATIONMODEL_H // flags POPULATIONMODEL-H as already read for the rest of the build

#include "Species.h" // imports Species blueprint this is required so the function accepts Species as input without it the compiler would not know what Species is

class PopulationModel { // Starts the class blueprint this does not hold any data it just takes numbers in and runs the formula and gives the answer
public:

    static double predictLogistic(const Species& sp, int targetYear); // static attaches the function to PopulationModel this is why main.cpp can call it using :: without creating a variable first double returns the data type the formula uses std:exp and division the result will come back as a decimal number the cost Species& sp passes the animal record into the calculator the & avoids wasting memory copying the entire Species object and const guarantees the math function can read the animal numbers and cannot chance them and int targetYear makes the target year a whole number
};

#endif