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
	FNSH,
	RMOT,
	RESC
};

enum class UnitType
{
	DU,
	MU,
	EU,
	WU,
	RU
};

enum class SequenceType
{
	SS,
	FS
};

enum class CarType
{
	NORMAL,
	VIP,
	COMBO,
	REMOTE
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

	MAX_VIP_LEVEL          = 3,
	VIP_LEVEL_WEIGHT       = 100000,
	VIP_WAIT_WEIGHT        = 100,
	VIP_MAX_DURATION       = 99,

	MAX_LINE_LENGTH        = 512,
	MAX_TOKENS             = 8,
	MAX_FILE_NAME          = 256
};
