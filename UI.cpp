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

		int start = 0;
		while (name[start] == ' ' || name[start] == '"' || name[start] == '\'')
			start++;
		int end = start;
		while (name[end] != '\0')
			end++;
		while (end > start && (name[end - 1] == ' ' || name[end - 1] == '"' || name[end - 1] == '\''
			|| name[end - 1] == '\r' || name[end - 1] == '\n'))
			end--;
		int k = 0;
		for (int i = start; i < end; i++)
			name[k++] = name[i];
		name[k] = '\0';
	}
}

void UI::PrintError(const char* message) const
{
	cout << "Error: " << message << endl;
}

void UI::PrintBonusScreen(const VIPList& vipRedy, const VIPList& vipMU, const VIPList& vipEU, const VIPList& vipWU,
	const LinkedQueue<Car*>& comboWait, const LinkedQueue<Car*>& rmot,
	const LinkedQueue<RescueBay*>& freeRescueBays, const priQueue<Car*>& resc) const
{
	PrintSectionHeader("BONUS: VIP Cars (* = VIP) [CarID, VT, PT] / [CarID, next Serv Time]");
	PrintList("VIP REDY", vipRedy);
	PrintList("VIP MB cars waiting", vipMU);
	PrintList("VIP EB cars waiting", vipEU);
	PrintList("VIP WB cars waiting", vipWU);

	PrintSectionHeader("BONUS: COMBO Cars waiting for MB + EB [CarID, Combo Serv Time]");
	PrintList("COMBO cars waiting", comboWait);

	PrintSectionHeader("BONUS: Remote Cars [CarID, Distance] / Rescue [CarID, RB ID]");
	PrintList("RMOT cars", rmot);
	PrintList("RB free", freeRescueBays, ", ");
	PrintList("Cars being rescued", resc);
}

void UI::PrintTimestepScreen(int timestep,
	const IDLE_List& idle, const ERLY_List& erly, const LATE_List& late, const LinkedQueue<Car*>& redy,
	const LinkedQueue<DiagBay*>& freeDiagBays, const priQueue<Car*>& diag,
	const WAIT_MU& waitMU, const WAIT_EU& waitEU, const WAIT_WU& waitWU,
	const LinkedQueue<MechBay*>& freeMechBays, const LinkedQueue<ElecBay*>& freeElecBays,
	const LinkedQueue<WashBay*>& freeWashBays,
	const priQueue<Car*>& serv, const CarStack& cncl, const CarStack& fnsh) const
{
	cout << endl << "Current Timestep:" << timestep << endl;

	PrintSectionHeader("IDLE Cars [CarID, VT, PT]");
	PrintList("cars", idle, " ", IDLE_PRINT_LIMIT);

	PrintSectionHeader("ERLY & LATE & REDY Cars [CarID, VT, PT]");
	PrintList("ERLY", erly);
	PrintList("LATE", late);
	PrintList("REDY", redy);

	PrintSubHeader("Free Diagnosis Bays IDs");
	PrintList("Diag Bays", freeDiagBays, ", ");

	PrintSectionHeader("DIAG Cars [CarID, Diag Bay ID]");
	PrintList("Cars in Diag", diag);

	PrintSectionHeader("Cars waiting for Service [CarID, next Serv Time]");
	PrintList("MB cars waiting", waitMU);
	PrintList("EB cars waiting", waitEU);
	PrintList("WB cars waiting", waitWU);

	PrintSubHeader("Free Bays IDs");
	PrintList("MB free", freeMechBays, ", ");
	PrintList("EB free", freeElecBays, ", ");
	PrintList("WB free [ID(remaining capacity)]", freeWashBays, ", ");

	PrintSectionHeader("In-Service Cars [CarID, Bay ID]");
	PrintList("Cars in Serv", serv);

	PrintSectionHeader("CNCL Cars [CarID, CancelTime]");
	PrintList("cancelled", cncl);

	PrintSectionHeader("FNSH Cars [CarID, FinishTime]");
	PrintList("DONE", fnsh);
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
