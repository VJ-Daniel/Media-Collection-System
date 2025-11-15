/*
Citation and Sources...
Assignment 3
Module: Collection
Filename: collection.cpp
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#define _CRT_SECURE_NO_WARNINGS
#include <algorithm>
#include <vector>
#include "collection.h"

using namespace std;
using namespace seneca;

Collection::Collection(const std::string& name) : m_cName(name), m_observer(nullptr) {}

Collection::~Collection() {
    for (auto ptr : m_collection) {
        delete ptr;
    }

    m_collection.clear();
}

const string& Collection::name() const {
    return m_cName;
}

size_t Collection::size() const {
    return m_collection.size();
}

void Collection::setObserver(void (*observer)(const Collection&, const MediaItem&)) {
        m_observer = observer;
}

Collection& Collection::operator+=(MediaItem* item) {
    if (item) {
        m_collection.push_back(item);
        if (m_observer) {
            m_observer(*this, *item);
        }
    }
    return *this;
}

MediaItem* Collection::operator[](size_t idx) const {
    if (idx >= m_collection.size()) {
        throw out_of_range("Bad index [" + to_string(idx) + "]. Collection has [" + to_string(m_collection.size()) + "] items.");
    }

    auto rt = next(m_collection.begin(), idx);
    return *rt;
}

MediaItem* Collection::operator[](const std::string& title) const {
    for (auto item : m_collection) {
        if (item && item->getTitle() == title) {
            return item;
        }
    }
    return nullptr;
}

void Collection::removeQuotes() {
    for_each(m_collection.begin(), m_collection.end(), [](MediaItem* item) {
        auto remove = [](string& str) {
            if (!str.empty() && str.front() == '"') str.erase(0, 1);
            if (!str.empty() && str.back() == '"')  str.pop_back();
            };

        string title = item->getTitle();
        string summary = item->getSummary();

        remove(title);
        remove(summary);

        item->setTitle(title);
        item->setSummary(summary);
        });
}

void Collection::sort(const std::string& field) {
    std::vector<MediaItem*> temp(m_collection.begin(), m_collection.end());
    if (field == "title") {
        std::sort(temp.begin(), temp.end(), [](const MediaItem* a, const MediaItem* b) { return a->getTitle() < b->getTitle(); });
    }
    else if (field == "year") {
        std::sort(temp.begin(), temp.end(), [](const MediaItem* a, const MediaItem* b) { return a->getYear() < b->getYear(); });
    }
    else if (field == "summary") {
        std::sort(temp.begin(), temp.end(), [](const MediaItem* a, const MediaItem* b) { return a->getSummary() < b->getSummary(); });
    }
    m_collection.assign(temp.begin(), temp.end());
}

namespace seneca {
    std::ostream& operator<<(std::ostream& os, const Collection& col) {
        for (auto item : col.m_collection) {
            if (item != nullptr) 
                os << *item;
        }
        return os;
    }
}

