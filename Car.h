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

	void setStatus(CarStatus s);
	void setCurrentUnit(UnitType u);

	void AssignBay(Bay* bay, int startTime, int endTime);
	Bay* ReleaseBay();

	void GenerateRandomServices();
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
