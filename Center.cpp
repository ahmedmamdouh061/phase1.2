#include "Center.h"
#include <cstdlib>
#include <iomanip>

Center::Center()
	: currentTime(0), totalCars(0),
	N_DU(0), N_MU(0), N_EU(0), N_WU(0), WB_Cap(0), Pcancel(0), Presc(0),
	onTimeCarsForLate(0), newOnTimeArrivals(0),
	diagBays(nullptr), mechBays(nullptr), elecBays(nullptr), washBays(nullptr),
	CNCL(nullptr), FNSH(nullptr)
{
}

Center::~Center()
{
	Car* car;
	int pri;
	while (IDLE.dequeue(car)) delete car;
	while (ERLY.dequeue(car, pri)) delete car;
	while (LATE.dequeue(car)) delete car;
	while (REDY.dequeue(car)) delete car;
	while (DIAG.dequeue(car, pri)) delete car;
	while (WAIT_MU_List.dequeue(car)) delete car;
	while (WAIT_EU_List.dequeue(car)) delete car;
	while (WAIT_WU_List.dequeue(car)) delete car;
	while (SERV.dequeue(car, pri)) delete car;
	if (CNCL) { while (CNCL->pop(car)) delete car; delete CNCL; }
	if (FNSH) { while (FNSH->pop(car)) delete car; delete FNSH; }

	for (int i = 0; i < N_DU && diagBays; i++) delete diagBays[i];
	for (int i = 0; i < N_MU && mechBays; i++) delete mechBays[i];
	for (int i = 0; i < N_EU && elecBays; i++) delete elecBays[i];
	for (int i = 0; i < N_WU && washBays; i++) delete washBays[i];
	delete[] diagBays;
	delete[] mechBays;
	delete[] elecBays;
	delete[] washBays;
}

int Center::ParseCarID(const char* token)
{
	int id = 0;
	bool found = false;
	for (int i = 0; token[i] != '\0'; i++)
	{
		if (token[i] >= '0' && token[i] <= '9')
		{
			id = id * 10 + (token[i] - '0');
			found = true;
		}
	}
	return found ? id : -1;
}

bool Center::LoadInputFile(const char* fileName)
{
	ifstream fin(fileName);
	if (!fin.is_open())
	{
		ui.PrintError("cannot open the input file.");
		return false;
	}

	int nDU, nMU, nEU, nWU, cap, pCancel, pResc, m;
	if (!(fin >> nDU >> nMU >> nEU >> nWU >> cap >> pCancel >> pResc >> m))
	{
		ui.PrintError("the input file header is not in the correct format.");
		return false;
	}
	if (nDU < 1 || nMU < 1 || nEU < 1 || nWU < 1 || cap < 1 || m < 0)
	{
		ui.PrintError("every unit must have at least one bay and WB_Cap must be at least 1.");
		return false;
	}

	N_DU = nDU; N_MU = nMU; N_EU = nEU; N_WU = nWU;
	WB_Cap = cap;
	Pcancel = pCancel < 0 ? 0 : (pCancel > 100 ? 100 : pCancel);
	Presc = pResc < 0 ? 0 : (pResc > 100 ? 100 : pResc);

	CreateBays();

	CNCL = new ArrayStack<Car*>(m > 0 ? m : 1);
	FNSH = new ArrayStack<Car*>(m > 0 ? m : 1);

	totalCars = 0;
	int lastVT = 0;
	for (int i = 0; i < m; i++)
	{
		int vt, pt, dd;
		char token[32];
		if (!(fin >> vt >> setw(32) >> token >> pt >> dd))
		{
			ui.PrintError("the input file has fewer car lines than M. Only the loaded cars are simulated.");
			break;
		}
		int id = ParseCarID(token);
		if (id < 0)
			id = i + 1;
		if (dd < 1)
			dd = 1;

		Car* car = new Car(id, vt, pt, dd);
		if (totalCars == 0 || vt >= lastVT)
		{
			IDLE.enqueue(car);
			lastVT = vt;
		}
		else
			IDLE.InsertCar(car);
		totalCars++;
	}
	return true;
}

