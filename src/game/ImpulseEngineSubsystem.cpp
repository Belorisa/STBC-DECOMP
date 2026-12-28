/*
===============================================================================

	ImpulseEngineSubsystem.cpp

===============================================================================
*/

#include <iostream>
#include "ImpulseEngineSubsystem.h"
#include "ImpulseEngineProperty.h"
#include "NiMain.h"
#include "ShipClass.h"
#include "TractorBeamSystem.h"
#include "TGEventHandlerTable.h"
#include "TGStream.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00561f40 _$E485
// FUNCTION: STBC 0x00561f60 _$E484

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00560f40 _$E32
// FUNCTION: STBC 0x00560f50 _$E29
// FUNCTION: STBC 0x00560f60 _$E31
// FUNCTION: STBC 0x00560f70 _$E30
// FUNCTION: STBC 0x00560f80 _$E38
// FUNCTION: STBC 0x00560f90 _$E35
// FUNCTION: STBC 0x00560fa0 _$E37
// FUNCTION: STBC 0x00560fb0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00561780 _$E97
// FUNCTION: STBC 0x00561790 _$E96
// FUNCTION: STBC 0x00561800 _$E101
// FUNCTION: STBC 0x00561810 _$E100
// FUNCTION: STBC 0x00561820 _$E105
// FUNCTION: STBC 0x00561830 _$E104
// FUNCTION: STBC 0x00561840 _$E109
// FUNCTION: STBC 0x00561850 _$E108
// FUNCTION: STBC 0x00561860 _$E113
// FUNCTION: STBC 0x00561870 _$E112
// FUNCTION: STBC 0x00561880 _$E117
// FUNCTION: STBC 0x00561890 _$E116
// FUNCTION: STBC 0x005618a0 _$E134
// FUNCTION: STBC 0x005618b0 _$E133
// FUNCTION: STBC 0x005618c0 _$E141
// FUNCTION: STBC 0x005618d0 _$E140
// FUNCTION: STBC 0x005618e0 _$E154
// FUNCTION: STBC 0x005618f0 _$E153
// FUNCTION: STBC 0x00561900 _$E159
// FUNCTION: STBC 0x00561910 _$E158
// FUNCTION: STBC 0x00561920 _$E166
// FUNCTION: STBC 0x00561930 _$E165
// FUNCTION: STBC 0x00561940 _$E170
// FUNCTION: STBC 0x00561950 _$E169
// FUNCTION: STBC 0x00561960 _$E174
// FUNCTION: STBC 0x00561970 _$E173
// FUNCTION: STBC 0x00561980 _$E181
// FUNCTION: STBC 0x00561990 _$E180
// FUNCTION: STBC 0x005619a0 _$E191
// FUNCTION: STBC 0x005619b0 _$E190
// FUNCTION: STBC 0x005619c0 _$E195
// FUNCTION: STBC 0x005619d0 _$E194
// FUNCTION: STBC 0x005619e0 _$E200
// FUNCTION: STBC 0x005619f0 _$E199
// FUNCTION: STBC 0x00561a00 _$E209
// FUNCTION: STBC 0x00561a10 _$E208
// FUNCTION: STBC 0x00561a20 _$E213
// FUNCTION: STBC 0x00561a30 _$E212
// FUNCTION: STBC 0x00561a40 _$E217
// FUNCTION: STBC 0x00561a50 _$E216
// FUNCTION: STBC 0x00561a60 _$E224
// FUNCTION: STBC 0x00561a70 _$E223
// FUNCTION: STBC 0x00561a80 _$E228
// FUNCTION: STBC 0x00561a90 _$E227
// FUNCTION: STBC 0x00561aa0 _$E234
// FUNCTION: STBC 0x00561ab0 _$E233
// FUNCTION: STBC 0x00561ac0 _$E238
// FUNCTION: STBC 0x00561ad0 _$E237
// FUNCTION: STBC 0x00561ae0 _$E242
// FUNCTION: STBC 0x00561af0 _$E241
// FUNCTION: STBC 0x00561b00 _$E246
// FUNCTION: STBC 0x00561b10 _$E245
// FUNCTION: STBC 0x00561b20 _$E250
// FUNCTION: STBC 0x00561b30 _$E249
// FUNCTION: STBC 0x00561b40 _$E254
// FUNCTION: STBC 0x00561b50 _$E253
// FUNCTION: STBC 0x00561b60 _$E258
// FUNCTION: STBC 0x00561b70 _$E257
// FUNCTION: STBC 0x00561b80 _$E262
// FUNCTION: STBC 0x00561b90 _$E261
// FUNCTION: STBC 0x00561ba0 _$E266
// FUNCTION: STBC 0x00561bb0 _$E265
// FUNCTION: STBC 0x00561bc0 _$E270
// FUNCTION: STBC 0x00561bd0 _$E269
// FUNCTION: STBC 0x00561be0 _$E274
// FUNCTION: STBC 0x00561bf0 _$E273
// FUNCTION: STBC 0x00561c00 _$E279
// FUNCTION: STBC 0x00561c10 _$E278
// FUNCTION: STBC 0x00561c20 _$E283
// FUNCTION: STBC 0x00561c30 _$E282
// FUNCTION: STBC 0x00561c40 _$E288
// FUNCTION: STBC 0x00561c50 _$E287
// FUNCTION: STBC 0x00561c60 _$E292
// FUNCTION: STBC 0x00561c70 _$E291
// FUNCTION: STBC 0x00561c80 _$E296
// FUNCTION: STBC 0x00561c90 _$E295
// FUNCTION: STBC 0x00561ca0 _$E300
// FUNCTION: STBC 0x00561cb0 _$E299
// FUNCTION: STBC 0x00561cc0 _$E304
// FUNCTION: STBC 0x00561cd0 _$E303
// FUNCTION: STBC 0x00561ce0 _$E309
// FUNCTION: STBC 0x00561cf0 _$E308
// FUNCTION: STBC 0x00561d00 _$E313
// FUNCTION: STBC 0x00561d10 _$E312
// FUNCTION: STBC 0x00561d20 _$E317
// FUNCTION: STBC 0x00561d30 _$E316
// FUNCTION: STBC 0x00561d40 _$E321
// FUNCTION: STBC 0x00561d50 _$E320
// FUNCTION: STBC 0x00561d60 _$E327
// FUNCTION: STBC 0x00561d70 _$E326
// FUNCTION: STBC 0x00561d80 _$E332
// FUNCTION: STBC 0x00561d90 _$E331
// FUNCTION: STBC 0x00561da0 _$E337
// FUNCTION: STBC 0x00561db0 _$E336
// FUNCTION: STBC 0x00561dc0 _$E341
// FUNCTION: STBC 0x00561dd0 _$E340
// FUNCTION: STBC 0x00561de0 _$E346
// FUNCTION: STBC 0x00561df0 _$E345
// FUNCTION: STBC 0x00561e00 _$E350
// FUNCTION: STBC 0x00561e10 _$E349
// FUNCTION: STBC 0x00561e20 _$E354
// FUNCTION: STBC 0x00561e30 _$E353
// FUNCTION: STBC 0x00561e40 _$E359
// FUNCTION: STBC 0x00561e50 _$E358
// FUNCTION: STBC 0x00561e60 _$E363
// FUNCTION: STBC 0x00561e70 _$E362
// FUNCTION: STBC 0x00561e80 _$E368
// FUNCTION: STBC 0x00561e90 _$E367
// FUNCTION: STBC 0x00561ea0 _$E372
// FUNCTION: STBC 0x00561eb0 _$E371
// FUNCTION: STBC 0x00561ec0 _$E376
// FUNCTION: STBC 0x00561ed0 _$E375
// FUNCTION: STBC 0x00561ee0 _$E381
// FUNCTION: STBC 0x00561ef0 _$E380
// FUNCTION: STBC 0x00561f00 _$E386
// FUNCTION: STBC 0x00561f10 _$E385
// FUNCTION: STBC 0x00561f20 _$E390
// FUNCTION: STBC 0x00561f30 _$E389
// FUNCTION: STBC 0x00561f70 _$E394
// FUNCTION: STBC 0x00561f80 _$E393
// FUNCTION: STBC 0x00561f90 _$E398
// FUNCTION: STBC 0x00561fa0 _$E397
// FUNCTION: STBC 0x00561fb0 _$E402
// FUNCTION: STBC 0x00561fc0 _$E401
// FUNCTION: STBC 0x00561fd0 _$E406
// FUNCTION: STBC 0x00561fe0 _$E405
// FUNCTION: STBC 0x00561ff0 _$E410
// FUNCTION: STBC 0x00562000 _$E409
// FUNCTION: STBC 0x00562010 _$E414
// FUNCTION: STBC 0x00562020 _$E413
// FUNCTION: STBC 0x00562030 _$E418
// FUNCTION: STBC 0x00562040 _$E417
// FUNCTION: STBC 0x00562050 _$E423
// FUNCTION: STBC 0x00562060 _$E422
// FUNCTION: STBC 0x00562070 _$E427
// FUNCTION: STBC 0x00562080 _$E426
// FUNCTION: STBC 0x00562090 _$E432
// FUNCTION: STBC 0x005620a0 _$E431
// FUNCTION: STBC 0x005620b0 _$E437
// FUNCTION: STBC 0x005620c0 _$E436
// FUNCTION: STBC 0x005620d0 _$E460
// FUNCTION: STBC 0x005620e0 _$E459
// FUNCTION: STBC 0x005620f0 _$E465
// FUNCTION: STBC 0x00562100 _$E464
// FUNCTION: STBC 0x00562110 _$E469
// FUNCTION: STBC 0x00562120 _$E468

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00560fd0 _$E475
// FUNCTION: STBC 0x00560fe0 _$E471
// FUNCTION: STBC 0x00560ff0 _$E474
// FUNCTION: STBC 0x00561000 _$E472
// DATA: STBC 0x0098bb00
TGEventHandlerTable ImpulseEngineSubsystem::classHandlers;

