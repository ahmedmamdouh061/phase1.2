#pragma once
#include <iostream>
#include "Defs.h"
using namespace std;

class UI
{
private:
	SimMode mode;

public:
	UI();

	SimMode ReadMode();
	SimMode getMode() const;

	void ReadFileName(const char* prompt, char* name, int size) const;
	void PrintError(const char* message) const;

	void PrintTimestep(int timestep) const;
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

	bool WaitForKey() const;
	void PrintSkippingToEnd() const;

	void PrintSilentStart() const;
	void PrintSimulationEnd(int timestep, int finished, int cancelled) const;
	void PrintOutputCreated(const char* fileName) const;
};
