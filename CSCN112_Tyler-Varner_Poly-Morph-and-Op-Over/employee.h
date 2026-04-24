// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#pragma once
#include <string>

// Define the Employee class
class Employee {
public:
	// Constructors and destructor
	Employee(int e_id = 0, std::string e_name_first = "", std::string e_name_last = "");
	Employee(const Employee&);
	~Employee();

	// Assigmnment operator
	Employee& operator=(const Employee&);

	// Accessors (getters)
	int         getId() const;
	std::string getFirstName() const;
	std::string getLastName() const;

	// Mutators (setters)
	void setId(int);
	void setFirstName(std::string);
	void setLastName(std::string);

	// Print function
	void printDetails(std::ostream&, const int&) const;

private:
	// Class attributes
	int*         id;
	std::string* name_first;
	std::string* name_last;
};