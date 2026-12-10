#pragma once
#include "../DS/priQueue.h"
#include "../Car.h"

class VIPList : public priQueue<Car*>
{
public:
	void AddCar(Car* car, int currentTime, int duration)
	{
		if (duration > VIP_MAX_DURATION)
			duration = VIP_MAX_DURATION;
		int priority = car->getVIPLevel() * VIP_LEVEL_WEIGHT
			- currentTime * VIP_WAIT_WEIGHT
			- duration;
		enqueue(car, priority);
	}
};
