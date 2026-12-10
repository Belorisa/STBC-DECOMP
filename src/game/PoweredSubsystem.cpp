/*
===============================================================================

	PoweredSubsystem.cpp

===============================================================================
*/

#include <iostream>
#include "PoweredSubsystem.h"
#include "PoweredSubsystemProperty.h"
#include "PowerSubsystem.h"
#include "ShipClass.h"
#include "TGBoolEvent.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGStream.h"
#include "UtopiaModule.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00563230 _$E481
// FUNCTION: STBC 0x00563250 _$E480

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00562360 _$E85
// FUNCTION: STBC 0x00562370 _$E84
// FUNCTION: STBC 0x00562410 _$E184
// FUNCTION: STBC 0x00562420 _$E183
// FUNCTION: STBC 0x00562a70 _$E89
// FUNCTION: STBC 0x00562a80 _$E88
// FUNCTION: STBC 0x00562a90 _$E93
// FUNCTION: STBC 0x00562aa0 _$E92
// FUNCTION: STBC 0x00562ab0 _$E97
// FUNCTION: STBC 0x00562ac0 _$E96
// FUNCTION: STBC 0x00562ad0 _$E101
// FUNCTION: STBC 0x00562ae0 _$E100
// FUNCTION: STBC 0x00562af0 _$E116
// FUNCTION: STBC 0x00562b00 _$E115
// FUNCTION: STBC 0x00562b10 _$E191
// FUNCTION: STBC 0x00562b20 _$E190
// FUNCTION: STBC 0x00562b30 _$E204
// FUNCTION: STBC 0x00562b40 _$E203
// FUNCTION: STBC 0x00562b50 _$E121
// FUNCTION: STBC 0x00562b60 _$E120
// FUNCTION: STBC 0x00562b70 _$E286
// FUNCTION: STBC 0x00562b80 _$E285
// FUNCTION: STBC 0x00562b90 _$E125
// FUNCTION: STBC 0x00562ba0 _$E124
// FUNCTION: STBC 0x00562bb0 _$E290
// FUNCTION: STBC 0x00562bc0 _$E289
// FUNCTION: STBC 0x00562bd0 _$E297
// FUNCTION: STBC 0x00562be0 _$E296
// FUNCTION: STBC 0x00562bf0 _$E316
// FUNCTION: STBC 0x00562c00 _$E315
// FUNCTION: STBC 0x00562c10 _$E320
// FUNCTION: STBC 0x00562c20 _$E319
// FUNCTION: STBC 0x00562c30 _$E209
// FUNCTION: STBC 0x00562c40 _$E208
// FUNCTION: STBC 0x00562c50 _$E146
// FUNCTION: STBC 0x00562c60 _$E145
// FUNCTION: STBC 0x00562c70 _$E150
// FUNCTION: STBC 0x00562c80 _$E149
// FUNCTION: STBC 0x00562c90 _$E154
// FUNCTION: STBC 0x00562ca0 _$E153
// FUNCTION: STBC 0x00562cb0 _$E161
// FUNCTION: STBC 0x00562cc0 _$E160
// FUNCTION: STBC 0x00562cd0 _$E165
// FUNCTION: STBC 0x00562ce0 _$E164
// FUNCTION: STBC 0x00562cf0 _$E171
// FUNCTION: STBC 0x00562d00 _$E170
// FUNCTION: STBC 0x00562d10 _$E324
// FUNCTION: STBC 0x00562d20 _$E323
// FUNCTION: STBC 0x00562d30 _$E328
// FUNCTION: STBC 0x00562d40 _$E327
// FUNCTION: STBC 0x00562d50 _$E332
// FUNCTION: STBC 0x00562d60 _$E331
// FUNCTION: STBC 0x00562d70 _$E336
// FUNCTION: STBC 0x00562d80 _$E335
// FUNCTION: STBC 0x00562d90 _$E340
// FUNCTION: STBC 0x00562da0 _$E339
// FUNCTION: STBC 0x00562db0 _$E344
// FUNCTION: STBC 0x00562dc0 _$E343
// FUNCTION: STBC 0x00562dd0 _$E348
// FUNCTION: STBC 0x00562de0 _$E347
// FUNCTION: STBC 0x00562df0 _$E352
// FUNCTION: STBC 0x00562e00 _$E351
// FUNCTION: STBC 0x00562e10 _$E356
// FUNCTION: STBC 0x00562e20 _$E355
// FUNCTION: STBC 0x00562e30 _$E360
// FUNCTION: STBC 0x00562e40 _$E359
// FUNCTION: STBC 0x00562e50 _$E214
// FUNCTION: STBC 0x00562e60 _$E213
// FUNCTION: STBC 0x00562e70 _$E364
// FUNCTION: STBC 0x00562e80 _$E363
// FUNCTION: STBC 0x00562e90 _$E219
// FUNCTION: STBC 0x00562ea0 _$E218
// FUNCTION: STBC 0x00562eb0 _$E368
// FUNCTION: STBC 0x00562ec0 _$E367
// FUNCTION: STBC 0x00562ed0 _$E372
// FUNCTION: STBC 0x00562ee0 _$E371
// FUNCTION: STBC 0x00562ef0 _$E376
// FUNCTION: STBC 0x00562f00 _$E375
// FUNCTION: STBC 0x00562f10 _$E380
// FUNCTION: STBC 0x00562f20 _$E379
// FUNCTION: STBC 0x00562f30 _$E224
// FUNCTION: STBC 0x00562f40 _$E223
// FUNCTION: STBC 0x00562f50 _$E384
// FUNCTION: STBC 0x00562f60 _$E383
// FUNCTION: STBC 0x00562f70 _$E388
// FUNCTION: STBC 0x00562f80 _$E387
// FUNCTION: STBC 0x00562f90 _$E392
// FUNCTION: STBC 0x00562fa0 _$E391
// FUNCTION: STBC 0x00562fb0 _$E230
// FUNCTION: STBC 0x00562fc0 _$E229
// FUNCTION: STBC 0x00562fd0 _$E235
// FUNCTION: STBC 0x00562fe0 _$E234
// FUNCTION: STBC 0x00562ff0 _$E245
// FUNCTION: STBC 0x00563000 _$E244
// FUNCTION: STBC 0x00563010 _$E396
// FUNCTION: STBC 0x00563020 _$E395
// FUNCTION: STBC 0x00563030 _$E250
// FUNCTION: STBC 0x00563040 _$E249
// FUNCTION: STBC 0x00563050 _$E400
// FUNCTION: STBC 0x00563060 _$E399
// FUNCTION: STBC 0x00563070 _$E404
// FUNCTION: STBC 0x00563080 _$E403
// FUNCTION: STBC 0x00563090 _$E255
// FUNCTION: STBC 0x005630a0 _$E254
// FUNCTION: STBC 0x005630b0 _$E408
// FUNCTION: STBC 0x005630c0 _$E407
// FUNCTION: STBC 0x005630d0 _$E240
// FUNCTION: STBC 0x005630e0 _$E239
// FUNCTION: STBC 0x005630f0 _$E412
// FUNCTION: STBC 0x00563100 _$E411
// FUNCTION: STBC 0x00563110 _$E416
// FUNCTION: STBC 0x00563120 _$E415
// FUNCTION: STBC 0x00563130 _$E260
// FUNCTION: STBC 0x00563140 _$E259
// FUNCTION: STBC 0x00563150 _$E265
// FUNCTION: STBC 0x00563160 _$E264
// FUNCTION: STBC 0x00563170 _$E420
// FUNCTION: STBC 0x00563180 _$E419
// FUNCTION: STBC 0x00563190 _$E424
// FUNCTION: STBC 0x005631a0 _$E423
// FUNCTION: STBC 0x005631b0 _$E428
// FUNCTION: STBC 0x005631c0 _$E427
// FUNCTION: STBC 0x005631d0 _$E432
// FUNCTION: STBC 0x005631e0 _$E431
// FUNCTION: STBC 0x005631f0 _$E436
// FUNCTION: STBC 0x00563200 _$E435
// FUNCTION: STBC 0x00563210 _$E440
// FUNCTION: STBC 0x00563220 _$E439
// FUNCTION: STBC 0x00563260 _$E444
// FUNCTION: STBC 0x00563270 _$E443
// FUNCTION: STBC 0x00563280 _$E448
// FUNCTION: STBC 0x00563290 _$E447
// FUNCTION: STBC 0x005632a0 _$E270
// FUNCTION: STBC 0x005632b0 _$E269
// FUNCTION: STBC 0x005632c0 _$E452
// FUNCTION: STBC 0x005632d0 _$E451
// FUNCTION: STBC 0x005632e0 _$E275
// FUNCTION: STBC 0x005632f0 _$E274
// FUNCTION: STBC 0x00563300 _$E280
// FUNCTION: STBC 0x00563310 _$E279
// FUNCTION: STBC 0x00563320 _$E456
// FUNCTION: STBC 0x00563330 _$E455
// FUNCTION: STBC 0x00563340 _$E461
// FUNCTION: STBC 0x00563350 _$E460
// FUNCTION: STBC 0x00563360 _$E465
// FUNCTION: STBC 0x00563370 _$E464

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00562130 _$E32
// FUNCTION: STBC 0x00562140 _$E29
// FUNCTION: STBC 0x00562150 _$E31
// FUNCTION: STBC 0x00562160 _$E30
// FUNCTION: STBC 0x00562170 _$E38
// FUNCTION: STBC 0x00562180 _$E35
// FUNCTION: STBC 0x00562190 _$E37
// FUNCTION: STBC 0x005621a0 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x005621c0 _$E471
// FUNCTION: STBC 0x005621d0 _$E467
// FUNCTION: STBC 0x005621e0 _$E470
// FUNCTION: STBC 0x005621f0 _$E468

