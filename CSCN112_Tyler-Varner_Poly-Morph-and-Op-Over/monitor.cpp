// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#include "monitor.h"
#include <iomanip>

// Default constructor
Monitor::Monitor()
	: Equipment(),
	display_type("") {
}

// Parameterized constructor
Monitor::Monitor(int m_id, std::string m_name, Date m_purchase_date, double m_original_cost, int m_useful_life, double m_salvage_value, std::string m_display_type)
	: Equipment(m_id, m_name, m_purchase_date, m_original_cost, m_useful_life, m_salvage_value),
	display_type(m_display_type) {
}

// Destructor
Monitor::~Monitor() {}

// Accessors (getters)
std::string Monitor::getDisplayType() const { return display_type; }

// Mutators (setters)
void Monitor::setDisplayType(std::string m_display_type) { display_type = m_display_type; }

// Function definition: Print monitor details
void Monitor::printDetails() const {
	Equipment::printDetails();
	std::cout << "Display Type:        " << display_type << std::endl;
}

// Function definition: Display the straight-line depreciation schedule
void Monitor::depreciate(std::ostream& out) const {
    // Declare local variable(s)
    int period = 1;
    double book_value = getOriginalCost();
    double salvage = getSalvageValue();
    int life = getUsefulLife();
    double total = 0;

    // Depreciation type
    out << "                         ";
    out << "Straigh-Line Depreciation\n";

    // Display equipment info
    out << std::fixed << std::setprecision(2);
    out << std::string(15, ' ') << std::setw(25) << std::left << "Equipment ID:" << std::setw(25) << std::right << getId() << "\n";
    out << std::string(15, ' ') << std::setw(25) << std::left << "Equipment name:" << std::setw(25) << std::right << getName() << "\n";
    out << std::string(15, ' ') << std::setw(25) << std::left << "Original cost ($):" << std::setw(25) << std::right << book_value << "\n";
    out << std::string(15, ' ') << std::setw(25) << std::left << "Salvage value($):" << std::setw(25) << std::right << salvage << "\n";
    out << std::string(15, ' ') << std::setw(25) << std::left << "Useful life (years):" << std::setw(25) << std::right << life << "\n\n";

    // Display column headers
    out << std::string(10, ' ') << std::right // Right-justify all
        << std::setw(10) << "Period"
        << std::setw(30) << "Depreciation Expense ($)"
        << std::setw(20) << "Book Value ($)" << "\n";
    out << std::setw(70) << std::right << book_value << std::endl;

    // Recursively populate the schedule
    produceSchedule(out, period, book_value, salvage, life, total);
}

// Function definition: Produce the straight-line depreciation schedule
void Monitor::produceSchedule(std::ostream& out, int p, double bv, double sv, int ul, double t_dep) const {
    // Final recursion case
    if (p > ul) {
        // Display the total deprecation
        out << "\nTotal Depreciation: " << std::fixed << std::setprecision(2) << t_dep << "\n";
        return;
    }

    // Depreciation calculation
    double depreciation = (getOriginalCost() - sv) / ul;
    if (bv - depreciation < sv) { depreciation = bv - sv; }
    double new_bv = bv - depreciation;
    double new_t_dep = t_dep + depreciation;

    // Output data row
    out << std::string(10, ' ') << std::fixed << std::setprecision(2) << std::right // Right-justify all
        << std::setw(10) << p
        << std::setw(30) << depreciation
        << std::setw(20) << new_bv << "\n";

    // recursive call
    produceSchedule(out, p + 1, new_bv, sv, ul, new_t_dep);
}