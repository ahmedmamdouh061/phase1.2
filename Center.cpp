#include "Center.h"
#include <cstdlib>
#include <iomanip>

Center::Center()
	: currentTime(0), totalCars(0),
	N_DU(0), N_MU(0), N_EU(0), N_WU(0), WB_Cap(0), Pcancel(0), Presc(0), N_RB(0), RB_Speed(1),
	onTimeCarsForLate(0), newOnTimeArrivals(0), rescueResponseSum(0), rescuedCount(0),
	diagBays(nullptr), mechBays(nullptr), elecBays(nullptr), washBays(nullptr), rescueBays(nullptr)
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
	while (CNCL.pop(car)) delete car;
	while (FNSH.pop(car)) delete car;
	while (VIP_REDY.dequeue(car, pri)) delete car;
	while (VIP_MU_List.dequeue(car, pri)) delete car;
	while (VIP_EU_List.dequeue(car, pri)) delete car;
	while (VIP_WU_List.dequeue(car, pri)) delete car;
	while (COMBO_WAIT.dequeue(car)) delete car;
	while (RMOT.dequeue(car)) delete car;
	while (RESC.dequeue(car, pri)) delete car;

	for (int i = 0; i < N_DU && diagBays; i++) delete diagBays[i];
	for (int i = 0; i < N_MU && mechBays; i++) delete mechBays[i];
	for (int i = 0; i < N_EU && elecBays; i++) delete elecBays[i];
	for (int i = 0; i < N_WU && washBays; i++) delete washBays[i];
	for (int i = 0; i < N_RB && rescueBays; i++) delete rescueBays[i];
	delete[] diagBays;
	delete[] mechBays;
	delete[] elecBays;
	delete[] washBays;
	delete[] rescueBays;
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

int Center::Tokenize(char* line, char* tokens[], int maxTokens)
{
	int count = 0;
	int i = 0;
	while (line[i] != '\0' && count < maxTokens)
	{
		while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n')
			line[i++] = '\0';
		if (line[i] == '\0')
			break;
		tokens[count++] = &line[i];
		while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n')
			i++;
	}
	return count;
}

bool Center::ReadTokens(ifstream& fin, char* line, char* tokens[], int& count)
{
	count = 0;
	while (count == 0)
	{
		if (!fin.getline(line, MAX_LINE_LENGTH))
			return false;
		count = Tokenize(line, tokens, MAX_TOKENS);
	}
	return true;
}

bool Center::OpenInputFile(ifstream& fin, const char* fileName)
{
	const char* folders[3] = { "", "TestFiles/", "../TestFiles/" };
	const char* endings[2] = { "", ".txt" };
	char path[MAX_FILE_NAME + 32];

	for (int f = 0; f < 3; f++)
	{
		for (int e = 0; e < 2; e++)
		{
			int k = 0;
			const char* parts[3] = { folders[f], fileName, endings[e] };
			for (int p = 0; p < 3; p++)
				for (int i = 0; parts[p][i] != '\0' && k < MAX_FILE_NAME + 31; i++)
					path[k++] = parts[p][i];
			path[k] = '\0';

			fin.clear();
			fin.open(path);
			if (fin.is_open())
				return true;
		}
	}
	return false;
}