// DATA: STBC 0x0098bc38
TGEventHandlerTable PoweredSubsystem::classHandlers;

/*
================
PoweredSubsystem::GetProperty
================
*/
// FUNCTION: STBC 0x005621b0
PoweredSubsystemProperty *PoweredSubsystem::GetProperty( void ) {
	return (PoweredSubsystemProperty *)property;
}

/*
================
PoweredSubsystem::Cast

The object as a PoweredSubsystem; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00562210
PoweredSubsystem *PoweredSubsystem::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_POWERED_SUBSYSTEM ) ) {
		return (PoweredSubsystem *)object;
	}
	return NULL;
}

/*
================
PoweredSubsystem::PoweredSubsystem

A subsystem that is on and wants all of its normal power.
================
*/
// FUNCTION: STBC 0x00562240
PoweredSubsystem::PoweredSubsystem( long id ) : ShipSubsystem( id ) {
	powerReceived = 0.0f;
	powerWanted = 0.0f;
	powerPercentageWanted = 1.0f;
	normalPowerPercentage = 1.0f;
	powerPercentage = 1.0f;
	on = true;
	powerMode = POWER_MODE_DEDUCT;
}

/*
================
PoweredSubsystem::GetObjType
================
*/
// FUNCTION: STBC 0x00562290
int PoweredSubsystem::GetObjType( void ) {
	return CT_POWERED_SUBSYSTEM;
}

