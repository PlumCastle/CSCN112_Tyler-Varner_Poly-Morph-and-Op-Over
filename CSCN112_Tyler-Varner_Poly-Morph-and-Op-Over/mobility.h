// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#pragma once
#include "equipment.h"
#include <iostream>
#include <string>

// Derive the Mobility class from the Equipment class
class Mobility : public Equipment {
public:
	// Constructors and destructor
	Mobility();
	Mobility(int, std::string, Date, double, int, double, std::string);
	~Mobility();

	// Accessors (getters)
	std::string getDisplayType() const;

	// Mutators (setters)
	void setDisplayType(std::string);

	// Function overrides
	void printDetails() const;
	void depreciate(std::ostream&) const override;

private:
	std::string operation_mode;

	// Helper functions
	void produceSchedule(std::ostream&, int, double, double, int, double) const;
};