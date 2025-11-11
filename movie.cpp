#define CRT_SECURE_NO_WARNINGS
#include <iomanip>
#include <fstream>
#include <sstream>
#include "movie.h"
#include "settings.h"

using namespace std;
using namespace seneca;

Movie::Movie() : MediaItem("", "", 0) {}

Movie::Movie(const std::string& title, const std::string& summary, unsigned short year): MediaItem(title, summary, year) {}

void Movie::display(std::ostream& out) const {
    if (g_settings.m_tableView)
    {
        out << "M | ";
        out << std::left << std::setfill('.');
        out << std::setw(50) << this->getTitle() << " | ";
        out << std::right << std::setfill(' ');
        out << std::setw(9) << this->getYear() << " | ";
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
        out << std::setw(this->getTitle().size() + 7) << std::setfill('-') << ""
            << std::setfill(' ') << '\n';
    }
}

Movie* Movie::createItem(const std::string& strMovie) {
    if (strMovie.empty() || strMovie[0] == '#')
        throw std::invalid_argument("Not a valid movie.");

    std::stringstream ss(strMovie);
    std::string title, summary, yearStr;

    std::getline(ss, title, ',');
    std::getline(ss, summary, ',');
    std::getline(ss, yearStr, ',');

    MediaItem::trim(title);
    MediaItem::trim(summary);
    MediaItem::trim(yearStr);

    unsigned short year = static_cast<unsigned short>(std::stoi(yearStr));

    return new Movie(title, summary, year);
}
