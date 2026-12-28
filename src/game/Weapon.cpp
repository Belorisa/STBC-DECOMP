/*
===============================================================================

	Weapon.cpp

===============================================================================
*/

#include <iostream>
#include "Weapon.h"
#include "WeaponProperty.h"
#include "TGStream.h"
#include "TGEventHandlerTable.h"

#include <math.h>
#include <stdlib.h>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00583a00 _$E464
// FUNCTION: STBC 0x00583a20 _$E463

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00583480 _$E32
// FUNCTION: STBC 0x00583490 _$E29
// FUNCTION: STBC 0x005834a0 _$E31
// FUNCTION: STBC 0x005834b0 _$E30
// FUNCTION: STBC 0x005834c0 _$E38
// FUNCTION: STBC 0x005834d0 _$E35
// FUNCTION: STBC 0x005834e0 _$E37
// FUNCTION: STBC 0x005834f0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00583500 _$E97
// FUNCTION: STBC 0x00583510 _$E96
// FUNCTION: STBC 0x00583520 _$E101
// FUNCTION: STBC 0x00583530 _$E100
// FUNCTION: STBC 0x00583540 _$E105
// FUNCTION: STBC 0x00583550 _$E104
// FUNCTION: STBC 0x00583560 _$E109
// FUNCTION: STBC 0x00583570 _$E108
// FUNCTION: STBC 0x00583580 _$E113
// FUNCTION: STBC 0x00583590 _$E112
// FUNCTION: STBC 0x005835a0 _$E117
// FUNCTION: STBC 0x005835b0 _$E116
// FUNCTION: STBC 0x005835c0 _$E134
// FUNCTION: STBC 0x005835d0 _$E133
// FUNCTION: STBC 0x005835e0 _$E141
// FUNCTION: STBC 0x005835f0 _$E140
// FUNCTION: STBC 0x00583600 _$E154
// FUNCTION: STBC 0x00583610 _$E153
// FUNCTION: STBC 0x00583620 _$E159
// FUNCTION: STBC 0x00583630 _$E158
// FUNCTION: STBC 0x00583640 _$E166
// FUNCTION: STBC 0x00583650 _$E165
// FUNCTION: STBC 0x00583660 _$E170
// FUNCTION: STBC 0x00583670 _$E169
// FUNCTION: STBC 0x00583680 _$E174
// FUNCTION: STBC 0x00583690 _$E173
// FUNCTION: STBC 0x005836a0 _$E181
// FUNCTION: STBC 0x005836b0 _$E180
// FUNCTION: STBC 0x005836c0 _$E191
// FUNCTION: STBC 0x005836d0 _$E190
// FUNCTION: STBC 0x005836e0 _$E195
// FUNCTION: STBC 0x005836f0 _$E194
// FUNCTION: STBC 0x00583700 _$E200
// FUNCTION: STBC 0x00583710 _$E199
// FUNCTION: STBC 0x00583720 _$E209
// FUNCTION: STBC 0x00583730 _$E208
// FUNCTION: STBC 0x00583740 _$E213
// FUNCTION: STBC 0x00583750 _$E212
// FUNCTION: STBC 0x00583760 _$E217
// FUNCTION: STBC 0x00583770 _$E216
// FUNCTION: STBC 0x00583780 _$E224
// FUNCTION: STBC 0x00583790 _$E223
// FUNCTION: STBC 0x005837a0 _$E228
// FUNCTION: STBC 0x005837b0 _$E227
// FUNCTION: STBC 0x005837c0 _$E234
// FUNCTION: STBC 0x005837d0 _$E233
// FUNCTION: STBC 0x005837e0 _$E238
// FUNCTION: STBC 0x005837f0 _$E237
// FUNCTION: STBC 0x00583800 _$E242
// FUNCTION: STBC 0x00583810 _$E241
// FUNCTION: STBC 0x00583820 _$E246
// FUNCTION: STBC 0x00583830 _$E245
// FUNCTION: STBC 0x00583840 _$E250
// FUNCTION: STBC 0x00583850 _$E249
// FUNCTION: STBC 0x00583860 _$E254
// FUNCTION: STBC 0x00583870 _$E253
// FUNCTION: STBC 0x00583880 _$E258
// FUNCTION: STBC 0x00583890 _$E257
// FUNCTION: STBC 0x005838a0 _$E262
// FUNCTION: STBC 0x005838b0 _$E261
// FUNCTION: STBC 0x005838c0 _$E266
// FUNCTION: STBC 0x005838d0 _$E265
// FUNCTION: STBC 0x005838e0 _$E270
// FUNCTION: STBC 0x005838f0 _$E269
// FUNCTION: STBC 0x00583900 _$E274
// FUNCTION: STBC 0x00583910 _$E273
// FUNCTION: STBC 0x00583920 _$E279
// FUNCTION: STBC 0x00583930 _$E278
// FUNCTION: STBC 0x00583940 _$E283
// FUNCTION: STBC 0x00583950 _$E282
// FUNCTION: STBC 0x00583960 _$E288
// FUNCTION: STBC 0x00583970 _$E287
// FUNCTION: STBC 0x00583980 _$E292
// FUNCTION: STBC 0x00583990 _$E291
// FUNCTION: STBC 0x005839a0 _$E296
// FUNCTION: STBC 0x005839b0 _$E295
// FUNCTION: STBC 0x005839c0 _$E300
// FUNCTION: STBC 0x005839d0 _$E299
// FUNCTION: STBC 0x005839e0 _$E304
// FUNCTION: STBC 0x005839f0 _$E303
// FUNCTION: STBC 0x00583a30 _$E309
// FUNCTION: STBC 0x00583a40 _$E308
// FUNCTION: STBC 0x00583a50 _$E313
// FUNCTION: STBC 0x00583a60 _$E312
// FUNCTION: STBC 0x00583a70 _$E317
// FUNCTION: STBC 0x00583a80 _$E316
// FUNCTION: STBC 0x00583a90 _$E321
// FUNCTION: STBC 0x00583aa0 _$E320
// FUNCTION: STBC 0x00583ab0 _$E327
// FUNCTION: STBC 0x00583ac0 _$E326
// FUNCTION: STBC 0x00583ad0 _$E332
// FUNCTION: STBC 0x00583ae0 _$E331
// FUNCTION: STBC 0x00583af0 _$E337
// FUNCTION: STBC 0x00583b00 _$E336
// FUNCTION: STBC 0x00583b10 _$E341
// FUNCTION: STBC 0x00583b20 _$E340
// FUNCTION: STBC 0x00583b30 _$E346
// FUNCTION: STBC 0x00583b40 _$E345
// FUNCTION: STBC 0x00583b50 _$E350
// FUNCTION: STBC 0x00583b60 _$E349
// FUNCTION: STBC 0x00583b70 _$E354
// FUNCTION: STBC 0x00583b80 _$E353
// FUNCTION: STBC 0x00583b90 _$E359
// FUNCTION: STBC 0x00583ba0 _$E358
// FUNCTION: STBC 0x00583bb0 _$E363
// FUNCTION: STBC 0x00583bc0 _$E362
// FUNCTION: STBC 0x00583bd0 _$E368
// FUNCTION: STBC 0x00583be0 _$E367
// FUNCTION: STBC 0x00583bf0 _$E372
// FUNCTION: STBC 0x00583c00 _$E371
// FUNCTION: STBC 0x00583c10 _$E376
// FUNCTION: STBC 0x00583c20 _$E375
// FUNCTION: STBC 0x00583c30 _$E381
// FUNCTION: STBC 0x00583c40 _$E380
// FUNCTION: STBC 0x00583c50 _$E386
// FUNCTION: STBC 0x00583c60 _$E385
// FUNCTION: STBC 0x00583c70 _$E390
// FUNCTION: STBC 0x00583c80 _$E389
// FUNCTION: STBC 0x00583c90 _$E394
// FUNCTION: STBC 0x00583ca0 _$E393
// FUNCTION: STBC 0x00583cb0 _$E398
// FUNCTION: STBC 0x00583cc0 _$E397
// FUNCTION: STBC 0x00583cd0 _$E402
// FUNCTION: STBC 0x00583ce0 _$E401
// FUNCTION: STBC 0x00583cf0 _$E406
// FUNCTION: STBC 0x00583d00 _$E405
// FUNCTION: STBC 0x00583d10 _$E410
// FUNCTION: STBC 0x00583d20 _$E409
// FUNCTION: STBC 0x00583d30 _$E414
// FUNCTION: STBC 0x00583d40 _$E413
// FUNCTION: STBC 0x00583d50 _$E418
// FUNCTION: STBC 0x00583d60 _$E417
// FUNCTION: STBC 0x00583d70 _$E423
// FUNCTION: STBC 0x00583d80 _$E422
// FUNCTION: STBC 0x00583d90 _$E427
// FUNCTION: STBC 0x00583da0 _$E426
// FUNCTION: STBC 0x00583db0 _$E432
// FUNCTION: STBC 0x00583dc0 _$E431
// FUNCTION: STBC 0x00583dd0 _$E437
// FUNCTION: STBC 0x00583de0 _$E436
// FUNCTION: STBC 0x00583df0 _$E441
// FUNCTION: STBC 0x00583e00 _$E440
// FUNCTION: STBC 0x00583e10 _$E446
// FUNCTION: STBC 0x00583e20 _$E445
// FUNCTION: STBC 0x00583e30 _$E450
// FUNCTION: STBC 0x00583e40 _$E449

