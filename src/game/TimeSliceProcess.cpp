/*
===============================================================================

	TimeSliceProcess.cpp

===============================================================================
*/

// <iostream>'s statics: the ios_base::Init and _Winit quads, then the locale
// id pair at the unit's end.
// FUNCTION: STBC 0x0046f9f0 _$E32
// FUNCTION: STBC 0x0046fa00 _$E29
// FUNCTION: STBC 0x0046fa10 _$E31
// FUNCTION: STBC 0x0046fa20 _$E30
// FUNCTION: STBC 0x0046fa30 _$E38
// FUNCTION: STBC 0x0046fa40 _$E35
// FUNCTION: STBC 0x0046fa50 _$E37
// FUNCTION: STBC 0x0046fa60 _$E36
// FUNCTION: STBC 0x0046fec0 _$E479
// FUNCTION: STBC 0x0046fee0 _$E478
#include <iostream>

#include "TimeSliceProcess.h"
#include "PythonMethodProcess.h"
#include "NiMain.h"
#include "PyEmbed.h"
#include "TGSystemWrapperClass.h"
#include "UtopiaModule.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0046fa70 _$E72
// FUNCTION: STBC 0x0046fa80 _$E71
// FUNCTION: STBC 0x0046fa90 _$E76
// FUNCTION: STBC 0x0046faa0 _$E75
// FUNCTION: STBC 0x0046fab0 _$E80
// FUNCTION: STBC 0x0046fac0 _$E79
// FUNCTION: STBC 0x0046fad0 _$E84
// FUNCTION: STBC 0x0046fae0 _$E83
// FUNCTION: STBC 0x0046faf0 _$E88
// FUNCTION: STBC 0x0046fb00 _$E87
// FUNCTION: STBC 0x0046fb10 _$E92
// FUNCTION: STBC 0x0046fb20 _$E91
// FUNCTION: STBC 0x0046fb30 _$E114
// FUNCTION: STBC 0x0046fb40 _$E113
// FUNCTION: STBC 0x0046fb50 _$E121
// FUNCTION: STBC 0x0046fb60 _$E120
// FUNCTION: STBC 0x0046fb70 _$E134
// FUNCTION: STBC 0x0046fb80 _$E133
// FUNCTION: STBC 0x0046fb90 _$E139
// FUNCTION: STBC 0x0046fba0 _$E138
// FUNCTION: STBC 0x0046fbb0 _$E146
// FUNCTION: STBC 0x0046fbc0 _$E145
// FUNCTION: STBC 0x0046fbd0 _$E150
// FUNCTION: STBC 0x0046fbe0 _$E149
// FUNCTION: STBC 0x0046fc10 _$E154
// FUNCTION: STBC 0x0046fc20 _$E153
// FUNCTION: STBC 0x0046fc30 _$E161
// FUNCTION: STBC 0x0046fc40 _$E160
// FUNCTION: STBC 0x0046fc50 _$E171
// FUNCTION: STBC 0x0046fc60 _$E170
// FUNCTION: STBC 0x0046fc70 _$E175
// FUNCTION: STBC 0x0046fc80 _$E174
// FUNCTION: STBC 0x0046fc90 _$E180
// FUNCTION: STBC 0x0046fca0 _$E179
// FUNCTION: STBC 0x0046fce0 _$E192
// FUNCTION: STBC 0x0046fcf0 _$E191
// FUNCTION: STBC 0x0046fd00 _$E196
// FUNCTION: STBC 0x0046fd10 _$E195
// FUNCTION: STBC 0x0046fd20 _$E200
// FUNCTION: STBC 0x0046fd30 _$E199
// FUNCTION: STBC 0x0046fd40 _$E207
// FUNCTION: STBC 0x0046fd50 _$E206
// FUNCTION: STBC 0x0046fd60 _$E211
// FUNCTION: STBC 0x0046fd70 _$E210
// FUNCTION: STBC 0x0046fd80 _$E217
// FUNCTION: STBC 0x0046fd90 _$E216
// FUNCTION: STBC 0x0046fda0 _$E221
// FUNCTION: STBC 0x0046fdb0 _$E220
// FUNCTION: STBC 0x0046fdc0 _$E225
// FUNCTION: STBC 0x0046fdd0 _$E224
// FUNCTION: STBC 0x0046fde0 _$E229
// FUNCTION: STBC 0x0046fdf0 _$E228
// FUNCTION: STBC 0x0046fe00 _$E233
// FUNCTION: STBC 0x0046fe10 _$E232
// FUNCTION: STBC 0x0046fe20 _$E237
// FUNCTION: STBC 0x0046fe30 _$E236
// FUNCTION: STBC 0x0046fe40 _$E241
// FUNCTION: STBC 0x0046fe50 _$E240
// FUNCTION: STBC 0x0046fe60 _$E245
// FUNCTION: STBC 0x0046fe70 _$E244
// FUNCTION: STBC 0x0046fe80 _$E249
// FUNCTION: STBC 0x0046fe90 _$E248
// FUNCTION: STBC 0x0046fea0 _$E253
// FUNCTION: STBC 0x0046feb0 _$E252
// FUNCTION: STBC 0x0046fef0 _$E257
// FUNCTION: STBC 0x0046ff00 _$E256
// FUNCTION: STBC 0x0046ff10 _$E262
// FUNCTION: STBC 0x0046ff20 _$E261
// FUNCTION: STBC 0x0046ff30 _$E266
// FUNCTION: STBC 0x0046ff40 _$E265
// FUNCTION: STBC 0x0046ff50 _$E271
// FUNCTION: STBC 0x0046ff60 _$E270
// FUNCTION: STBC 0x0046ff70 _$E275
// FUNCTION: STBC 0x0046ff80 _$E274
// FUNCTION: STBC 0x0046ff90 _$E279
// FUNCTION: STBC 0x0046ffa0 _$E278
// FUNCTION: STBC 0x0046ffb0 _$E283
// FUNCTION: STBC 0x0046ffc0 _$E282
// FUNCTION: STBC 0x0046ffd0 _$E287
// FUNCTION: STBC 0x0046ffe0 _$E286
// FUNCTION: STBC 0x0046fff0 _$E292
// FUNCTION: STBC 0x00470000 _$E291
// FUNCTION: STBC 0x00470010 _$E296
// FUNCTION: STBC 0x00470020 _$E295
// FUNCTION: STBC 0x00470030 _$E300
// FUNCTION: STBC 0x00470040 _$E299
// FUNCTION: STBC 0x00470050 _$E304
// FUNCTION: STBC 0x00470060 _$E303
// FUNCTION: STBC 0x00470070 _$E310
// FUNCTION: STBC 0x00470080 _$E309
// FUNCTION: STBC 0x00470090 _$E315
// FUNCTION: STBC 0x004700a0 _$E314
// FUNCTION: STBC 0x004700b0 _$E320
// FUNCTION: STBC 0x004700c0 _$E319
// FUNCTION: STBC 0x004700d0 _$E324
// FUNCTION: STBC 0x004700e0 _$E323
// FUNCTION: STBC 0x004700f0 _$E329
// FUNCTION: STBC 0x00470100 _$E328
// FUNCTION: STBC 0x00470110 _$E333
// FUNCTION: STBC 0x00470120 _$E332
// FUNCTION: STBC 0x00470130 _$E337
// FUNCTION: STBC 0x00470140 _$E336
// FUNCTION: STBC 0x00470150 _$E342
// FUNCTION: STBC 0x00470160 _$E341
// FUNCTION: STBC 0x00470170 _$E346
// FUNCTION: STBC 0x00470180 _$E345
// FUNCTION: STBC 0x00470190 _$E351
// FUNCTION: STBC 0x004701a0 _$E350
// FUNCTION: STBC 0x004701b0 _$E355
// FUNCTION: STBC 0x004701c0 _$E354
// FUNCTION: STBC 0x004701d0 _$E359
// FUNCTION: STBC 0x004701e0 _$E358
// FUNCTION: STBC 0x004701f0 _$E364
// FUNCTION: STBC 0x00470200 _$E363
// FUNCTION: STBC 0x00470210 _$E369
// FUNCTION: STBC 0x00470220 _$E368
// FUNCTION: STBC 0x00470230 _$E373
// FUNCTION: STBC 0x00470240 _$E372
// FUNCTION: STBC 0x00470250 _$E377
// FUNCTION: STBC 0x00470260 _$E376
// FUNCTION: STBC 0x00470270 _$E381
// FUNCTION: STBC 0x00470280 _$E380
// FUNCTION: STBC 0x00470290 _$E385
// FUNCTION: STBC 0x004702a0 _$E384
// FUNCTION: STBC 0x004702b0 _$E389
// FUNCTION: STBC 0x004702c0 _$E388
// FUNCTION: STBC 0x004702d0 _$E393
// FUNCTION: STBC 0x004702e0 _$E392
// FUNCTION: STBC 0x004702f0 _$E397
// FUNCTION: STBC 0x00470300 _$E396
// FUNCTION: STBC 0x00470310 _$E401
// FUNCTION: STBC 0x00470320 _$E400
// FUNCTION: STBC 0x00470330 _$E406
// FUNCTION: STBC 0x00470340 _$E405
// FUNCTION: STBC 0x00470350 _$E410
// FUNCTION: STBC 0x00470360 _$E409
// FUNCTION: STBC 0x00470370 _$E415
// FUNCTION: STBC 0x00470380 _$E414
// FUNCTION: STBC 0x00470390 _$E420
// FUNCTION: STBC 0x004703a0 _$E419
// FUNCTION: STBC 0x004703b0 _$E456
// FUNCTION: STBC 0x004703c0 _$E455
// FUNCTION: STBC 0x004703d0 _$E461
// FUNCTION: STBC 0x004703e0 _$E460
// FUNCTION: STBC 0x004703f0 _$E465
// FUNCTION: STBC 0x00470400 _$E464

