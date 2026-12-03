/***********************************************************************
// OOP345 Assignment 4, utilities module
//
// File	Utilities.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the utilities module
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
#include <iostream>
#include <string>
#include "Utilities.h"
using namespace std;
namespace seneca {

    void Utilities::setFieldWidth(std::size_t newWidth) {
        m_widthField = newWidth;
    }

    std::size_t Utilities::getFieldWidth() const {
        return m_widthField;
    }

    std::string Utilities::extractToken(const std::string& str, std::size_t& next_pos, bool& more) {
        std::size_t index = str.find(m_delimiter, next_pos);
        std::string token = str.substr(next_pos, index);
        more = (token != "");
        if (more) {
            next_pos = index;
        }
        else if (token.size() == 1  &&  token[0] == m_delimiter) {
            throw "Delimiter found";
        }
        m_widthField = (m_widthField < token.length()) ? token.length() : m_widthField;
        std::size_t beginning = token.find_first_not_of(' ');
        std::size_t end = token.find_last_not_of(' ');
        return (beginning != std::string::npos) ? token.substr(beginning, end - beginning + 1) : token;
    }

    void Utilities::setDelimiter(char newDelimeter) {
        m_delimiter = newDelimeter;
    }
    
    char Utilities::getDelimiter() {
        return m_delimiter;
    }
}
