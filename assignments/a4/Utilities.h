/***********************************************************************
// OOP345 Assignment 4, utilities module
//
// File	Utilities.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the utilities module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/01/2026      Beginning Utilities module
// Grace Currier-Moritsugu  12/01/2026      Fixing typos
/////////////////////////////////////////////////////////////////
***********************************************************************/
#ifndef SENECA_UTILITIES_H
#define SENECA_UTILITIES_H
#include <iostream>
#include <string>
namespace seneca {
    class Utilities {
        private:
            std::size_t m_widthField = 1;
            static inline char m_delimiter;
        public:
            void setFieldWidth(std::size_t newWidth);
            std::size_t getFieldWidth() const;
            std::string extractToken(const std::string& str, std::size_t& next_pos, bool& more);
            static void setDelimiter(char newDelimeter);
            static char getDelimiter();
    };
}
#endif