// The least time a frame leaves the processes (name invented).
#define MIN_FRAME_TIME			0.01f

// The arrays' dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0046f2e0 _$E471
// FUNCTION: STBC 0x0046f2f0 _$E467
// FUNCTION: STBC 0x0046f310 _$E470
// FUNCTION: STBC 0x0046f320 _$E468
// DATA: STBC 0x00981490
NiTArray<TimeSliceProcess *>	TimeSliceProcess::processes[NUM_PRIORITIES];
// DATA: STBC 0x00981560
double	TimeSliceProcess::frameTimes[TSP_NUM_FRAME_TIMES];
// DATA: STBC 0x009815e0
int		TimeSliceProcess::frameTimeIndex;
// DATA: STBC 0x009815e4
int		TimeSliceProcess::frameCount;

/*
================
TimeSliceProcess::TimeSliceProcess
================
*/
// FUNCTION: STBC 0x0046f380
TimeSliceProcess::TimeSliceProcess( void ) {
	priority = NORMAL;
	delay = 0.0;
	updated = false;
	delayUsesGameTime = true;
	lastUpdateTime = -1.0e20;
	createdUpdate = g_kSystemWrapper.GetUpdateNumber();
	AddToArray( this );
}

/*
================
TimeSliceProcess::~TimeSliceProcess
================
*/
// FUNCTION: STBC 0x0046f3e0
TimeSliceProcess::~TimeSliceProcess() {
	RemoveFromArray( this );
}

