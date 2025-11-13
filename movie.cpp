/*
Citation and Sources...
Assignment 3
Module: Movie
Filename: movie.cpp
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#define _CRT_SECURE_NO_WARNINGS
#include <iomanip>
#include <fstream>
#include <sstream>
#include "movie.h"
#include "settings.h"

using namespace std;
using namespace seneca;

Movie::Movie() : MediaItem("", "", 0) {}

Movie::Movie(const std::string& title, unsigned short year, const std::string& summary): MediaItem(title, summary, year) {}

//unmodifiable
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
    //skips comments
    if (strMovie.empty() || strMovie[0] == '#')
        throw "Not a valid movie.";

    //parsing process
    std::stringstream ss(strMovie);
    std::string title, summary, yearStr;

    std::getline(ss, title, ',');
    std::getline(ss, yearStr, ',');
    std::getline(ss, summary, '\n');

    MediaItem::trim(title);
    MediaItem::trim(yearStr);
    MediaItem::trim(summary);

    unsigned short year = static_cast<unsigned short>(std::stoi(yearStr));

    return new Movie(title, year, summary);
}
