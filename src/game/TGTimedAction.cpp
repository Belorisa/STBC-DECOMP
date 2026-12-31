/*
===============================================================================

	TGTimedAction.cpp

===============================================================================
*/

#include <iostream>
#include <windows.h>

#include "TGTimedAction.h"
#include "TGActionManager.h"
#include "TGObjPtrEvent.h"
#include "TGStream.h"
#include "TGTimer.h"
#include "TGTimerManager.h"
#include "NiMain.h"
#include "UtopiaModule.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x007018e0 _$E36
// FUNCTION: STBC 0x007018f0 _$E33
// FUNCTION: STBC 0x00701900 _$E35
// FUNCTION: STBC 0x00701910 _$E34
// FUNCTION: STBC 0x00701920 _$E42
// FUNCTION: STBC 0x00701930 _$E39
// FUNCTION: STBC 0x00701940 _$E41
// FUNCTION: STBC 0x00701950 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00701960 _$E89
// FUNCTION: STBC 0x00701970 _$E88
// FUNCTION: STBC 0x00701980 _$E93
// FUNCTION: STBC 0x00701990 _$E92
// FUNCTION: STBC 0x007019a0 _$E113
// FUNCTION: STBC 0x007019b0 _$E112
// FUNCTION: STBC 0x007019c0 _$E117
// FUNCTION: STBC 0x007019d0 _$E116
// FUNCTION: STBC 0x007019e0 _$E121
// FUNCTION: STBC 0x007019f0 _$E120
// FUNCTION: STBC 0x00701a00 _$E125
// FUNCTION: STBC 0x00701a10 _$E124
// FUNCTION: STBC 0x00701a20 _$E131
// FUNCTION: STBC 0x00701a30 _$E130
// FUNCTION: STBC 0x00701a40 _$E142
// FUNCTION: STBC 0x00701a50 _$E141
// FUNCTION: STBC 0x00701a60 _$E156
// FUNCTION: STBC 0x00701a70 _$E155
// FUNCTION: STBC 0x00701a80 _$E161
// FUNCTION: STBC 0x00701a90 _$E160
// FUNCTION: STBC 0x00701aa0 _$E170
// FUNCTION: STBC 0x00701ab0 _$E169
// FUNCTION: STBC 0x00701ac0 _$E174
// FUNCTION: STBC 0x00701ad0 _$E173
// FUNCTION: STBC 0x00701ae0 _$E181
// FUNCTION: STBC 0x00701af0 _$E180
// FUNCTION: STBC 0x00701b00 _$E188
// FUNCTION: STBC 0x00701b10 _$E187
// FUNCTION: STBC 0x00701b20 _$E198
// FUNCTION: STBC 0x00701b30 _$E197
// FUNCTION: STBC 0x00701b40 _$E202
// FUNCTION: STBC 0x00701b50 _$E201
// FUNCTION: STBC 0x00701b60 _$E207
// FUNCTION: STBC 0x00701b70 _$E206
// FUNCTION: STBC 0x00701b80 _$E212
// FUNCTION: STBC 0x00701b90 _$E211
// FUNCTION: STBC 0x00701ba0 _$E221
// FUNCTION: STBC 0x00701bb0 _$E220
// FUNCTION: STBC 0x00701bc0 _$E225
// FUNCTION: STBC 0x00701bd0 _$E224
// FUNCTION: STBC 0x00701be0 _$E232
// FUNCTION: STBC 0x00701bf0 _$E231
// FUNCTION: STBC 0x00701c00 _$E236
// FUNCTION: STBC 0x00701c10 _$E235
// FUNCTION: STBC 0x00701c20 _$E242
// FUNCTION: STBC 0x00701c30 _$E241
// FUNCTION: STBC 0x00701c40 _$E246
// FUNCTION: STBC 0x00701c50 _$E245
// FUNCTION: STBC 0x00701c60 _$E250
// FUNCTION: STBC 0x00701c70 _$E249
// FUNCTION: STBC 0x00701c80 _$E254
// FUNCTION: STBC 0x00701c90 _$E253
// FUNCTION: STBC 0x00701ca0 _$E258
// FUNCTION: STBC 0x00701cb0 _$E257
// FUNCTION: STBC 0x00701cc0 _$E262
// FUNCTION: STBC 0x00701cd0 _$E261
// FUNCTION: STBC 0x00701ce0 _$E266
// FUNCTION: STBC 0x00701cf0 _$E265
// FUNCTION: STBC 0x00701d00 _$E270
// FUNCTION: STBC 0x00701d10 _$E269
// FUNCTION: STBC 0x00701d20 _$E274
// FUNCTION: STBC 0x00701d30 _$E273
// FUNCTION: STBC 0x00701d40 _$E278
// FUNCTION: STBC 0x00701d50 _$E277
// FUNCTION: STBC 0x00701d60 _$E283
// FUNCTION: STBC 0x00701d70 _$E282
// FUNCTION: STBC 0x00701d80 _$E288
// FUNCTION: STBC 0x00701d90 _$E287
// FUNCTION: STBC 0x00701da0 _$E292
// FUNCTION: STBC 0x00701db0 _$E291
// FUNCTION: STBC 0x00701dc0 _$E297
// FUNCTION: STBC 0x00701dd0 _$E296
// FUNCTION: STBC 0x00701de0 _$E301
// FUNCTION: STBC 0x00701df0 _$E300
// FUNCTION: STBC 0x00701e00 _$E305
// FUNCTION: STBC 0x00701e10 _$E304
// FUNCTION: STBC 0x00701e20 _$E309
// FUNCTION: STBC 0x00701e30 _$E308
// FUNCTION: STBC 0x00701e40 _$E313
// FUNCTION: STBC 0x00701e50 _$E312
// FUNCTION: STBC 0x00701e60 _$E318
// FUNCTION: STBC 0x00701e70 _$E317
// FUNCTION: STBC 0x00701e80 _$E322
// FUNCTION: STBC 0x00701e90 _$E321
// FUNCTION: STBC 0x00701ea0 _$E326
// FUNCTION: STBC 0x00701eb0 _$E325
// FUNCTION: STBC 0x00701ec0 _$E330
// FUNCTION: STBC 0x00701ed0 _$E329
// FUNCTION: STBC 0x00701ee0 _$E336
// FUNCTION: STBC 0x00701ef0 _$E335
// FUNCTION: STBC 0x00701f00 _$E341
// FUNCTION: STBC 0x00701f10 _$E340
// FUNCTION: STBC 0x00701f20 _$E346
// FUNCTION: STBC 0x00701f30 _$E345
// FUNCTION: STBC 0x00701f40 _$E350
// FUNCTION: STBC 0x00701f50 _$E349
// FUNCTION: STBC 0x00701f60 _$E355
// FUNCTION: STBC 0x00701f70 _$E354
// FUNCTION: STBC 0x00701f80 _$E359
// FUNCTION: STBC 0x00701f90 _$E358
// FUNCTION: STBC 0x00701fa0 _$E363
// FUNCTION: STBC 0x00701fb0 _$E362
// FUNCTION: STBC 0x00701fc0 _$E368
// FUNCTION: STBC 0x00701fd0 _$E367
// FUNCTION: STBC 0x00701fe0 _$E372
// FUNCTION: STBC 0x00701ff0 _$E371
// FUNCTION: STBC 0x00702000 _$E377
// FUNCTION: STBC 0x00702010 _$E376
// FUNCTION: STBC 0x00702020 _$E381
// FUNCTION: STBC 0x00702030 _$E380
// FUNCTION: STBC 0x00702040 _$E385
// FUNCTION: STBC 0x00702050 _$E384
// FUNCTION: STBC 0x00702060 _$E390
// FUNCTION: STBC 0x00702070 _$E389
// FUNCTION: STBC 0x00702080 _$E395
// FUNCTION: STBC 0x00702090 _$E394
// FUNCTION: STBC 0x007020a0 _$E399
// FUNCTION: STBC 0x007020b0 _$E398
// FUNCTION: STBC 0x007020c0 _$E403
// FUNCTION: STBC 0x007020d0 _$E402
// FUNCTION: STBC 0x007020e0 _$E408
// FUNCTION: STBC 0x007020f0 _$E407
// FUNCTION: STBC 0x00702100 _$E412
// FUNCTION: STBC 0x00702110 _$E411
// FUNCTION: STBC 0x00702120 _$E416
// FUNCTION: STBC 0x00702130 _$E415
// FUNCTION: STBC 0x00702140 _$E420
// FUNCTION: STBC 0x00702150 _$E419
// FUNCTION: STBC 0x00702160 _$E424
// FUNCTION: STBC 0x00702170 _$E423
// FUNCTION: STBC 0x00702180 _$E433
// FUNCTION: STBC 0x00702190 _$E432
// FUNCTION: STBC 0x007021a0 _$E438
// FUNCTION: STBC 0x007021b0 _$E437
// FUNCTION: STBC 0x007021c0 _$E442
// FUNCTION: STBC 0x007021d0 _$E441
// FUNCTION: STBC 0x007021e0 _$E447
// FUNCTION: STBC 0x007021f0 _$E446
// FUNCTION: STBC 0x00702200 _$E452
// FUNCTION: STBC 0x00702210 _$E451