/*
================
TimeSliceProcess::Update

The process has had its turn: notes when, on the clock its delay uses.
================
*/
// FUNCTION: STBC 0x0046f3f0
void TimeSliceProcess::Update( double time ) {
	updated = true;
	if ( delayUsesGameTime ) {
		lastUpdateTime = g_kUtopiaModule.GetGameTime();
	} else {
		lastUpdateTime = g_kSystemWrapper.GetTimeInSeconds();
	}
}

/*
================
TimeSliceProcess::UpdateProcesses

The time the processes get is the average of the last frames' update
starts (the shortest and the longest left out) less this frame's, but
never less than MIN_FRAME_TIME. The unstoppable processes that are due all
run; of the other priorities the frame count picks the one that goes
first, and the rest follow while time is left.
================
*/
// FUNCTION: STBC 0x0046f420
void TimeSliceProcess::UpdateProcesses( void ) {
	double now = g_kSystemWrapper.GetTimeSinceFrameStart();
	frameTimes[frameTimeIndex] = now;
	frameTimeIndex = ( frameTimeIndex + 1 ) % TSP_NUM_FRAME_TIMES;

	double total = 0.0;
	double shortest = frameTimes[0];
	double longest = frameTimes[0];
	for ( int i = 0; i < TSP_NUM_FRAME_TIMES; i++ ) {
		total += frameTimes[i];
		if ( frameTimes[i] < shortest ) {
			shortest = frameTimes[i];
		}
		if ( longest < frameTimes[i] ) {
			longest = frameTimes[i];
		}
	}
	double endTime = ( total - shortest - longest ) * ( 1.0 / ( TSP_NUM_FRAME_TIMES - 2 ) );
	double timeLeft = endTime - now;
	if ( timeLeft < MIN_FRAME_TIME ) {
		timeLeft = MIN_FRAME_TIME;
	}

	for ( i = 0; i < (int)processes[UNSTOPPABLE].GetSize(); i++ ) {
		TimeSliceProcess *process = processes[UNSTOPPABLE].GetAt( i );
		if ( process != NULL && process->IsReady() ) {
			process->Update( g_kSystemWrapper.GetTimeSinceFrameStart() + timeLeft );
		}
	}

	timeLeft = endTime - g_kSystemWrapper.GetTimeSinceFrameStart();
	if ( timeLeft < 0.0 ) {
		timeLeft = 0.0;
	}

	// the priority whose bit the count has just set
	int lastCount = frameCount++;
	int changed = frameCount ^ lastCount;
	for ( int first = CRITICAL; first < NUM_PRIORITIES; first++ ) {
		if ( changed & ( frameCount & ( 1 << ( first - 1 ) ) ) ) {
			break;
		}
	}
	if ( first == NUM_PRIORITIES ) {
		frameCount++;
		first = CRITICAL;
	}

	UpdatePriority( first, &timeLeft, endTime );
	for ( i = CRITICAL; timeLeft > 0.0 && i < NUM_PRIORITIES; i++ ) {
		if ( i != first ) {
			UpdatePriority( i, &timeLeft, endTime );
		}
	}
}

