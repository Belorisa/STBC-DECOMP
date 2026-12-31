/*
===============================================================================

	ImpulseEngineSubsystem.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ImpulseEngineSubsystem.h"
#include "ImpulseEngineProperty.h"
#include "ShipClass.h"
#include "TractorBeamSystem.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00561f40 _$E582
// FUNCTION: STBC 0x00561f60 _$E581

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00560f40 _$E36
// FUNCTION: STBC 0x00560f50 _$E33
// FUNCTION: STBC 0x00560f60 _$E35
// FUNCTION: STBC 0x00560f70 _$E34
// FUNCTION: STBC 0x00560f80 _$E42
// FUNCTION: STBC 0x00560f90 _$E39
// FUNCTION: STBC 0x00560fa0 _$E41
// FUNCTION: STBC 0x00560fb0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00561780 _$E87
// FUNCTION: STBC 0x00561790 _$E86
// FUNCTION: STBC 0x00561800 _$E91
// FUNCTION: STBC 0x00561810 _$E90
// FUNCTION: STBC 0x00561820 _$E111
// FUNCTION: STBC 0x00561830 _$E110
// FUNCTION: STBC 0x00561840 _$E115
// FUNCTION: STBC 0x00561850 _$E114
// FUNCTION: STBC 0x00561860 _$E119
// FUNCTION: STBC 0x00561870 _$E118
// FUNCTION: STBC 0x00561880 _$E123
// FUNCTION: STBC 0x00561890 _$E122
// FUNCTION: STBC 0x005618a0 _$E129
// FUNCTION: STBC 0x005618b0 _$E128
// FUNCTION: STBC 0x005618c0 _$E140
// FUNCTION: STBC 0x005618d0 _$E139
// FUNCTION: STBC 0x005618e0 _$E154
// FUNCTION: STBC 0x005618f0 _$E153
// FUNCTION: STBC 0x00561900 _$E159
// FUNCTION: STBC 0x00561910 _$E158
// FUNCTION: STBC 0x00561920 _$E168
// FUNCTION: STBC 0x00561930 _$E167
// FUNCTION: STBC 0x00561940 _$E172
// FUNCTION: STBC 0x00561950 _$E171
// FUNCTION: STBC 0x00561960 _$E179
// FUNCTION: STBC 0x00561970 _$E178
// FUNCTION: STBC 0x00561980 _$E186
// FUNCTION: STBC 0x00561990 _$E185
// FUNCTION: STBC 0x005619a0 _$E196
// FUNCTION: STBC 0x005619b0 _$E195
// FUNCTION: STBC 0x005619c0 _$E200
// FUNCTION: STBC 0x005619d0 _$E199
// FUNCTION: STBC 0x005619e0 _$E205
// FUNCTION: STBC 0x005619f0 _$E204
// FUNCTION: STBC 0x00561a00 _$E210
// FUNCTION: STBC 0x00561a10 _$E209
// FUNCTION: STBC 0x00561a20 _$E219
// FUNCTION: STBC 0x00561a30 _$E218
// FUNCTION: STBC 0x00561a40 _$E223
// FUNCTION: STBC 0x00561a50 _$E222
// FUNCTION: STBC 0x00561a60 _$E230
// FUNCTION: STBC 0x00561a70 _$E229
// FUNCTION: STBC 0x00561a80 _$E234
// FUNCTION: STBC 0x00561a90 _$E233
// FUNCTION: STBC 0x00561aa0 _$E240
// FUNCTION: STBC 0x00561ab0 _$E239
// FUNCTION: STBC 0x00561ac0 _$E244
// FUNCTION: STBC 0x00561ad0 _$E243
// FUNCTION: STBC 0x00561ae0 _$E248
// FUNCTION: STBC 0x00561af0 _$E247
// FUNCTION: STBC 0x00561b00 _$E252
// FUNCTION: STBC 0x00561b10 _$E251
// FUNCTION: STBC 0x00561b20 _$E256
// FUNCTION: STBC 0x00561b30 _$E255
// FUNCTION: STBC 0x00561b40 _$E260
// FUNCTION: STBC 0x00561b50 _$E259
// FUNCTION: STBC 0x00561b60 _$E264
// FUNCTION: STBC 0x00561b70 _$E263
// FUNCTION: STBC 0x00561b80 _$E268
// FUNCTION: STBC 0x00561b90 _$E267
// FUNCTION: STBC 0x00561ba0 _$E272
// FUNCTION: STBC 0x00561bb0 _$E271
// FUNCTION: STBC 0x00561bc0 _$E276
// FUNCTION: STBC 0x00561bd0 _$E275
// FUNCTION: STBC 0x00561be0 _$E281
// FUNCTION: STBC 0x00561bf0 _$E280
// FUNCTION: STBC 0x00561c00 _$E286
// FUNCTION: STBC 0x00561c10 _$E285
// FUNCTION: STBC 0x00561c20 _$E290
// FUNCTION: STBC 0x00561c30 _$E289
// FUNCTION: STBC 0x00561c40 _$E295
// FUNCTION: STBC 0x00561c50 _$E294
// FUNCTION: STBC 0x00561c60 _$E299
// FUNCTION: STBC 0x00561c70 _$E298
// FUNCTION: STBC 0x00561c80 _$E303
// FUNCTION: STBC 0x00561c90 _$E302
// FUNCTION: STBC 0x00561ca0 _$E307
// FUNCTION: STBC 0x00561cb0 _$E306
// FUNCTION: STBC 0x00561cc0 _$E311
// FUNCTION: STBC 0x00561cd0 _$E310
// FUNCTION: STBC 0x00561ce0 _$E316
// FUNCTION: STBC 0x00561cf0 _$E315
// FUNCTION: STBC 0x00561d00 _$E320
// FUNCTION: STBC 0x00561d10 _$E319
// FUNCTION: STBC 0x00561d20 _$E324
// FUNCTION: STBC 0x00561d30 _$E323
// FUNCTION: STBC 0x00561d40 _$E328
// FUNCTION: STBC 0x00561d50 _$E327
// FUNCTION: STBC 0x00561d60 _$E334
// FUNCTION: STBC 0x00561d70 _$E333
// FUNCTION: STBC 0x00561d80 _$E339
// FUNCTION: STBC 0x00561d90 _$E338
// FUNCTION: STBC 0x00561da0 _$E344
// FUNCTION: STBC 0x00561db0 _$E343
// FUNCTION: STBC 0x00561dc0 _$E348
// FUNCTION: STBC 0x00561dd0 _$E347
// FUNCTION: STBC 0x00561de0 _$E353
// FUNCTION: STBC 0x00561df0 _$E352
// FUNCTION: STBC 0x00561e00 _$E357
// FUNCTION: STBC 0x00561e10 _$E356
// FUNCTION: STBC 0x00561e20 _$E361
// FUNCTION: STBC 0x00561e30 _$E360
// FUNCTION: STBC 0x00561e40 _$E366
// FUNCTION: STBC 0x00561e50 _$E365
// FUNCTION: STBC 0x00561e60 _$E370
// FUNCTION: STBC 0x00561e70 _$E369
// FUNCTION: STBC 0x00561e80 _$E375
// FUNCTION: STBC 0x00561e90 _$E374
// FUNCTION: STBC 0x00561ea0 _$E379
// FUNCTION: STBC 0x00561eb0 _$E378
// FUNCTION: STBC 0x00561ec0 _$E383
// FUNCTION: STBC 0x00561ed0 _$E382
// FUNCTION: STBC 0x00561ee0 _$E388
// FUNCTION: STBC 0x00561ef0 _$E387
// FUNCTION: STBC 0x00561f00 _$E393
// FUNCTION: STBC 0x00561f10 _$E392
// FUNCTION: STBC 0x00561f20 _$E397
// FUNCTION: STBC 0x00561f30 _$E396
// FUNCTION: STBC 0x00561f70 _$E401
// FUNCTION: STBC 0x00561f80 _$E400
// FUNCTION: STBC 0x00561f90 _$E406
// FUNCTION: STBC 0x00561fa0 _$E405
// FUNCTION: STBC 0x00561fb0 _$E410
// FUNCTION: STBC 0x00561fc0 _$E409
// FUNCTION: STBC 0x00561fd0 _$E414
// FUNCTION: STBC 0x00561fe0 _$E413
// FUNCTION: STBC 0x00561ff0 _$E418
// FUNCTION: STBC 0x00562000 _$E417
// FUNCTION: STBC 0x00562010 _$E422
// FUNCTION: STBC 0x00562020 _$E421
// FUNCTION: STBC 0x00562030 _$E431
// FUNCTION: STBC 0x00562040 _$E430
// FUNCTION: STBC 0x00562050 _$E436
// FUNCTION: STBC 0x00562060 _$E435
// FUNCTION: STBC 0x00562070 _$E440
// FUNCTION: STBC 0x00562080 _$E439
// FUNCTION: STBC 0x00562090 _$E445
// FUNCTION: STBC 0x005620a0 _$E444
// FUNCTION: STBC 0x005620b0 _$E450
// FUNCTION: STBC 0x005620c0 _$E449
// FUNCTION: STBC 0x005620d0 _$E520
// FUNCTION: STBC 0x005620e0 _$E519
// FUNCTION: STBC 0x005620f0 _$E525
// FUNCTION: STBC 0x00562100 _$E524
// FUNCTION: STBC 0x00562110 _$E529
// FUNCTION: STBC 0x00562120 _$E528

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00560fd0 _$E569
// FUNCTION: STBC 0x00560fe0 _$E565
// FUNCTION: STBC 0x00560ff0 _$E568
// FUNCTION: STBC 0x00561000 _$E566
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
