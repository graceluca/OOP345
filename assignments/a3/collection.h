/***********************************************************************
// OOP345 Assignment 3, collection module
//
// File	collection.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the collection module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  11/28/2026      Beginning collection module
// Grace Currier-Moritsugu  11/29/2026      Added definition of insertion operator
// Grace Currier-Moritsugu  11/30/2026      Renaming trimSummary to better describe it
/////////////////////////////////////////////////////////////////
***********************************************************************/
#ifndef SENECA_COLLECTION_H
#define SENECA_COLLECTION_H
#include <iostream>
#include <string>
#include <vector>
#include "mediaItem.h"
namespace seneca {
    class Collection {
        private:
            std::string m_name;
            std::vector<MediaItem*> m_items{};
            void (*m_ptr)(const Collection&, const MediaItem&);
            void trimQuotes(MediaItem* item);
        public:
            Collection(const std::string& name);
            
            Collection(const Collection& other) = delete;
            Collection(Collection&& other) noexcept = delete;
            Collection& operator=(const Collection& other) = delete;
            Collection& operator=(const Collection&& other) noexcept = delete;
            ~Collection();

            const std::string& name() const;
            std::size_t size() const;
            void setObserver(void (*observer)(const Collection&, const MediaItem&));
            Collection& operator+=(MediaItem* item);
            MediaItem* operator[](size_t idx) const;
            MediaItem* operator[](const std::string& title) const;
            void removeQuotes();
            void sort(const std::string& field);
            friend std::ostream& operator<<(std::ostream& os, const Collection& col);

    };
    
}
#endif