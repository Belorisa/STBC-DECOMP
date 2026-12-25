/*
===============================================================================

	EngPowerDisplay.cpp

===============================================================================
*/

#include "EngPowerDisplay.h"
#include "Game.h"
#include "PyEmbed.h"
#include "TGEventHandlerTable.h"
#include "TGStream.h"
#include <iostream>
#include "PowerSubsystem.h"
#include "ShipClass.h"
#include "ShipSubsystem.h"
#include "STColors.h"
#include "STFillGauge.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x005504a0 _$E500
// FUNCTION: STBC 0x005504c0 _$E499

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0054f8f0 _$E40
// FUNCTION: STBC 0x0054f900 _$E39
// FUNCTION: STBC 0x0054f910 _$E44
// FUNCTION: STBC 0x0054f920 _$E43
// FUNCTION: STBC 0x0054fd00 _$E48
// FUNCTION: STBC 0x0054fd10 _$E47
// FUNCTION: STBC 0x0054fd20 _$E52
// FUNCTION: STBC 0x0054fd30 _$E51
// FUNCTION: STBC 0x0054fd40 _$E56
// FUNCTION: STBC 0x0054fd50 _$E55
// FUNCTION: STBC 0x0054fd60 _$E60
// FUNCTION: STBC 0x0054fd70 _$E59
// FUNCTION: STBC 0x0054fd80 _$E82
// FUNCTION: STBC 0x0054fd90 _$E81
// FUNCTION: STBC 0x0054fda0 _$E89
// FUNCTION: STBC 0x0054fdb0 _$E88
// FUNCTION: STBC 0x0054fdc0 _$E102
// FUNCTION: STBC 0x0054fdd0 _$E101
// FUNCTION: STBC 0x0054fde0 _$E107
// FUNCTION: STBC 0x0054fdf0 _$E106
// FUNCTION: STBC 0x0054fe00 _$E194
// FUNCTION: STBC 0x0054fe10 _$E193
// FUNCTION: STBC 0x0054fe20 _$E198
// FUNCTION: STBC 0x0054fe30 _$E197
// FUNCTION: STBC 0x0054fe40 _$E202
// FUNCTION: STBC 0x0054fe50 _$E201
// FUNCTION: STBC 0x0054fe60 _$E209
// FUNCTION: STBC 0x0054fe70 _$E208
// FUNCTION: STBC 0x0054fe80 _$E335
// FUNCTION: STBC 0x0054fe90 _$E334
// FUNCTION: STBC 0x0054fea0 _$E339
// FUNCTION: STBC 0x0054feb0 _$E338
// FUNCTION: STBC 0x0054fec0 _$E112
// FUNCTION: STBC 0x0054fed0 _$E111
// FUNCTION: STBC 0x0054fee0 _$E292
// FUNCTION: STBC 0x0054fef0 _$E291
// FUNCTION: STBC 0x0054ff00 _$E296
// FUNCTION: STBC 0x0054ff10 _$E295
// FUNCTION: STBC 0x0054ff20 _$E300
// FUNCTION: STBC 0x0054ff30 _$E299
// FUNCTION: STBC 0x0054ff40 _$E307
// FUNCTION: STBC 0x0054ff50 _$E306
// FUNCTION: STBC 0x0054ff60 _$E311
// FUNCTION: STBC 0x0054ff70 _$E310
// FUNCTION: STBC 0x0054ff80 _$E317
// FUNCTION: STBC 0x0054ff90 _$E316
// FUNCTION: STBC 0x0054ffa0 _$E343
// FUNCTION: STBC 0x0054ffb0 _$E342
// FUNCTION: STBC 0x0054ffc0 _$E347
// FUNCTION: STBC 0x0054ffd0 _$E346
// FUNCTION: STBC 0x0054ffe0 _$E351
// FUNCTION: STBC 0x0054fff0 _$E350
// FUNCTION: STBC 0x00550000 _$E355
// FUNCTION: STBC 0x00550010 _$E354
// FUNCTION: STBC 0x00550020 _$E359
// FUNCTION: STBC 0x00550030 _$E358
// FUNCTION: STBC 0x00550040 _$E363
// FUNCTION: STBC 0x00550050 _$E362
// FUNCTION: STBC 0x00550060 _$E367
// FUNCTION: STBC 0x00550070 _$E366
// FUNCTION: STBC 0x00550080 _$E371
// FUNCTION: STBC 0x00550090 _$E370
// FUNCTION: STBC 0x005500a0 _$E375
// FUNCTION: STBC 0x005500b0 _$E374
// FUNCTION: STBC 0x005500c0 _$E379
// FUNCTION: STBC 0x005500d0 _$E378
// FUNCTION: STBC 0x005500e0 _$E117
// FUNCTION: STBC 0x005500f0 _$E116
// FUNCTION: STBC 0x00550100 _$E383
// FUNCTION: STBC 0x00550110 _$E382
// FUNCTION: STBC 0x00550120 _$E122
// FUNCTION: STBC 0x00550130 _$E121
// FUNCTION: STBC 0x00550140 _$E387
// FUNCTION: STBC 0x00550150 _$E386
// FUNCTION: STBC 0x00550160 _$E391
// FUNCTION: STBC 0x00550170 _$E390
// FUNCTION: STBC 0x00550180 _$E395
// FUNCTION: STBC 0x00550190 _$E394
// FUNCTION: STBC 0x005501a0 _$E399
// FUNCTION: STBC 0x005501b0 _$E398
// FUNCTION: STBC 0x005501c0 _$E131
// FUNCTION: STBC 0x005501d0 _$E130
// FUNCTION: STBC 0x005501e0 _$E403
// FUNCTION: STBC 0x005501f0 _$E402
// FUNCTION: STBC 0x00550200 _$E407
// FUNCTION: STBC 0x00550210 _$E406
// FUNCTION: STBC 0x00550220 _$E411
// FUNCTION: STBC 0x00550230 _$E410
// FUNCTION: STBC 0x00550240 _$E137
// FUNCTION: STBC 0x00550250 _$E136
// FUNCTION: STBC 0x00550260 _$E142
// FUNCTION: STBC 0x00550270 _$E141
// FUNCTION: STBC 0x00550280 _$E152
// FUNCTION: STBC 0x00550290 _$E151
// FUNCTION: STBC 0x005502a0 _$E415
// FUNCTION: STBC 0x005502b0 _$E414
// FUNCTION: STBC 0x005502c0 _$E157
// FUNCTION: STBC 0x005502d0 _$E156
// FUNCTION: STBC 0x005502e0 _$E419
// FUNCTION: STBC 0x005502f0 _$E418
// FUNCTION: STBC 0x00550300 _$E423
// FUNCTION: STBC 0x00550310 _$E422
// FUNCTION: STBC 0x00550320 _$E162
// FUNCTION: STBC 0x00550330 _$E161
// FUNCTION: STBC 0x00550340 _$E427
// FUNCTION: STBC 0x00550350 _$E426
// FUNCTION: STBC 0x00550360 _$E147
// FUNCTION: STBC 0x00550370 _$E146
// FUNCTION: STBC 0x00550380 _$E431
// FUNCTION: STBC 0x00550390 _$E430
// FUNCTION: STBC 0x005503a0 _$E435
// FUNCTION: STBC 0x005503b0 _$E434
// FUNCTION: STBC 0x005503c0 _$E167
// FUNCTION: STBC 0x005503d0 _$E166
// FUNCTION: STBC 0x005503e0 _$E172
// FUNCTION: STBC 0x005503f0 _$E171
// FUNCTION: STBC 0x00550400 _$E439
// FUNCTION: STBC 0x00550410 _$E438
// FUNCTION: STBC 0x00550420 _$E443
// FUNCTION: STBC 0x00550430 _$E442
// FUNCTION: STBC 0x00550440 _$E447
// FUNCTION: STBC 0x00550450 _$E446
// FUNCTION: STBC 0x00550460 _$E451
// FUNCTION: STBC 0x00550470 _$E450
// FUNCTION: STBC 0x00550480 _$E455
// FUNCTION: STBC 0x00550490 _$E454
// FUNCTION: STBC 0x005504d0 _$E459
// FUNCTION: STBC 0x005504e0 _$E458
// FUNCTION: STBC 0x005504f0 _$E463
// FUNCTION: STBC 0x00550500 _$E462
// FUNCTION: STBC 0x00550510 _$E467
// FUNCTION: STBC 0x00550520 _$E466
// FUNCTION: STBC 0x00550530 _$E177
// FUNCTION: STBC 0x00550540 _$E176
// FUNCTION: STBC 0x00550550 _$E471
// FUNCTION: STBC 0x00550560 _$E470
// FUNCTION: STBC 0x00550570 _$E182
// FUNCTION: STBC 0x00550580 _$E181
// FUNCTION: STBC 0x00550590 _$E187
// FUNCTION: STBC 0x005505a0 _$E186
// FUNCTION: STBC 0x005505b0 _$E475
// FUNCTION: STBC 0x005505c0 _$E474
// FUNCTION: STBC 0x005505d0 _$E480
// FUNCTION: STBC 0x005505e0 _$E479
// FUNCTION: STBC 0x005505f0 _$E484
// FUNCTION: STBC 0x00550600 _$E483

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0054f870 _$E259
// FUNCTION: STBC 0x0054f880 _$E256
// FUNCTION: STBC 0x0054f890 _$E258
// FUNCTION: STBC 0x0054f8a0 _$E257
// FUNCTION: STBC 0x0054f8b0 _$E265
// FUNCTION: STBC 0x0054f8c0 _$E262
// FUNCTION: STBC 0x0054f8d0 _$E264
// FUNCTION: STBC 0x0054f8e0 _$E263

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0054f930 _$E490
// FUNCTION: STBC 0x0054f940 _$E486
// FUNCTION: STBC 0x0054f950 _$E489
// FUNCTION: STBC 0x0054f960 _$E487
// DATA: STBC 0x0098af30
TGEventHandlerTable EngPowerDisplay::classHandlers;