/*
================
PoweredSubsystem::GetClassName
================
*/
// FUNCTION: STBC 0x005622f0
char *PoweredSubsystem::GetClassName( void ) {
	return "PoweredSubsystem";
}

/*
================
PoweredSubsystem::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00562300
char *PoweredSubsystem::GetSwigTypeName( void ) {
	return "_p_PoweredSubsystem";
}

/*
================
PoweredSubsystem::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00562310
char *PoweredSubsystem::GetPythonClassName( void ) {
	return "PoweredSubsystemPtr";
}

/*
================
PoweredSubsystem::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00562320
TGEventHandlerTable *PoweredSubsystem::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
PoweredSubsystem::~PoweredSubsystem
================
*/
// FUNCTION: STBC 0x00562380
// FUNCTION: STBC 0x00562330 ??_GPoweredSubsystem@@UAEPAXI@Z
PoweredSubsystem::~PoweredSubsystem( void ) {
}

/*
================
PoweredSubsystem::SetParentShip

The power wanted follows the new ship's normal power.
================
*/
// FUNCTION: STBC 0x00562390
void PoweredSubsystem::SetParentShip( ShipClass *ship ) {
	ShipSubsystem::SetParentShip( ship );
	// Named as Update names it: retail copies the setting through fld/fstp
	// into the spill before the call, which needs this copy level.
	float percentageWanted = GetPowerPercentageWanted();
	powerWanted = percentageWanted * GetNormalPowerWanted();
}

/*
================
PoweredSubsystem::SetPowerSource

The power subsystem adds this one to those it powers.
================
*/
// FUNCTION: STBC 0x005623c0
void PoweredSubsystem::SetPowerSource( PowerSubsystem *source ) {
	source->AddPoweredSubsystem( this );
}

