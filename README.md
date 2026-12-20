ECOLOGY CLI SYSTEM (C++)

A command-line application built in C++17 for managing endangered and extinct species records, predicting future population sizes, and ranking species by conservation risk. I built this as part of my university coursework to practice object-oriented design, file handling, and working with real-world data in C++.

What it can do
- Manage species records: Add, view, search (by ID, scientific name, or common name), update, and delete entries through an interactive menu.
- Selective viewing: Inspect just the population math parameters or just the conservation status details for any species.
- Predict future populations: Forecasts population counts for a target year using the logistic growth model.
- Sort by risk: Uses a custom selection sort to rank species from most endangered to least concern (CR, EN, VU, NT, LC).
- Save and load data: Automatically saves and reloads records from a CSV text file (species_data.txt), and comes with a built-in 10-species test dataset so you can test it right away.

Built with
- C++17
- CMake

How to run it
Make sure you have a C++ compiler installed (like g++), then run:

    g++ -std=c++17 main.cpp Species.cpp PopulationModel.cpp RecordStore.cpp -o ecology
    ./ecology

On Windows, run ecology.exe instead of ./ecology.