// DATA: STBC 0x0098b044
EngPowerDisplay *EngPowerDisplay::instance;

/*
================
EngPowerDisplay::Cast

The object as an EngPowerDisplay; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0054f980
EngPowerDisplay *EngPowerDisplay::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ENG_POWER_DISPLAY ) ) {
		return (EngPowerDisplay *)object;
	}
	return NULL;
}

/*
================
EngPowerDisplay::EngPowerDisplay

An empty pane of the given size; the script fills it, and it becomes the one
display.
================
*/
// FUNCTION: STBC 0x0054f9b0 ??0EngPowerDisplay@@QAE@MM@Z
EngPowerDisplay::EngPowerDisplay( float width, float height ) : TGPane( width, height ) {
	CallInitScript();
	instance = this;
}

/*
================
EngPowerDisplay::~EngPowerDisplay

The display is no more.
================
*/
// FUNCTION: STBC 0x0054faf0 ??1EngPowerDisplay@@UAE@XZ
EngPowerDisplay::~EngPowerDisplay() {
	if ( instance == this ) {
		instance = NULL;
	}
}

/*
================
EngPowerDisplay::RegisterHandlerNames

The display has no handler methods of its own.
================
*/
// FUNCTION: STBC 0x0054fb10
void EngPowerDisplay::RegisterHandlerNames( void ) {
}