bool Center::LoadInputFile(const char* fileName)
{
	ifstream fin;
	if (!OpenInputFile(fin, fileName))
	{
		ui.PrintError("cannot open the input file. Example: TestFiles/File1.txt (or just File1)");
		return false;
	}

	char line[MAX_LINE_LENGTH];
	char* tok[MAX_TOKENS];
	int n;

	if (!ReadTokens(fin, line, tok, n) || n < 4)
	{
		ui.PrintError("the first line must be: N_DU N_MU N_EU N_WU");
		return false;
	}
	int nDU = atoi(tok[0]), nMU = atoi(tok[1]), nEU = atoi(tok[2]), nWU = atoi(tok[3]);

	if (!ReadTokens(fin, line, tok, n))
	{
		ui.PrintError("missing WB_Cap line.");
		return false;
	}
	int cap = atoi(tok[0]);

	if (!ReadTokens(fin, line, tok, n) || n < 2)
	{
		ui.PrintError("missing Pcancel Presc line.");
		return false;
	}
	int pCancel = atoi(tok[0]), pResc = atoi(tok[1]);

	if (!ReadTokens(fin, line, tok, n))
	{
		ui.PrintError("missing M line.");
		return false;
	}
	int nRB = 0, rbSpeed = 1;
	if (n >= 2)
	{
		nRB = atoi(tok[0]);
		rbSpeed = atoi(tok[1]);
		if (!ReadTokens(fin, line, tok, n))
		{
			ui.PrintError("missing M line.");
			return false;
		}
	}
	int m = atoi(tok[0]);

	if (nDU < 1 || nMU < 1 || nEU < 1 || nWU < 1 || cap < 1 || m < 0 || nRB < 0)
	{
		ui.PrintError("every unit must have at least one bay and WB_Cap must be at least 1.");
		return false;
	}

	N_DU = nDU; N_MU = nMU; N_EU = nEU; N_WU = nWU;
	WB_Cap = cap;
	Pcancel = pCancel < 0 ? 0 : (pCancel > 100 ? 100 : pCancel);
	Presc = pResc < 0 ? 0 : (pResc > 100 ? 100 : pResc);
	N_RB = nRB;
	RB_Speed = rbSpeed < 1 ? 1 : rbSpeed;

	CreateBays();

	totalCars = 0;
	int lastVT = 0;
	bool remoteWithoutRB = false;
	for (int i = 0; i < m; i++)
	{
		if (!ReadTokens(fin, line, tok, n) || n < 4)
		{
			ui.PrintError("the input file has fewer car lines than M. Only the loaded cars are simulated.");
			break;
		}
		int vt = atoi(tok[0]);
		int id = ParseCarID(tok[1]);
		int pt = atoi(tok[2]);
		int dd = atoi(tok[3]);
		if (id < 0)
			id = i + 1;
		if (dd < 1)
			dd = 1;

		Car* car = new Car(id, vt, pt, dd);
		if (n >= 5)
		{
			char kind = tok[4][0];
			int value = (n >= 6) ? atoi(tok[5]) : 0;
			if (kind == 'V' || kind == 'v')
				car->MakeVIP(value > 0 ? value : 1);
			else if (kind == 'C' || kind == 'c')
				car->MakeCombo();
			else if (kind == 'R' || kind == 'r')
			{
				if (N_RB < 1)
					remoteWithoutRB = true;
				else
					car->MakeRemote(value);
			}
		}

		if (totalCars == 0 || vt >= lastVT)
		{
			IDLE.enqueue(car);
			lastVT = vt;
		}
		else
			IDLE.InsertCar(car);
		totalCars++;
	}
	if (remoteWithoutRB)
		ui.PrintError("remote cars need N_RB >= 1. Those cars are simulated as normal cars.");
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
	rescueBays = new RescueBay*[N_RB > 0 ? N_RB : 1];
	for (int i = 0; i < N_RB; i++)
	{
		rescueBays[i] = new RescueBay(i + 1);
		Free_RB_List.enqueue(rescueBays[i]);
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
		ui.PrintSimulationEnd(currentTime, FNSH.getCount(), CNCL.getCount());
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
	FinishRescues();
	ReturnRescueBays();
	FinishDiagnosis();
	ArriveCars();
	RescheduleEarlyCar();
	CancelLateCar();
	MoveEarlyCarsToRedy();
	MoveLateCarsToRedy();
	AssignDiagnosisBays();
	AssignServiceBays();
	AssignRescueBays();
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
		ReturnBay(car->ReleaseSecondBay());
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

		if (car->isCombo())
			car->GenerateComboService();
		else
			car->GenerateRandomServices();

		if (car->isVIP() || !CancelAfterDiagnosis(car))
			MoveToWaitList(car);
	}
}

bool Center::CancelAfterDiagnosis(Car* car)
{
	if (!RandomEventHappens(Pcancel))
		return false;
	CancelCar(car);
	return true;
}

