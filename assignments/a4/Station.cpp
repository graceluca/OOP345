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
        seneca::Utilities utils;
        std::size_t indexA = strStation.find_first_not_of(' ');
        std::size_t indexB = strStation.find(utils.getDelimiter(), indexA);
        m_itemName = strStation.substr(indexA, indexB - indexA);
        indexA = indexB;
        indexB = strStation.find(utils.getDelimiter(), indexA + 1);
        m_nextSerial = std::stoi(strStation.substr(indexB, indexA - indexB));
        indexA = indexB;
        indexB = strStation.find(utils.getDelimiter(), indexA + 1);
        m_stock = std::stoi(strStation.substr(indexB, indexA - indexB));
        m_widthField = (utils.getFieldWidth() > m_widthField) ? utils.getFieldWidth() : m_widthField;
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
            << std::setw(3) << m_id << " | "  
            << std::setw(m_widthField) 
            << m_itemName << " | " 
            << std::setw(6) << m_nextSerial << " | ";
        if (full) {
            os << std::setw(4) << m_stock << " | " << m_description; 
        }
        os << std::endl;
    }
}
