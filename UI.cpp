#include "UI.h"

#ifdef _WIN32
#include <conio.h>
#endif

UI::UI() : mode(SimMode::INTERACTIVE)
{
}

SimMode UI::ReadMode()
{
	int choice = 0;
	while (choice != 1 && choice != 2)
	{
		cout << "Select the program mode:" << endl;
		cout << "  1) Interactive mode" << endl;
		cout << "  2) Silent mode" << endl;
		cout << "Your choice: ";
		if (!(cin >> choice))
		{
			if (cin.eof())
			{
				choice = 2;
				break;
			}
			cin.clear();
			choice = 0;
		}
		cin.ignore(10000, '\n');
	}
	mode = (choice == 1) ? SimMode::INTERACTIVE : SimMode::SILENT;
	return mode;
}

SimMode UI::getMode() const
{
	return mode;
}

void UI::ReadFileName(const char* prompt, char* name, int size) const
{
	name[0] = '\0';
	while (name[0] == '\0')
	{
		cout << prompt;
		if (!cin.getline(name, size))
		{
			if (cin.eof())
				return;
			cin.clear();
			cin.ignore(10000, '\n');
			name[0] = '\0';
		}
	}
}

void UI::PrintError(const char* message) const
{
	cout << "Error: " << message << endl;
}

void UI::PrintTimestep(int timestep) const
{
	cout << endl << "Current Timestep:" << timestep << endl;
}

void UI::PrintSectionHeader(const char* title) const
{
	cout << "==============  " << title << "  ==============" << endl;
}

void UI::PrintSubHeader(const char* title) const
{
	cout << "-------------- " << title << " --------------" << endl;
}

bool UI::WaitForKey() const
{
	cout << "PRESS N TO MOVE TO NEXT STEP, OR E TO GO TO THE END !" << endl;
	while (true)
	{
#ifdef _WIN32
		int key = _getch();
#else
		int key = cin.get();
		int c = key;
		while (c != '\n' && c != EOF)
			c = cin.get();
		if (c == EOF)
			return false;
#endif
		if (key == 'n' || key == 'N')
			return true;
		if (key == 'e' || key == 'E')
			return false;
	}
}

void UI::PrintSkippingToEnd() const
{
	cout << endl << "Going to the end of the simulation ..." << endl;
}

void UI::PrintSilentStart() const
{
	cout << "Simulation Starts in Silent mode ..." << endl;
}

void UI::PrintSimulationEnd(int timestep, int finished, int cancelled) const
{
	cout << endl << "Simulation ended at timestep " << timestep
		<< ": " << finished << " finished, " << cancelled << " cancelled." << endl;
}

void UI::PrintOutputCreated(const char* fileName) const
{
	cout << "Simulation ends, Output file created" << endl;
	cout << "Output file: " << fileName << endl;
}