/*
================
TimeSliceProcess::UpdatePriority
================
*/
// FUNCTION: STBC 0x0046f610
void TimeSliceProcess::UpdatePriority( int priority_, double *timeLeft, double endTime ) {
	// MATCH-PENDING: R17, the first walk's test is a conditional, where the
	// same test in UpdateProcesses is a plain &&: only the registers show it
	// (ebx for the array offset, 0x46F61F, edi for the vtable pointer, 0x46F677)
	if ( processes[priority_].GetEffectiveSize() < 1 ) {
		return;
	}

	int numUpdated = 0;
	for ( ;; ) {
		bool anyReady = false;
		for ( int i = 0; i < (int)processes[priority_].GetSize(); i++ ) {
			TimeSliceProcess *process = processes[priority_].GetAt( i );
			if ( process != NULL ? process->IsReady() : false ) {
				anyReady = true;
				if ( !process->updated ) {
					process->Update( g_kSystemWrapper.GetTimeSinceFrameStart() + *timeLeft );
					numUpdated++;
					*timeLeft = endTime - g_kSystemWrapper.GetTimeSinceFrameStart();
					if ( *timeLeft < 0.0 ) {
						break;
					}
				}
			}
		}
		if ( numUpdated != 0 || !anyReady ) {
			return;
		}

		// every process that was due had its turn: start the round again
		for ( i = 0; i < (int)processes[priority_].GetSize(); i++ ) {
			TimeSliceProcess *process = processes[priority_].GetAt( i );
			if ( process != NULL ) {
				process->updated = false;
			}
		}
	}
}

/*
================
TimeSliceProcess::SetPriority
================
*/
// FUNCTION: STBC 0x0046f720
void TimeSliceProcess::SetPriority( int priority_ ) {
	RemoveFromArray( this );
	priority = priority_;
	AddToArray( this );
}

/*
================
TimeSliceProcess::IsReady
================
*/
// FUNCTION: STBC 0x0046f740
bool TimeSliceProcess::IsReady( void ) {
	if ( createdUpdate == g_kSystemWrapper.GetUpdateNumber() ) {
		return false;
	}
	float time;
	if ( delayUsesGameTime ) {
		time = g_kUtopiaModule.GetGameTime();
	} else {
		time = g_kSystemWrapper.GetTimeInSeconds();
	}
	return time - lastUpdateTime >= delay;
}

/*
================
TimeSliceProcess::RemoveAllProcesses
================
*/
// FUNCTION: STBC 0x0046f790
void TimeSliceProcess::RemoveAllProcesses( void ) {
	for ( int i = 0; i < NUM_PRIORITIES; i++ ) {
		processes[i].RemoveAll();
	}
	frameTimeIndex = 0;
	frameCount = 0;
}

/*
================
TimeSliceProcess::AddToArray
================
*/
// FUNCTION: STBC 0x0046f7d0
void TimeSliceProcess::AddToArray( TimeSliceProcess *process ) {
	processes[process->priority].AddFirstEmpty( this );
}

/*
================
TimeSliceProcess::RemoveFromArray
================
*/
// FUNCTION: STBC 0x0046f8d0
void TimeSliceProcess::RemoveFromArray( TimeSliceProcess *process ) {
	NiTArray<TimeSliceProcess *> &array = processes[process->priority];
	for ( int i = 0; i < (int)array.GetSize(); i++ ) {
		if ( array.GetAt( i ) == this ) {
			array.RemoveAt( i );
			return;
		}
	}
}

/*
================
PythonMethodProcess::Update

Calls the instance's method with the time.
================
*/
// FUNCTION: STBC 0x0046f930
void PythonMethodProcess::Update( double time ) {
	TimeSliceProcess::Update( time );
	PyEmbed::CallMethod( instance, function, "", NULL, "(f)", time );
	PyErr_Print();
}

/*
================
PythonMethodProcess_SetInstance

The Python method SetInstance of PythonMethodProcess, installed by hand:
it takes the raw Python object. The instance is not counted (the
function's name is invented after the method).
================
*/
// FUNCTION: STBC 0x0046f970
PyObject *PythonMethodProcess_SetInstance( PyObject *self, PyObject *args ) {
	PyObject *processObject = NULL;
	PyObject *instance = NULL;
	if ( PyArg_ParseTuple( args, "OO", &processObject, &instance ) != -1 ) {
		PythonMethodProcess *process = NULL;
		PyEmbed::GetTypedObjectPointer( processObject, (void **)&process, "PythonMethodProcess" );
		if ( process != NULL ) {
			process->SetInstance( instance );
			Py_INCREF( Py_None );
			return Py_None;
		}
	}
	return NULL;
}
