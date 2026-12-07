/***********************************************************************
// OOP345 Assignment 4, CustomerOrder module
//
// File	CustomerOrder.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the CustomerOrder module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  12/07/2026      Beginning CustomerOrder module
/////////////////////////////////////////////////////////////////
***********************************************************************/
#ifndef SENECA_CUSTOMERORDER_H
#define SENECA_CUSTOMERORDER_H
#include <iostream>
#include "Station.h"
namespace seneca {  
    struct Item {
        std::string m_itemName;
        std::size_t m_serialNumber{0};
        bool m_isFilled{false};
        
        Item(const std::string& src) : m_itemName(src) {};
    };

    class CustomerOrder {
        private:
            std::string m_name;
            std::string m_product;
            std::size_t m_cntItem;
            Item** m_lstItem;
            static std::size_t m_widthField;
        public: 
            CustomerOrder() = default;
            CustomerOrder(const std::string& strOrder);
            CustomerOrder(const CustomerOrder& other);
            CustomerOrder& operator=(const CustomerOrder& other) = delete;
            CustomerOrder(CustomerOrder&& other) noexcept;
            CustomerOrder& operator=(CustomerOrder&& other) noexcept;
            ~CustomerOrder();
            bool isOrderFilled() const;
            bool isItemFilled(const std::string& itemName) const;
            void fillItem(Station& station, std::ostream& os);
            void display(std::ostream& os) const;
    };

}
#endif