void Center::CreateBays()
{
	diagBays = new DiagBay*[N_DU];
	for (int i = 0; i < N_DU; i++)
	{
		diagBays[i] = new DiagBay(i + 1);
		Free_DU_List.enqueue(diagBays[i]);
	}
	mechBays = new MechBay*[N_MU];
	for (int i = 0; i < N_MU; i++)
	{
		mechBays[i] = new MechBay(i + 1);
		Free_MU_List.enqueue(mechBays[i]);
	}
	elecBays = new ElecBay*[N_EU];
	for (int i = 0; i < N_EU; i++)
	{
		elecBays[i] = new ElecBay(i + 1);
		Free_EU_List.enqueue(elecBays[i]);
	}
	washBays = new WashBay*[N_WU];
	for (int i = 0; i < N_WU; i++)
	{
		washBays[i] = new WashBay(i + 1, WB_Cap);
		Free_WU_List.enqueue(washBays[i]);
	}
}

void Center::Run()
{
	char inputName[MAX_FILE_NAME];
	char outputName[MAX_FILE_NAME];

	while (true)
	{
		ui.ReadFileName("Enter the input file name: ", inputName, MAX_FILE_NAME);
		if (inputName[0] == '\0')
			return;
		if (LoadInputFile(inputName))
			break;
	}
	ui.ReadFileName("Enter the output file name: ", outputName, MAX_FILE_NAME);

	SimMode mode = ui.ReadMode();
	bool stepByStep = (mode == SimMode::INTERACTIVE);
	bool skipped = false;

	if (mode == SimMode::SILENT)
		ui.PrintSilentStart();

	currentTime = 0;
	while (!AllCarsDone())
	{
		currentTime++;
		SimulateTimestep();

		if (stepByStep)
		{
			PrintInterface();
			if (!AllCarsDone())
			{
				stepByStep = ui.WaitForKey();
				if (!stepByStep)
				{
					skipped = true;
					ui.PrintSkippingToEnd();
				}
			}
		}
	}

	if (mode == SimMode::INTERACTIVE)
	{
		if (skipped)
			PrintInterface();
		ui.PrintSimulationEnd(currentTime, FNSH->getCount(), CNCL->getCount());
	}

	if (WriteOutputFile(outputName))
		ui.PrintOutputCreated(outputName);
	else
		ui.PrintError("cannot create the output file.");
}

void Center::SimulateTimestep()
{
	newOnTimeArrivals = 0;

	FinishServices();
	FinishDiagnosis();
	ArriveCars();
	RescheduleEarlyCar();
	CancelLateCar();
	MoveEarlyCarsToRedy();
	MoveLateCarsToRedy();
	AssignDiagnosisBays();
	AssignServiceBays();
	UpdateBaysBusyTime();
}

void Center::FinishServices()
{
	Car* car;
	int pri;
	while (SERV.peek(car, pri) && car->getCurrentEndTime() <= currentTime)
	{
		SERV.dequeue(car, pri);
		car->CompleteService(currentTime);
		ReturnBay(car->ReleaseBay());

		if (car->HasServicesLeft())
			MoveToWaitList(car);
		else
			FinishCar(car);
	}
}

void Center::FinishDiagnosis()
{
	Car* car;
	int pri;
	while (DIAG.peek(car, pri) && car->getCurrentEndTime() <= currentTime)
	{
		DIAG.dequeue(car, pri);
		ReturnBay(car->ReleaseBay());

		car->GenerateRandomServices();

		if (RandomEventHappens(Pcancel))
			CancelCar(car);
		else
			MoveToWaitList(car);
	}
}

void Center::ArriveCars()
{
	Car* car;
	while (IDLE.peek(car) && car->getVT() <= currentTime)
	{
		IDLE.dequeue(car);
		if (car->getVT() < car->getPT())
		{
			car->setStatus(CarStatus::ERLY);
			ERLY.AddCar(car);
		}
		else if (car->getVT() > car->getPT())
		{
			car->setStatus(CarStatus::LATE);
			LATE.enqueue(car);
		}
		else
		{
			newOnTimeArrivals++;
			AddToRedy(car, true);
		}
	}
}

void Center::RescheduleEarlyCar()
{
	if (ERLY.isEmpty() || !RandomEventHappens(Presc))
		return;

	Car* car;
	if (!ERLY.RemoveRandomCar(car))
		return;

	int base = (car->getPT() > currentTime) ? car->getPT() : currentTime;
	int newPT = base + 1 + rand() % MAX_RESCHEDULE_DELAY;
	int newVT = currentTime + 1 + rand() % (newPT - currentTime);

	car->Reschedule(newVT, newPT);
	IDLE.InsertCar(car);
}

