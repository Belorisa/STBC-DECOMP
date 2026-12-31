/*
===============================================================================

	EngPowerDisplay.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "EngPowerDisplay.h"
#include "Game.h"
#include "PyEmbed.h"
#include "PowerSubsystem.h"
#include "ShipClass.h"
#include "ShipSubsystem.h"
#include "STColors.h"
#include "STFillGauge.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x005504a0 _$E611
// FUNCTION: STBC 0x005504c0 _$E610

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0054f8f0 _$E87
// FUNCTION: STBC 0x0054f900 _$E86
// FUNCTION: STBC 0x0054f910 _$E91
// FUNCTION: STBC 0x0054f920 _$E90
// FUNCTION: STBC 0x0054fd00 _$E111
// FUNCTION: STBC 0x0054fd10 _$E110
// FUNCTION: STBC 0x0054fd20 _$E115
// FUNCTION: STBC 0x0054fd30 _$E114
// FUNCTION: STBC 0x0054fd40 _$E119
// FUNCTION: STBC 0x0054fd50 _$E118
// FUNCTION: STBC 0x0054fd60 _$E123
// FUNCTION: STBC 0x0054fd70 _$E122
// FUNCTION: STBC 0x0054fd80 _$E129
// FUNCTION: STBC 0x0054fd90 _$E128
// FUNCTION: STBC 0x0054fda0 _$E140
// FUNCTION: STBC 0x0054fdb0 _$E139
// FUNCTION: STBC 0x0054fdc0 _$E154
// FUNCTION: STBC 0x0054fdd0 _$E153
// FUNCTION: STBC 0x0054fde0 _$E159
// FUNCTION: STBC 0x0054fdf0 _$E158
// FUNCTION: STBC 0x0054fe00 _$E168
// FUNCTION: STBC 0x0054fe10 _$E167
// FUNCTION: STBC 0x0054fe20 _$E172
// FUNCTION: STBC 0x0054fe30 _$E171
// FUNCTION: STBC 0x0054fe40 _$E179
// FUNCTION: STBC 0x0054fe50 _$E178
// FUNCTION: STBC 0x0054fe60 _$E186
// FUNCTION: STBC 0x0054fe70 _$E185
// FUNCTION: STBC 0x0054fe80 _$E196
// FUNCTION: STBC 0x0054fe90 _$E195
// FUNCTION: STBC 0x0054fea0 _$E200
// FUNCTION: STBC 0x0054feb0 _$E199
// FUNCTION: STBC 0x0054fec0 _$E205
// FUNCTION: STBC 0x0054fed0 _$E204
// FUNCTION: STBC 0x0054fee0 _$E210
// FUNCTION: STBC 0x0054fef0 _$E209
// FUNCTION: STBC 0x0054ff00 _$E219
// FUNCTION: STBC 0x0054ff10 _$E218
// FUNCTION: STBC 0x0054ff20 _$E223
// FUNCTION: STBC 0x0054ff30 _$E222
// FUNCTION: STBC 0x0054ff40 _$E230
// FUNCTION: STBC 0x0054ff50 _$E229
// FUNCTION: STBC 0x0054ff60 _$E234
// FUNCTION: STBC 0x0054ff70 _$E233
// FUNCTION: STBC 0x0054ff80 _$E240
// FUNCTION: STBC 0x0054ff90 _$E239
// FUNCTION: STBC 0x0054ffa0 _$E244
// FUNCTION: STBC 0x0054ffb0 _$E243
// FUNCTION: STBC 0x0054ffc0 _$E248
// FUNCTION: STBC 0x0054ffd0 _$E247
// FUNCTION: STBC 0x0054ffe0 _$E252
// FUNCTION: STBC 0x0054fff0 _$E251
// FUNCTION: STBC 0x00550000 _$E256
// FUNCTION: STBC 0x00550010 _$E255
// FUNCTION: STBC 0x00550020 _$E260
// FUNCTION: STBC 0x00550030 _$E259
// FUNCTION: STBC 0x00550040 _$E264
// FUNCTION: STBC 0x00550050 _$E263
// FUNCTION: STBC 0x00550060 _$E268
// FUNCTION: STBC 0x00550070 _$E267
// FUNCTION: STBC 0x00550080 _$E272
// FUNCTION: STBC 0x00550090 _$E271
// FUNCTION: STBC 0x005500a0 _$E276
// FUNCTION: STBC 0x005500b0 _$E275
// FUNCTION: STBC 0x005500c0 _$E281
// FUNCTION: STBC 0x005500d0 _$E280
// FUNCTION: STBC 0x005500e0 _$E286
// FUNCTION: STBC 0x005500f0 _$E285
// FUNCTION: STBC 0x00550100 _$E290
// FUNCTION: STBC 0x00550110 _$E289
// FUNCTION: STBC 0x00550120 _$E295
// FUNCTION: STBC 0x00550130 _$E294
// FUNCTION: STBC 0x00550140 _$E299
// FUNCTION: STBC 0x00550150 _$E298
// FUNCTION: STBC 0x00550160 _$E303
// FUNCTION: STBC 0x00550170 _$E302
// FUNCTION: STBC 0x00550180 _$E307
// FUNCTION: STBC 0x00550190 _$E306
// FUNCTION: STBC 0x005501a0 _$E311
// FUNCTION: STBC 0x005501b0 _$E310
// FUNCTION: STBC 0x005501c0 _$E316
// FUNCTION: STBC 0x005501d0 _$E315
// FUNCTION: STBC 0x005501e0 _$E320
// FUNCTION: STBC 0x005501f0 _$E319
// FUNCTION: STBC 0x00550200 _$E324
// FUNCTION: STBC 0x00550210 _$E323
// FUNCTION: STBC 0x00550220 _$E328
// FUNCTION: STBC 0x00550230 _$E327
// FUNCTION: STBC 0x00550240 _$E334
// FUNCTION: STBC 0x00550250 _$E333
// FUNCTION: STBC 0x00550260 _$E339
// FUNCTION: STBC 0x00550270 _$E338
// FUNCTION: STBC 0x00550280 _$E344
// FUNCTION: STBC 0x00550290 _$E343
// FUNCTION: STBC 0x005502a0 _$E348
// FUNCTION: STBC 0x005502b0 _$E347
// FUNCTION: STBC 0x005502c0 _$E353
// FUNCTION: STBC 0x005502d0 _$E352
// FUNCTION: STBC 0x005502e0 _$E357
// FUNCTION: STBC 0x005502f0 _$E356
// FUNCTION: STBC 0x00550300 _$E361
// FUNCTION: STBC 0x00550310 _$E360
// FUNCTION: STBC 0x00550320 _$E366
// FUNCTION: STBC 0x00550330 _$E365
// FUNCTION: STBC 0x00550340 _$E370
// FUNCTION: STBC 0x00550350 _$E369
// FUNCTION: STBC 0x00550360 _$E375
// FUNCTION: STBC 0x00550370 _$E374
// FUNCTION: STBC 0x00550380 _$E379
// FUNCTION: STBC 0x00550390 _$E378
// FUNCTION: STBC 0x005503a0 _$E383
// FUNCTION: STBC 0x005503b0 _$E382
// FUNCTION: STBC 0x005503c0 _$E388
// FUNCTION: STBC 0x005503d0 _$E387
// FUNCTION: STBC 0x005503e0 _$E393
// FUNCTION: STBC 0x005503f0 _$E392
// FUNCTION: STBC 0x00550400 _$E397
// FUNCTION: STBC 0x00550410 _$E396
// FUNCTION: STBC 0x00550420 _$E401
// FUNCTION: STBC 0x00550430 _$E400
// FUNCTION: STBC 0x00550440 _$E406
// FUNCTION: STBC 0x00550450 _$E405
// FUNCTION: STBC 0x00550460 _$E410
// FUNCTION: STBC 0x00550470 _$E409
// FUNCTION: STBC 0x00550480 _$E414
// FUNCTION: STBC 0x00550490 _$E413
// FUNCTION: STBC 0x005504d0 _$E418
// FUNCTION: STBC 0x005504e0 _$E417
// FUNCTION: STBC 0x005504f0 _$E422
// FUNCTION: STBC 0x00550500 _$E421
// FUNCTION: STBC 0x00550510 _$E431
// FUNCTION: STBC 0x00550520 _$E430
// FUNCTION: STBC 0x00550530 _$E436
// FUNCTION: STBC 0x00550540 _$E435
// FUNCTION: STBC 0x00550550 _$E440
// FUNCTION: STBC 0x00550560 _$E439
// FUNCTION: STBC 0x00550570 _$E445
// FUNCTION: STBC 0x00550580 _$E444
// FUNCTION: STBC 0x00550590 _$E450
// FUNCTION: STBC 0x005505a0 _$E449
// FUNCTION: STBC 0x005505b0 _$E520
// FUNCTION: STBC 0x005505c0 _$E519
// FUNCTION: STBC 0x005505d0 _$E525
// FUNCTION: STBC 0x005505e0 _$E524
// FUNCTION: STBC 0x005505f0 _$E529
// FUNCTION: STBC 0x00550600 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0054f870 _$E36
// FUNCTION: STBC 0x0054f880 _$E33
// FUNCTION: STBC 0x0054f890 _$E35
// FUNCTION: STBC 0x0054f8a0 _$E34
// FUNCTION: STBC 0x0054f8b0 _$E42
// FUNCTION: STBC 0x0054f8c0 _$E39
// FUNCTION: STBC 0x0054f8d0 _$E41
// FUNCTION: STBC 0x0054f8e0 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0054f930 _$E598
// FUNCTION: STBC 0x0054f940 _$E594
// FUNCTION: STBC 0x0054f950 _$E597
// FUNCTION: STBC 0x0054f960 _$E595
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
