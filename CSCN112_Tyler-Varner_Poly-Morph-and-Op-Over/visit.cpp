// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#include "visit.h"
#include <iomanip>
#include <cstring>
#include <cstdlib>

// Constructor (parameterized)
Visit::Visit(int v_id, const char v_date[])
    : visit_id(v_id) {
    setVisitDate(v_date);
}

// Destructor
Visit::~Visit() {}

// Accessors (getters)
int   Visit::getVisitId() const { return visit_id; }
Date  Visit::getVisitDate() const { return visit_date; }
Nurse Visit::getNurse() const { return visit_nurse; }
Aide  Visit::getAide() const { return visit_aide; }

// Mutators (setters)
void Visit::setVisitId(int v_id) { visit_id = v_id; }

void Visit::setVisitDate(const char v_date[]) {
	// Declare local variable(s)
    int m, d, y;

    // Parse date
    char buffer[20];
    strcpy_s(buffer, v_date);

	// Tokenize date and set visit_date
    tokenizeDate(buffer, m, d, y);
	visit_date.setDate(m, d, y);
}

void Visit::setNurse(const Nurse& v_nurse) { visit_nurse = v_nurse; }
void Visit::setAide(const Aide& v_aide) { visit_aide = v_aide; }

// Service functions
void Visit::addService(const Service& service) {
	services.push_back(service);
}

// Tokenization function
void Visit::tokenizeDate(char* c, int& month, int& day, int& year) {
	// Declare local variable(s)
	char seps[] = "/";
    char* token = nullptr;
	char* next_token = nullptr;

	// Get month
	token = strtok_s(c, seps, &next_token);
	month = atoi(token);

	// Get day
	token = strtok_s(nullptr, seps, &next_token);
	day = atoi(token);

	// Get year
	token = strtok_s(nullptr, seps, &next_token);
	year = atoi(token);
}

// Print function
void Visit::printVisit(std::ostream& output, const int& pad, const int& half) const {
    // Declare local variable(s) and set decimal precision
    int         quarter = half / 2;
    bool        first = true;
    std::string PADDING = std::string(pad, ' ');
    output << std::fixed << std::setprecision(2);

    // Display breaker line
    output << "\n" << PADDING << std::string(half * 2, '-');

    // Print visit info
    output << "\n" << PADDING
           << std::setw(quarter) << std::left << "Visit ID:"
           << std::setw(quarter) << std::left << visit_id
           << std::setw(quarter) << std::left << "Visit Date:"
           << std::setw(quarter) << std::left << visit_date;

    // Print Nurse and Aide details (if they exist)
    if (visit_nurse.getId() != 0) { output << "\n" << PADDING << std::setw(quarter) << std::left << "Nurse:" << std::setw(quarter) << std::left << visit_nurse.getFirstName() + " " + visit_nurse.getLastName(); }
    if (visit_aide.getId() != 0) { output << "\n" << PADDING << std::setw(quarter) << std::left << "Aide:" << std::setw(quarter) << std::left << visit_aide.getFirstName() + " " + visit_aide.getLastName(); }

    // Print Services
    for (const auto& service : services) {
        if (first) {
            output << "\n\n" << PADDING << std::setw(half) << "Services provided:";
            first = false;
        }
        else {
            output << "\n" << PADDING << std::setw(half) << std::string(half, ' ');
        }
        output << std::setw(half) << std::left << service.getName();
    }
    output << "\n";
}