void Center::ArriveCars()
{
	Car* car;
	while (IDLE.peek(car) && car->getVT() <= currentTime)
	{
		IDLE.dequeue(car);
		if (car->isRemote())
		{
			car->setStatus(CarStatus::RMOT);
			RMOT.enqueue(car);
		}
		else if (car->isVIP())
		{
			car->setStatus(CarStatus::REDY);
			VIP_REDY.AddCar(car, currentTime, car->getDD());
		}
		else if (car->getVT() < car->getPT())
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
	int pri;
	DiagBay* bay;
	while ((!VIP_REDY.isEmpty() || !REDY.isEmpty()) && Free_DU_List.dequeue(bay))
	{
		if (!VIP_REDY.dequeue(car, pri))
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
		AssignFromWaitList(units[i], true);

	AssignComboBays();

	for (int i = 0; i < 3; i++)
		AssignFromWaitList(units[i], false);
}

void Center::AssignFromWaitList(UnitType unit, bool vip)
{
	while (HasFreeBay(unit))
	{
		Car* car;
		int pri;
		if (vip)
		{
			if (!GetVIPList(unit).dequeue(car, pri))
				return;
		}
		else
		{
			if (!GetWaitList(unit).dequeue(car))
				return;
		}
		Bay* bay = TakeFreeBay(unit);
		int endTime = currentTime + car->getNextServiceDuration();
		car->AssignBay(bay, currentTime, endTime);
		car->setStatus(CarStatus::SERV);
		SERV.enqueue(car, -endTime);
	}
}

void Center::AssignComboBays()
{
	Car* car;
	while (!COMBO_WAIT.isEmpty() && HasFreeBay(UnitType::MU) && HasFreeBay(UnitType::EU))
	{
		COMBO_WAIT.dequeue(car);
		Bay* mechBay = TakeFreeBay(UnitType::MU);
		Bay* elecBay = TakeFreeBay(UnitType::EU);
		int endTime = currentTime + car->getNextServiceDuration();
		car->AssignComboBays(mechBay, elecBay, currentTime, endTime);
		car->setStatus(CarStatus::SERV);
		SERV.enqueue(car, -endTime);
	}
}

void Center::AssignRescueBays()
{
	Car* car;
	RescueBay* bay;
	while (!RMOT.isEmpty() && Free_RB_List.dequeue(bay))
	{
		RMOT.dequeue(car);
		bay->addCar();

		int travelTime = (car->getDistance() + RB_Speed - 1) / RB_Speed;
		int serviceTime = MIN_SERVICE_DURATION + rand() % (MAX_SERVICE_DURATION - MIN_SERVICE_DURATION + 1);
		int startTime = currentTime + travelTime;
		int endTime = startTime + serviceTime;

		car->AssignBay(bay, startTime, endTime);
		car->setStatus(CarStatus::RESC);
		RESC.enqueue(car, -endTime);
		RB_RETURNING.enqueue(bay, -(endTime + travelTime));

		rescueResponseSum += startTime - car->getVT();
		rescuedCount++;
	}
}

void Center::FinishRescues()
{
	Car* car;
	int pri;
	while (RESC.peek(car, pri) && car->getCurrentEndTime() <= currentTime)
	{
		RESC.dequeue(car, pri);
		car->CompleteService(currentTime);
		car->ReleaseBay();
		FinishCar(car);
	}
}

void Center::ReturnRescueBays()
{
	RescueBay* bay;
	int pri;
	while (RB_RETURNING.peek(bay, pri) && -pri <= currentTime)
	{
		RB_RETURNING.dequeue(bay, pri);
		bay->removeCar();
		Free_RB_List.enqueue(bay);
	}
}

void Center::UpdateBaysBusyTime()
{
	for (int i = 0; i < N_DU; i++) diagBays[i]->UpdateBusyTime();
	for (int i = 0; i < N_MU; i++) mechBays[i]->UpdateBusyTime();
	for (int i = 0; i < N_EU; i++) elecBays[i]->UpdateBusyTime();
	for (int i = 0; i < N_WU; i++) washBays[i]->UpdateBusyTime();
	for (int i = 0; i < N_RB; i++) rescueBays[i]->UpdateBusyTime();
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
	car->setStatus(CarStatus::WAIT);

	if (car->isCombo())
	{
		car->setCurrentUnit(UnitType::MU);
		COMBO_WAIT.enqueue(car);
		return;
	}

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
			int total = car->isVIP() ? GetVIPList(units[i]).getCount()
				: GetWaitList(units[i]).GetTotalServiceTime();
			if (!found || total < bestTotal)
			{
				bestTotal = total;
				target = units[i];
				found = true;
			}
		}
	}

	car->setCurrentUnit(target);
	if (car->isVIP())
		GetVIPList(target).AddCar(car, currentTime, car->getNextServiceDuration());
	else
		GetWaitList(target).enqueue(car);
}

VIPList& Center::GetVIPList(UnitType t)
{
	switch (t)
	{
	case UnitType::EU: return VIP_EU_List;
	case UnitType::WU: return VIP_WU_List;
	default:           return VIP_MU_List;
	}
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
	case UnitType::RU: return !Free_RB_List.isEmpty();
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
	case UnitType::RU:
	{
		RescueBay* bay;
		if (!Free_RB_List.dequeue(bay)) return nullptr;
		bay->addCar();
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
	case UnitType::RU: Free_RB_List.enqueue(static_cast<RescueBay*>(bay)); break;
	}
}

void Center::CancelCar(Car* car)
{
	car->Cancel(currentTime);
	CNCL.push(car);
}

void Center::FinishCar(Car* car)
{
	car->Finish(currentTime);
	FNSH.push(car);
}

bool Center::RandomEventHappens(int probability) const
{
	return (1 + rand() % 100) <= probability;
}