/*
================
Weapon::Cast

The object as a Weapon; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00583200
Weapon *Weapon::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_WEAPON ) ) {
		return (Weapon *)object;
	}
	return NULL;
}

/*
================
Weapon::GetProperty
================
*/
// FUNCTION: STBC 0x00583230
WeaponProperty *Weapon::GetProperty( void ) {
	return (WeaponProperty *)property;
}

/*
================
Weapon::IsMemberOfGroup
================
*/
// FUNCTION: STBC 0x00583240
bool Weapon::IsMemberOfGroup( int group ) {
	return GetProperty()->IsMemberOfGroup( group );
}

/*
================
Weapon::GetDamageRadiusFactor
================
*/
// FUNCTION: STBC 0x00583260
float Weapon::GetDamageRadiusFactor( void ) {
	return GetProperty()->GetDamageRadiusFactor();
}

/*
================
Weapon::IsDumbFire
================
*/
// FUNCTION: STBC 0x00583270
bool Weapon::IsDumbFire( void ) {
	return GetProperty()->IsDumbfire();
}

/*
================
Weapon::Weapon

Not firing and without a target.
================
*/
// FUNCTION: STBC 0x00583280
Weapon::Weapon( long id ) : ShipSubsystem( id ) {
	firing = false;
	timeSinceFiringCheck = fmod( NiUnitRandom(), FIRING_INTERVAL );
}

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x005831b0 _$E456
// FUNCTION: STBC 0x005831c0 _$E452
// FUNCTION: STBC 0x005831d0 _$E455
// FUNCTION: STBC 0x005831e0 _$E453
// DATA: STBC 0x0098d1d0
TGEventHandlerTable Weapon::classHandlers;

