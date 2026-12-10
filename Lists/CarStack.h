#pragma once
#include "../DS/LinkedQueue.h"
#include "../Car.h"

class CarStack : public LinkedQueue<Car*>
{
public:
	bool push(Car* const& car)
	{
		Node<Car*>* newNode = new Node<Car*>(car, frontPtr);
		if (isEmpty())
			backPtr = newNode;
		frontPtr = newNode;
		count++;
		return true;
	}

	bool pop(Car*& car)
	{
		return dequeue(car);
	}
};
