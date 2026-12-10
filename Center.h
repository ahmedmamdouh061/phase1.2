#pragma once
#include <fstream>
#include "Defs.h"
#include "Car.h"
#include "Bay.h"
#include "UI.h"

#include "DS/LinkedQueue.h"
#include "DS/priQueue.h"

#include "Lists/IDLE_List.h"
#include "Lists/ERLY_List.h"
#include "Lists/LATE_List.h"
#include "Lists/WaitLists.h"
#include "Lists/CarStack.h"

class Center
{
private:
	int currentTime;
	int totalCars;

	int N_DU, N_MU, N_EU, N_WU;
	int WB_Cap;
	int Pcancel, Presc;

	int onTimeCarsForLate;
	int newOnTimeArrivals;

	DiagBay** diagBays;
	MechBay** mechBays;
	ElecBay** elecBays;
	WashBay** washBays;

	IDLE_List IDLE;
	ERLY_List ERLY;
	LATE_List LATE;
	LinkedQueue<Car*> REDY;

	LinkedQueue<DiagBay*> Free_DU_List;
	priQueue<Car*> DIAG;

	WAIT_MU WAIT_MU_List;
	WAIT_EU WAIT_EU_List;
	WAIT_WU WAIT_WU_List;

	LinkedQueue<MechBay*> Free_MU_List;
	LinkedQueue<ElecBay*> Free_EU_List;
	LinkedQueue<WashBay*> Free_WU_List;

	priQueue<Car*> SERV;

	CarStack CNCL;
	CarStack FNSH;

	UI ui;

	bool LoadInputFile(const char* fileName);
	static bool OpenInputFile(ifstream& fin, const char* fileName);
	void CreateBays();
	static int ParseCarID(const char* token);

	void SimulateTimestep();
	void FinishServices();
	void FinishDiagnosis();
	void ArriveCars();
	void RescheduleEarlyCar();
	void CancelLateCar();
	bool CancelAfterDiagnosis(Car* car);
	void MoveEarlyCarsToRedy();
	void MoveLateCarsToRedy();
	void AssignDiagnosisBays();
	void AssignServiceBays();
	void UpdateBaysBusyTime();

	void AddToRedy(Car* car, bool onTime);
	void MoveToWaitList(Car* car);
	WaitList& GetWaitList(UnitType t);
	Bay* TakeFreeBay(UnitType t);
	bool HasFreeBay(UnitType t) const;
	void ReturnBay(Bay* bay);
	void CancelCar(Car* car);
	void FinishCar(Car* car);
	bool RandomEventHappens(int probability) const;
	bool AllCarsDone() const;

	void PrintInterface() const;
	bool WriteOutputFile(const char* fileName);

	template <typename B>
	double BayUtilization(B** bays, int count) const
	{
		if (count <= 0 || currentTime <= 0)
			return 0.0;
		long long busy = 0;
		for (int i = 0; i < count; i++)
			busy += bays[i]->getBusyTime();
		return 100.0 * busy / (static_cast<double>(currentTime) * count);
	}

public:
	Center();
	~Center();

	void Run();

	Center(const Center&) = delete;
	Center& operator=(const Center&) = delete;
};
