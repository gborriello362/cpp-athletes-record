# C++ Athletes Directory

A C++ command-line application that models winter sports participants (**Skiers** and **Skaters**) using object-oriented inheritance and runtime polymorphism, loading input data from text files and exporting formatted reports.

## Project Structure
* `Athletes_directory/athletes_directory.cpp` — Main C++ source code (base class `Atleta`, derived classes `Sciatore` and `Pattinatore`, and menu/utility functions)
* `Athletes_directory/athletes_directory.exe` — Compiled Windows executable
* `Athletes_directory/dimension.txt` — Input file specifying the number of athlete records to load
* `Athletes_directory/nomi.txt` — Input file containing candidate athlete and partner names
* `Athletes_directory/nazioni.txt` — Input file containing candidate nations
* `Athletes_directory/output.txt` — Output file where formatted tables are appended

## How It Works
1. **Input File Validation & Loading:** Prompts for a `.txt` filename containing the athlete count (`dimension.txt`), validates that it is a non-zero integer, and reads names and nations from `nomi.txt` and `nazioni.txt`.
2. **Polymorphic Athlete Generation:** Dynamically allocates `Atleta**` (`new Atleta*[dim]`) and randomly instantiates either `Sciatore` (specialty `S`, `D`, or `G` and `tempo_manche` float) or `Pattinatore` (`nome_partner` and 3 artistic scores in `punteggio_artistico[3]`).
3. **Console & File Output:** Appends a formatted table to `output.txt` (`ios::app`) via `printOnFile()` and prints the records to standard output using virtual `print()` / `printFile()` methods.
4. **Filter by Nation (`atletaNazione`):** Case-insensitively matches a user-provided country name and displays matching athletes through their derived `print()` implementation.
5. **Swap Records (`swapp`):** Lets the user pick two valid indices (`0` to `dim - 1`), swaps the corresponding `Atleta*` pointers with `std::swap`, and reprints the updated list.
6. **Score Average & Closest Match (`medie`):** Computes the average artistic score across `Pattinatore` entries and identifies the skater whose average score is closest to the overall average.
7. **Insert with Shift (`inserisciSpostando`):** Prompts for an insertion position and athlete type (`S` or `P`), allocates a new `Atleta**` array of size `dim + 1`, shifts existing pointers right from `pos`, inserts the new athlete, and prints the updated collection.

## Build and Run
From the `Athletes_directory` directory in a terminal:

```bash
g++ athletes_directory.cpp -o athletes_directory
./athletes_directory