void Center::CancelLateCar()
{
	if (LATE.isEmpty() || !RandomEventHappens(Pcancel))
		return;

	Car* car;
	if (LATE.CancelRandomCar(car))
		CancelCar(car);

	if (LATE.isEmpty())
		onTimeCarsForLate = 0;
}

void Center::MoveEarlyCarsToRedy()
{
	Car* car;
	int pri;
	while (ERLY.peek(car, pri) && car->getPT() <= currentTime)
	{
		ERLY.dequeue(car, pri);
		AddToRedy(car, true);
	}

	if (REDY.isEmpty() && newOnTimeArrivals == 0)
	{
		for (int i = 0; i < MAX_EARLY_EXTRA_MOVES && ERLY.dequeue(car, pri); i++)
			AddToRedy(car, false);
	}
}

void Center::MoveLateCarsToRedy()
{
	bool noMoreOnTimeCars = IDLE.isEmpty() && ERLY.isEmpty();
	int moved = 0;
	Car* car;

	while (moved < MAX_LATE_MOVES && !LATE.isEmpty()
		&& (noMoreOnTimeCars || onTimeCarsForLate >= ONTIME_CARS_PER_LATE))
	{
		LATE.dequeue(car);
		if (!noMoreOnTimeCars)
			onTimeCarsForLate -= ONTIME_CARS_PER_LATE;
		AddToRedy(car, false);
		moved++;
	}

	if (LATE.isEmpty())
		onTimeCarsForLate = 0;
}

void Center::AssignDiagnosisBays()
{
	Car* car;
	DiagBay* bay;
	while (!REDY.isEmpty() && Free_DU_List.dequeue(bay))
	{
		REDY.dequeue(car);
		bay->addCar();
		int endTime = currentTime + car->getDD();
		car->AssignBay(bay, currentTime, endTime);
		car->setStatus(CarStatus::DIAG);
		DIAG.enqueue(car, -endTime);
	}
}

void Center::AssignServiceBays()
{
	UnitType units[3] = { UnitType::MU, UnitType::EU, UnitType::WU };
	for (int i = 0; i < 3; i++)
	{
		WaitList& waitList = GetWaitList(units[i]);
		while (!waitList.isEmpty() && HasFreeBay(units[i]))
		{
			Car* car;
			waitList.dequeue(car);
			Bay* bay = TakeFreeBay(units[i]);
			int endTime = currentTime + car->getNextServiceDuration();
			car->AssignBay(bay, currentTime, endTime);
			car->setStatus(CarStatus::SERV);
			SERV.enqueue(car, -endTime);
		}
	}
}

void Center::UpdateBaysBusyTime()
{
	for (int i = 0; i < N_DU; i++) diagBays[i]->UpdateBusyTime();
	for (int i = 0; i < N_MU; i++) mechBays[i]->UpdateBusyTime();
	for (int i = 0; i < N_EU; i++) elecBays[i]->UpdateBusyTime();
	for (int i = 0; i < N_WU; i++) washBays[i]->UpdateBusyTime();
}

void Center::AddToRedy(Car* car, bool onTime)
{
	car->setStatus(CarStatus::REDY);
	REDY.enqueue(car);
	if (onTime && !LATE.isEmpty())
		onTimeCarsForLate++;
}

void Center::MoveToWaitList(Car* car)
{
	UnitType target = UnitType::MU;

	if (car->getSequenceType() == SequenceType::SS)
	{
		car->getFirstServiceType(target);
	}
	else
	{
		UnitType units[3] = { UnitType::MU, UnitType::EU, UnitType::WU };
		bool found = false;
		int bestTotal = 0;
		for (int i = 0; i < 3; i++)
		{
			if (!car->HasService(units[i]))
				continue;
			int total = GetWaitList(units[i]).GetTotalServiceTime();
			if (!found || total < bestTotal)
			{
				bestTotal = total;
				target = units[i];
				found = true;
			}
		}
	}

	car->setCurrentUnit(target);
	car->setStatus(CarStatus::WAIT);
	GetWaitList(target).enqueue(car);
}