// The unit's static initialisers and exit-time registrations (<iostream> and header statics).

// FUNCTION: STBC 0x007025d0 _$E487
// FUNCTION: STBC 0x007025f0 _$E486

/*
================
TGTimedAction::TGTimedAction
================
*/
// FUNCTION: STBC 0x00702220
TGTimedAction::TGTimedAction( long id ) : TGAction( id ) {
	timerID = 0;
	duration = -1.0f;
}

/*
================
TGTimedAction::~TGTimedAction
================
*/
// FUNCTION: STBC 0x00702280
// FUNCTION: STBC 0x00702250 ??_GTGTimedAction@@UAEPAXI@Z
TGTimedAction::~TGTimedAction( void ) {
	if ( timerID != 0 ) {
		if ( IsUseRealTime() ) {
			g_kRealtimeTimerManager.DeleteTimer( timerID );
		} else {
			g_kTimerManager.DeleteTimer( timerID );
		}
	}
}

/*
================
TGTimedAction::Play

Starts the timer that completes the action after the duration.
================
*/
// FUNCTION: STBC 0x007022f0
void TGTimedAction::Play( void ) {
	if ( duration < 0.0f ) {
		Completed();
		return;
	}

	TGObjPtrEvent *event = new TGObjPtrEvent;
	event->SetEventType( ET_ACTION_COMPLETED );
	event->SetDestination( &g_kTGActionManager );
	event->SetObjPtr( this );

	TGTimer *timer = new TGTimer;
	if ( IsUseRealTime() ) {
		timer->SetTimerStart( g_kUtopiaModule.GetRealTime() + duration );
	} else {
		timer->SetTimerStart( g_kUtopiaModule.GetGameTime() + duration );
	}
	timer->SetEvent( event );
	timerID = timer->GetObjID();
	if ( IsUseRealTime() ) {
		g_kRealtimeTimerManager.AddTimer( timer );
	} else {
		g_kTimerManager.AddTimer( timer );
	}

	TGAction::Play();
}