bool Center::AllCarsDone() const
{
	return FNSH.getCount() + CNCL.getCount() == totalCars;
}

void Center::PrintInterface() const
{
	ui.PrintTimestepScreen(currentTime, IDLE, ERLY, LATE, REDY,
		Free_DU_List, DIAG,
		WAIT_MU_List, WAIT_EU_List, WAIT_WU_List,
		Free_MU_List, Free_EU_List, Free_WU_List,
		SERV, CNCL, FNSH);
	ui.PrintBonusScreen(VIP_REDY, VIP_MU_List, VIP_EU_List, VIP_WU_List,
		COMBO_WAIT, RMOT, Free_RB_List, RESC);
}

bool Center::WriteOutputFile(const char* fileName)
{
	ofstream fout(fileName);
	if (!fout.is_open())
		return false;

	fout << left
		<< setw(8) << "FT" << setw(8) << "CID" << setw(8) << "PT" << setw(8) << "VT"
		<< setw(8) << "TW" << setw(8) << "TS" << setw(8) << "State" << "Type" << endl;

	CarStack doneF;
	CarStack doneC;

	int finished = 0, cancelled = 0, rescheduled = 0;
	long long sumTW = 0, sumTS = 0;
	long long sumTW_SS = 0, sumTW_FS = 0;
	int countSS = 0, countFS = 0;
	int countN = 0, countVIP = 0, countCombo = 0, countRemote = 0;
	long long sumTW_N = 0, sumTW_VIP = 0, sumTW_Combo = 0, sumTW_Remote = 0;

	while (true)
	{
		Car* f = nullptr;
		Car* c = nullptr;
		bool hasF = FNSH.peek(f);
		bool hasC = CNCL.peek(c);
		if (!hasF && !hasC)
			break;

		Car* car;
		char state;
		if (hasF && (!hasC || f->getFT() >= c->getFT()))
		{
			FNSH.pop(car);
			doneF.push(car);
			state = 'F';
			finished++;
			sumTW += car->getTW();
			sumTS += car->getTS();
			if (car->isCombo())
			{
				sumTW_Combo += car->getTW();
				countCombo++;
			}
			else if (car->isRemote())
			{
				sumTW_Remote += car->getTW();
				countRemote++;
			}
			else
			{
				if (car->isVIP())
				{
					sumTW_VIP += car->getTW();
					countVIP++;
				}
				else
				{
					sumTW_N += car->getTW();
					countN++;
				}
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
		}
		else
		{
			CNCL.pop(car);
			doneC.push(car);
			state = 'C';
			cancelled++;
		}
		if (car->isRescheduled())
			rescheduled++;

		fout << setw(8) << car->getFT();
		fout << "C" << setw(7) << car->getID();
		fout << setw(8) << car->getPT() << setw(8) << car->getVT()
			<< setw(8) << car->getTW() << setw(8) << car->getTS() << setw(8) << state;
		switch (car->getType())
		{
		case CarType::VIP:    fout << "VIP" << car->getVIPLevel(); break;
		case CarType::COMBO:  fout << "COMBO"; break;
		case CarType::REMOTE: fout << "REMOTE"; break;
		default:              fout << "N"; break;
		}
		fout << endl;
	}

	Car* car;
	while (doneF.pop(car)) FNSH.push(car);
	while (doneC.pop(car)) CNCL.push(car);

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

	fout << endl << "------------------------   Bonus Statistics   ------------------------" << endl;
	fout << "Finished Normal Cars = " << countN << " | Avg Waiting Time (TW) = "
		<< (countN ? static_cast<double>(sumTW_N) / countN : 0.0) << " timesteps" << endl;
	fout << "Finished VIP Cars = " << countVIP << " | VIP Avg Waiting Time (TW) = "
		<< (countVIP ? static_cast<double>(sumTW_VIP) / countVIP : 0.0) << " timesteps" << endl;
	fout << "Finished COMBO Cars = " << countCombo << " | COMBO Avg Waiting Time (TW) = "
		<< (countCombo ? static_cast<double>(sumTW_Combo) / countCombo : 0.0) << " timesteps" << endl;
	fout << "Rescued Remote Cars = " << countRemote << " | Remote Avg Waiting Time (TW) = "
		<< (countRemote ? static_cast<double>(sumTW_Remote) / countRemote : 0.0) << " timesteps" << endl;
	fout << "Avg Rescue Response Time (request -> RB arrives) = "
		<< (rescuedCount ? static_cast<double>(rescueResponseSum) / rescuedCount : 0.0) << " timesteps"
		<< " | RB Utilization = " << BayUtilization(rescueBays, N_RB) << "%" << endl;

	return true;
}