/*
================
ImpulseEngineSubsystem::GetProperty
================
*/
// FUNCTION: STBC 0x00560fc0
ImpulseEngineProperty *ImpulseEngineSubsystem::GetProperty( void ) {
	return (ImpulseEngineProperty *)property;
}

/*
================
ImpulseEngineSubsystem::Cast

The object as an ImpulseEngineSubsystem; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00561020
ImpulseEngineSubsystem *ImpulseEngineSubsystem::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_IMPULSE_ENGINE_SUBSYSTEM ) ) {
		return (ImpulseEngineSubsystem *)object;
	}
	return NULL;
}

/*
================
ImpulseEngineSubsystem::ImpulseEngineSubsystem
================
*/
// FUNCTION: STBC 0x00561050
ImpulseEngineSubsystem::ImpulseEngineSubsystem( long id ) : PoweredSubsystem( id ) {
	tractorBeamSystem = NULL;
	curMaxSpeed = 0.0f;
	curMaxAccel = 0.0f;
	curMaxAngularVelocity = 0.0f;
	curMaxAngularAccel = 0.0f;
}

/*
================
ImpulseEngineSubsystem::GetObjType
================
*/
// FUNCTION: STBC 0x00561090
int ImpulseEngineSubsystem::GetObjType( void ) {
	return CT_IMPULSE_ENGINE_SUBSYSTEM;
}

