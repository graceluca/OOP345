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
// Grace Currier-Moritsugu  11/29/2026      Adding in rest of the functions
// Grace Currier-Moritsugu  11/30/2026      Fixing memory leaks and logic issues
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include "mediaItem.h"
#include "collection.h"
using namespace std;
namespace seneca {
    void Collection::trimQuotes(MediaItem* item) {
        if (item == nullptr) {
            return;
        }

        std::string summary = item->getSummary();
        summary.erase(
            std::remove(summary.begin(), summary.end(), '"'),
            summary.end()
        );
        item->setSummary(summary);
        
        std::string title = item->getTitle();
        title.erase(
            std::remove(title.begin(), title.end(), '"'),
            title.end()
        );
        item->setTitle(title);
    }

    Collection::Collection(const std::string& name) : m_name(name), m_ptr(nullptr) {
    }

    Collection::~Collection() {
        for (auto item : m_items) {
            delete item;
        }
    }

    const std::string& Collection::name() const {
        return m_name;
    }

    std::size_t Collection::size() const {
        return m_items.size();
    }

    void Collection::setObserver(void (*observer)(const Collection&, const MediaItem&)) {
        m_ptr = observer;
    }

    Collection& Collection::operator+=(MediaItem* item) {
        std::string title = item->getTitle();
        auto it = std::find_if(
            m_items.begin(), m_items.end(), 
            [title](const MediaItem* extant) {
                return extant->getTitle() == title;
            }
        );
        if (it == m_items.end()) {
            m_items.push_back(item);
            if (m_ptr) {
                m_ptr(*this, *item);
            }
        }
        else {
            delete item;
        }
        return *this;
    }

    MediaItem* Collection::operator[](std::size_t idx) const {
        if (idx >= m_items.size() || idx < 0) {
            throw std::out_of_range("Bad index " + std::to_string(idx) + ". Collection has " + std::to_string(m_items.size()) + " items.");
        }
        return m_items[idx];
    }

    MediaItem* Collection::operator[](const std::string& title) const {
        auto it = std::find_if(m_items.begin(), m_items.end(), [title](const MediaItem* item) {
            return item->getTitle() == title;
        });
        return it == m_items.end() ? nullptr : *it;
    }

    void Collection::removeQuotes() {
        for_each(m_items.begin(), m_items.end(), 
            [this](MediaItem* item) { 
                trimQuotes(item);
            }
        );
    }

    void Collection::sort(const std::string& field) {
        std::sort(m_items.begin(), m_items.end(), [&field](MediaItem* a, MediaItem* b) {
            if (field == "title") {
                return a->getTitle() < b->getTitle();
            }
            else if (field == "year") {
                return a->getYear() < b->getYear();
            }
            return false;
        });
    }

    std::ostream& operator<<(std::ostream& os, const Collection& col) {
        std::for_each(col.m_items.begin(), col.m_items.end(), [&os] (const MediaItem* item) {
            os << *item; 
        });
        return os;
    }
}