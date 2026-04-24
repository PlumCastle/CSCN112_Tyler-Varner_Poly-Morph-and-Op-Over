// Date: 2026-04-22
// Class: CSCN112
// Description: This is a C++ program that makes use of
//				operator overloading and polymorphism to manage
//              patient data for Health Care Options (HCO).

// Preprocessor directives
#pragma once
#include "employee.h"
#include "caseManager.h"
#include "visit.h"
#include <iostream>
#include <string>
#include <vector>

// Define the Patient class
class Patient {
	// Declare the insertion operator as a friend function to allow access to private members
	friend std::ostream& operator<<(std::ostream&, const Patient&);

public:
	// Constructors and destructor
	Patient();
	Patient(int p_id, std::string p_name_first, std::string p_name_last, std::string p_address, int p_age, float p_height, float p_weight, char p_gender, bool p_is_ambulatory);
	~Patient();

	// Accessors (getters)
	int              getId() const;
	std::string      getFirstName() const;
	std::string      getLastName() const;
	std::string      getAddress() const;
	int              getAge() const;
	float            getHeight() const;
	float            getWeight() const;
	char             getGender() const;
	bool             getIsAmbulatory() const;
	std::vector<int> getBpmReadings() const;
	caseManager      getCaseManager() const;

	// Mutators (setters)
	void setId(int p_id);
	void setFirstName(std::string);
	void setLastName(std::string);
	void setAddress(std::string);
	bool setAge(int);
	bool setHeight(float);
	bool setWeight(float);
	bool setGender(char);
	void setIsAmbulatory(bool);
	void setCaseManager(caseManager);

	// Heart rate functions
	bool   addHeartRate(const int&);
	int    returnHeartRate(const int&) const;
	int    returnHeartRateCount() const;
	void   sortHeartRates();
	int    getMinHeartRate() const;
	int    getMaxHeartRate() const;
	double getAverageHeartRate() const;

	// Visit function
	void addVisit(const Visit&);

	// Operator overloads
	Patient& operator++();
	Patient& operator++(int);
	bool operator<(const Patient&) const;

private:
	// Class attributes
	int                id;
	std::string        name_first;
	std::string        name_last;
	std::string        address;
	int                age;
	float              height;
	float              weight;
	char               gender;
	bool               is_ambulatory;
	std::vector<int>   bpm_readings;
	std::vector<Visit> visits;
	caseManager        case_manager;
};