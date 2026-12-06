/***********************************************************************
// OOP345 Assignment 4, station module
//
// File	Station.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the station module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/01/2026      Beginning Station module
// Grace Currier-Moritsugu  12/01/2026      Fixing typos
// Grace Currier-Moritsugu  12/06/2026      Fixing error with id initialization
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <string>
#include <iomanip>
#include "Station.h"
#include "Utilities.h"
using namespace std;
namespace seneca {
    Station::Station(const std::string& strStation) {
        static std::size_t nextId = 1;
        m_id = nextId++;
        seneca::Utilities utils;
        auto beginning = strStation.find_first_not_of(' ');
        auto delimiter1 = strStation.find(utils.getDelimiter(), beginning);
        auto delimiter2 = strStation.find(utils.getDelimiter(), delimiter1 + 1);
        auto delimiter3 = strStation.find(utils.getDelimiter(), delimiter2 + 1);

        m_itemName = strStation.substr(beginning, delimiter1);
        m_nextSerial = std::stoi(strStation.substr(delimiter1 + 1, delimiter2 - delimiter1 - 1));
        m_stock = std::stoi(strStation.substr(delimiter2 + 1, delimiter3 - delimiter2 - 1));
        m_widthField = (utils.getFieldWidth() > m_widthField) ? utils.getFieldWidth() : m_widthField;
        m_description = strStation.substr(delimiter3 + 1);
    }

    const std::string& Station::getItemName() const {
        return m_itemName;
    }

    std::size_t Station::getNextSerialNumber() {
        return m_nextSerial++;
    }

    std::size_t Station::getQuantity() const {
        return m_stock;
    }
    
    void Station::updateQuantity() {
        if (m_stock != 0) {
            m_stock--;
        }
    }

    void Station::display(std::ostream& os, bool full) const {
        os 
            << std::setfill('0') << std::setw(3) << m_id << " | "  
            << std::setw(m_widthField) << m_itemName << " | " 
            << std::setfill('0') << std::setw(6) << m_nextSerial << std::setfill(' ') << " | ";
        if (full) {
            os 
                << std::setfill(' ') << std::setw(4) << m_stock
                << " | " << m_description;
        }
        os << std::endl;
    }
}
