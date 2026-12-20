#include "RecordStore.h" // Connects file to the .h header so it can see records and nextID
#include <iostream>
#include <fstream> // Loads file handling tools
#include <sstream> // Loads std::stringstream which lets read a single line of text
#include <cctype> // loads characther tools like std::tolower() for converting capital letters to lowercase

static std::string toLowerCase(std::string str) { // helper function private to this file it takes a copy of std and loops it through every character
    for (size_t i = 0; i < str.size(); i++) { // converts each letter to lowercase and returns lowercase version so searching tiger matches Tiger
        str[i] = std::tolower(str[i]);
    }
    return str;
}


static int getRiskRank(const std::string& status) { // function that turns IUCN risk letters into numbers so the sorting loop can compare which animal is more endangered
    if (status == "CR") return 1;
    if (status == "EN") return 2;
    if (status == "VU") return 3;
    if (status == "NT") return 4;
    if (status == "LC") return 5;
    return 6;
}

RecordStore::RecordStore() : nextId(1) {} // This is an constructor that runs when RecordStore store; is created in main.cpp setting the ID counter nextId to 1

void RecordStore::addSpecies(Species sp) { // function that adds a new animal into memory
    for (size_t i = 0; i < records.size(); i++) { // loops through every animal in records
        if (records[i].getScientificName() == sp.getScientificName() && // checks if an existing entry has the same scientific name and the same taxa is fo it prints a NOTICE warning but keeps them separate
            records[i].getTaxa() == sp.getTaxa()) {
            std::cout << "[NOTICE] Duplicate scientific name + taxa (ID "
                      << records[i].getId() << "). Stored as separate entry." << std::endl;
        } else if (records[i].getCommonName() == sp.getCommonName()) { // if sp already came with an ID it makes sure  IDs never collide
            std::cout << "[NOTICE] Shared common name '" << sp.getCommonName()
                      << "' (ID " << records[i].getId() << "). Disambiguated via unique ID." << std::endl;
        }
    }

    if (sp.getId() <= 0) { // checks if it is  a new animal whose ID defaulted to 0
        sp.setId(nextId++); // puts the current nextId onto the animal and increases by 1 for the next one
    } else if (sp.getId() >= nextId) { //  runs if an animal already has an ID and it makes sure nextId jumps head so the future IDs dont collide
        nextId = sp.getId() + 1; // updates nextId to one higher than the loaded ID.
    }

    records.push_back(sp); // appends the finished Species object onto the end of the records vector in RAM
    std::cout << "[SUCCESS] Added " << sp.getCommonName() << " (ID: " << sp.getId() << ")" << std::endl;
}

Species* RecordStore::findById(int id) { // looks up an animal ID and returns a pointer to its exact location in memory
    for (size_t i = 0; i < records.size(); i++) { // Loops through every animal in records
        if (records[i].getId() == id) { // checks the current animal ID matches the requsted id
            return &records[i]; // returns memory address of the real animal in RAM so you can update/predict directly
        }
    }
    return nullptr; // if the loop finishes with nothing found it returns nothing found
}

void RecordStore::searchRecords(const std::string& query) const { // searches animals by ID, scientific name or common name
    std::string lowerQuery = toLowerCase(query); //  converts user's search to lowercase so "tiger and "Tiger matches
    int matchCount = 0; // tracks how many matching animals are found

    std::cout << "\n--- SEARCH RESULTS FOR '" << query << "' ---" << std::endl; // prints search header
    for (size_t i = 0; i < records.size(); i++) { // loops through every animal in records
        bool idMatch = (std::to_string(records[i].getId()) == query); // turns the animal integer ID into text and checks if it matches query
        bool sciMatch = (toLowerCase(records[i].getScientificName()).find(lowerQuery) != std::string::npos); // checks if LowerQuery appears anywhere inside the lowercase scientific name
        bool comMatch = (toLowerCase(records[i].getCommonName()).find(lowerQuery) != std::string::npos); // same thing but for common name

        if (idMatch || sciMatch || comMatch) { // if any of the three checks matches
            records[i].displayFull();
            matchCount++; // adds 1 to matchCount
        }
    }

    if (matchCount == 0) { // prints if no matches are found
        std::cout << "No matching records found." << std::endl;
    }
    std::cout << "-----------------------------------------\n" << std::endl;
}

