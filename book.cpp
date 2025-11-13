/*
Citation and Sources...
Assignment 3
Module: Book
Filename: Book.cpp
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
#include <cstring>
#include "book.h" 
#include "settings.h"

using namespace seneca;
using namespace std;

Book::Book() : MediaItem("", "", 0), m_author(""), m_country{}, m_price(0.0) {}

Book::Book(const string& author, const string& title, const char country[3], double price, unsigned short year, const string& summary) 
    : MediaItem(title, summary, year), m_author(author), m_price(price) {
    strncpy(m_country, country, 2);
    m_country[2] = '\0';
}

//unmodifiable
void Book::display(std::ostream& out) const {
    if (g_settings.m_tableView)
    {
        out << "B | ";
        out << std::left << std::setfill('.');
        out << std::setw(50) << this->getTitle() << " | ";
        out << std::right << std::setfill(' ');
        out << std::setw(2) << this->m_country << " | ";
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
        out << this->getTitle() << " [" << this->getYear() << "] [";
        out << m_author << "] [" << m_country << "] [" << m_price << "]\n";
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

Book* Book::createItem(const std::string& strBook) {
    //ignore first line
    if (strBook.empty() || strBook[0] == '#')
        throw "Not a valid book.";

    //parsing process
    std::stringstream ss(strBook);
    std::string author, title, country, priceStr, yearStr, summary;

    std::getline(ss, author, ',');
    std::getline(ss, title, ',');
    std::getline(ss, country, ',');
    std::getline(ss, priceStr, ',');
    std::getline(ss, yearStr, ',');
    std::getline(ss, summary);

    MediaItem::trim(author);
    MediaItem::trim(title);
    MediaItem::trim(country);
    MediaItem::trim(priceStr);
    MediaItem::trim(yearStr);
    MediaItem::trim(summary);

    double price = std::stod(priceStr);
    unsigned short year = static_cast<unsigned short>(std::stoi(yearStr));

    return new Book(author, title, country.c_str(), price, year, summary);
}