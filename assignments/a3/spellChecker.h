/***********************************************************************
// OOP345 Assignment 3, spellChecker module
//
// File	spellChecker.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the spellChecker module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  11/28/2026      Beginning spellChecker module
// Grace Currier-Moritsugu  11/30/2026      Adding trim helper function
/////////////////////////////////////////////////////////////////
***********************************************************************/
#ifndef SENECA_SPELLCHECKER_H
#define SENECA_SPELLCHECKER_H
#include <iostream>
#include <string>
namespace seneca {
    class SpellChecker {
        private:
            std::string m_badWords[6];
            std::string m_goodWords[6];
            int m_timesCorrected[6]{};
        public:
            SpellChecker(const char* filename);
            void operator()(std::string& text);
            void showStatistics(std::ostream& out) const;
    };
    std::string trimString(const std::string& s);
}
#endif