/*
================
ImpulseEngineSubsystem::GetClassName
================
*/
// FUNCTION: STBC 0x00561100
char *ImpulseEngineSubsystem::GetClassName( void ) {
	return "ImpulseEngineSubsystem";
}

/*
================
ImpulseEngineSubsystem::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00561110
char *ImpulseEngineSubsystem::GetSwigTypeName( void ) {
	return "_p_ImpulseEngineSubsystem";
}

/*
================
ImpulseEngineSubsystem::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00561120
char *ImpulseEngineSubsystem::GetPythonClassName( void ) {
	return "ImpulseEngineSubsystemPtr";
}

/*
================
ImpulseEngineSubsystem::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00561130
TGEventHandlerTable *ImpulseEngineSubsystem::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
ImpulseEngineSubsystem::~ImpulseEngineSubsystem
================
*/
// FUNCTION: STBC 0x00561170
// FUNCTION: STBC 0x00561140 ??_GImpulseEngineSubsystem@@UAEPAXI@Z
ImpulseEngineSubsystem::~ImpulseEngineSubsystem( void ) {
}

/*
================
ImpulseEngineSubsystem::Update

The current limits are the property's, scaled by the power received;
the children update with the engines.
================
*/
// FUNCTION: STBC 0x00561180
void ImpulseEngineSubsystem::Update( float deltaTime ) {
	PoweredSubsystem::Update( deltaTime );

	curMaxSpeed = GetMaxSpeed() * GetPowerPercentage();
	curMaxAccel = GetMaxAccel() * GetPowerPercentage();
	curMaxAngularVelocity = GetMaxAngularVelocity() * GetPowerPercentage();
	curMaxAngularAccel = GetMaxAngularAccel() * GetPowerPercentage();

	int numChildren = GetNumChildSubsystems();
	for ( int i = 0; i < numChildren; i++ ) {
		ShipSubsystem *child = GetChildSubsystem( i );
		if ( child != NULL ) {
			child->Update( deltaTime );
		}
	}
}

