// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#include "equipment.h"
#include <iostream>

// Default constructor
Equipment::Equipment()
	: id(0),
	name(""),
	purchase_date(Date()),
	original_cost(0.0),
	useful_life(0),
	salvage_value(0.0) {
}

// Parameterized constructor
Equipment::Equipment(int e_id, std::string e_name, Date e_purcahse_date, double e_original_cost, int e_useful_life, double e_salvage_value)
	: id(e_id),
	name(e_name),
	purchase_date(e_purcahse_date),
	original_cost(e_original_cost),
	useful_life(e_useful_life),
	salvage_value(e_salvage_value) {
}

// Destructor
Equipment::~Equipment() {}

// Accessors (getters)
int         Equipment::getId() const { return id; }
std::string Equipment::getName() const { return name; }
Date        Equipment::getPurchaseDate() const { return purchase_date; }
double      Equipment::getOriginalCost() const { return original_cost; }
int         Equipment::getUsefulLife() const { return useful_life; }
double      Equipment::getSalvageValue() const { return salvage_value; }

// Mutators (setters)
void Equipment::setId(int e_id) { id = e_id; }
void Equipment::setName(std::string e_name) { name = e_name; }
void Equipment::setPurchaseDate(Date e_purchase_date) { purchase_date = e_purchase_date; }
void Equipment::setOriginalCost(double e_original_cost) { original_cost = e_original_cost; }
void Equipment::setUsefulLife(int e_useful_life) { useful_life = e_useful_life; }
void Equipment::setSalvageValue(double e_salvage_value) { salvage_value = e_salvage_value; }

// Function definition: print equipment details
void Equipment::printDetails() const {
	std::cout << "Equipment ID:        " << id << std::endl;
	std::cout << "Name:                " << name << std::endl;
	std::cout << "Purchase Date:       " << purchase_date << std::endl;
	std::cout << "Original Cost ($):   " << original_cost << std::endl;
	std::cout << "Useful Life (years): " << useful_life << std::endl;
	std::cout << "Salvage Value ($):   " << salvage_value << std::endl;
}

// Operator overlaod (less than)
bool Equipment::operator<(Equipment& other) const {
	return id < other.getId();
}