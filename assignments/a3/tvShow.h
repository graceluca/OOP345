/***********************************************************************
// OOP345 Assignment 3, tvShow module
//
// File	tvShow.h
// Author: Grace Currier-Moritsugu
// Email: gcurrier-moritsugu@myseneca.ca
// Student ID: 136335247
// Contains the headers for the tvShow module
// 
// I declare that this submission is the result of my own work and I only copied the code that my professor provided to complete my assignments. 
// This submitted piece of work has not been shared with any other student or 3rd party content provider except for the code copied from the professor.
// Revision History
// -----------------------------------------------------------
// Name                     Date            Reason
// Grace Currier-Moritsugu  11/24/2026      Beginning tvShow module
// Grace Currier-Moritsugu  11/26/2026      Fixing typos and adding in more functions
// Grace Currier-Moritsugu  11/27/2026      Removed redundant helper function
// Grace Currier-Moritsugu  11/29/2026      Fixing compilation errors
// Grace Currier-Moritsugu  11/30/2026      Fixing memory leaks
// Grace Currier-Moritsugu  12/01/2026      Fixing issue with the output
/////////////////////////////////////////////////////////////////
***********************************************************************/
#ifndef SENECA_TVSHOW_H
#define SENECA_TVSHOW_H
#include <iostream>
#include <string>
#include <iterator>
#include <list>
#include "mediaItem.h"
#include "spellChecker.h"
namespace seneca {
    class TvShow;
    struct TvEpisode
    {
        const TvShow* m_show{};
        unsigned short m_numberOverall{};
        unsigned short m_season{};
        unsigned short m_numberInSeason{};
        std::string m_airDate{};
        unsigned int m_length{};
        std::string m_title{};
        std::string m_summary{};
    };
    class TvShow : public MediaItem {
        private:
            std::string m_id{}; // stored as a string due to the length and complexities of these ids
            std::list<TvEpisode> m_episodes; // stored as a list for ease of scaling and addition
            TvShow(const std::string& title, const std::string& summary, unsigned short year, const std::string id);
            bool matchingId(std::string otherId) const;
        public:
            void display(std::ostream& out) const override;
            static TvShow* createItem(const std::string& strShow);

            template<typename Collection_t> 
            static void addEpisode(Collection_t& col, const std::string& strEpisode) {
                if (strEpisode.empty() || strEpisode[0] == '#') {
                    throw "Not a valid episode.";
                }
                std::size_t indexA, indexB;
                TvEpisode episode;

                // find the id
                indexA = strEpisode.find(',');
                std::string id = strEpisode.substr(0, indexA);

                // find the overall episode number
                indexA = strEpisode.find_first_not_of(' ', indexA + 1);
                indexB = strEpisode.find(',', indexA);
                episode.m_numberOverall = std::stoi(strEpisode.substr(indexA, indexB - indexA), nullptr);
            
                // find the season
                indexA = strEpisode.find_first_not_of(' ', indexB + 1);
                indexB = strEpisode.find(',', indexA);
                if (indexA == indexB || strEpisode[indexA] == ',') {
                    episode.m_season = 1;
                }   
                else {
                    episode.m_season = std::stoi(strEpisode.substr(indexA, indexB - indexA), nullptr);
                }

                // find the episode number in season
                indexA = strEpisode.find_first_not_of(' ', indexB + 1);
                indexB = strEpisode.find(',', indexA);
                episode.m_numberInSeason = std::stoi(strEpisode.substr(indexA, indexB - indexA), nullptr);

                // find the air date
                indexA = strEpisode.find_first_not_of(' ', indexB + 1);
                indexB = strEpisode.find(',', indexA);
                episode.m_airDate = strEpisode.substr(indexA, indexB - indexA);

                // find the length
                indexA = strEpisode.find_first_not_of(' ', indexB + 1);
                indexB = strEpisode.find(',', indexA);
                std::string strTime = strEpisode.substr(indexA, indexB - indexA);
                unsigned int hours = std::stoi(strTime.substr(0,2));
                unsigned int minutes = std::stoi(strTime.substr(3,2));
                unsigned int seconds = std::stoi(strTime.substr(6,2));
                episode.m_length = (hours * 3600) + (minutes * 60) + seconds;

                // find the title
                indexA = strEpisode.find_first_not_of(' ', indexB + 1);
                indexB = strEpisode.find(',', indexA + 1);
                if (strEpisode[indexA] == ',') {
                    episode.m_title = "";
                    indexB = indexA;
                }
                else { // if (strEpisode[indexA] == '"') {
                    // indexB = strEpisode.find('"', indexA + 1);
                    episode.m_title = seneca::trimString(strEpisode.substr(indexA, indexB - indexA));
                    // indexB = strEpisode.find(',', indexB + 1);
                }
                
                // find the summary
                indexA = strEpisode.find_first_not_of(' ', indexB + 1);
                episode.m_summary = strEpisode.substr(indexA);

                // std::string commaPlaceholder = "__COMMA__";
                // indexA = episode.m_title.find(commaPlaceholder);

                // while (indexA != std::string::npos) {
                    // episode.m_title.replace(indexA, commaPlaceholder.size(), ",");
                   //  indexA = episode.m_title.find(commaPlaceholder, indexA + 1);
                // }

                for (std::size_t i = 0; i < col.size(); i++) {
                    auto* show = dynamic_cast<TvShow*>(col[i]);
                    if (show && show->matchingId(id)) {
                        show->m_episodes.push_back(episode);
                        break;
                    }
                }
            }

            double getEpisodeAverageLength() const;
            std::list<std::string> getLongEpisodes() const;
    };
}
#endif