#pragma once
#include <iostream>
#include "Defs.h"
#include "Bay.h"
#include "DS/LinkedQueue.h"
#include "DS/priQueue.h"
#include "Lists/IDLE_List.h"
#include "Lists/ERLY_List.h"
#include "Lists/LATE_List.h"
#include "Lists/WaitLists.h"
#include "Lists/CarStack.h"
#include "Lists/VIPList.h"
using namespace std;

class UI
{
private:
	SimMode mode;

	void PrintSectionHeader(const char* title) const;
	void PrintSubHeader(const char* title) const;

	template <typename L>
	void PrintList(const char* label, const L& list, const char* separator = " ", int maxItems = -1) const
	{
		cout << list.getCount() << " " << label << ": ";
		list.print(separator, maxItems);
		if (maxItems >= 0 && list.getCount() > maxItems)
			cout << " .... and so on";
		cout << endl;
	}

public:
	UI();

	SimMode ReadMode();
	SimMode getMode() const;

	void ReadFileName(const char* prompt, char* name, int size) const;
	void PrintError(const char* message) const;

	void PrintTimestepScreen(int timestep,
		const IDLE_List& idle, const ERLY_List& erly, const LATE_List& late, const LinkedQueue<Car*>& redy,
		const LinkedQueue<DiagBay*>& freeDiagBays, const priQueue<Car*>& diag,
		const WAIT_MU& waitMU, const WAIT_EU& waitEU, const WAIT_WU& waitWU,
		const LinkedQueue<MechBay*>& freeMechBays, const LinkedQueue<ElecBay*>& freeElecBays,
		const LinkedQueue<WashBay*>& freeWashBays,
		const priQueue<Car*>& serv, const CarStack& cncl, const CarStack& fnsh) const;

	void PrintBonusScreen(const VIPList& vipRedy, const VIPList& vipMU, const VIPList& vipEU, const VIPList& vipWU,
		const LinkedQueue<Car*>& comboWait, const LinkedQueue<Car*>& rmot,
		const LinkedQueue<RescueBay*>& freeRescueBays, const priQueue<Car*>& resc) const;

	bool WaitForKey() const;
	void PrintSkippingToEnd() const;

	void PrintSilentStart() const;
	void PrintSimulationEnd(int timestep, int finished, int cancelled) const;
	void PrintOutputCreated(const char* fileName) const;
};
