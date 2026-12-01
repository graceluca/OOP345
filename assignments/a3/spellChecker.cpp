/***********************************************************************
// OOP345 Assignment 3, spellChecker module
//
// File	spellChecker.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the spellChecker module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  11/28/2026      Beginning spellChecker module
// Grace Currier-Moritsugu  11/30/2026      Fixing logic issues and adding in trim helper function
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include "spellChecker.h"
using namespace std;
namespace seneca {
    SpellChecker::SpellChecker(const char* filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
                throw ("Bad file name!");
        }
        std::string line;
        std::size_t i = 0, buffer;
        while (getline(file, line) && i < 6) {
            buffer = line.find(' ');
            m_badWords[i] = line.substr(0,buffer);
            buffer = line.find_first_not_of(' ', buffer);
            m_goodWords[i] = line.substr(buffer);
            i++;
        }
    }
    void SpellChecker::operator()(std::string& text) {
        std::string::size_type wordFound = -2;
        std::size_t i = 0;
        while (i < 6) {
            wordFound = text.find(m_badWords[i], 0);
            while (wordFound != string::npos) {
                text.replace(wordFound, m_badWords[i].length(), m_goodWords[i]);
                m_timesCorrected[i]++;
                wordFound = text.find(m_badWords[i],wordFound+1);
            }
            i++;
        }
      }
    void SpellChecker::showStatistics(std::ostream& out) const {
        out << "Spellchecker Statistics" << std::endl;
        for (std::size_t i = 0; i < 6; i++) {
            out 
                << std::setw(15) << std::right << m_badWords[i] 
                << ": " << m_timesCorrected[i] << " replacements" << std::endl;
        }
        
    }
    std::string trimString(const std::string& s) {
        std::size_t beginning = s.find_first_not_of(" \t\r\n");
        if (beginning == std::string::npos) {
            return "";
        }
        std::size_t end = s.find_last_not_of(" \t\r\n");
          return s.substr(beginning, end - beginning + 1);
}
}