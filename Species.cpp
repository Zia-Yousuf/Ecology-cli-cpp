#include "Species.h" // connects this file to the .h header so it can see all private variables
#include <iostream>

Species::Species() // this is a default constructor that runs auto when an empty Species object is created with no inputs the colon : starts a member initializer list which sets all 6 numbers variables to 0 right as the object is created in RAM te text variables auto starts as empty text
    : id(0), statusYearAssessed(0), initialPopulation(0.0), yearRecorded(0), growthRate(0.0), carryingCapacity(0.0) {}

// line 8-13 are parameterized constructor that takes all 11 input arguments passed in from main.cpp or RecordStore.cpp and copies each one into its matching private variable and the reason = 0 is not written next to int recordId is because they are written once in .h file
Species::Species(std::string sciName, std::string comName, std::string taxaGroup,
                 std::string status, int statusYear, std::string desc,
                 double n0, int yearRec, double rVal, double kVal, int recordId)
    : id(recordId), scientificName(sciName), commonName(comName), taxa(taxaGroup),
      conservationStatus(status), statusYearAssessed(statusYear), description(desc),
      initialPopulation(n0), yearRecorded(yearRec), growthRate(rVal), carryingCapacity(kVal) {}

// line 16-26 returns a read only view to one private variable
int Species::getId() const { return id; }
std::string Species::getScientificName() const { return scientificName; }
std::string Species::getCommonName() const { return commonName; }
std::string Species::getTaxa() const { return taxa; }
std::string Species::getConservationStatus() const { return conservationStatus; }
int Species::getStatusYearAssessed() const { return statusYearAssessed; }
std::string Species::getDescription() const { return description; }
double Species::getInitialPopulation() const { return initialPopulation; }
int Species::getYearRecorded() const { return yearRecorded; }
double Species::getGrowthRate() const { return growthRate; }
double Species::getCarryingCapacity() const { return carryingCapacity; }

void Species::setId(int newId) { id = newId; } // Overwrites id with newId its called inside RecordStore::addSpecies to assign the next increased ID
// line 30-32 updates both the status code and assesment year together when the user runs update then presses option 2 passing the const std::string& status avoids making an copy of the ext while promising not to alter the input string
void Species::setConservationStatus(const std::string& status, int yearAssessed) {
    conservationStatus = status;
    statusYearAssessed = yearAssessed;
}
// line 34-39 overwrites all four math variables at once when the user runs update option 1
void Species::setPopulationParams(double n0, int yearRec, double rVal, double kVal) {
    initialPopulation = n0;
    yearRecorded = yearRec;
    growthRate = rVal;
    carryingCapacity = kVal;
}

void Species::displayFull() const { // prints all 11 fields on one clean line separated by dividers
    std::cout << "[ID: " << id << "] " << scientificName << " (" << commonName << ")"
              << " | Taxa: " << taxa
              << " | Status: " << conservationStatus << " (" << statusYearAssessed << ")"
              << " | N0: " << initialPopulation << " (" << yearRecorded << ")"
              << " | r: " << growthRate << " | K: " << carryingCapacity
              << " | Desc: " << description << std::endl;
}

void Species::displayParams() const { // this is the selective view it prints only the ID,scientific name and the four population parameters so the user can see the math inputs without conservation info
    std::cout << "[ID: " << id << "] " << scientificName << " -> Growth Parameters: "
              << "N0 = " << initialPopulation << " (Recorded: " << yearRecorded << "), "
              << "r = " << growthRate << ", K = " << carryingCapacity << std::endl;
}

void Species::displayStatus() const { // this is another selective view it prints only the ID,scientific name, conservation status, assesment year and description
    std::cout << "[ID: " << id << "] " << scientificName << " -> Conservation Status: "
              << conservationStatus << " (Assessed: " << statusYearAssessed << ") | "
              << "Habitat/Threats: " << description << std::endl;
}