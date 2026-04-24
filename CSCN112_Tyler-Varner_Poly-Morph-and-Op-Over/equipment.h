// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#pragma once
#include "date.h"
#include <iostream>
#include <string>

// Define the Equipment class
class Equipment {
public:
	// Constructors and destructor
	Equipment();
	Equipment(int, std::string, Date, double, int, double);
	virtual ~Equipment();

	// Accessors (getters)
	int         getId() const;
	std::string getName() const;
	Date        getPurchaseDate() const;
	double      getOriginalCost() const;
	int         getUsefulLife() const;
	double      getSalvageValue() const;

	// Mutators (setters)
	void setId(int);
	void setName(std::string);
	void setPurchaseDate(Date);
	void setOriginalCost(double);
	void setUsefulLife(int);
	void setSalvageValue(double);

	// Other member functions
	void printDetails() const;
	virtual void depreciate(std::ostream&) const = 0;

	// Operator overloads
	bool operator<(Equipment& other) const;

private:
	int         id;
	std::string name;
	Date        purchase_date;
	double      original_cost;
	int         useful_life;
	double      salvage_value;
};