/***********************************************************************
// OOP345 Assignment 4, LineManager module
//
// File	LineManager.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the LineManager module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/15/2026      Beginning LineManager module
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <algorithm>
#include "Workstation.h"
#include "LineManager.h"
using namespace std;
namespace seneca {
    void LineManager::display(std::ostream& os) const {
        std::for_each(m_activeLine.begin(), m_activeLine.end(),
            [&os](const Workstation& station) {
                station.display(os);
            });
    }
}