// DATA: STBC 0x00893830
const float Weapon::FIRING_INTERVAL = 0.33f;

/*
================
Weapon::GetObjType
================
*/
// FUNCTION: STBC 0x005832f0
int Weapon::GetObjType( void ) {
	return CT_WEAPON;
}

/*
================
Weapon::GetClassName
================
*/
// FUNCTION: STBC 0x00583350
char *Weapon::GetClassName( void ) {
	return "Weapon";
}

/*
================
Weapon::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00583360
char *Weapon::GetSwigTypeName( void ) {
	return "_p_Weapon";
}

/*
================
Weapon::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00583370
char *Weapon::GetPythonClassName( void ) {
	return "WeaponPtr";
}

/*
================
Weapon::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00583380
TGEventHandlerTable *Weapon::GetClassHandlers( void ) {
	return &classHandlers;
}
/*
================
Weapon::CalculateWeaponAppeal

A plain weapon has no appeal.
================
*/
// FUNCTION: STBC 0x00583390
float Weapon::CalculateWeaponAppeal( void ) {
	return 0.0f;
}

/*
================
Weapon::~Weapon
================
*/
// FUNCTION: STBC 0x005833d0
// FUNCTION: STBC 0x005833a0 ??_GWeapon@@UAEPAXI@Z
Weapon::~Weapon( void ) {
}

/*
================
Weapon::Update
================
*/
// FUNCTION: STBC 0x005833e0
void Weapon::Update( float deltaTime ) {
	ShipSubsystem::Update( deltaTime );
}

/*
================
Weapon::StopFiring
================
*/
// FUNCTION: STBC 0x005833f0
void Weapon::StopFiring( void ) {
	target.targetID = 0;
}

/*
================
Weapon::Serialize
================
*/
// FUNCTION: STBC 0x00583400
bool Weapon::Serialize( TGStream *stream ) {
	if ( !ShipSubsystem::Serialize( stream ) ) {
		return false;
	}

	stream->WriteFloat( timeSinceFiringCheck );
	target.Serialize( stream );
	return true;
}

/*
================
Weapon::UnSerialize

A loaded weapon is not firing.
================
*/
// FUNCTION: STBC 0x00583440
bool Weapon::UnSerialize( TGStream *stream ) {
	if ( !ShipSubsystem::UnSerialize( stream ) ) {
		return false;
	}

	firing = false;
	timeSinceFiringCheck = stream->ReadFloat();
	target.UnSerialize( stream );
	return true;
}
