/***********************************************************************
// OOP345 Assignment 4, CustomerOrder module
//
// File	CustomerOrder.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the CustomerOrder module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/07/2026      Beginning CustomerOrder module
// Grace Currier-Moritsugu  12/10/2026      Fixing display issues
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <string>
#include <utility>
#include <algorithm>
#include <iomanip>
#include "CustomerOrder.h"
#include "Station.h"
#include "Utilities.h"
using namespace std;
namespace seneca {

    std::size_t CustomerOrder::m_widthField = 0;

    CustomerOrder::CustomerOrder(const std::string& strOrder) {
        seneca::Utilities utils;
        std::size_t next = 0;
        bool more = true;
        m_name = utils.extractToken(strOrder, next, more);
        m_product = utils.extractToken(strOrder, next, more);
        const std::size_t itemStart = next;
        m_cntItem = 0;
        for (std::size_t i = itemStart; i < strOrder.size();) {
            ++m_cntItem;

            const std::size_t delimiter = strOrder.find(utils.getDelimiter(), i);

            if (delimiter == std::string::npos) {
                break;
            }
            i = delimiter + 1;
        }
        m_lstItem = new Item*[m_cntItem]{};
        next = itemStart;
        for (std::size_t i = 0; i < m_cntItem; i++) {
            m_lstItem[i] = new Item(utils.extractToken(strOrder, next, more));
        }
        m_widthField = std::max(m_widthField, utils.getFieldWidth());
    }

    CustomerOrder::CustomerOrder(const CustomerOrder& other) {
        throw std::runtime_error("Copying is not allowed");
    }

    CustomerOrder::CustomerOrder(CustomerOrder&& other) noexcept :  
        m_name(std::move(other.m_name)),
        m_product(std::move(other.m_product)),
        m_cntItem(std::exchange(other.m_cntItem, 0)),
        m_lstItem(std::exchange(other.m_lstItem, nullptr)){}
    
    CustomerOrder& CustomerOrder::operator=(CustomerOrder&& other) noexcept {
        if (this != &other) {
            for (std::size_t i = 0; i < m_cntItem; i++) {
                delete m_lstItem[i];
            }
            delete[] m_lstItem;
            m_name = std::move(other.m_name);
            m_product = std::move(other.m_product);
            m_cntItem = std::exchange(other.m_cntItem, 0);
            m_lstItem = std::exchange(other.m_lstItem, nullptr);
        } 
        
        return *this;
    }

    CustomerOrder::~CustomerOrder() {
        for (std::size_t i = 0; i < m_cntItem; ++i) {
            delete m_lstItem[i];
        }
        delete[] m_lstItem;
    }

    bool CustomerOrder::isOrderFilled() const {
        return m_cntItem == 0 || 
            (m_lstItem != nullptr && 
                std::all_of(
                    m_lstItem,
                    m_lstItem + m_cntItem,
                    [](const Item* item) {
                        return item !=  nullptr && item->m_isFilled;
                    }
            ));
    }

    bool CustomerOrder::isItemFilled(const std::string& itemName) const {
        return m_cntItem == 0 || 
            (m_lstItem != nullptr && 
                std::all_of(
                    m_lstItem,
                    m_lstItem + m_cntItem,
                    [&itemName](const Item* item) {
                        return item != nullptr 
                            && (item->m_itemName != itemName || item->m_isFilled);
                        }
                )
            );
    }

    void CustomerOrder::fillItem(Station& station, std::ostream& os) {

        if (m_cntItem == 0 || m_lstItem == nullptr) {
            return; 
        }

        auto end = m_lstItem + m_cntItem;

        auto it = std::find_if(
            m_lstItem,
            end,
            [&station](const Item* item) {
                return item != nullptr && 
                    !item->m_isFilled && 
                    item->m_itemName == station.getItemName();
            }
        );

        if (it == end) {
            return;
        }

        Item* item = *it;
        
        if (station.getQuantity() > 0) {
            item->m_serialNumber = station.getNextSerialNumber();
            item->m_isFilled = true;
            station.updateQuantity();
            os << "    Filled " ;
        }

        else {
            os << "    Unable to fill ";
        }

        os 
            << m_name << ", " 
            << m_product << " [" <<  item->m_itemName << ']' << std::endl;
    }

    void CustomerOrder::display(std::ostream& os) const {
        os << m_name << " - " << m_product << std::endl;
        std::string status;
        for (std::size_t i = 0; i < m_cntItem; i++) {
            status = m_lstItem[i]->m_isFilled ? "FILLED" : "TO BE FILLED";
            os 
                << '[' << std::right << std::setfill('0')
                << std::setw(6) << m_lstItem[i]->m_serialNumber << "] " 
                << std::left << std::setfill(' ') << std::setw(m_widthField) 
                << m_lstItem[i]->m_itemName << " - " 
                << status << std::endl;
        }
    }

}