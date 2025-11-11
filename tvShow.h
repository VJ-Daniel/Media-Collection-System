#ifndef SENECA_TVSHOW_H
#define SENECA_TVSHOW_H
#include <list>
#include <vector>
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
		TvShow* createItem(const std::string& strShow);

        template<typename Collection_t>
        void addEpisode(Collection_t& col, const std::string& strEpisode) {
            // Validate
            if (strEpisode.empty() || strEpisode[0] == '#')
                throw std::invalid_argument("Not a valid episode.");

            std::stringstream ss(strEpisode);
            std::string idStr, epsNum, seaNum, epsInSea, airDate, lengthStr, title, summary;

            getline(ss, idStr, ',');
            getline(ss, epsNum, ',');
            getline(ss, seaNum, ',');
            getline(ss, epsInSea, ',');
            getline(ss, airDate, ',');
            getline(ss, lengthStr, ',');
            getline(ss, title, ',');
            getline(ss, summary);

            // Trim all
            MediaItem::trim(idStr);
            MediaItem::trim(epsNum);
            MediaItem::trim(seaNum);
            MediaItem::trim(epsInSea);
            MediaItem::trim(airDate);
            MediaItem::trim(lengthStr);
            MediaItem::trim(title);
            MediaItem::trim(summary);

            // Convert
            unsigned int id = std::stoi(idStr);
            unsigned short numberOverall = static_cast<unsigned short>(std::stoi(epsNum));

            // If no season number, default is season 1
            unsigned short season = seaNum.empty() ? 1 : static_cast<unsigned short>(std::stoi(seaNum));

            unsigned short numberInSeason = static_cast<unsigned short>(std::stoi(epsInSea));
            unsigned int length = static_cast<unsigned>(std::stoi(lengthStr));

            // Find TV show in collection by id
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


            // Create episode
            TvEpisode ep;
            ep.m_show = show;
            ep.m_numberOverall = numberOverall;
            ep.m_season = season;
            ep.m_numberInSeason = numberInSeason;
            ep.m_airDate = airDate;
            ep.m_length = length;
            ep.m_title = title;
            ep.m_summary = summary;

            // Add to the show
            show->m_episodes.push_back(ep);
        }


		double getEpisodeAverageLength() const;
		std::list<std::string> getLongEpisodes() const;
	};
}

#endif // !SENECA_TVSHOW_H