bool RecordStore::deleteSpecies(int id) { // deletes the animal with the matching id
    for (size_t i = 0; i < records.size(); i++) { // loops through records
        if (records[i].getId() == id) { // checks if this slot has matching ID
            std::cout << "[DELETED] Removed ID " << id << " (" << records[i].getScientificName() << ")." << std::endl;
            records.erase(records.begin() + i); // removes item from position i from records vectory
            return true;
        }
    }
    return false;
}

void RecordStore::displayAll() const { /
    if (records.empty()) {
        std::cout << "No species records available." << std::endl;
        return;
    }

    std::cout << "\n--- ALL STORED SPECIES (" << records.size() << ") ---" << std::endl;
    for (size_t i = 0; i < records.size(); i++) { // loops through every animal and calls displayFull()
        records[i].displayFull();
    }
    std::cout << "------------------------------------\n" << std::endl;
}

void RecordStore::displaySelective(int id, const std::string& fieldType) const { // field display
    for (size_t i = 0; i < records.size(); i++) { // loops through records to find id
        if (records[i].getId() == id) {
            if (fieldType == "params") records[i].displayParams();
            else if (fieldType == "status") records[i].displayStatus();
            else records[i].displayFull();
            return;
        }
    }
    std::cout << "[ERROR] No species found with ID " << id << "." << std::endl;
}


void RecordStore::sortByRisk() {
    size_t n = records.size(); // stores all numbers of animals in n
    for (size_t i = 0; i < n; i++) { // picks each slot i from start to finish to place next to most endangered animal into it
        size_t highestRiskIdx = i; // assumes that animal in the slot i is the most endangered from one left
        for (size_t j = i + 1; j < n; j++) { // scans every remaining animal after slot i
            if (getRiskRank(records[j].getConservationStatus()) < getRiskRank(records[highestRiskIdx].getConservationStatus())) { // checks if animal has a smaller rank number than  the current best pick
                highestRiskIdx = j; //updates highestRiskIdx to remember position
            }
        }
        Species temp = records[i]; // copies slot into a temporary variable
        records[i] = records[highestRiskIdx]; // moves highest risk animal into slot
        records[highestRiskIdx] = temp; // and puts temp back into the old spot
    }
    std::cout << "[SORTED] Records sorted by Conservation Risk (Most Endangered first)." << std::endl;
}

void RecordStore::loadDefaultTestDataset() {
    records.clear(); // wipes any existing animals in RAM
    nextId = 1; // resets ID counter to 1
    // line 136-145 creates 10 species records across different taxa and on risk levels
    addSpecies(Species("Panthera_tigris", "Tiger", "Mammalia", "EN", 2022, "Asian_forests", 4500.0, 2022, 0.03, 10000.0));
    addSpecies(Species("Panthera_uncia", "Snow_Leopard", "Mammalia", "VU", 2020, "Central_Asian_mountains", 4000.0, 2020, 0.02, 7500.0));
    addSpecies(Species("Diceros_bicornis", "Black_Rhinoceros", "Mammalia", "CR", 2020, "Sub_Saharan_savannah", 5630.0, 2020, 0.04, 15000.0));
    addSpecies(Species("Ailuropoda_melanoleuca", "Giant_Panda", "Mammalia", "VU", 2021, "Bamboo_forests_China", 1864.0, 2021, 0.025, 3500.0));
    addSpecies(Species("Gorilla_beringei", "Eastern_Gorilla", "Mammalia", "CR", 2018, "Montane_forests_DRC", 2600.0, 2018, -0.02, 6000.0));
    addSpecies(Species("Chelonia_mydas", "Green_Turtle", "Reptilia", "EN", 2023, "Tropical_oceans", 85000.0, 2020, 0.015, 200000.0));
    addSpecies(Species("Balaenoptera_musculus", "Blue_Whale", "Mammalia", "EN", 2018, "Global_oceans", 15000.0, 2018, 0.035, 50000.0));
    addSpecies(Species("Ara_macao", "Scarlet_Macaw", "Aves", "LC", 2022, "Neotropical_rainforests", 50000.0, 2020, 0.0, 100000.0));
    addSpecies(Species("Pongo_abelii", "Sumatran_Orangutan", "Mammalia", "CR", 2023, "Sumatra_tropical_forest", 13846.0, 2020, -0.015, 30000.0));
    addSpecies(Species("Hydrocynus_vittatus", "Tiger", "Actinopterygii", "LC", 2019, "African_rivers", 25000.0, 2019, 0.02, 60000.0));

    std::cout << "[DATASET READY] Loaded 10-species test dataset." << std::endl;
}

