// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#include "equipment.h"
#include "mobility.h"
#include "monitor.h"
#include "patient.h"
#include "service.h"
#include "visit.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iomanip>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

// Declare namespace
using namespace std;

// Define colors
#define RESET "\033[0m"
#define GRAY  "\033[90m"

// Declare constants
const int    MAX_PATIENTS{ 50 },
             F_WIDTH{ 80 },
             H_WIDTH{ 40 },
             Q_WIDTH{ 20 },
             I_WIDTH{ 8 };
const string INDENT{ string(I_WIDTH, ' ') },
             FILE_NAME_SERVICE{ "services.txt" },
             FILE_NAME_EQUIPMENT{ "equipment.txt" };

// Declare menu option enumeration
enum MenuOptions {
	PATIENTS = 1,
	EMPLOYEES,
	EQUIPMENT,
	EXIT
};

// Function prototypes (utility)
void clearBuff();
void wait();
void getChar(char&, const string);
void getStr(string&, const string);
template<typename T> void getNum(T&, const string);
template<typename T> void getRate(T&, const string);
void getBool(bool&, const string);
void getDate(char[], int, const string);
string textBlock(const vector<string>&);

// Function prototypes (interface)
int optionMenu(const bool&);
void patientSubmenu(vector<Patient>&, const bool&, mt19937&, uniform_int_distribution<int>&, const vector<Service>&, Nurse**, int, Aide**, int, caseManager**, int);
void employeeSubmenu(Nurse**, int, Aide**, int, caseManager**, int);
void equipmentSubmenu(vector<Equipment*>&);
void showDepreciationSchedule(vector<Equipment*>&);

// Function prototypes (patient)
void patientLimitReached();
void validateID(int&, const vector<Patient>&);
void getPatientData(vector<Patient>&, mt19937&, uniform_int_distribution<int>&);
void importPatientData(vector<Patient>&, mt19937&, uniform_int_distribution<int>&);
void deletePatientData(vector<Patient>&);
void createVisit(vector<Patient>&, const vector<Service>&, Nurse**, const int&, Aide**, const int&);
void assignCaseManager(vector<Patient>&, caseManager**, const int&);
void buildPatientList(ostream&, const vector<Patient>&);
void printPatients(const vector<Patient>&);
void savePatients(const vector<Patient>&);
void increasePatientAge(vector<Patient>&);
void showPatientList(vector<Patient>&);

// Function prototypes (service)
bool loadServices(vector<Service>&);
void displayServices(const vector<Service>&);
void getService(int&, const string, const vector<Service>&);

// Function prototypes (equipment)
void loadEquipment(vector<Equipment*>&);
void showEquipmentList(vector<Equipment*>&);

// Function prototypes (employees)
template <typename T> void loadEmployeeData(T**&, int&, const string&);
template <typename T> void showEmployees(T**, const int&, string, bool);
template <typename T> int findEmployee(int, T**, const int&);
template <typename T> void sortEmployees(T**, const int&);

// Function prototypes (exit)
void exit();

// Main function
int main() {
	// Generate an RNG object
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<> dist(1, 1000);

	// Declare local variable(s)
	vector<Patient>    patients;
	vector<Service>    services;
	vector<Equipment*> equipment;
	int                count_nurses{ 0 };
	int                count_aides{ 0 };
	int                count_case_managers{ 0 };
	Nurse**            nurses = nullptr;
	Aide**             aides = nullptr;
	caseManager**      case_managers = nullptr;
	int                patient_count{ 0 },
		               user_selection{ 0 };
	bool               patient_exists{ false };

	// Load the data from files
	loadEquipment(equipment);
	loadServices(services);
	loadEmployeeData(nurses, count_nurses, "nurses.txt");
	loadEmployeeData(aides, count_aides, "aides.txt");
	loadEmployeeData(case_managers, count_case_managers, "caseManagers.txt");

	// Sort the employees
	sortEmployees(nurses, count_nurses);
	sortEmployees(aides, count_aides);
	sortEmployees(case_managers, count_case_managers);

	// Main program loop
	do {
		// Display the option menu and get user selection
		if (patients.size() > 0) { patient_exists = true; }
		else { patient_exists = false; }
		user_selection = optionMenu(patient_exists);

		// Display the appropriate sub-menu based on what the user selected
		switch (user_selection) {
		case PATIENTS:
			// Redirect to the patients submenu
			patientSubmenu(patients, patient_exists, gen, dist, services, nurses, count_nurses, aides, count_aides, case_managers, count_case_managers);
			break;
		case EMPLOYEES:
			// Redirect to the employees submenu
			employeeSubmenu(nurses, count_nurses, aides, count_aides, case_managers, count_case_managers);
			break;
		case EQUIPMENT:
			// Redirect to the equipment submenu
			equipmentSubmenu(equipment);
			break;
		case EXIT:
			// Exit the program
			exit();
			break;
		}
	} while (user_selection != EXIT);

	// Delete nurses
	for (int i = 0; i < count_nurses; i++) {
		delete nurses[i];
		nurses[i] = nullptr;
	}
	delete[] nurses;
	nurses = nullptr;

	// Delete aides
	for (int i = 0; i < count_aides; i++) {
		delete aides[i];
		aides[i] = nullptr;
	}
	delete[] aides;
	aides = nullptr;

	// Delete case managers
	for (int i = 0; i < count_case_managers; i++) {
		delete case_managers[i];
		case_managers[i] = nullptr;
	}
	delete[] case_managers;
	case_managers = nullptr;

	// Exit the program
	return 0;
}