/*
================
ImpulseEngineSubsystem::GetMaxSpeed

The property's maximum, less each engine's share for every disabled or
damaged engine and the tractor beams' load, at most the property's
maximum, scaled by the power wanted; none while the engines are disabled
or off.
================
*/
// FUNCTION: STBC 0x00561230
float ImpulseEngineSubsystem::GetMaxSpeed( void ) {
	if ( IsDisabled() || !IsOn() ) {
		return 0.0f;
	}

	float maximum = GetProperty()->GetMaxSpeed();
	float value = maximum;
	int count = GetNumChildSubsystems();
	float engineShare = value / count;
	for ( int i = 0; i < count; i++ ) {
		ShipSubsystem *engine = GetChildSubsystem( i );
		if ( engine != NULL ) {
			if ( engine->IsDisabled() == true ) {
				value -= engineShare;
			} else {
				value -= ( 1.0f - engine->GetConditionPercentage() ) * engineShare;
			}
		}
	}

	if ( tractorBeamSystem != NULL ) {
		value *= 1.0f - tractorBeamSystem->GetLoad();
	}
	if ( value > maximum ) {
		value = maximum;
	}
	if ( value < 0.0f ) {
		return 0.0f;
	}
	return GetPowerPercentageWanted() * value;
}

/*
================
ImpulseEngineSubsystem::GetMaxAccel

The property's maximum, less each engine's share for every disabled or
damaged engine, scaled by the power wanted and by what the tractor beams'
load leaves (between none and all); none while the engines are disabled
or off.
================
*/
// FUNCTION: STBC 0x00561330
float ImpulseEngineSubsystem::GetMaxAccel( void ) {
	// MATCH-PENDING: R17, exact only through the property getter's second copy level (ImpulseEngineProperty.h), which moves the maximum's load after the child count; retail shows no fld/fstp copy of its own here, only the schedule, though the class's GetMaxSpeed has the level on fld/fstp evidence
	if ( IsDisabled() || !IsOn() ) {
		return 0.0f;
	}

	float maximum = GetProperty()->GetMaxAccel();
	int count = GetNumChildSubsystems();
	float value = maximum;
	float engineShare = maximum / count;
	for ( int i = 0; i < count; i++ ) {
		ShipSubsystem *engine = GetChildSubsystem( i );
		if ( engine != NULL ) {
			if ( engine->IsDisabled() == true ) {
				value -= engineShare;
			} else {
				value -= ( 1.0f - engine->GetConditionPercentage() ) * engineShare;
			}
		}
	}

	float tractorFactor = 1.0f;
	if ( tractorBeamSystem != NULL ) {
		tractorFactor = 1.0f - tractorBeamSystem->GetLoad();
		if ( tractorFactor < 0.0f ) {
			tractorFactor = 0.0f;
		} else if ( tractorFactor > 1.0f ) {
			tractorFactor = 1.0f;
		}
	}
	return tractorFactor * powerPercentageWanted * value;
}

/*
================
ImpulseEngineSubsystem::GetMaxAngularVelocity

The property's maximum, less each engine's share for every disabled or
damaged engine, scaled by the power wanted and by what the tractor beams'
load leaves (between none and all); none while the engines are disabled
or off.
================
*/
// FUNCTION: STBC 0x00561430
float ImpulseEngineSubsystem::GetMaxAngularVelocity( void ) {
	// MATCH-PENDING: R17, exact only through the property getter's second copy level (ImpulseEngineProperty.h), which moves the maximum's load after the child count; retail shows no fld/fstp copy of its own here, only the schedule, though the class's GetMaxSpeed has the level on fld/fstp evidence
	if ( IsDisabled() || !IsOn() ) {
		return 0.0f;
	}

	float maximum = GetProperty()->GetMaxAngularVelocity();
	int count = GetNumChildSubsystems();
	float value = maximum;
	float engineShare = maximum / count;
	for ( int i = 0; i < count; i++ ) {
		ShipSubsystem *engine = GetChildSubsystem( i );
		if ( engine != NULL ) {
			if ( engine->IsDisabled() == true ) {
				value -= engineShare;
			} else {
				value -= ( 1.0f - engine->GetConditionPercentage() ) * engineShare;
			}
		}
	}

	float tractorFactor = 1.0f;
	if ( tractorBeamSystem != NULL ) {
		tractorFactor = 1.0f - tractorBeamSystem->GetLoad();
		if ( tractorFactor < 0.0f ) {
			tractorFactor = 0.0f;
		} else if ( tractorFactor > 1.0f ) {
			tractorFactor = 1.0f;
		}
	}
	return tractorFactor * powerPercentageWanted * value;
}

