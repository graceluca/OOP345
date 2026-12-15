/***********************************************************************
// OOP345 Assignment 4, Workstation module
//
// File	Workstation.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the Workstation module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/10/2026      Beginning Workstation module
/////////////////////////////////////////////////////////////////
***********************************************************************/
#ifndef SENECA_WORKSTATION_H
#define SENECA_WORKSTATION_H
#include <iostream>
#include <vector>
#include "CustomerOrder.h"
#include "Station.h"
namespace seneca {
    class Workstation : public Station {
        private:
            std::vector<CustomerOrder> m_orders;
            Workstation* m_pNextStation;
        public: 
            static inline std::vector<CustomerOrder> g_pending;
            static inline std::vector<CustomerOrder> g_completed;
            static inline std::vector<CustomerOrder> g_incomplete;
            Workstation(const std::string& strStation);

            Workstation(const Workstation& other) = delete;
            Workstation(Workstation&& other) noexcept = delete;
            Workstation& operator=(const Workstation& other) = delete;
            Workstation& operator=(Workstation&& other) noexcept = delete;

            void fill(std::ostream& os);
            bool attemptToMoveOrder();
            void setNextStation(Workstation* station = nullptr);
            Workstation* getNextStation() const;
            void display(std::ostream& os) const;
            Workstation& operator+=(CustomerOrder&& newOrder);
            
    };
}
#endif