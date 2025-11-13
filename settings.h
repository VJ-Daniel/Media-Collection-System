/*
Citation and Sources...
Assignment 3
Module: Settings
Filename: settings.h
Author: VJ Daniel Uy
Date: 11/15/2025
-----------------------------------------------------------
I declare that this submission is the result of my
own work and I only copied the code that my professor provided to complete my assignments.
This submitted piece of work has not been shared with any other student or 3rd party content provider.
-----------------------------------------------------------
*/
#ifndef SENECA_SETTINGS_H
#define SENECA_SETTINGS_H

namespace seneca {
	struct Settings {
		short m_maxSummaryWidth = 80;
		bool m_tableView = false;
		Settings();
	};

	extern Settings g_settings;
}
#endif // !SENECA_SETTINGS_H

