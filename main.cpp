#include <iostream>
#include <string> // store words and sentences
#include "Species.h" // connects Species blueprint so it knows what the animal object is
#include "PopulationModel.h" // runs the population prediction formula
#include "RecordStore.h" // connects database manager so it can store,search,sort and save animals

const std::string DEFAULT_FILE = "species_data.txt"; // creates a permanent text variable storing the file name for auto loading/saving

void printMenu() { // menu display function
    std::cout << "\n==========================================" << std::endl;
    std::cout << "        ECOLOGY CLI SYSTEM MENU           " << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "  display  - View all stored species" << std::endl;
    std::cout << "  add      - Add a new species record" << std::endl;
    std::cout << "  search   - Search by ID, scientific, or common name" << std::endl;
    std::cout << "  fields   - Selective display (params / status)" << std::endl;
    std::cout << "  update   - Modify parameters or status by ID" << std::endl;
    std::cout << "  delete   - Delete a record by ID" << std::endl;
    std::cout << "  predict  - Calculate future population" << std::endl;
    std::cout << "  sort     - Custom sort by conservation risk" << std::endl;
    std::cout << "  seed     - Load 10-species test dataset" << std::endl;
    std::cout << "  save     - Save database to file" << std::endl;
    std::cout << "  load     - Load database from file" << std::endl;
    std::cout << "  help     - Show menu options" << std::endl;
    std::cout << "  quit     - Exit (auto-saves data)" << std::endl;
    std::cout << "==========================================\n" << std::endl;
}

int main() { // program starts
    RecordStore store; // creates memory database object named "store"

    if (!store.loadFromFile( DEFAULT_FILE)) { // opens and loads saved animals ! means NOT just asks if loading the file failed
        store.loadDefaultTestDataset(); // if there is no save file it automatically loads the pre built test animals so the database isn't empty
    }

    std::string command; // creates text box to hold whatever the user types next
    printMenu();

    while (true) { // makes a infinite loop unless user types quit
        std::cout << "> ";
        std::cin >> command; // saves the user input

        if (command == "quit") {
            store.saveToFile(DEFAULT_FILE); // auto saves all animals in store in species_data.txt before closing
            break;
        }
        else if (command == "display") {
            store.displayAll();
        }
        else if (command == "add") {
            std::string sciName, comName, taxa, status, desc; // creates empty text variables to hold user input for a new animal
            int statusYear, yearRec;
            double n0, rVal, kVal;
            // prints question and waits for user input
            std::cout << "Scientific Name: "; std::cin >> sciName;
            std::cout << "Common Name: "; std::cin >> comName;
            std::cout << "Taxa/Group: "; std::cin >> taxa;
            std::cout << "Conservation Status (CR/EN/VU/NT/LC): "; std::cin >> status;
            std::cout << "Year Assessed: "; std::cin >> statusYear;
            std::cout << "Description: "; std::cin >> desc;
            std::cout << "Initial Population N0: "; std::cin >> n0;
            std::cout << "Year Recorded: "; std::cin >> yearRec;
            std::cout << "Growth Rate r: "; std::cin >> rVal;
            std::cout << "Carrying Capacity K: "; std::cin >> kVal;

            store.addSpecies(Species(sciName, comName, taxa, status, statusYear, desc, n0, yearRec, rVal, kVal)); // creates new "Species" and puts it in store.addSpecies to get ID and to be added to the list
        }
        else if (command == "search") {
            std::string query; // creates text variable "query"
            std::cout << "Enter ID, scientific name, or common name: ";
            std::cin >> query; // reads user input
            store.searchRecords(query); // asks "store" to search all animals and print the one that the user says in the query
        }
        else if (command == "fields") {
            int id;
            std::string fieldType; // creates text variable for the data section user wants
            std::cout << "Enter Species ID: "; std::cin >> id; // asks/saves input of user
            std::cout << "Choose view (params / status / full): "; std::cin >> fieldType; // asks user which view it wants to see
            store.displaySelective(id, fieldType); // prints the requested ID
        }
        else if (command == "update") {
            int id;
            std::cout << "Enter Species ID to update: ";
            std::cin >> id;

            Species* sp = store.findById(id);  // this pointer looks up the ID in store when found the sp points it to the animal in memory if not found sp becomes nullptr so basically nothing
            if (sp != nullptr) { // checks if the animal was found
                int choice;
                std::cout << "Update (1) Growth Parameters or (2) Conservation Status? ";
                std::cin >> choice;

                if (choice == 1) {
                    double n0, rVal, kVal;
                    int yearRec;
                    // asks & reads new recorded data
                    std::cout << "New N0: "; std::cin >> n0;
                    std::cout << "New Year Recorded: "; std::cin >> yearRec;
                    std::cout << "New Growth Rate r: "; std::cin >> rVal;
                    std::cout << "New Carrying Capacity K: "; std::cin >> kVal;
                    sp->setPopulationParams(n0, yearRec, rVal, kVal); //  what the arrow does here it overwrites the animal data replacing it with the new data
                    std::cout << "[UPDATED] Parameters updated." << std::endl;
                } else if (choice == 2) {
                    std::string status;
                    int year;
                    std::cout << "New Status (CR/EN/VU/NT/LC): "; std::cin >> status;
                    std::cout << "New Assessment Year: "; std::cin >> year;
                    sp->setConservationStatus(status, year); // the arrow updates the old info with the new data
                    std::cout << "[UPDATED] Status updated." << std::endl;
                }
            } else { // runs if the user typed an ID that does not exist
                std::cout << "[ERROR] Species ID not found." << std::endl;
            }
        }
        else if (command == "delete") {
            int id;
            std::cout << "Enter Species ID to delete: ";
            std::cin >> id;
            if (!store.deleteSpecies(id)) { // calls deleteSpecis(id) and the ! is for in case deleting failed
                std::cout << "[ERROR] Species ID not found." << std::endl;
            }
        }
        else if (command == "predict") {
            int id;
            std::cout << "Enter Species ID: ";
            std::cin >> id;

            Species* sp = store.findById(id); // finds memory pointer for the animal
            if (sp != nullptr) { // checks the animal exists
                int targetYear;
                std::cout << "Enter target year: ";
                std::cin >> targetYear;

                double predicted = PopulationModel::predictLogistic(*sp, targetYear); // runs the math formula putting * in front of sp dereferences the pointer meaning it grabs the actual Species object in the memory and pass it into the formula then saves  the calculated answer in predicted
                std::cout << "[RESULT] Predicted population in " << targetYear << ": " << predicted << std::endl;
            } else {
                std::cout << "[ERROR] Species ID not found." << std::endl;
            }
        }
        else if (command == "sort") {
            store.sortByRisk();
            store.displayAll();
        }
        else if (command == "seed") {
            store.loadDefaultTestDataset(); //  resets memory and loads the built in test species
            store.displayAll();
        }
        else if (command == "save") {
            // asks for the backup.txt and reads it
            std::string filename;
            std::cout << "Enter file name: "; std::cin >> filename;
            store.saveToFile(filename); // saves it to the current records in that file
        }
        else if (command == "load") {
            //  asks & loads the file and reads it
            std::string filename;
            std::cout << "Enter file name: "; std::cin >> filename;
            store.loadFromFile(filename); // deletes the current memory and loads the records from that file
        }
        // prints the menu again
        else if (command == "help") {
            printMenu();
        }

        else {
            std::cout << "[UNKNOWN COMMAND] Type 'help' for options." << std::endl;
        }
    }

    return 0;
}