WaitList& Center::GetWaitList(UnitType t)
{
	switch (t)
	{
	case UnitType::EU: return WAIT_EU_List;
	case UnitType::WU: return WAIT_WU_List;
	default:           return WAIT_MU_List;
	}
}

bool Center::HasFreeBay(UnitType t) const
{
	switch (t)
	{
	case UnitType::DU: return !Free_DU_List.isEmpty();
	case UnitType::MU: return !Free_MU_List.isEmpty();
	case UnitType::EU: return !Free_EU_List.isEmpty();
	case UnitType::WU: return !Free_WU_List.isEmpty();
	}
	return false;
}

Bay* Center::TakeFreeBay(UnitType t)
{
	switch (t)
	{
	case UnitType::DU:
	{
		DiagBay* bay;
		if (!Free_DU_List.dequeue(bay)) return nullptr;
		bay->addCar();
		return bay;
	}
	case UnitType::MU:
	{
		MechBay* bay;
		if (!Free_MU_List.dequeue(bay)) return nullptr;
		bay->addCar();
		return bay;
	}
	case UnitType::EU:
	{
		ElecBay* bay;
		if (!Free_EU_List.dequeue(bay)) return nullptr;
		bay->addCar();
		return bay;
	}
	case UnitType::WU:
	{
		WashBay* bay;
		if (!Free_WU_List.peek(bay)) return nullptr;
		bay->addCar();
		if (bay->isFull())
			Free_WU_List.dequeue(bay);
		return bay;
	}
	}
	return nullptr;
}

void Center::ReturnBay(Bay* bay)
{
	if (!bay)
		return;

	bool wasFull = bay->isFull();
	bay->removeCar();
	if (!wasFull)
		return;

	switch (bay->getType())
	{
	case UnitType::DU: Free_DU_List.enqueue(static_cast<DiagBay*>(bay)); break;
	case UnitType::MU: Free_MU_List.enqueue(static_cast<MechBay*>(bay)); break;
	case UnitType::EU: Free_EU_List.enqueue(static_cast<ElecBay*>(bay)); break;
	case UnitType::WU: Free_WU_List.enqueue(static_cast<WashBay*>(bay)); break;
	}
}

void Center::CancelCar(Car* car)
{
	car->Cancel(currentTime);
	CNCL->push(car);
}

void Center::FinishCar(Car* car)
{
	car->Finish(currentTime);
	FNSH->push(car);
}

bool Center::RandomEventHappens(int probability) const
{
	return (1 + rand() % 100) <= probability;
}

bool Center::AllCarsDone() const
{
	return FNSH->getCount() + CNCL->getCount() == totalCars;
}

void Center::PrintInterface() const
{
	ui.PrintTimestep(currentTime);

	ui.PrintSectionHeader("IDLE Cars [CarID, VT, PT]");
	ui.PrintList("cars", IDLE, " ", IDLE_PRINT_LIMIT);

	ui.PrintSectionHeader("ERLY & LATE & REDY Cars [CarID, VT, PT]");
	ui.PrintList("ERLY", ERLY);
	ui.PrintList("LATE", LATE);
	ui.PrintList("REDY", REDY);

	ui.PrintSubHeader("Free Diagnosis Bays IDs");
	ui.PrintList("Diag Bays", Free_DU_List, ", ");

	ui.PrintSectionHeader("DIAG Cars [CarID, Diag Bay ID]");
	ui.PrintList("Cars in Diag", DIAG);

	ui.PrintSectionHeader("Cars waiting for Service [CarID, next Serv Time]");
	ui.PrintList("MB cars waiting", WAIT_MU_List);
	ui.PrintList("EB cars waiting", WAIT_EU_List);
	ui.PrintList("WB cars waiting", WAIT_WU_List);

	ui.PrintSubHeader("Free Bays IDs");
	ui.PrintList("MB free", Free_MU_List, ", ");
	ui.PrintList("EB free", Free_EU_List, ", ");
	ui.PrintList("WB free [ID(remaining capacity)]", Free_WU_List, ", ");

	ui.PrintSectionHeader("In-Service Cars [CarID, Bay ID]");
	ui.PrintList("Cars in Serv", SERV);

	ui.PrintSectionHeader("CNCL Cars [CarID, CancelTime]");
	ui.PrintList("cancelled", *CNCL);

	ui.PrintSectionHeader("FNSH Cars [CarID, FinishTime]");
	ui.PrintList("DONE", *FNSH);
}

