// Eli Fukawa - Programming Assignment #10.cpp : This file contains the 'main' function. Program execution begins and ends there.
// CIS 142
// Due Date: 12/11/2026
// Extra Features: Added Species Statistics & Difficulty Selection

#include <iostream>
#include <ctime>
#include <string>
#include <cstdlib>
#include <fstream>
#include <limits>
using namespace std;

int main()
{
	// Seed the random number generator
	srand(time(0));

	// Initialize starting variables
	int population = 12;
	int months = 0;
	bool gameover = false;
	int difficulty = 0;
	int deathRate = 5;
	string difficultyName;

	// Initialize arrays to hold animal data
	string animals[50] = { "Dog", "Dog", "Cat", "Cat", "Goldfish", "Goldfish", "Shark", "Shark", "Eagle", "Eagle", "Parakeet", "Parakeet" };
	int ages[50] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
	string gender[50] = { "male", "female", "male", "female", "male", "female", "male", "female", "male", "female", "male", "female" };

	// Initialize species array to keep original species
	string species[] = {"Dog", "Cat", "Goldfish", "Shark", "Eagle", "Parakeet"};

	// Allow player to select start option
	int startChoice = 0;
	cout << "Welcome to Noah's Ark!" << endl;
	cout << "1 - New game" << endl;
	cout << "2 - Load game." << endl;
	cout << "3 - Quit." << endl;
	cin >> startChoice;
	
	// Validate startup selection
	while (cin.fail() || startChoice < 1 || startChoice > 3) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		cout << "Invalid input. Please enter a number between 1 and 3." << endl;
		cin >> startChoice;
	}
	 
	// Increase readability

	cout << "" << endl;

	if (startChoice == 1) {
		// Allow player to select difficulty
		cout << "Select a difficulty:" << endl;
		cout << "(Increases the death rate for a greater challenge!)" << endl;
		cout << "1 - Easy" << endl;
		cout << "2 - Normal" << endl;
		cout << "3 - Hard" << endl;
		cout << "4 - Extreme" << endl;
		cin >> difficulty;

		// Validate difficulty selection
		while (cin.fail() || difficulty < 1 || difficulty > 4) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid input. Please enter a number between 1 and 4." << endl;
			cin >> difficulty;
		}

		// Set death rate based on difficulty
		if (difficulty == 1) {
			deathRate = 1;
			difficultyName = "Easy";
		}
		else if (difficulty == 2) {
			deathRate = 5;
			difficultyName = "Normal";
		}
		else if (difficulty == 3) {
			deathRate = 10;
			difficultyName = "Hard";
		}
		else if (difficulty == 4) {
			deathRate = 20;
			difficultyName = "Extreme";
		}

		cout << "You have selected " << difficultyName << " difficulty." << endl;
		cout << "" << endl;
	}

	// Load an existing game
	else if (startChoice == 2) {
		ifstream saveFile("arkSave.txt");

		if (saveFile.is_open()) {
			saveFile >> population;
			saveFile >> months;
			saveFile >> difficulty;
			saveFile >> deathRate;
			saveFile >> difficultyName;

			// Validate saved data
			if (saveFile.fail() || population < 12 || population > 50
				|| months < 0 || months >= 36
				|| difficulty < 1 || difficulty > 4) {
				cout << "Invalid save file." << endl;
				return 1;
			}

			// Overwrite existing animal data
			for (int i = 0; i < population; i++) {
				saveFile >> animals[i] >> ages[i] >> gender[i];

				if (saveFile.fail()) {
					cout << "Invalid animal data." << endl;
					return 1;
				}
			}

			saveFile.close();
			cout << "Game loaded." << endl;
		}
		else {
			cout << "Unable to load game." << endl;
			return 1;
		}
	}

	// Quit the game
	else if (startChoice == 3) {
		return 0;
	}

	int choice = 0;

	while (choice != 4 && !gameover) {
		// Display menu
		cout << "You have been on the ark for " << months << " months." << endl;
		cout << "There are currently " << population << "/50 animals on the ark." << endl;
		cout << "1 - Let another month pass." << endl;
		cout << "2 - Check inventory." << endl;
		cout << "3 - View species statistics." << endl;
		cout << "4 - Quit." << endl;
		cout << "5 - Save game." << endl;
		cin >> choice;
		// Validate input
		while (cin.fail() || choice < 1 || choice > 5) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');

			cout << "Invalid input. Please enter a number between 1 and 5." << endl;
			cin >> choice;
		}
		if (choice == 1) {
			months++;
			// Increment ages of all animals
			for (int i =0; i < population; i++) {
				ages[i]++;
			}
			
			// Chance of death for each animal
			for (int i = 0; i < population; i++) {
				int deathChance = rand() % 1000 + 1;
				if (deathChance == deathRate) {
					// Display message that animal has died
					cout << "A " << gender[i] << " " << animals[i] << " has died at " << ages[i] << " months old." << endl;

					// Remove animal from arrays
					for (int j = i; j < population - 1; j++) {
						animals[j] = animals[j + 1];
						ages[j] = ages[j + 1];
						gender[j] = gender[j + 1];
					}
					population--;
					i--; 
				}
			}
			// Check if any species has gone extinct or can no longer reproduce
			for (int i = 0; i < 6; i++) {
				bool hasMale = false;
				bool hasFemale = false;
				for (int j = 0; j < population; j++) {
					if (animals[j] == species[i]) {
						if (gender[j] == "male") {
							hasMale = true;
						}
						else {
							hasFemale = true;
						}
					}
				}
				// print if a species has gone extinct or can no longer reproduce & end the game

				if (!hasMale && !hasFemale) {
					cout << "All " << species[i] << "s have gone extinct." << endl;
					gameover = true;
					break;
				}
				if (!hasMale || !hasFemale) {
					cout << species[i] << " can no longer reproduce." << endl;
					gameover = true;
					break;
				}
			}
			
			// Ends the game if extinction or inability to reproduce has occurred
			if (gameover) {
				break;
			}

			// Record the original population before adding new animals
			int ogPopulation = population;

			for (int i = 0; i < ogPopulation; i++) {
				// Stop if ark is full
				if (population >= 50) {
					break;
				}
				// Skip if the animal is male
				else if (gender[i] == "male") {
					continue;
				}
				// Add a new animal depending on the type and age of the female animal
				else if ((animals[i] == "Dog" || animals[i] == "Cat") && ages[i] % 12 == 0) {
					animals[population] = animals[i];
					ages[population] = 0;
					gender[population] = rand() % 2 == 0 ? "male" : "female";
					cout << "A " << gender[population] << " " << animals[population] << " has been born." << endl;
					population++;
				}
				else if ((animals[i] == "Goldfish" || animals[i] == "Shark") && ages[i] % 6 == 0){
					animals[population] = animals[i];
					ages[population] = 0;
					gender[population] = rand() % 2 == 0 ? "male" : "female";
					cout << "A " << gender[population] << " " << animals[population] << " has been born." << endl;
					population++;
				}
				else if ((animals[i] == "Eagle" || animals[i] == "Parakeet") && ages[i] % 9 == 0){
					animals[population] = animals[i];
					ages[population] = 0;
					gender[population] = rand() % 2 == 0 ? "male" : "female";
					cout << "A " << gender[population] << " " << animals[population] << " has been born." << endl;
					population++;
				}
			}
			//increase readability
			cout << "" << endl;

			// Check if the player has survived for 36 months
			if (months >= 36) {
				cout << "You have survived for 36 months! You win!" << endl;
				cout << "Final population: " << population << endl;
				gameover = true;
				return 0;
			}
		}

		else if (choice == 2) {
			// Display inventory
			cout << "\nInventory:" << endl;
			for (int i = 0; i < population; i++) {
				cout << "Animal #" << i + 1 << ": I am a " << gender[i] << " " << animals[i] << ", " << ages[i] << " months old"  << endl;
			}
			cout << "" << endl;
		}
		else if (choice == 3) {
			// Display statistics for each species
			cout << "\nSpecies Statistics:" << endl;

			for (int i = 0; i < 6; i++) {
				int males = 0;
				int females = 0;

				// Count males and females of each species
				for (int j = 0; j < population; j++) {
					if (animals[j] == species[i]) {
						if (gender[j] == "male") {
							males++;
						}
						else if (gender[j] == "female") {
							females++;
						}
					}
				}

				// Display species information
				cout << species[i] << ":" << endl;
				cout << "  Total: " << males + females << endl;
				cout << "  Males: " << males << endl;
				cout << "  Females: " << females << endl;
			}
			cout << "" << endl;
		}
		else if (choice == 5) {
			// Save game
			ofstream saveFile("arkSave.txt");

			if (saveFile.is_open()) {
				saveFile << population << endl;
				saveFile << months << endl;
				saveFile << difficulty << endl;
				saveFile << deathRate << endl;
				saveFile << difficultyName << endl;

				for (int i = 0; i < population; i++) {
					saveFile << animals[i] << " " << ages[i] << " " << gender[i] << endl;
				}

				saveFile.close();
				cout << "Game saved." << endl;
			}
			else {
				cout << "Unable to save game." << endl;
			}

		}
	}
	// Display final message if the game is over
	if (gameover) {
		cout << "Game over. You survived for " << months << " months." << endl;
		cout << "Final population: " << population << endl;
	}
	return 0;
}
