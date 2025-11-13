/*
Citation and Sources...
Assignment 3
Module: TvShow
Filename: tvShow.h
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_TVSHOW_H
#define SENECA_TVSHOW_H
#include <list>
#include <vector>
#include <sstream>
#include <fstream>
#include "mediaItem.h"

namespace seneca {
    class TvShow : public MediaItem {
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

        unsigned int m_id;
        std::vector<TvEpisode> m_episodes;

        TvShow();
        TvShow(unsigned int id, const std::string& title, unsigned short year, const std::string& summary);
        //add any constructors that are necessary for your design
        //this class will not offer any public constructors
        //add any other private members that is required by your design

    public:
        void display(std::ostream& out) const override;
        static TvShow* createItem(const std::string& strShow);

        template<typename Collection_t>
        static void addEpisode(Collection_t& col, const std::string& strEpisode) {
            // 1. Validate input
            if (strEpisode.empty() || strEpisode[0] == '#') {
                throw "Not a valid episode.";
            }

            // 2. Extract tokens
            std::stringstream ss(strEpisode);
            std::string idStr, epsNumStr, seasonStr, epsInSeasonStr, airDate, lengthStr, title, summary;

            std::getline(ss, idStr, ',');
            std::getline(ss, epsNumStr, ',');
            std::getline(ss, seasonStr, ',');
            std::getline(ss, epsInSeasonStr, ',');
            std::getline(ss, airDate, ',');
            std::getline(ss, lengthStr, ',');
            std::getline(ss, title, ',');
            std::getline(ss, summary);

            // 3. Trim values
            MediaItem::trim(idStr);
            MediaItem::trim(epsNumStr);
            MediaItem::trim(seasonStr);
            MediaItem::trim(epsInSeasonStr);
            MediaItem::trim(airDate);
            MediaItem::trim(lengthStr);
            MediaItem::trim(title);
            MediaItem::trim(summary);

            // 4. Convert numeric fields
            unsigned int id = std::stoul(idStr);
            unsigned short epNum = static_cast<unsigned short>(std::stoul(epsNumStr));
            unsigned short season = seasonStr.empty() ? 1 : static_cast<unsigned short>(std::stoul(seasonStr));
            unsigned short epInSeason = static_cast<unsigned short>(std::stoul(epsInSeasonStr));
            unsigned int length = std::stoul(lengthStr);

            TvShow* show = nullptr;
            for (size_t i = 0; i < col.size(); i++) {
                TvShow* candidate = dynamic_cast<TvShow*>(col[i]);
                if (candidate && candidate->m_id == id) {
                    show = candidate;
                    break;
                }
            }

            if (!show)
                throw std::invalid_argument("Show not found.");


            // 6. Build the episode object
            TvEpisode ep;
            ep.m_show = show;
            ep.m_numberOverall = epNum;
            ep.m_season = season;
            ep.m_numberInSeason = epInSeason;
            ep.m_airDate = airDate;
            ep.m_length = length;
            ep.m_title = title;
            ep.m_summary = summary;

            // 7. Add to show
            show->m_episodes.push_back(ep);
        }
    
		double getEpisodeAverageLength() const;
		std::list<std::string> getLongEpisodes() const;
	};
}

#endif // !SENECA_TVSHOW_H

