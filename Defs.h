#pragma once

enum class CarStatus
{
	IDLE,
	ERLY,
	LATE,
	REDY,
	DIAG,
	WAIT,
	SERV,
	CNCL,
	FNSH
};

enum class UnitType
{
	DU,
	MU,
	EU,
	WU
};

enum class SequenceType
{
	SS,
	FS
};

enum class SimMode
{
	INTERACTIVE,
	SILENT
};

enum SimConstants
{
	IDLE_PRINT_LIMIT       = 15,

	MIN_SERVICES_PER_CAR   = 1,
	MAX_SERVICES_PER_CAR   = 3,
	MIN_SERVICE_DURATION   = 1,
	MAX_SERVICE_DURATION   = 10,

	ONTIME_CARS_PER_LATE   = 3,
	MAX_LATE_MOVES         = 2,
	MAX_EARLY_EXTRA_MOVES  = 3,

	MAX_RESCHEDULE_DELAY   = 10,

	MAX_FILE_NAME          = 256
};
