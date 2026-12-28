/*
===============================================================================

	EngPowerDisplay.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "EngPowerDisplay.h"
#include "Game.h"
#include "PyEmbed.h"
#include "TGEventHandlerTable.h"
#include "TGStream.h"
#include "PowerSubsystem.h"
#include "ShipClass.h"
#include "ShipSubsystem.h"
#include "STColors.h"
#include "STFillGauge.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x005504a0 _$E516
// FUNCTION: STBC 0x005504c0 _$E515

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0054f8f0 _$E68
// FUNCTION: STBC 0x0054f900 _$E67
// FUNCTION: STBC 0x0054f910 _$E72
// FUNCTION: STBC 0x0054f920 _$E71
// FUNCTION: STBC 0x0054fd00 _$E76
// FUNCTION: STBC 0x0054fd10 _$E75
// FUNCTION: STBC 0x0054fd20 _$E80
// FUNCTION: STBC 0x0054fd30 _$E79
// FUNCTION: STBC 0x0054fd40 _$E84
// FUNCTION: STBC 0x0054fd50 _$E83
// FUNCTION: STBC 0x0054fd60 _$E88
// FUNCTION: STBC 0x0054fd70 _$E87
// FUNCTION: STBC 0x0054fd80 _$E110
// FUNCTION: STBC 0x0054fd90 _$E109
// FUNCTION: STBC 0x0054fda0 _$E117
// FUNCTION: STBC 0x0054fdb0 _$E116
// FUNCTION: STBC 0x0054fdc0 _$E130
// FUNCTION: STBC 0x0054fdd0 _$E129
// FUNCTION: STBC 0x0054fde0 _$E135
// FUNCTION: STBC 0x0054fdf0 _$E134
// FUNCTION: STBC 0x0054fe00 _$E142
// FUNCTION: STBC 0x0054fe10 _$E141
// FUNCTION: STBC 0x0054fe20 _$E146
// FUNCTION: STBC 0x0054fe30 _$E145
// FUNCTION: STBC 0x0054fe40 _$E150
// FUNCTION: STBC 0x0054fe50 _$E149
// FUNCTION: STBC 0x0054fe60 _$E157
// FUNCTION: STBC 0x0054fe70 _$E156
// FUNCTION: STBC 0x0054fe80 _$E167
// FUNCTION: STBC 0x0054fe90 _$E166
// FUNCTION: STBC 0x0054fea0 _$E171
// FUNCTION: STBC 0x0054feb0 _$E170
// FUNCTION: STBC 0x0054fec0 _$E176
// FUNCTION: STBC 0x0054fed0 _$E175
// FUNCTION: STBC 0x0054fee0 _$E188
// FUNCTION: STBC 0x0054fef0 _$E187
// FUNCTION: STBC 0x0054ff00 _$E192
// FUNCTION: STBC 0x0054ff10 _$E191
// FUNCTION: STBC 0x0054ff20 _$E196
// FUNCTION: STBC 0x0054ff30 _$E195
// FUNCTION: STBC 0x0054ff40 _$E203
// FUNCTION: STBC 0x0054ff50 _$E202
// FUNCTION: STBC 0x0054ff60 _$E207
// FUNCTION: STBC 0x0054ff70 _$E206
// FUNCTION: STBC 0x0054ff80 _$E213
// FUNCTION: STBC 0x0054ff90 _$E212
// FUNCTION: STBC 0x0054ffa0 _$E217
// FUNCTION: STBC 0x0054ffb0 _$E216
// FUNCTION: STBC 0x0054ffc0 _$E221
// FUNCTION: STBC 0x0054ffd0 _$E220
// FUNCTION: STBC 0x0054ffe0 _$E225
// FUNCTION: STBC 0x0054fff0 _$E224
// FUNCTION: STBC 0x00550000 _$E229
// FUNCTION: STBC 0x00550010 _$E228
// FUNCTION: STBC 0x00550020 _$E233
// FUNCTION: STBC 0x00550030 _$E232
// FUNCTION: STBC 0x00550040 _$E237
// FUNCTION: STBC 0x00550050 _$E236
// FUNCTION: STBC 0x00550060 _$E241
// FUNCTION: STBC 0x00550070 _$E240
// FUNCTION: STBC 0x00550080 _$E245
// FUNCTION: STBC 0x00550090 _$E244
// FUNCTION: STBC 0x005500a0 _$E249
// FUNCTION: STBC 0x005500b0 _$E248
// FUNCTION: STBC 0x005500c0 _$E253
// FUNCTION: STBC 0x005500d0 _$E252
// FUNCTION: STBC 0x005500e0 _$E258
// FUNCTION: STBC 0x005500f0 _$E257
// FUNCTION: STBC 0x00550100 _$E262
// FUNCTION: STBC 0x00550110 _$E261
// FUNCTION: STBC 0x00550120 _$E267
// FUNCTION: STBC 0x00550130 _$E266
// FUNCTION: STBC 0x00550140 _$E271
// FUNCTION: STBC 0x00550150 _$E270
// FUNCTION: STBC 0x00550160 _$E275
// FUNCTION: STBC 0x00550170 _$E274
// FUNCTION: STBC 0x00550180 _$E279
// FUNCTION: STBC 0x00550190 _$E278
// FUNCTION: STBC 0x005501a0 _$E283
// FUNCTION: STBC 0x005501b0 _$E282
// FUNCTION: STBC 0x005501c0 _$E288
// FUNCTION: STBC 0x005501d0 _$E287
// FUNCTION: STBC 0x005501e0 _$E292
// FUNCTION: STBC 0x005501f0 _$E291
// FUNCTION: STBC 0x00550200 _$E296
// FUNCTION: STBC 0x00550210 _$E295
// FUNCTION: STBC 0x00550220 _$E300
// FUNCTION: STBC 0x00550230 _$E299
// FUNCTION: STBC 0x00550240 _$E306
// FUNCTION: STBC 0x00550250 _$E305
// FUNCTION: STBC 0x00550260 _$E311
// FUNCTION: STBC 0x00550270 _$E310
// FUNCTION: STBC 0x00550280 _$E316
// FUNCTION: STBC 0x00550290 _$E315
// FUNCTION: STBC 0x005502a0 _$E320
// FUNCTION: STBC 0x005502b0 _$E319
// FUNCTION: STBC 0x005502c0 _$E325
// FUNCTION: STBC 0x005502d0 _$E324
// FUNCTION: STBC 0x005502e0 _$E329
// FUNCTION: STBC 0x005502f0 _$E328
// FUNCTION: STBC 0x00550300 _$E333
// FUNCTION: STBC 0x00550310 _$E332
// FUNCTION: STBC 0x00550320 _$E338
// FUNCTION: STBC 0x00550330 _$E337
// FUNCTION: STBC 0x00550340 _$E342
// FUNCTION: STBC 0x00550350 _$E341
// FUNCTION: STBC 0x00550360 _$E347
// FUNCTION: STBC 0x00550370 _$E346
// FUNCTION: STBC 0x00550380 _$E351
// FUNCTION: STBC 0x00550390 _$E350
// FUNCTION: STBC 0x005503a0 _$E355
// FUNCTION: STBC 0x005503b0 _$E354
// FUNCTION: STBC 0x005503c0 _$E360
// FUNCTION: STBC 0x005503d0 _$E359
// FUNCTION: STBC 0x005503e0 _$E365
// FUNCTION: STBC 0x005503f0 _$E364
// FUNCTION: STBC 0x00550400 _$E369
// FUNCTION: STBC 0x00550410 _$E368
// FUNCTION: STBC 0x00550420 _$E373
// FUNCTION: STBC 0x00550430 _$E372
// FUNCTION: STBC 0x00550440 _$E377
// FUNCTION: STBC 0x00550450 _$E376
// FUNCTION: STBC 0x00550460 _$E381
// FUNCTION: STBC 0x00550470 _$E380
// FUNCTION: STBC 0x00550480 _$E385
// FUNCTION: STBC 0x00550490 _$E384
// FUNCTION: STBC 0x005504d0 _$E389
// FUNCTION: STBC 0x005504e0 _$E388
// FUNCTION: STBC 0x005504f0 _$E393
// FUNCTION: STBC 0x00550500 _$E392
// FUNCTION: STBC 0x00550510 _$E397
// FUNCTION: STBC 0x00550520 _$E396
// FUNCTION: STBC 0x00550530 _$E402
// FUNCTION: STBC 0x00550540 _$E401
// FUNCTION: STBC 0x00550550 _$E406
// FUNCTION: STBC 0x00550560 _$E405
// FUNCTION: STBC 0x00550570 _$E411
// FUNCTION: STBC 0x00550580 _$E410
// FUNCTION: STBC 0x00550590 _$E416
// FUNCTION: STBC 0x005505a0 _$E415
// FUNCTION: STBC 0x005505b0 _$E491
// FUNCTION: STBC 0x005505c0 _$E490
// FUNCTION: STBC 0x005505d0 _$E496
// FUNCTION: STBC 0x005505e0 _$E495
// FUNCTION: STBC 0x005505f0 _$E500
// FUNCTION: STBC 0x00550600 _$E499

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0054f870 _$E32
// FUNCTION: STBC 0x0054f880 _$E29
// FUNCTION: STBC 0x0054f890 _$E31
// FUNCTION: STBC 0x0054f8a0 _$E30
// FUNCTION: STBC 0x0054f8b0 _$E38
// FUNCTION: STBC 0x0054f8c0 _$E35
// FUNCTION: STBC 0x0054f8d0 _$E37
// FUNCTION: STBC 0x0054f8e0 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0054f930 _$E506
// FUNCTION: STBC 0x0054f940 _$E502
// FUNCTION: STBC 0x0054f950 _$E505
// FUNCTION: STBC 0x0054f960 _$E503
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
