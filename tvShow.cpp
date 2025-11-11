#include <iomanip>
#include <fstream>
#include <sstream>
#include <numeric>
#include <algorithm>
#include "tvShow.h"
#include "settings.h"

using namespace std;
using namespace seneca;

TvShow::TvShow() : MediaItem("", "", 0), m_id(0) {}

TvShow::TvShow(unsigned int id, const std::string& title, unsigned short year, const std::string& summary): MediaItem(title, summary, year), m_id(id) {}

void TvShow::display(std::ostream& out) const
{
    if (g_settings.m_tableView)
    {
        out << "S | ";
        out << std::left << std::setfill('.');
        out << std::setw(50) << this->getTitle() << " | ";
        out << std::right << std::setfill(' ');
        out << std::setw(2) << this->m_episodes.size() << " | ";
        out << std::setw(4) << this->getYear() << " | ";
        out << std::left;
        if (g_settings.m_maxSummaryWidth > -1)
        {
            if (static_cast<short>(this->getSummary().size()) <= g_settings.m_maxSummaryWidth)
                out << this->getSummary();
            else
                out << this->getSummary().substr(0, g_settings.m_maxSummaryWidth - 3) << "...";
        }
        else
            out << this->getSummary();
        out << std::endl;
    }
    else
    {
        size_t pos = 0;
        out << this->getTitle() << " [" << this->getYear() << "]\n";
        out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << "" << '\n';
        while (pos < this->getSummary().size())
        {
            out << "    " << this->getSummary().substr(pos, g_settings.m_maxSummaryWidth) << '\n';
            pos += g_settings.m_maxSummaryWidth;
        }
        for (auto& item : m_episodes)
        {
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
    ifstream file(strShow);
    if (!file.is_open()) {
        m_id = 0;
        setTitle(nullptr);
        setYear(0);
        setSummary(nullptr);
        return;
    }

    string line;
    while (getline(file, line)) {
        MediaItem::trim(line);

        if (line.empty() || line[0] == '#') {
            throw invalid_argument("Not a valid show.");
        }

        stringstream ss(line);
        string idStr, title, yearStr, summary;

        getline(ss, idStr, ',');
        getline(ss, title, ',');
        getline(ss, yearStr, ',');
        getline(ss, summary);

        MediaItem::trim(idStr);
        MediaItem::trim(title);
        MediaItem::trim(yearStr);
        MediaItem::trim(summary);

        unsigned int id = static_cast<unsigned int>(stoi(idStr));
        unsigned short year = static_cast<unsigned short>(stoi(yearStr));

        return new TvShow(id, title, year, summary);
    }
}

double TvShow::getEpisodeAverageLength() const {
    if (m_episodes.empty())
        return 0.0;

    unsigned int total = std::accumulate(
        m_episodes.begin(),
        m_episodes.end(),
        0u,
        [](unsigned int sum, const TvEpisode& ep) {
            return sum + ep.m_length;
        }
    );

    return static_cast<double>(total) / m_episodes.size();
}

std::list<std::string> TvShow::getLongEpisodes() const {
    std::list<std::string> result;

    // Step 1: filter episodes that are at least 1 hour long into a temporary vector
    std::vector<TvEpisode> longEpisodes;
    std::copy_if(
        m_episodes.begin(),
        m_episodes.end(),
        std::back_inserter(longEpisodes),
        [](const TvEpisode& ep) {
            return ep.m_length >= 3600;  // 1 hour in seconds
        }
    );

    // Step 2: transform filtered episodes into titles
    std::transform(
        longEpisodes.begin(),
        longEpisodes.end(),
        std::back_inserter(result),
        [](const TvEpisode& ep) {
            return ep.m_title;   // return the episode title
        }
    );

    return result;
}