/*
================
TGTimedAction::Restart

As Play, as if started delay seconds ago; the duration is not checked.
================
*/
// FUNCTION: STBC 0x007023e0
void TGTimedAction::Restart( float delay ) {
	TGObjPtrEvent *event = new TGObjPtrEvent;
	event->SetEventType( ET_ACTION_COMPLETED );
	event->SetDestination( &g_kTGActionManager );
	event->SetObjPtr( this );

	TGTimer *timer = new TGTimer;
	if ( IsUseRealTime() ) {
		timer->SetTimerStart( g_kUtopiaModule.GetRealTime() + ( duration - delay ) );
	} else {
		timer->SetTimerStart( g_kUtopiaModule.GetGameTime() + ( duration - delay ) );
	}
	timer->SetEvent( event );
	timerID = timer->GetObjID();
	if ( IsUseRealTime() ) {
		g_kRealtimeTimerManager.AddTimer( timer );
	} else {
		g_kTimerManager.AddTimer( timer );
	}

	TGAction::Play();
}

/*
================
TGTimedAction::Completed
================
*/
// FUNCTION: STBC 0x007024c0
void TGTimedAction::Completed( void ) {
	if ( timerID != 0 ) {
		if ( IsUseRealTime() ) {
			g_kRealtimeTimerManager.DeleteTimer( timerID );
		} else {
			g_kTimerManager.DeleteTimer( timerID );
		}
		timerID = 0;
	}
	TGAction::Completed();
}

/*
================
TGTimedAction::Skip
================
*/
// FUNCTION: STBC 0x00702500
void TGTimedAction::Skip( void ) {
	if ( timerID != 0 ) {
		if ( IsUseRealTime() ) {
			g_kRealtimeTimerManager.DeleteTimer( timerID );
		} else {
			g_kTimerManager.DeleteTimer( timerID );
		}
		timerID = 0;
	}
	TGAction::Skip();
}

/*
================
TGTimedAction::Serialize
================
*/
// FUNCTION: STBC 0x00702540
bool TGTimedAction::Serialize( TGStream *stream ) {
	if ( !TGAction::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( duration );
	stream->WriteID( timerID );
	stream->WriteBool( IsUseRealTime() );
	return true;
}

/*
================
TGTimedAction::UnSerialize
================
*/
// FUNCTION: STBC 0x00702590
bool TGTimedAction::UnSerialize( TGStream *stream ) {
	if ( !TGAction::UnSerialize( stream ) ) {
		return false;
	}
	duration = stream->ReadFloat();
	timerID = stream->ReadID();
	useRealTime = stream->ReadBool();
	return true;
}