bool Center::WriteOutputFile(const char* fileName)
{
	ofstream fout(fileName);
	if (!fout.is_open())
		return false;

	fout << left
		<< setw(8) << "FT" << setw(8) << "CID" << setw(8) << "PT" << setw(8) << "VT"
		<< setw(8) << "TW" << setw(8) << "TS" << "State" << endl;

	int size = (totalCars > 0) ? totalCars : 1;
	ArrayStack<Car*> doneF(size);
	ArrayStack<Car*> doneC(size);

	int finished = 0, cancelled = 0, rescheduled = 0;
	long long sumTW = 0, sumTS = 0;
	long long sumTW_SS = 0, sumTW_FS = 0;
	int countSS = 0, countFS = 0;

	while (true)
	{
		Car* f = nullptr;
		Car* c = nullptr;
		bool hasF = FNSH->peek(f);
		bool hasC = CNCL->peek(c);
		if (!hasF && !hasC)
			break;

		Car* car;
		char state;
		if (hasF && (!hasC || f->getFT() >= c->getFT()))
		{
			FNSH->pop(car);
			doneF.push(car);
			state = 'F';
			finished++;
			sumTW += car->getTW();
			sumTS += car->getTS();
			if (car->getSequenceType() == SequenceType::SS)
			{
				sumTW_SS += car->getTW();
				countSS++;
			}
			else
			{
				sumTW_FS += car->getTW();
				countFS++;
			}
		}
		else
		{
			CNCL->pop(car);
			doneC.push(car);
			state = 'C';
			cancelled++;
		}
		if (car->isRescheduled())
			rescheduled++;

		fout << setw(8) << car->getFT();
		fout << "C" << setw(7) << car->getID();
		fout << setw(8) << car->getPT() << setw(8) << car->getVT()
			<< setw(8) << car->getTW() << setw(8) << car->getTS() << state << endl;
	}

	Car* car;
	while (doneF.pop(car)) FNSH->push(car);
	while (doneC.pop(car)) CNCL->push(car);

	double avgTW = finished ? static_cast<double>(sumTW) / finished : 0.0;
	double avgTS = finished ? static_cast<double>(sumTS) / finished : 0.0;
	double ratio = (avgTS > 0) ? 100.0 * avgTW / avgTS : 0.0;
	double cancelRate = totalCars ? 100.0 * cancelled / totalCars : 0.0;
	double rescRate = totalCars ? 100.0 * rescheduled / totalCars : 0.0;
	double avgSS = countSS ? static_cast<double>(sumTW_SS) / countSS : 0.0;
	double avgFS = countFS ? static_cast<double>(sumTW_FS) / countFS : 0.0;
	double reduction = (avgSS > 0) ? 100.0 * (avgSS - avgFS) / avgSS : 0.0;

	fout << fixed << setprecision(1);
	fout << endl << "---------------------------   Statistics   ---------------------------" << endl;
	fout << "Total Simulation Time = " << currentTime << " | Total Cars = " << totalCars << endl;
	fout << "Finished Cars = " << finished << " | Cancelled Cars = " << cancelled << endl;
	fout << "Avg Waiting Time (TW) = " << avgTW << " timesteps | Avg Service Time (TS) = " << avgTS << " timesteps" << endl;
	fout << "Average Wait-to-Service Ratio: " << ratio << "%   (Avg wait/Avg Service)" << endl;
	fout << "Bay Utilization: MB = " << BayUtilization(mechBays, N_MU)
		<< "%, WB = " << BayUtilization(washBays, N_WU)
		<< "%, EB = " << BayUtilization(elecBays, N_EU)
		<< "%, DB = " << BayUtilization(diagBays, N_DU) << "%" << endl;
	fout << "Cancellation Rate = " << cancelRate << "% | Rescheduling Rate = " << rescRate << "%" << endl;
	fout << "Flexible Sequence (FS) Average WT: " << avgFS << " timesteps" << endl;
	fout << "Strict Sequence (SS) Average WT: " << avgSS << " timesteps" << endl;
	if (reduction >= 0)
		fout << "=> " << reduction << "% latency reduction via FS" << endl;
	else
		fout << "=> " << -reduction << "% latency increase via FS" << endl;

	return true;
}