/*
================
PoweredSubsystem::GetNormalPowerWanted

The property's normal power per second; none while the subsystem is
disabled or off, or without a property.
================
*/
// FUNCTION: STBC 0x005623d0
float PoweredSubsystem::GetNormalPowerWanted( void ) {
	if ( IsDisabled() != true && on && property != NULL ) {
		return GetProperty()->GetNormalPowerPerSecond();
	}
	return 0.0f;
}

/*
================
PoweredSubsystem::SetPowerPercentageWanted

Scales the power wanted to the new percentage.
================
*/
// FUNCTION: STBC 0x00562430
void PoweredSubsystem::SetPowerPercentageWanted( float percentage ) {
	float oldPercentage = powerPercentageWanted;
	powerPercentageWanted = percentage;
	if ( oldPercentage != 0.0f ) {
		SetPowerWanted( GetPowerWanted() * percentage / oldPercentage );
	}
}

/*
================
PoweredSubsystem::Update

Asks the ship's power subsystem for the power the subsystem wants this
step, the normal power scaled by the percentage wanted, and records how
much of it and of its normal power it received.
================
*/
// FUNCTION: STBC 0x00562470
void PoweredSubsystem::Update( float deltaTime ) {
	ShipSubsystem::Update( deltaTime );

	float percentageWanted = GetPowerPercentageWanted();
	float power = percentageWanted * GetNormalPowerWanted() * deltaTime;
	powerWanted = power;

	PowerSubsystem *powerSubsystem = GetParentShip()->GetPowerSubsystem();
	if ( powerMode == POWER_MODE_DEDUCT ) {
		powerReceived = powerSubsystem->DeductPower( power );
	} else if ( powerMode == POWER_MODE_STEAL ) {
		powerReceived = powerSubsystem->StealPower( power );
	} else {
		powerReceived = powerSubsystem->StealPowerFromReserve( power );
	}

	if ( powerWanted > 0.0f ) {
		powerPercentage = powerReceived / powerWanted;
	} else {
		powerPercentage = 0.0f;
	}

	float length = GetLastUpdateLength();
	float normalPower = length * GetNormalPowerWanted();
	if ( normalPower <= 0.0f ) {
		normalPowerPercentage = 1.0f;
	} else {
		normalPowerPercentage = powerReceived / normalPower;
	}
}

/*
================
PoweredSubsystem::TurnOn

Tells the ship that the subsystem's state changed; in multiplayer the
subsystem may also tell its own handlers.
================
*/
// FUNCTION: STBC 0x00562560
void PoweredSubsystem::TurnOn( void ) {
	if ( on ) {
		return;
	}
	on = true;

	TGBoolEvent *event = new TGBoolEvent;
	event->SetSource( this );
	event->SetDestination( GetParentShip() );
	event->SetBool( true );
	event->SetEventType( ET_SUBSYSTEM_STATE_CHANGED );
	g_kEventManager.AddEvent( event );

	if ( g_kUtopiaModule.IsMultiplayer() && notifyChanges ) {
		TGBoolEvent *notify = new TGBoolEvent;
		notify->SetBool( true );
		notify->SetEventType( ET_SUBSYSTEM_STATE_CHANGED_NOTIFY );
		notify->SetDestination( this );
		g_kEventManager.AddEvent( notify );
	}
}

/*
================
PoweredSubsystem::TurnOff
================
*/
// FUNCTION: STBC 0x00562630
void PoweredSubsystem::TurnOff( void ) {
	if ( !on ) {
		return;
	}
	on = false;

	TGBoolEvent *event = new TGBoolEvent;
	event->SetSource( this );
	event->SetDestination( GetParentShip() );
	event->SetBool( false );
	event->SetEventType( ET_SUBSYSTEM_STATE_CHANGED );
	g_kEventManager.AddEvent( event );

	if ( g_kUtopiaModule.IsMultiplayer() && notifyChanges ) {
		TGBoolEvent *notify = new TGBoolEvent;
		notify->SetBool( false );
		notify->SetEventType( ET_SUBSYSTEM_STATE_CHANGED_NOTIFY );
		notify->SetDestination( this );
		g_kEventManager.AddEvent( notify );
	}
}

