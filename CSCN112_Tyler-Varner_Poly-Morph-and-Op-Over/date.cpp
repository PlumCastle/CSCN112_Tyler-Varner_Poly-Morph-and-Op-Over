// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#include "Date.h"

// Overloaded output operator
std::ostream& operator<<(std::ostream& output, Date d) {
	output << std::to_string(d.month) + "/" + std::to_string(d.day) + "/" + std::to_string(d.year);
	return output;
}

// Constructor (parameterized)
Date::Date(int m, int d, int yyyy) {
	setDate(m, d, yyyy);
}

// Destructor
Date::~Date() {}

// Mutators (setters)
void Date::setDate(int  m, int d, int yyyy) {
	month = m;
	day = d;
	year = yyyy;
}