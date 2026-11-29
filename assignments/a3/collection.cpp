/***********************************************************************
// OOP345 Assignment 3, collection module
//
// File	collection.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the collection module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  11/28/2026      Beginning collection module
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "mediaItem.h"
using namespace std;
namespace seneca {
    Collection::Collection(const std::string& name) : m_name(name), m_ptr(NULL) {
    }

    Collection::~Collection() {
        m_ptr = nullptr;
    }

    const std::string& Collection::name() const {
        return m_name;
    }

    std::size_t Collection::size() const {
        return m_items.size();
    }

    void Collection::setObserver(void (*observer)(const Collection&, const MediaItem&)) {
        m_ptr = &observer;
    }

    Collection& Collection::operator+=(MediaItem* item) {
        std::string title = item.getTitle()
        auto it = std::find_if(m_items.begin(), m_items.end()[title](const MediaItem& item) {
            return item.getTitle() == title;
        });
        if (it != m_items.end()) {
            m_ptr(*this, item)
        }
        else {
            delete item;
        }
        return *this;
    }
}