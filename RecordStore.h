#ifndef RECORDSTORE_H // checks if compiler has read this file  already so it does not make an duplicate error
#define RECORDSTORE_H //marks it as already read

#include <vector> // auto resizing list container
#include <string> // text handling for accepting file name and searching queries
#include "Species.h"  // brings in Species class so RecordStore knows what a Species object is and store lists of them

class RecordStore {
private: // everything below private is locked up and main.cpp cannot do anything to it directly
    std::vector<Species> records;
    // main in memory holding all species object
    int nextId; // number counter for each new animal it fixes the issue of two animal having the same common name

public: // everything below here main.cpp can use
    RecordStore();

    // its an constructor that has the same name as the class and runs when main.cpp writes RecordStore store; so it set up empty store and start nextId at 1

    void addSpecies(Species sp);

    // takes Species object assigns it a unique ID checks for duplicates and pushes into records
    Species *findById(int id);

    // Searches records for matching id and returns a pointer to the memory address in RAM so main.cpp can update/predict on it
    void searchRecords(const std::string &query) const; // searches for word/ID and prints all matching animals
    bool deleteSpecies(int id); // removes animal with matching id from records and returns a bool

    void displayAll() const;
    void displaySelective(int id, const std::string &fieldType) const;

    void sortByRisk();

    void loadDefaultTestDataset(); // Clears records and loads 10 pre built species

    bool saveToFile(const std::string &filename) const;

    // writes animals in records to a comma separated text file and returns true if saving was successful or false if the file could not be opened
    bool loadFromFile(const std::string &filename);

    // opens filename and deletes whatever is in records and loads saved animals back into RAM and returns true if the file existed/loaded or false if no file found
};

#endif