/*
================
ImpulseEngineSubsystem::GetMaxAngularAccel

The property's maximum, less each engine's share for every disabled or
damaged engine, scaled by the power wanted and by what the tractor beams'
load leaves (between none and all); none while the engines are disabled
or off.
================
*/
// FUNCTION: STBC 0x00561530
float ImpulseEngineSubsystem::GetMaxAngularAccel( void ) {
	// MATCH-PENDING: R17, exact only through the property getter's second copy level (ImpulseEngineProperty.h), which moves the maximum's load after the child count; retail shows no fld/fstp copy of its own here, only the schedule, though the class's GetMaxSpeed has the level on fld/fstp evidence
	if ( IsDisabled() || !IsOn() ) {
		return 0.0f;
	}

	float maximum = GetProperty()->GetMaxAngularAccel();
	int count = GetNumChildSubsystems();
	float value = maximum;
	float engineShare = maximum / count;
	for ( int i = 0; i < count; i++ ) {
		ShipSubsystem *engine = GetChildSubsystem( i );
		if ( engine != NULL ) {
			if ( engine->IsDisabled() == true ) {
				value -= engineShare;
			} else {
				value -= ( 1.0f - engine->GetConditionPercentage() ) * engineShare;
			}
		}
	}

	float tractorFactor = 1.0f;
	if ( tractorBeamSystem != NULL ) {
		tractorFactor = 1.0f - tractorBeamSystem->GetLoad();
		if ( tractorFactor < 0.0f ) {
			tractorFactor = 0.0f;
		} else if ( tractorFactor > 1.0f ) {
			tractorFactor = 1.0f;
		}
	}
	return tractorFactor * powerPercentageWanted * value;
}

/*
================
ImpulseEngineSubsystem::SetParentShip

The ship's tractor beam system drags on these engines; the current limits
start at the property's.
================
*/
// FUNCTION: STBC 0x00561630
void ImpulseEngineSubsystem::SetParentShip( ShipClass *ship ) {
	PoweredSubsystem::SetParentShip( ship );

	TractorBeamSystem *tractorBeams = ship->GetTractorBeamSystem();
	if ( tractorBeams != NULL ) {
		tractorBeams->SetImpulseEngineSubsystem( this );
		tractorBeamSystem = tractorBeams;
	}

	curMaxSpeed = GetProperty()->GetMaxSpeed();
	curMaxAccel = GetProperty()->GetMaxAccel();
	curMaxAngularVelocity = GetProperty()->GetMaxAngularVelocity();
	curMaxAngularAccel = GetProperty()->GetMaxAngularAccel();
}

/*
================
ImpulseEngineSubsystem::Serialize

The tractor beam system is written by ID, 0 without one.
================
*/
// FUNCTION: STBC 0x005616a0
bool ImpulseEngineSubsystem::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystem::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( GetSavedID( tractorBeamSystem ) );
	stream->WriteFloat( curMaxSpeed );
	stream->WriteFloat( curMaxAccel );
	stream->WriteFloat( curMaxAngularVelocity );
	stream->WriteFloat( curMaxAngularAccel );
	return true;
}

/*
================
ImpulseEngineSubsystem::UnSerialize

The tractor beam system stays an ID until FixUpPointers.
================
*/
// FUNCTION: STBC 0x00561710
bool ImpulseEngineSubsystem::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystem::UnSerialize( stream ) ) {
		return false;
	}
	tractorBeamSystem = (TractorBeamSystem *)stream->ReadID();
	curMaxSpeed = stream->ReadFloat();
	curMaxAccel = stream->ReadFloat();
	curMaxAngularVelocity = stream->ReadFloat();
	curMaxAngularAccel = stream->ReadFloat();
	return true;
}

/*
================
ImpulseEngineSubsystem::FixUpPointers

False while the tractor beam system's ID names no object yet.
================
*/
// FUNCTION: STBC 0x005617a0
bool ImpulseEngineSubsystem::FixUpPointers( void ) {
	if ( !PoweredSubsystem::FixUpPointers() ) {
		return false;
	}
	if ( tractorBeamSystem != NULL && GetTGObjectPtr( (long)tractorBeamSystem ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
ImpulseEngineSubsystem::PostFixUp

Turns the tractor beam system's ID back into the object.
================
*/
// FUNCTION: STBC 0x005617d0
void ImpulseEngineSubsystem::PostFixUp( void ) {
	PoweredSubsystem::PostFixUp();
	tractorBeamSystem = (TractorBeamSystem *)GetSavedObject( (long)tractorBeamSystem );
}
