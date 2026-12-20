#ifndef SPECIES_H // checks if compiler has read this file so it does not include it twice
#define SPECIES_H // marks it that it has been already read

#include <string> // loads class std::string so it can store texts

class Species {
private:
    int id;
    std::string scientificName;
    std::string commonName;
    std::string taxa;
    std::string conservationStatus;
    int statusYearAssessed;
    std::string description;

    double initialPopulation;
    int yearRecorded;
    double growthRate;
    double carryingCapacity;

public:
    Species(); // this is if someone creates an empty Species variable without passing any data it initializes all numbers to safe zeros so there is no random data in the memory
    // Everything below here what it is it builds a animal record in one go using all 100 attributes
    Species(std::string sciName, std::string comName, std::string taxaGroup,
            std::string status, int statusYear, std::string desc,
            double n0, int yearRec, double rVal, double kVal, int recordId = 0); // int recordId = 0 is a default parameter if you pass 10 arguments recordId automatically defaults to 0 until RecordStore assigns it a real ID

    // line 29-39 are getter functions its like an read only thing inside the private variables putting const at the end of every getter promises the compiler that calling it will be only read and the value can not be changed
    int getId() const;
    std::string getScientificName() const;
    std::string getCommonName() const;
    std::string getTaxa() const;
    std::string getConservationStatus() const;
    int getStatusYearAssessed() const;
    std::string getDescription() const;
    double getInitialPopulation() const;
    int getYearRecorded() const;
    double getGrowthRate() const;
    double getCarryingCapacity() const;


    void setId(int newId); // controlled setter allowing RecordStore::addSpecies to give a unique auto incremented ID on a new animal
    void setConservationStatus(const std::string& status, int yearAssessed); // used by the update command to overwrite both the conservation status and the assessment year together
    void setPopulationParams(double n0, int yearRec, double rVal, double kVal); // used by the update command to update all four population math numbers at once


    void displayFull() const;
    void displayParams() const;
    void displayStatus() const;
};

#endif