/*
================
PoweredSubsystem::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00562710
void PoweredSubsystem::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&PoweredSubsystem::StateChangedHandler, "PoweredSubsystem::StateChangedHandler" );
}

/*
================
PoweredSubsystem::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00562730
void PoweredSubsystem::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_SUBSYSTEM_STATE_CHANGED, "PoweredSubsystem::StateChangedHandler" );
}

/*
================
PoweredSubsystem::StateChangedHandler

Switches the subsystem on or off as the event says. The change is not
announced again while it is made.
================
*/
// FUNCTION: STBC 0x00562750
void PoweredSubsystem::StateChangedHandler( TGEvent *event ) {
	notifyChanges = false;
	if ( ( (TGBoolEvent *)event )->GetBool() == true ) {
		TurnOn();
	} else {
		TurnOff();
	}
	notifyChanges = true;
	CallNextHandler( event );
}

/*
================
PoweredSubsystem::Serialize
================
*/
// FUNCTION: STBC 0x005627b0
bool PoweredSubsystem::Serialize( TGStream *stream ) {
	if ( !ShipSubsystem::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( powerReceived );
	stream->WriteFloat( powerWanted );
	stream->WriteFloat( powerPercentageWanted );
	stream->WriteFloat( powerPercentage );
	stream->WriteFloat( normalPowerPercentage );
	stream->WriteBool( on );
	stream->WriteInt( powerMode );
	return true;
}

/*
================
PoweredSubsystem::UnSerialize
================
*/
// FUNCTION: STBC 0x00562830
bool PoweredSubsystem::UnSerialize( TGStream *stream ) {
	if ( !ShipSubsystem::UnSerialize( stream ) ) {
		return false;
	}
	powerReceived = stream->ReadFloat();
	powerWanted = stream->ReadFloat();
	powerPercentageWanted = stream->ReadFloat();
	powerPercentage = stream->ReadFloat();
	normalPowerPercentage = stream->ReadFloat();
	on = stream->ReadBool();
	powerMode = stream->ReadInt();
	return true;
}

/*
================
PoweredSubsystem::WriteNetState

After ShipSubsystem's state, the power percentage wanted, in percent,
negative while the subsystem is off.
================
*/
// FUNCTION: STBC 0x005628b0
void PoweredSubsystem::WriteNetState( TGStream *stream ) {
	ShipSubsystem::WriteNetState( stream );

	int power = (int)( powerPercentageWanted * 100.0f );
	if ( !on ) {
		power = -power;
	}
	stream->WriteChar( (char)power );
	stream->GetPos();
}

/*
================
PoweredSubsystem::ReadNetState

Reads what WriteNetState writes.
================
*/
// FUNCTION: STBC 0x00562900
void PoweredSubsystem::ReadNetState( TGStream *stream ) {
	ShipSubsystem::ReadNetState( stream );

	int power = stream->ReadChar();
	if ( power <= 0 ) {
		on = false;
		power = -power;
	} else {
		on = true;
	}
	powerPercentageWanted = power / 100.0f;
	stream->GetPos();
}

/*
================
PoweredSubsystem::WriteUpdateState

After ShipSubsystem's state, whether the power percentage wanted follows,
and unless the flag is set, the percentage itself.
================
*/
// FUNCTION: STBC 0x00562960
void PoweredSubsystem::WriteUpdateState( TGStream *stream, bool playersShip ) {
	ShipSubsystem::WriteUpdateState( stream, playersShip );

	if ( !playersShip ) {
		stream->WriteBool( true );
		stream->WriteChar( (char)(int)( powerPercentageWanted * 100.0f ) );
	} else {
		stream->WriteBool( false );
	}
	stream->GetPos();
}

/*
================
PoweredSubsystem::ReadUpdateState

Reads what WriteUpdateState writes; the percentage is taken only when the
state is newer than the last one taken.
================
*/
// FUNCTION: STBC 0x005629d0
void PoweredSubsystem::ReadUpdateState( TGStream *stream, float time ) {
	float lastTime = lastStateTime;
	ShipSubsystem::ReadUpdateState( stream, time );

	if ( stream->ReadBool() ) {
		int power = stream->ReadChar();
		if ( time > lastTime ) {
			SetPowerPercentageWanted( power / 100.0f );
		}
	}
	stream->GetPos();
}

/*
================
PoweredSubsystem::UpdatePowerPercentageWanted

Takes the power percentage wanted, when the time given is newer than the
last state taken.
================
*/
// FUNCTION: STBC 0x00562a40
bool PoweredSubsystem::UpdatePowerPercentageWanted( float percentage, float time ) {
	if ( time > lastStateTime ) {
		lastStateTime = time;
		SetPowerPercentageWanted( percentage );
	}
	return true;
}
