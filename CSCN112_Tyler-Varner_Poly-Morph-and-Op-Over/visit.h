// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#pragma once
#include "date.h"
#include "service.h"
#include "nurse.h"
#include "aide.h"
#include <string>
#include <vector>

// Define the Visit class
class Visit {
public:
	// Constructor and destructor
	Visit(int v_id = 0, const char v_date[] = "");
	~Visit();

	// Accessors (getters)
	int   getVisitId() const;
	Date  getVisitDate() const;
	Nurse getNurse() const;
	Aide  getAide() const;

	// Mutators (setters)
	void setVisitId(int);
	void setVisitDate(const char[]);
	void setNurse(const Nurse&);
	void setAide(const Aide&);

	// Service functions
	void addService(const Service&);

	// Print function
	void printVisit(std::ostream&, const int&, const int&) const;

private:
	// Tokenization function
	void tokenizeDate(char*, int&, int&, int&);

	// Class attributes
	int 	             visit_id;
	Date                 visit_date;
	Nurse				 visit_nurse;
	Aide				 visit_aide;
	std::vector<Service> services;
};