/*
================
EngPowerDisplay::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0054fb20
void EngPowerDisplay::RegisterHandlers( void ) {
}

/*
================
EngPowerDisplay::CallInitScript

Has the "Bridge.PowerDisplay" script build the display's gauges.
================
*/
// FUNCTION: STBC 0x0054fb30
void EngPowerDisplay::CallInitScript( void ) {
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Bridge.PowerDisplay", "Init", NULL, NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
EngPowerDisplay::CreateBatteryGauge

A gauge on the player's power subsystem: 0 shows the main battery, 1 the
backup battery and 2 the warp core's condition.
================
*/
// FUNCTION: STBC 0x0054fb70 ?CreateBatteryGauge@EngPowerDisplay@@QAEPAVSTFillGauge@@H@Z
STFillGauge *EngPowerDisplay::CreateBatteryGauge( int which ) {
	ShipClass *player = Game::GetCurrentPlayer();
	if ( player == NULL ) {
		return NULL;
	}
	PowerSubsystem *power = player->GetPowerSubsystem();
	if ( power == NULL ) {
		return NULL;
	}
	STFillGauge *gauge = new STFillGauge( 200, NULL, false );
	switch ( which ) {
	case 0:
		gauge->valueFunction = (GaugeValueFunction)&PowerSubsystem::GetMainBatteryPower;
		gauge->maxFunction = (GaugeValueFunction)&PowerSubsystem::GetMainBatteryLimit;
		gauge->SetFillColor( g_kEngineeringMainPowerColor );
		gauge->SetEmptyColor( NiColorA::BLACK );
		break;
	case 1:
		gauge->valueFunction = (GaugeValueFunction)&PowerSubsystem::GetBackupBatteryPower;
		gauge->maxFunction = (GaugeValueFunction)&PowerSubsystem::GetBackupBatteryLimit;
		gauge->SetFillColor( g_kEngineeringBackupPowerColor );
		gauge->SetEmptyColor( NiColorA::BLACK );
		break;
	case 2:
		gauge->valueFunction = (GaugeValueFunction)&ShipSubsystem::GetCondition;
		gauge->maxFunction = (GaugeValueFunction)&ShipSubsystem::GetMaxCondition;
		gauge->SetFillColor( g_kEngineeringWarpCoreColor );
		gauge->SetEmptyColor( NiColorA::BLACK );
		break;
	}
	gauge->SetFillDirection( STFillGauge::BOTTOM_TO_TOP );
	gauge->alternateFunction = NULL;
	gauge->SetObject( power );
	return gauge;
}

/*
================
EngPowerDisplay::UnSerialize

The pane; the display read is the one there is.
================
*/
// FUNCTION: STBC 0x0054fcd0 ?UnSerialize@EngPowerDisplay@@UAE_NPAVTGStream@@@Z
bool EngPowerDisplay::UnSerialize( TGStream *stream ) {
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	instance = this;
	return true;
}
