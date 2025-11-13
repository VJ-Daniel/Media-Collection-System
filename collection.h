/*
Citation and Sources...
Assignment 3
Module: Collection
Filename: collection.h
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_COLLECTION_H
#define SENECA_COLLECTION_H
#include <list>
#include "mediaItem.h"

namespace seneca {
	class Collection {
		std::string m_cName;
		std::list<MediaItem*> m_collection;
		//This is the observer function (it observes an event): when an item has been added to the collection, the class Collection will call 
		//this function informing the client about the addition.
		void (*m_observer)(const Collection& c, const MediaItem& m);

	public:
		Collection(const std::string& name);

		//this class doesn't support any copy/move operations; delete all of them.
		Collection(const Collection& src) = delete;
		Collection(Collection&& src) = delete;
		Collection& operator=(const Collection& src) = delete;
		Collection& operator=( Collection&& src) = delete;

		~Collection();
		const std::string& name() const;
		size_t size() const;
		void setObserver(void (*observer)(const Collection&, const MediaItem&));
		Collection& operator+=(MediaItem* item);
		MediaItem* operator[](size_t idx) const;
		MediaItem* operator[](const std::string& title) const; 
		void removeQuotes();
		void sort(const std::string& field);

		friend std::ostream& operator<<(std::ostream& os, const Collection& src);
	};
}
#endif // !SENECA_COLLECTION_H
