/***********************************************************************
// OOP345 Assignment 4, LineManager module
//
// File	LineManager.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the LineManager module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/15/2026      Beginning LineManager module
/////////////////////////////////////////////////////////////////
***********************************************************************/
#ifndef SENECA_LINEMANAGER_H
#define SENECA_LINEMANAGER_H
#include <iostream>
#include <vector>
#include "Workstation.h"
namespace seneca {
    class LineManager {
        private:
            std::vector<Workstation*> m_activeLine;
            std::size_t m_cntCustomerOrder;
            Workstation* m_firstStation;
        public: 
            LineManager(const std::string& file, const std::vector<Workstation*>& stations);
            void reorderStations();
            bool run(std::ostream& os);
            void display(std::ostream& os) const;
    };
}
#endif