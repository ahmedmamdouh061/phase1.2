#include "Car.h"
#include "Bay.h"
#include <cstdlib>

Car::Car(int id, int vt, int pt, int dd)
	: ID(id), VT(vt), PT(pt), DD(dd),
	seqType(SequenceType::SS),
	type(CarType::NORMAL), vipLevel(0), distance(0), comboDuration(0), secondBay(nullptr),
	status(CarStatus::IDLE), assignedBay(nullptr),
	currentUnit(UnitType::DU), currentStartTime(-1), currentEndTime(-1),
	FT(-1), CT(-1), TW(0), TS(0), rescheduled(false)
{
}

int Car::getID() const { return ID; }
int Car::getVT() const { return VT; }
int Car::getPT() const { return PT; }
int Car::getDD() const { return DD; }
CarStatus Car::getStatus() const { return status; }
SequenceType Car::getSequenceType() const { return seqType; }
Bay* Car::getBay() const { return assignedBay; }
UnitType Car::getCurrentUnit() const { return currentUnit; }
int Car::getCurrentEndTime() const { return currentEndTime; }
int Car::getFT() const { return FT; }
int Car::getCT() const { return CT; }
int Car::getTW() const { return TW; }
int Car::getTS() const { return TS; }
bool Car::isRescheduled() const { return rescheduled; }

CarType Car::getType() const { return type; }
bool Car::isVIP() const { return type == CarType::VIP; }
bool Car::isCombo() const { return type == CarType::COMBO; }
bool Car::isRemote() const { return type == CarType::REMOTE; }
int Car::getVIPLevel() const { return vipLevel; }
int Car::getDistance() const { return distance; }

void Car::MakeVIP(int level)
{
	type = CarType::VIP;
	if (level < 1) level = 1;
	if (level > MAX_VIP_LEVEL) level = MAX_VIP_LEVEL;
	vipLevel = level;
}

void Car::MakeCombo()
{
	type = CarType::COMBO;
}

void Car::MakeRemote(int dist)
{
	type = CarType::REMOTE;
	distance = (dist < 0) ? 0 : dist;
	PT = VT;
}

void Car::setStatus(CarStatus s) { status = s; }

void Car::setCurrentUnit(UnitType u) { currentUnit = u; }

void Car::AssignBay(Bay* bay, int startTime, int endTime)
{
	assignedBay = bay;
	currentStartTime = startTime;
	currentEndTime = endTime;
	if (bay)
		currentUnit = bay->getType();
}

void Car::AssignComboBays(Bay* mechBay, Bay* elecBay, int startTime, int endTime)
{
	AssignBay(mechBay, startTime, endTime);
	secondBay = elecBay;
}

Bay* Car::ReleaseSecondBay()
{
	Bay* bay = secondBay;
	secondBay = nullptr;
	return bay;
}

Bay* Car::ReleaseBay()
{
	Bay* bay = assignedBay;
	assignedBay = nullptr;
	currentStartTime = -1;
	currentEndTime = -1;
	return bay;
}

void Car::GenerateRandomServices()
{
	UnitType types[3] = { UnitType::MU, UnitType::EU, UnitType::WU };
	for (int i = 2; i > 0; i--)
	{
		int j = rand() % (i + 1);
		UnitType tmp = types[i];
		types[i] = types[j];
		types[j] = tmp;
	}

	int n = MIN_SERVICES_PER_CAR + rand() % (MAX_SERVICES_PER_CAR - MIN_SERVICES_PER_CAR + 1);
	for (int i = 0; i < n; i++)
	{
		int duration = MIN_SERVICE_DURATION + rand() % (MAX_SERVICE_DURATION - MIN_SERVICE_DURATION + 1);
		AddService(types[i], duration);
	}

	seqType = (rand() % 2 == 0) ? SequenceType::SS : SequenceType::FS;
}

void Car::GenerateComboService()
{
	comboDuration = MIN_SERVICE_DURATION + rand() % (MAX_SERVICE_DURATION - MIN_SERVICE_DURATION + 1);
}

void Car::AddService(UnitType serviceType, int duration)
{
	services.enqueue(Service(serviceType, duration));
}

bool Car::HasService(UnitType type) const { return services.HasType(type); }

bool Car::HasServicesLeft() const
{
	if (isCombo())
		return comboDuration > 0;
	return !services.isEmpty();
}

int Car::getServicesCount() const { return services.getCount(); }

bool Car::getFirstServiceType(UnitType& type) const
{
	Service s;
	if (!services.peek(s))
		return false;
	type = s.type;
	return true;
}

int Car::getNextServiceDuration() const
{
	if (isCombo())
		return comboDuration;
	return services.GetDurationOfType(currentUnit);
}

void Car::CompleteService(int currentTimestep)
{
	if (currentStartTime >= 0)
		TS += currentTimestep - currentStartTime;

	if (isCombo())
	{
		comboDuration = 0;
		return;
	}
	if (isRemote())
		return;

	Service done;
	if (!services.RemoveByType(currentUnit, done))
		services.dequeue(done);
}

void Car::Finish(int timestep)
{
	status = CarStatus::FNSH;
	FT = timestep;
	TW = FT - VT - TS;
	if (TW < 0)
		TW = 0;
}

void Car::Cancel(int timestep)
{
	status = CarStatus::CNCL;
	CT = timestep;
	FT = timestep;
	TW = FT - VT - TS;
	if (TW < 0)
		TW = 0;
}

void Car::Reschedule(int newVT, int newPT)
{
	VT = newVT;
	PT = newPT;
	rescheduled = true;
	status = CarStatus::IDLE;
}

void Car::Print(ostream& out) const
{
	out << "[C" << ID;
	if (isVIP())
		out << "*";
	out << ", ";
	switch (status)
	{
	case CarStatus::IDLE:
	case CarStatus::ERLY:
	case CarStatus::LATE:
	case CarStatus::REDY:
		out << VT << ", " << PT;
		break;
	case CarStatus::DIAG:
	case CarStatus::SERV:
	case CarStatus::RESC:
		if (assignedBay)
			out << assignedBay->getPrefix() << assignedBay->getID();
		if (secondBay)
			out << "+" << secondBay->getPrefix() << secondBay->getID();
		break;
	case CarStatus::RMOT:
		out << distance << "km";
		break;
	case CarStatus::WAIT:
		out << getNextServiceDuration();
		break;
	case CarStatus::CNCL:
		out << CT;
		break;
	case CarStatus::FNSH:
		out << FT;
		break;
	}
	out << "]";
}

ostream& operator<<(ostream& out, const Car* car)
{
	if (car)
		car->Print(out);
	else
		out << "null";
	return out;
}
