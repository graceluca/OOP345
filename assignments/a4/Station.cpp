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
// Grace Currier-Moritsugu  12/06/2026      Fixing error with id initialization and the constructor
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <string>
#include <iomanip>
#include <algorithm>
#include "Station.h"
#include "Utilities.h"
using namespace std;
namespace seneca {
    Station::Station(const std::string& strStation) {
        static std::size_t nextId = 1;
        m_id = nextId++;
        seneca::Utilities utils;
        std::size_t next = 0;
        bool more = true;

        m_itemName = utils.extractToken(strStation, next, more);
        
        m_nextSerial = std::stoi(
            utils.extractToken(strStation, next, more));
        m_stock = std::stoi(
            utils.extractToken(strStation, next, more));

        m_widthField = std::max(m_widthField, utils.getFieldWidth());

        if (more) {
            m_description = utils.extractToken(strStation, next, more);
        }
        else {
            m_description.clear();
        }
        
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
            << std::setfill(' ') << std::left << std::setw(m_widthField) << m_itemName 
            << std::right << " | " << std::setfill('0') << std::setw(6) << m_nextSerial 
            << std::setfill(' ') << " | ";
        if (full) {
            os 
                << std::setfill(' ') << std::setw(4) << m_stock
                << " | " << m_description;
        }
        os << std::endl;
    }
}
