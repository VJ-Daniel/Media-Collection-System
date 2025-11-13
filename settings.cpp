/*
Citation and Sources...
Assignment 3
Module: Settings
Filename: settings.cpp
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

#include "settings.h"

using namespace std;
namespace seneca {
	Settings::Settings() {
		m_maxSummaryWidth = 80;
		m_tableView = false;
	};

	Settings g_settings;
}