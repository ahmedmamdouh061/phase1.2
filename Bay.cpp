#include "Bay.h"

Bay::Bay(int id, UnitType t, int cap)
	: ID(id), type(t), capacity(cap > 0 ? cap : 1), carsInside(0), busyTime(0)
{
}

int Bay::getID() const { return ID; }

UnitType Bay::getType() const { return type; }

int Bay::getCapacity() const { return capacity; }

int Bay::getRemainingCapacity() const { return capacity - carsInside; }

int Bay::getBusyTime() const { return busyTime; }

bool Bay::isFull() const { return carsInside >= capacity; }

bool Bay::isOccupied() const { return carsInside > 0; }

bool Bay::addCar()
{
	if (isFull())
		return false;
	carsInside++;
	return true;
}

bool Bay::removeCar()
{
	if (carsInside == 0)
		return false;
	carsInside--;
	return true;
}

void Bay::UpdateBusyTime()
{
	if (isOccupied())
		busyTime++;
}

char Bay::getPrefix() const
{
	switch (type)
	{
	case UnitType::DU: return 'D';
	case UnitType::MU: return 'M';
	case UnitType::EU: return 'E';
	case UnitType::WU: return 'W';
	case UnitType::RU: return 'R';
	}
	return '?';
}

void Bay::Print(ostream& out) const
{
	out << getPrefix() << ID;
}

DiagBay::DiagBay(int id) : Bay(id, UnitType::DU) {}

MechBay::MechBay(int id) : Bay(id, UnitType::MU) {}

ElecBay::ElecBay(int id) : Bay(id, UnitType::EU) {}

RescueBay::RescueBay(int id) : Bay(id, UnitType::RU) {}

WashBay::WashBay(int id, int cap) : Bay(id, UnitType::WU, cap) {}

void WashBay::Print(ostream& out) const
{
	out << getPrefix() << ID << "(" << getRemainingCapacity() << ")";
}

ostream& operator<<(ostream& out, const Bay* bay)
{
	if (bay)
		bay->Print(out);
	else
		out << "null";
	return out;
}
