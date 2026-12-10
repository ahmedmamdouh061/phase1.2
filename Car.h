#pragma once
#include <iostream>
#include "Defs.h"
#include "Lists/RequiredServices.h"
using namespace std;

class Bay;

class Car
{
private:
	int ID;
	int VT;
	int PT;
	int DD;

	RequiredServices services;
	SequenceType seqType;

	CarType type;
	int vipLevel;
	int distance;
	int comboDuration;
	Bay* secondBay;

	CarStatus status;
	Bay* assignedBay;
	UnitType currentUnit;
	int currentStartTime;
	int currentEndTime;

	int FT;
	int CT;
	int TW;
	int TS;
	bool rescheduled;

public:
	Car(int id, int vt, int pt, int dd);

	int getID() const;
	int getVT() const;
	int getPT() const;
	int getDD() const;
	CarStatus getStatus() const;
	SequenceType getSequenceType() const;
	Bay* getBay() const;
	UnitType getCurrentUnit() const;
	int getCurrentEndTime() const;
	int getFT() const;
	int getCT() const;
	int getTW() const;
	int getTS() const;
	bool isRescheduled() const;

	CarType getType() const;
	bool isVIP() const;
	bool isCombo() const;
	bool isRemote() const;
	int getVIPLevel() const;
	int getDistance() const;

	void MakeVIP(int level);
	void MakeCombo();
	void MakeRemote(int dist);

	void setStatus(CarStatus s);
	void setCurrentUnit(UnitType u);

	void AssignBay(Bay* bay, int startTime, int endTime);
	Bay* ReleaseBay();
	void AssignComboBays(Bay* mechBay, Bay* elecBay, int startTime, int endTime);
	Bay* ReleaseSecondBay();

	void GenerateRandomServices();
	void GenerateComboService();
	void AddService(UnitType type, int duration);
	bool HasService(UnitType type) const;
	bool HasServicesLeft() const;
	int getServicesCount() const;
	bool getFirstServiceType(UnitType& type) const;
	int getNextServiceDuration() const;

	void CompleteService(int currentTimestep);

	void Finish(int timestep);
	void Cancel(int timestep);
	void Reschedule(int newVT, int newPT);

	void Print(ostream& out) const;
};

ostream& operator<<(ostream& out, const Car* car);
