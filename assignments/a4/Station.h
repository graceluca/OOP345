/***********************************************************************
// OOP345 Assignment 4, station module
//
// File	Station.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the station module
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
#ifndef SENECA_STATION_H
#define SENECA_STATION_H
#include <iostream>
#include <string>
namespace seneca {
    class Station {
        private:
            int m_id;
            std::string m_itemName;
            std::string m_description;
            std::size_t m_nextSerial;
            std::size_t m_stock;
            static inline std::size_t m_widthField = 0;
            static inline std::size_t id_generator;
        public: 
            Station(const std::string& strStation);
            const std::string& getItemName() const;
            std::size_t getNextSerialNumber();
            std::size_t getQuantity() const;
            void updateQuantity();
            void display(std::ostream& os, bool full) const;

    };
}
#endif