// Function definition: Clear the input buffer
void clearBuff() {
	// Escape a potential fail state and clear the buffer
	if (cin.rdbuf()->in_avail() > 0) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

// Function definition: Wait for user input to continue
void wait() {
	// Declare local variable(s)
	char input;

	// Clear the buffer and prompt the user to pres Enter
	clearBuff();
	cout << endl << INDENT << "Press Enter to continue . . . ";
	cin.get(input);
}

// Function definition: Get a char input from the user
void getChar(char& input, const string prompt) {
	// Clear the buffer and prompt the user for input
	clearBuff();
	cout << INDENT << prompt;
	cin >> input; // Only read the first character of the input
}

// Function definition: Get a string input from the user
void getStr(string& input, const string prompt) {
	// Clear the buffer and prompt the user for input
	clearBuff();
	cout << INDENT << prompt;
	getline(cin, input);
}

// Function definition: Get a valid numeric input from the user
template<typename T>
void getNum(T& input, const string prompt) {
	do { // Clear the buffer and prompt the user
		clearBuff();
		cout << INDENT << prompt;
		cin >> input;

		// Notify the user if value is invalid
		if (!cin) { cout << INDENT << "ERROR: Invalid input. Please enter a numeric value." << endl; }
		// Notify the user if the value is negative
		else if (input < 0) { cout << INDENT << "ERROR: Negative input. Please enter a positive value." << endl; }
		// Continue if the valie is a valid positvie input
		else {}
	} while (!cin || input < 0);
}

// Function definition: Get a valid heart rate
template<typename T>
void getRate(T& input, const string prompt) {
	do { // Clear the buffer and prompt the user
		clearBuff();
		cout << INDENT << prompt;
		cin >> input;

		// Notify the user if value is invalid
		if (!cin) { cout << INDENT << "ERROR: Invalid input. Please enter a numeric value." << endl; }
		// Notify the user if the value is negative
		else if (input < 0) { cout << INDENT << "ERROR: Negative input. Please enter a positive value." << endl; }
		// Continue if the valie is a valid positvie input
		else {}
	} while (!cin || input < -1);
}

// Function definition: Get a valid boolean input from the user
void getBool(bool& var, const string prompt) {
	// Declare local variable(s)
	char input;

	// Get a character from the user and ensure that it is either Y or N
	getChar(input, prompt);
	while (toupper(input) != 'Y' && toupper(input) != 'N') {
		// Notify the user if the input is invalid and re-attempt input
		cout << INDENT << "ERROR: Invalid input. Please enter Y or N." << endl;
		getChar(input, prompt);
	}

	// Set the value of var based on the input
	var = ((toupper(input) == 'Y') ? true : false);
}

// Function definition: Get a valid date with MM/DD/YYYY format
void getDate(char date[], int size, const string prompt) {
	// Declare local variable(s)
    int    month,
		   day,
		   year;
    char   slash_1,
		   slash_2;
	string input{ "" },
		   date_str{ "" };

	// Loop until a valid date is entered
    while (true) {
		// Get the date input as a string
        string input;
        getStr(input, prompt);

        istringstream iss(input);
        if (iss >> month >> slash_1 >> day >> slash_2 >> year
            && slash_1 == '/' && slash_2 == '/' 
            && month >= 1 && month <= 12 
            && day >= 1 && day <= 31 
            && year >= 1 && year <= 9999) {

			// Parse the string date into the character array
			date_str = iss.str();
			for (int i = 0; i < date_str.length() && i < size; i++) {
				date[i] = date_str[i];
			}
			date[min(date_str.length(), static_cast<size_t>(size))] = '\0';
            break;
        }
		else { cout << INDENT << "ERROR: Invalid date format. Please enter MM/DD/YYYY.\n"; }
    }
}

// Function definition: Construct a text block (header / footer)
string textBlock(const vector<string>& title) {
	// Declare local variable(s)
	string text_out{ "" };
	int    text_buffer{ 0 };

	// Construct a formatted block with centered text using iteration
	text_out += string(F_WIDTH, '*') + '\n';
	for (const auto& line : title) {
		// Format each line using a text buffer to center the text
		text_buffer = (F_WIDTH - 2 - line.length()) / 2;
		text_out += "*" + string(text_buffer, ' ') + line + string(text_buffer + line.length() % 2, ' ') + "*\n";
	}
	text_out += string(F_WIDTH, '*') + '\n';

	// Return the formatted block
	return text_out;
}

// Function definition: Display an option menu
int optionMenu(const bool& patient_exists) {
	// Declare local variable(s)
	int input{ 0 };

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Health Care Options, Inc.", "Patient Management"});

	// Display menu options (fade out the print and save options until at least one patient has been entered)
	cout << endl << INDENT << "1. Patients";
	cout << endl << INDENT << "2. Employees";
	cout << endl << INDENT << "3. Equipment";
	cout << endl << INDENT << "4. Exit" << endl << endl;

	// Get and validate user input
	getNum(input, "Enter selection (number only): ");
	while (input < 1 || input > 4) {
		// Re-attempt input
		cout << INDENT << "ERROR: Input out of range. Please enter a number between 1 and 4." << endl;
		getNum(input, "Enter selection (number only): ");
	}
	cout << endl; // Extra line after input

	// Return valid user input
	return input;
}

// Function definition: Display patient submenu
void patientSubmenu(vector<Patient>& patients, const bool& patient_exists, mt19937& gen, uniform_int_distribution<int>& dist, const vector<Service>& services, Nurse** nurses, int count_nurses, Aide** aides, int count_aides, caseManager** case_managers, int count_case_managers) {
	// Declare local variable(s)
	int input;

	do {
		// Clear the screen and display header
		system("cls");
		cout << textBlock({ "Patient Menu" }) << endl;

		// Display submenu
		cout << endl << INDENT << "1. Add new patient manually";
		cout << endl << INDENT << "2. Read patient information from file";
		cout << endl << INDENT << "3. Delete existing patient";
		cout << endl << INDENT << "4. Create visit for patient";
		cout << endl << INDENT << "5. Assign case manager to patient";
		cout << endl << INDENT << "6. Print patient report";
		cout << endl << INDENT << "7. Save patients report";
		cout << endl << INDENT << "8. Incrase patient age";
		cout << endl << INDENT << "9. Return to main menu" << endl << endl;

		// Get and validate user input
		getNum(input, "Enter selection (number only): ");
		while (input < 1 || input > 9) {
			// Re-attempt input
			cout << INDENT << "ERROR: Input out of range. Please enter a number between 1 and 9." << endl;
			getNum(input, "Enter selection (number only): ");
		}

		// Opperate based on the choice
		switch (input) {
		case 1: getPatientData(patients, gen, dist); break;
		case 2: importPatientData(patients, gen, dist); break;
		case 3: deletePatientData(patients); break;
		case 4: createVisit(patients, services, nurses, count_nurses, aides, count_aides); break;
		case 5: assignCaseManager(patients, case_managers, count_case_managers); break;
		case 6: printPatients(patients); break;
		case 7: savePatients(patients); break;
		case 8: increasePatientAge(patients); break;
		}
	} while (input != 9);
}

// Function definition: Display employee submenu
void employeeSubmenu(Nurse** nurses, int count_nurses, Aide** aides, int count_aides, caseManager** case_managers, int count_case_managers) {
	// Declare local variable(s)
	int input;

	do {
		// Clear the screen and display header
		system("cls");
		cout << textBlock({ "Employee Menu" }) << endl;

		// Display submenu
		cout << endl << INDENT << "1. Print employee report";
		cout << endl << INDENT << "2. Return to main menu" << endl << endl;

		// Get and validate user input
		getNum(input, "Enter selection (number only): ");
		while (input < 1 || input > 2) {
			// Re-attempt input
			cout << INDENT << "ERROR: Input out of range. Please enter a number between 1 and 2." << endl;
			getNum(input, "Enter selection (number only): ");
		}

		// Operate based on the choice
		switch (input) {
		case 1:
			// Output employee data to the screen
			system("cls");
			cout << textBlock(vector<string>{"Health Care Options, Inc.", "Employee List"}) << endl;
			cout << INDENT << "Nurses:\n";
			showEmployees(nurses, count_nurses, "Nurses", false);                      // false: flag for full output
			cout << INDENT << "Aides:\n";
			showEmployees(aides, count_aides, "Aides", false);                         // false: flag for full output
			cout << INDENT << "Case Managers:\n";
			showEmployees(case_managers, count_case_managers, "Case Managers", false); // false: flag for full output
			cout << textBlock(vector<string>{"End of Report"});
			wait();
		}
	} while (input != 2);
}

// Function definition: Display equipment submenu
void equipmentSubmenu(vector<Equipment*>& equipment) {
	// Declare local variable(s)
	int input;

	do {
		// Clear the screen and display header
		system("cls");
		cout << textBlock({ "Equipment Menu" }) << endl;

		// Display submenu
		cout << endl << INDENT << "1. Print equipment list";
		cout << endl << INDENT << "2. Produce depreciation schedule";
		cout << endl << INDENT << "3. Return to main menu" << endl << endl;

		// Get and validate user input
		getNum(input, "Enter selection (number only): ");
		while (input < 1 || input > 3) {
			// Re-attempt input
			cout << INDENT << "ERROR: Input out of range. Please enter a number between 1 and 3." << endl;
			getNum(input, "Enter selection (number only): ");
		}

		// Operate based on the choice
		switch (input) {
		case 1: showEquipmentList(equipment); cout << endl; wait();  break;
		case 2: showDepreciationSchedule(equipment); break;
		}
	} while (input != 3);
}

// Function definition: Display deprecation schedule
void showDepreciationSchedule(vector<Equipment*>& equipment) {
	// Clear the screen and display header
	system("cls");
	showEquipmentList(equipment);
	cout << endl;

	// Get the equipment ID from the user
	int id;
	getNum(id, "Enter Equipment ID: ");

	// Clear the screen and display header
	system("cls");
	cout << textBlock({ "Health Care Options, Inc.", "Depreciation Schedule" });

	// Depreciation schedule
	for (auto& e : equipment) {
		if (e->getId() == id) {
			e->depreciate(cout);
			cout << textBlock(vector<string>{"End of Report"});
			wait();
			return;
		}
	}
}

// Function definition: Notify the user when the maximum number of patients has been reached
void patientLimitReached() {
	// Clear the screen and display the message
	system("cls");
	cout << INDENT << "Heaalth Care Options, Inc. is not accepting new patients at this time." << endl;
	wait();
}

// Function definition: Validate input ID and return the index of the patient
void validateID(int& var, const vector<Patient>& patients) {
	// Declare local variable(s)
	int idx;

	do {
		idx = -1; // Reset each loop

		// Get patient ID from the user
		getNum(var, "Enter the ID of the patient (1-1000, 0 to escape): ");

		// First, check if the user exited by entering 0
		if (var == 0) { var = -1; return; } // If so, exit

		// If not, iterate over the patient vector to find a matching ID
		for (int i = 0; i < patients.size(); i++) {
			if (patients[i].getId() == var) {
				idx = i;
				break;
			}
		}

		// If no matching ID was found, notify the user and re-attempt input
		if (idx == -1) { cout << INDENT << "ERROR: No patient found with that ID. Please try again." << endl; }
	} while (idx == -1);
	var = idx;
}

// Function definition: Get patient data from manual input
void getPatientData(vector<Patient>& patients, mt19937& gen, uniform_int_distribution<int>& dist) {
	// Before doing anything, ensure that the maximum number of patients has not been reached
	if (patients.size() >= MAX_PATIENTS) {
		patientLimitReached();
		return;
	}

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient Information"}) << endl;

	// Declare local variable(s)
	int    patient_id = dist(gen); // Random ID between 1 and 1000
	string patient_name_first,
		   patient_name_last,
		   patient_address;
	int    patient_age;
	float  patient_height,
		   patient_weight;
	char   patient_gender;
	bool   patient_is_ambulatory;
	int    rate{ 0 };

	// Get patient data from user input
	getStr(patient_name_first, "First name: ");
	getStr(patient_name_last, "Last name: ");
	getStr(patient_address, "Street address: ");

	do { // Ensure that age is a reasonable value that is non-negative
		getNum(patient_age, "Age (full years): ");
		if (patient_age < 0) { cout << INDENT << "ERROR: Age cannot be negative.\n"; }
		else if (patient_age < 1 || patient_age > 120) { cout << INDENT << "ERROR: Age must be between 1 and 120.\n"; }
	} while (patient_age < 1 || patient_age > 120);

	do { // Ensure that heigh is a reasonable value that is non-negative
		getNum(patient_height, "Height (inches): ");
		if (patient_height < 0.0) { cout << INDENT << "ERROR: Height cannot be negative.\n"; }
	} while (patient_height < 0.0);

	do { // Ensure that weight is a reasonable value that is non-negative
		getNum(patient_weight, "Weight (lbs): ");
		if (patient_weight < 0.0) { cout << INDENT << "ERROR: Weight cannot be negative.\n"; }
	} while (patient_weight < 0.0);

	do { // Ensure that the gender is M or F
		getChar(patient_gender, "Gender (M or F): ");
		patient_gender = toupper(patient_gender);
		if (patient_gender != 'M' && patient_gender != 'F') { cout << INDENT << "ERROR: Invalid entry. Please enter M or F.\n"; }
	} while (patient_gender != 'M' && patient_gender != 'F');

	getBool(patient_is_ambulatory, "Is patient ambulatory (Y or N): ");

	// Create the patient object
	Patient p(patient_id,
		patient_name_first,
		patient_name_last,
		patient_address,
		patient_age,
		patient_height,
		patient_weight,
		patient_gender,
		patient_is_ambulatory);

	do { // Geth the heart rate readings
		getRate(rate, "Please enter a heart rate (-1 to end entry): ");
	} while (p.addHeartRate(rate));

	// Update the patient vector
	patients.push_back(p);
}

// Function definition: Import patient data from file
void importPatientData(vector<Patient>& patients, mt19937& gen, uniform_int_distribution<int>& dist) {
	// Before doing anything, ensure that the maximum number of patients has not been reached
	if (patients.size() >= MAX_PATIENTS) {
		patientLimitReached();
		return;
	}

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient Information"}) << endl;

	// Declare local variable(s)
	ifstream file_in;
	string   file_name;
	int      patient_id = dist(gen); // Random ID between 1 and 1000
	string   patient_name_first,
		     patient_name_last,
		     patient_address;
	int      patient_age;
	float    patient_height,
		     patient_weight;
	char     patient_gender,
		     patient_is_ambulatory_char;
	bool     patient_is_ambulatory;
	int      rate{ -1 };

	do { // Get the file name from the user
		getStr(file_name, "Enter the name of the input file: ");
		file_in.open(file_name);

		// Notify the user if the specified file failed to open
		if (!file_in) { cout << INDENT << "ERROR: Failed to open file. Please check the file name and try again." << endl; }
	} while (!file_in);

	// Import the patient data from the input file and close the file
	getline(file_in, patient_name_first);
	getline(file_in, patient_name_last);
	getline(file_in, patient_address);
	file_in >> patient_age;
	file_in >> patient_height;
	file_in >> patient_weight;
	file_in >> patient_gender;
	file_in >> patient_is_ambulatory_char;
	if (toupper(patient_is_ambulatory_char) == 'Y') { patient_is_ambulatory = true; }
	else { patient_is_ambulatory = false; }

	// Create the patient object
	Patient p(patient_id,
		patient_name_first,
		patient_name_last,
		patient_address,
		patient_age,
		patient_height,
		patient_weight,
		patient_gender,
		patient_is_ambulatory);

	// Import heart rate data
	while (!file_in.eof()) {
		file_in >> rate;
		p.addHeartRate(rate);
	}

	// Close the file
	file_in.close();

	// Update the patient vector
	patients.push_back(p);

	// Notify the user if the data loaded successfully and wait for the user to continue
	cout << endl << INDENT << "Patient data loaded successfully." << endl;
	wait();
}

// Function definition: Delete existing patient data
void deletePatientData(vector<Patient>& patients) {
	// Declare local variable(s)
	int  patient_id;
	bool remove_patient = false;

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient Removal"}) << endl;

	// Get the patient ID from the user
	getNum(patient_id, "Please enter the ID of the patient to be removed (1-1000): ");
	while (patient_id < 1 || patient_id > 1000) { // Ensure that the entered ID is valid
		cout << INDENT << "ERROR: Input out of range. Please enter a valid ID." << endl;
		getNum(patient_id, "Please enter the ID of the patient to be removed (1-1000): ");
	}

	// Search for the patient ID in the patient vector
	for (size_t i = 0; i < patients.size(); ++i) {
		// If a patient ID matches, continue with the deletion process
		if (patients[i].getId() == patient_id) {
			// Dispaly header and patient details
			cout << endl << textBlock(vector<string>{"Patient Data"});
			cout << patients[i];
			cout << endl << string(F_WIDTH, '*') << endl << endl;

			// Confirm if the user wants to delete the patient data
			getBool(remove_patient, "Do you wish to proceed in deleting this patient (Y or N): ");

			// If true, remove the patient
			if (remove_patient == true) {
				patients.erase(patients.begin() + i);
				cout << INDENT << "Patient removed." << endl;
			}
			// Otherwise, notify the user of the cancelation
			else {
				cout << INDENT << "Deletion canceled." << endl;
			}

			// Wait for the user then return to exit
			wait();
			return;
		}
	}

	// If no matching patient ID was found, notify the user and wait to exit
	cout << INDENT << "ERROR: Patient ID not found." << endl;
	wait();
}

// Function definition: Create a visit for an existing patient
void createVisit(vector<Patient>& patients, const vector<Service>& services, Nurse** nurses, const int& count_nurses, Aide** aides, const int& count_aides) {
	// Declare local variable(s) and constant(s)
	const int date_size{ 20 };
	int  patient_idx,
		 visit_service_idx,
		 visit_id,
		 nurse_id,
		 nurse_idx,
		 aide_id,
		 aide_idx;
	char visit_date[date_size];

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Create Visit"}) << endl;

	// Get a valid patient ID from the user and store the index of the patient
	validateID(patient_idx, patients);
	cout << endl; // Extra line after input

	// Escape if the user entered 0 to exit
	if (patient_idx == -1) { return; }

	// Get visit data from user input
	getNum(visit_id, "Enter visit ID: ");
	getDate(visit_date, date_size, "Enter visit date (MM/DD/YYYY): ");
	Visit v(visit_id, visit_date);

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Create Visit"}) << endl;

	// Display the available nurses
	showEmployees(nurses, count_nurses, "Nurses", true); // true: flag for short output

	do { // Get a valid nurse ID from the user and store the index of the nurse (if applicable)
		getNum(nurse_id, "Enter the ID of the Nurse to assign (enter 0 if none): ");
		if (nurse_id == 0) { break; } // Escape if the user does not want to assign a nurse

		// Try to find the nurse
		nurse_idx = findEmployee(nurse_id, nurses, count_nurses);
		if (nurse_idx == -1) { cout << INDENT << "ERROR: Nurse not found. Please try again." << endl; }
	} while (nurse_id != 0 && nurse_idx == -1);

	// Only assign if a valid nurse was found
	if (nurse_id != 0) { v.setNurse(*nurses[nurse_idx]); }

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Create Visit"}) << endl;

	// Display the available aides
	showEmployees(aides, count_aides, "Aides", true); // true: flag for short output

	do { // Get a valid aide ID from the user and store the index of the aide (if applicable)
		getNum(aide_id, "Enter the ID of the Aide to assign (enter 0 if none): ");
		if (aide_id == 0) { break; } // Escape if the user does not want to assign a aide

		// Try to find the aide
		aide_idx = findEmployee(aide_id, aides, count_aides);
		if (aide_idx == -1) { cout << INDENT << "ERROR: Aide not found. Please try again." << endl; }
	} while (aide_id != 0 && aide_idx == -1);

	// Only assign if a valid aide was found
	if (aide_id != 0) { v.setAide(*aides[aide_idx]); }

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Create Visit"}) << endl;

	// Display the available services
	displayServices(services);

	do { // Get a valid service ID from the user and add the service to the visit
		getService(visit_service_idx, "Enter the ID of the service to add (or enter 0 to quit): ", services);
		if (visit_service_idx != -1) {
			v.addService(services[visit_service_idx]);
			cout << INDENT << "Service added to visit." << endl;
		}
	} while (visit_service_idx != -1);

	// Add the visit to the patient object
	patients[patient_idx].addVisit(v);
}

// Function definition: Assign a case manager
void assignCaseManager(vector<Patient>& patients, caseManager** case_managers, const int& count_case_managers) {
	// Declare local variable(s)
	int patient_idx,
		case_manager_id,
		case_manager_idx;

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Assign Case Manager"}) << endl;

	// Get a valid patient ID from the user and store the index of the patient
	validateID(patient_idx, patients);
	cout << endl; // Extra line after input

	// Escape if the user entered 0 to exit
	if (patient_idx == -1) { return; }

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Assign Case Manager"}) << endl;

	// Display the available case managers
	showEmployees(case_managers, count_case_managers, "Case Managers", true); // true: flag for short output

	do { // Get a valid aide ID from the user and store the index of the aide (if applicable)
		getNum(case_manager_id, "Enter the ID of the Case Manager to assign (enter 0 if none): ");
		if (case_manager_id == 0) { break; } // Escape if the user does not want to assign a aide

		// Try to find the aide
		case_manager_idx = findEmployee(case_manager_id, case_managers, count_case_managers);
		if (case_manager_idx == -1) { cout << INDENT << "ERROR: Aide not found. Please try again." << endl; }
	} while (case_manager_id != 0 && case_manager_idx == -1);

	// Only assign if a valid aide was found
	if (case_manager_id != 0) { patients[patient_idx].setCaseManager(*case_managers[case_manager_idx]); }
}

// Function definition: Build a list all of the patient data
void buildPatientList(ostream& output, const vector<Patient>& patients) {
	// Declare local variable(s)
	bool first = true;

	// Dispaly header
	output << textBlock(vector<string>{"Patient List"});

	// Iterate through the patient vector and output the data for each patient
	for (const auto& patient : patients) {
		if (!first) { output << string(F_WIDTH, '*') << endl; }
		first = false;
		output << patient;
		output << endl;
	}

	// Display footer
	output << textBlock(vector<string>{"End of Report"});
}

// Function definition: Print patient data to the screen
void printPatients(const vector<Patient>& patients) {
	// Clear the screen and print the patient list to the screen and wait for the user to continue
	system("cls");
	buildPatientList(cout, patients);
	wait();
}

// Function definition: Export patient data to a file
void savePatients(const vector<Patient>& patients) {
	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Patient List"}) << endl << endl;

	// Get the output file name from the user
	string file_name = "";
	getStr(file_name, "Enter the name of the output file: ");
	ofstream file_out(file_name);

	// Export the patient list to the specified file and wait for the user to continue
	buildPatientList(file_out, patients);
	file_out.close();
	wait();
}

// Function definition: Increase patient age
void increasePatientAge(vector<Patient>& patients) {
	// Declare local variable(s)
	int idx = 0;

	// Clear the screen and dispaly header
	system("cls");
	cout << textBlock(vector<string>{"Increase Patient Age"}) << endl;

	// Display a list of current patients
	showPatientList(patients);

	// Get a valid patient ID from the user and store the index of the patient
	validateID(idx, patients);

	if (idx == -1) { return; }
	else {
		// Display patient information
		Patient& p = patients[idx];
		cout << endl << INDENT << "Patient Information:\n";
		cout << p;

		// Confirm that the user wants to increase the patient's age
		bool confirm;
		cout << endl;
		getBool(confirm, "Increase age by 1 year? (Y/N): ");

		// Increase patient age (if chosen)
		if (confirm) {
			++p;
			cout << endl << INDENT << "Age updated successfully";
		}
		else {
			cout << endl << INDENT << "Updated cancelled";
		}

		// Display patient information
		cout << endl << INDENT << "Patient Information:\n";
		cout << p;
		wait();
		return;
	}
}

// Function definition: Show patient list
void showPatientList(vector<Patient>& patients) {
	// Clear the screen and display header
	system("cls");
	cout << textBlock({ "Patient Selection List" }) << endl;

	// Sort patients by first name
	sort(patients.begin(), patients.end());
	
	// Display list header information
	cout << INDENT << setw(10) << left << "ID" << setw(25) << left << "Name" << endl;
	cout << INDENT << string(35, '*') << endl;

	// Display the patient information
	for (const auto& p : patients) {
		cout << INDENT << setw(10) << left << p.getId() << setw(25) << left << (p.getFirstName() + " " + p.getLastName()) << endl;
	}
	cout << endl;
}

// Function definition: Load services from file
bool loadServices(vector<Service>& services) {
	// Declare local variable(s)
	ifstream file_in(FILE_NAME_SERVICE);
	int      service_id;
	string   service_name;

	// Throw an error if file fails to open
	if (!file_in) {
		cout << INDENT << "ERROR: Failed to open service data file. Please check that " << FILE_NAME_SERVICE << " is in the correct directory and try again." << endl;
		return false; // Error flag
	}

	// Import the services
	while (file_in >> service_id) {
		file_in.ignore(); // Ignore the newline character after the service ID
		getline(file_in, service_name);
		services.emplace_back(service_id, service_name);
	}

	// Close the file
	file_in.close();
	return true; // Success flag
}

// Function definition: Display services
void displayServices(const vector<Service>& services) {
	// Iterate through the service vector and output the data for each service
	cout << INDENT << "The following serivces are currently offered by HCO:" << endl << endl;
	cout << INDENT << setw(32) << left << "Name" << setw(32) << left << "ID" << endl;
	cout << INDENT << string(64, '-') << endl;
	for (const auto& service : services) {
		cout << INDENT << setw(32) << left << service.getName() << setw(32) << left << service.getId() << endl;
	}
	cout << endl; // Extra line after output
}

// Function definition: Get a service ID from the user and return the index of the service
void getService(int& var, const string prompt, const vector<Service>& services) {
	// Declare local variable(s)
	int idx;

	do {
		idx = -1; // Reset each loop

		// Get service ID from the user
		getNum(var, prompt);

		// First, check if the user exited by entering 0
		if (var == 0) { var = -1; return; } // If so, exit

		// If not, iterate over the service vector to find a matching ID
		for (int i = 0; i < services.size(); i++) {
			if (services[i].getId() == var) {
				idx = i;
				break;
			}
		}

		// If no matching ID was found, notify the user and re-attempt input
		if (idx == -1) { cout << INDENT << "ERROR: No service found with that ID. Please try again." << endl; }
	} while (idx == -1);
	var = idx;
}

// Function definition: Load equipment from file
void loadEquipment(vector<Equipment*>& equipment) {
	// Declare local variable(s)
	ifstream file_in(FILE_NAME_EQUIPMENT);

	// Ensure that the file opened successfully
	if (!file_in) {
		cout << INDENT << "ERROR: Failed to open equipment data file. Please check that " << FILE_NAME_EQUIPMENT << " is in the correct directory and try again." << endl;
		return;
	}

	// Import the equipment
	while (!file_in.eof()) {
		// Declare local variable(s)
		int id;
		string name;
		string purchase_date_str;
		double original_cost;
		int useful_life;
		double salvage_value;
		string extra;

		// Read equipment data from the file
		file_in >> id;
		file_in.ignore();
		getline(file_in, name);
		getline(file_in, purchase_date_str);
		file_in >> original_cost;
		file_in >> useful_life;
		file_in >> salvage_value;
		file_in.ignore();
		getline(file_in, extra);

		// Convert the date string to a Date object
		int month = 0, day = 0, year = 0;
		char slash_1, slash_2;
		stringstream iss(purchase_date_str);
		iss >> month >> slash_1 >> day >> slash_2 >> year;
		Date purchase_date(month, day, year);

		// Create a new Equipment object and add it to the vector
		if (useful_life <= 5) { equipment.push_back(new Monitor(id, name, purchase_date, original_cost, useful_life, salvage_value, extra)); }
		else { equipment.push_back(new Mobility(id, name, purchase_date, original_cost, useful_life, salvage_value, extra)); }
	}
}

// Function definition: Show equipment list
void showEquipmentList(vector<Equipment*>& equipment) {
	// Clear the screen and display header
	system("cls");
	cout << textBlock({ "Equipment List" }) << endl;

	// Sort pointers by ID using lambda
	sort(equipment.begin(), equipment.end(), [](Equipment* a, Equipment* b) { return *a < *b; });

	// Display the equipment information headers
	cout << setw(6) << left << "ID"
		<< setw(24) << left << "Name"
		<< setw(10) << left << "Date"
		<< setw(8) << right << "Cost"
		<< setw(5) << right << "Life"
		<< setw(8) << right << "Salvage"
		<< setw(2) << "  "
		<< setw(17) << left << "Display/Operation" << endl;

	// Display the equipment information
	for (const auto& e : equipment) {
		// Declare local variable(s)
		string type;

		// Deter
		if (dynamic_cast<Monitor*>(e)) { type = "Monitor"; }
		else if (dynamic_cast<Mobility*>(e)) { type = "Mobility"; }

		// Display equipment information
		cout << fixed << setprecision(2)
			<< setw(6) << left << e->getId()
			<< setw(24) << left << e->getName()
			<< setw(10) << left << e->getPurchaseDate()
			<< setw(8) << right << e->getOriginalCost()
			<< setw(5) << right << e->getUsefulLife()
			<< setw(8) << right << e->getSalvageValue()
			<< setw(2) << "  "
			<< setw(17) << left << type << endl;
	}
}

// Function definition: Load employee data from file (template function to handle multiple employee types)
template<typename T>
void loadEmployeeData(T**& emp_array, int& emp_count, const string& file_name) {
	// Declare local variabl(s)
	int      id;
	string   name_first, name_last;
	ifstream file_in(file_name);

	// Notify the user and exit the function if the file fails to load
	if (!file_in) {
		cout << INDENT << "ERROR: Could not open " << file_name << endl;
		return;
	}

	// First pass: Count number of employee entries
	string line;
	while (file_in >> line) {
		file_in.ignore(); // Ignore the newline character
		getline(file_in, line);
		getline(file_in, line);
		getline(file_in, line);
		getline(file_in, line);
		emp_count++;
	}

	// Clear the file read
	file_in.clear();
	file_in.seekg(0);

	// Declare the employee array based on the count
	emp_array = new T* [emp_count];

	// Second pass: Import the employee data from the input file
	for (int i = 0; i < emp_count; i++) {
		// Import the data common to all employee types
		file_in >> id;
		file_in.ignore();
		getline(file_in, name_first);
		getline(file_in, name_last);

		// Nurse-specific data
		if constexpr (is_same<T, Nurse>::value) {
			// Declare local variable(s)
			float wage;
			string designation;

			// Import the nurse-specific data
			file_in >> wage;
			file_in.ignore();
			getline(file_in, designation);

			// Update the employee vector
			emp_array[i] = new Nurse(id, name_first, name_last, wage, designation);
		}

		// Aid-specific data
		else if constexpr (is_same<T, Aide>::value) {
			// Declare local variable(s)
			float wage;
			string certification;

			// Import the aide-specific data
			file_in >> wage;
			file_in.ignore();
			getline(file_in, certification);

			// Update the employee vector
			emp_array[i] = new Aide(id, name_first, name_last, wage, certification);
		}

		// Case manager-specific data
		else if constexpr (is_same<T, caseManager>::value) {
			// Declare local variable(s)
			float salary;
			string degree;

			// Import the case manager-specific data
			file_in >> salary;
			file_in.ignore();
			getline(file_in, degree);

			// Update the employee vector
			emp_array[i] = new caseManager(id, name_first, name_last, salary, degree);
		}
	}

	// Close the input file
	file_in.close();
}

// Function definition: Display employee data (template function to handle multiple employee types)
template <typename T>
void showEmployees(T** emp_array, const int& emp_count, string emp_type, bool short_output) {
	// Opperate based on the value of short_output
	if (short_output) { // Short output (name and ID only)
		// Display header
		cout << INDENT << "The following " << emp_type << " are currently employed by HCO:" << endl << endl;

		// Iterate through the employee vector and output the data for each employee
		cout << INDENT << setw(32) << left << "Name" << setw(32) << left << "ID" << endl;
		cout << INDENT << string(64, '-') << endl;
		for (int i = 0; i < emp_count; i++) {
			emp_array[i]->printDetails(cout, I_WIDTH, true); // true: flag for short output
		}
		cout << endl; // Extra line after output
	}
	else { // Full output (all employee details)
		// Declare local variable(s)
		string att1, att2;

		// Set the attribute labels based on the employee type
		if (emp_type == "Nurses") {
			att1 = "Hourly Wage";
			att2 = "Designation";
		}
		else if (emp_type == "Aides") {
			att1 = "Hourly Wage";
			att2 = "Certification";
		}
		else if (emp_type == "Case Managers") {
			att1 = "Salary";
			att2 = "Degree";
		}

		// Iterate through the employee vector and output the data for each employee
		cout << INDENT << setw(8) << left << "ID" << setw(20) << left << "Employee Name" << setw(16) << att1 << setw(20) << att2 << endl;
		cout << INDENT << string(64, '-') << endl;
		for (int i = 0; i < emp_count; i++) {
			emp_array[i]->printDetails(cout, I_WIDTH, false); // false: flag for full output
		}
		cout << endl; // Extra line after output
	}
}

// Function definition: Find an employee by ID and return the index (template function to handle multiple employee types)
template <typename T>
int findEmployee(int id, T** emp_array, const int& emp_count) {
	// Iterate through the employee vector to find a matching ID and return the index if found
	for (int i = 0; i < emp_count; i++) {
		if (emp_array[i]->getId() == id) {
			return i;
		}
	}
	return -1; // Not found
}

// Function definition: Sort employees by last name (template function to handle multiple employee types)
template <typename T>
void sortEmployees(T** emp_array, const int& emp_count) {
	// Sort the employee array by last name in ascending order
	for (int i = 0; i < emp_count - 1; i++) {
		for (int j = 0; j < emp_count - i - 1; j++) {
			// Compare last names of adjacent employees and swap if they are out of order
			if (emp_array[j]->getLastName() > emp_array[j + 1]->getLastName()) {
				T* temp = emp_array[j];
				emp_array[j] = emp_array[j + 1];
				emp_array[j + 1] = temp;
			}
		}
	}
}

// Function definition: Display an exit message
void exit() {
	// Clear the screen, display the message, and wait for the user to press Enter
	system("cls");
	cout << textBlock(vector<string>{"Thank you for using the Patient Management System."});
	wait();
}