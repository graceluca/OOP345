/***********************************************************************
// OOP345 Assignment 4, Workstation module
//
// File	Workstation.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the Workstation module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/14/2026      Beginning Workstation module
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include "CustomerOrder.h"
#include "Station.h"
#include "Workstation.h"
using namespace std;
namespace seneca {

    Workstation::Workstation(const std::string& strStation) : Station(strStation) {

    }

    void Workstation::fill(std::ostream& os) {
        if (m_orders.empty()) {
            m_orders.front().fillItem(*this, os);
        }
    }

    bool Workstation::attemptToMoveOrder() {
        if (m_orders.empty()) {
            auto it = m_orders.front();
            if (m_pNextStation != nullptr && (it.isOrderFilled() || Station::getQuantity == 0)) {
                m_pNextStation->m_orders.push_back(std::move(it));
                m_orders.erase(m_orders.begin());
                return true;
            }
            else if (m_pNextStation == nullptr && !it.isOrderFilled()) {
                g_incomplete.push_back(std::move(it));
                m_orders.erase(m_orders.begin());
            }
            else if (m_pNextStation == nullptr && it.isOrderFilled()) {
                g_completed.push_back(std::move(it));
                m_orders.erase(m_orders.begin());
            }
        }   
        return false;
    }

    void Workstation::setNextStation(Workstation* station) {
        m_pNextStation = station;
    }

    Workstation* Workstation::getNextStation() const {
        return m_pNextStation;
    }

    void Workstation::display(std::ostream& os) const {
        os 
            << Station::getItemName() << " --> " 
            << (m_pNextStation != nullptr ? m_pNextStation->getItemName() : "End of Line") 
            << std::endl;
    }

    Workstation& Workstation::operator+=(CustomerOrder&& newOrder) {
        m_orders.push_back(newOrder);
    }
}