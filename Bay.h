#pragma once
#include <iostream>
#include "Defs.h"
using namespace std;

class Bay
{
protected:
	int ID;
	UnitType type;
	int capacity;
	int carsInside;
	int busyTime;

public:
	Bay(int id, UnitType t, int cap = 1);
	virtual ~Bay() {}

	int getID() const;
	UnitType getType() const;
	int getCapacity() const;
	int getRemainingCapacity() const;
	int getBusyTime() const;

	bool isFull() const;
	bool isOccupied() const;
	bool addCar();
	bool removeCar();

	void UpdateBusyTime();

	char getPrefix() const;

	virtual void Print(ostream& out) const;
};

class DiagBay : public Bay
{
public:
	DiagBay(int id);
};

class MechBay : public Bay
{
public:
	MechBay(int id);
};

class ElecBay : public Bay
{
public:
	ElecBay(int id);
};

class RescueBay : public Bay
{
public:
	RescueBay(int id);
};

class WashBay : public Bay
{
public:
	WashBay(int id, int cap);

	void Print(ostream& out) const override;
};

ostream& operator<<(ostream& out, const Bay* bay);