bool RecordStore::saveToFile(const std::string& filename) const { // writes all records in RAM on text file
    std::ofstream outFile(filename); // opens filename for writing
    if (!outFile.is_open()) {
        std::cout << "[ERROR] Could not open file: " << filename << std::endl;
        return false;
    }

    for (size_t i = 0; i < records.size(); i++) { // Loops through every animal in records
        //  line 159-169 its like std::cout difference is that instead of printing it on screen it writes all of the fields in a file separated by commas and ends each animal with a newline
        outFile << records[i].getId() << ","
                << records[i].getScientificName() << ","
                << records[i].getCommonName() << ","
                << records[i].getTaxa() << ","
                << records[i].getConservationStatus() << ","
                << records[i].getStatusYearAssessed() << ","
                << records[i].getDescription() << ","
                << records[i].getInitialPopulation() << ","
                << records[i].getYearRecorded() << ","
                << records[i].getGrowthRate() << ","
                << records[i].getCarryingCapacity() << "\n";
    }

    outFile.close();
    std::cout << "[FILE SAVED] Saved " << records.size() << " records to '" << filename << "'." << std::endl;
    return true;
}

bool RecordStore::loadFromFile(const std::string& filename) { // reads saved records from filename back into RAM
    std::ifstream inFile(filename); // Opens filename for reading
    if (!inFile.is_open()) {
        std::cout << "[WARNING] File '" << filename << "' not found." << std::endl;
        return false;
    }
    // deletes memory so a mid run loads overwrites existing data
    records.clear();
    nextId = 1;

    std::string line;
    int loadedCount = 0; // counts how many animals are loaded

    while (std::getline(inFile, line)) {  // reads file one row at a time
        if (line.empty()) continue; // skips blank lines at the bottom of the file

        std::stringstream ss(line); // wraps single CSV line inside stringstream so you can split into comma
        std::vector<std::string> tokens; // temporary list to store the 11 separated pieces of text from that line
        std::string token;

        while (std::getline(ss, token, ',')) { // chops at every comma and pushes each piece into tokens
            tokens.push_back(token);
        }

        if (tokens.size() == 11) { // verifies the row has 11 fields before building object
            int id = std::stoi(tokens[0]); // converts text back into integer
            // line 204-206 builds species object using std::stoi for whole numbers and std::stod then adds it to records
            records.push_back(Species(tokens[1], tokens[2], tokens[3], tokens[4],
                                      std::stoi(tokens[5]), tokens[6], std::stod(tokens[7]),
                                      std::stoi(tokens[8]), std::stod(tokens[9]), std::stod(tokens[10]), id));
            if (id >= nextId) nextId = id + 1; // keeps nextId ahead of the highest loaded ID
            loadedCount++; // adds 1 to the loaded counter
        }
    }

    inFile.close();
    std::cout << "[FILE LOADED] Loaded " << loadedCount << " records from '" << filename << "'." << std::endl;
    return true;
}