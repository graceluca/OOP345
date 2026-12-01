/***********************************************************************
// OOP345 Assignment 3, tvShow module
//
// File	tvShow.cpp
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the code for the tvShow module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  11/24/2026      Beginning tvShow module
// Grace Currier-Moritsugu  11/26/2026      Fixing typos and adding in more functions
// Grace Currier-Moritsugu  11/27/2026      Changing episodes to list
// Grace Currier-Moritsugu  11/30/2026      Fixing memory leaks and logic issues
/////////////////////////////////////////////////////////////////
***********************************************************************/
#include <iostream>
#include <string>
#include <iomanip>
#include <iterator>
#include <numeric>
#include <list>
#include <algorithm>
#include "mediaItem.h"
#include "tvShow.h"
#include "settings.h"
#include "spellChecker.h"
namespace seneca {
    TvShow::TvShow(const std::string& title, const std::string& summary, unsigned short year, const std::string id) : 
        MediaItem(title,summary,year), m_id(id), m_episodes()
    {
    }
    bool TvShow::matchingId(std::string otherId) const {
        return m_id == otherId;
    }

    void TvShow::display(std::ostream& out) const {
        if (g_settings.m_tableView)
        {
            out << "S | ";
            out << std::left << std::setfill('.');
            out << std::setw(50) << this->getTitle() << " | ";
            out << std::right << std::setfill(' ');
            out << std::setw(2) << this->m_episodes.size() << " | ";
            out << std::setw(4) << this->getYear() << " | ";
            out << std::left;
            if (g_settings.m_maxSummaryWidth > -1) {
                if (static_cast<short>(this->getSummary().size()) <= g_settings.m_maxSummaryWidth)
                    out << this->getSummary();
                else
                    out << this->getSummary().substr(0, g_settings.m_maxSummaryWidth - 3) << "...";
            }
            else
                out << this->getSummary();
            out << std::endl;
        }
        else {
            size_t pos = 0;
            out << this->getTitle() << " [" << this->getYear() << "]\n";
            out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << "" << '\n';
            while (pos < this->getSummary().size()) {
                out << "    " << this->getSummary().substr(pos, g_settings.m_maxSummaryWidth) << '\n';
                pos += g_settings.m_maxSummaryWidth;
            }
            for (auto& item : m_episodes) {
                out << std::setfill('0') << std::right;
                out << "    " << 'S' << std::setw(2) << item.m_season
                << 'E' << std::setw(2) << item.m_numberInSeason << ' ';
                if (item.m_title != "")
                    out << item.m_title << '\n';
                else
                    out << "Episode " << item.m_numberOverall << '\n';
                pos = 0;
                while (pos < item.m_summary.size())
                {
                    out << "            " << item.m_summary.substr(pos, g_settings.m_maxSummaryWidth - 8) << '\n';
                    pos += g_settings.m_maxSummaryWidth - 8;
                }
            }
            out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << ""
                << std::setfill(' ') << '\n';
        }
    }

    TvShow* TvShow::createItem(const std::string& strShow) {
        if (strShow.empty() || strShow[0] == '#') {
            throw "Not a valid show.";
        }
        std::size_t indexA, indexB;

        // find the id
        indexA = strShow.find_first_not_of(' ');
        indexB = strShow.find(',');
        std::string id = strShow.substr(indexA, indexB - indexA);

        // find the title
        indexA = strShow.find_first_not_of(' ', indexB + 1);
        indexB = strShow.find(',', indexA);
        std::string title = seneca::trimString(strShow.substr(indexA, indexB - indexA));

        // find the year
        indexA = strShow.find_first_not_of(' ', indexB + 1);
        indexB = strShow.find(',', indexA);
        unsigned short year = std::stoi(strShow.substr(indexA, indexB - indexA), nullptr);

        // find the summary
        indexA = strShow.find_first_not_of(' ', indexB + 1);
        std::string summary = strShow.substr(indexA);
        
        return new TvShow(title,summary,year,id);
    }

    double TvShow::getEpisodeAverageLength() const {
        unsigned int totalLength = std::accumulate(
            m_episodes.begin(), m_episodes.end(), 0, 
                [](unsigned int sum, const auto& episode) {
                    return sum + episode.m_length; 
                });
        return totalLength / m_episodes.size();
    }
        std::list<std::string> TvShow::getLongEpisodes() const {
        std::list<TvEpisode> longEps;
        std::list<std::string> longEpsStr;

        std::copy_if(m_episodes.begin(), m_episodes.end(), 
            std::back_inserter(longEps), 
                [](const auto& episode) { 
                        return episode.m_length >= 3600; 
                    });

        std::transform(longEps.begin(), longEps.end(), std::back_inserter(longEpsStr), [](const auto& episode) {
            return episode.m_title;
        });
        return longEpsStr;
    }



}