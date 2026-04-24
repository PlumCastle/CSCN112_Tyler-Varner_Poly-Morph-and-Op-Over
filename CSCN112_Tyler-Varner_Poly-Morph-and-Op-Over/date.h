// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#pragma once
#include <iostream>
#include <cstdlib>
#include <cctype>
#include <string>

// Define the Date class
class Date {
	friend std::ostream& operator<<(std::ostream& output, Date d);
	
public:
	// Constructor and destructor
	Date(int = 0, int = 0, int = 0);
	~Date();

	// Mutators (setters)
	void setDate(int, int, int);
	
private:
	int month;
	int day;
	int year;
};
