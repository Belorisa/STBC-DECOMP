/*
===============================================================================

	Weapon.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "Weapon.h"
#include "WeaponProperty.h"

#include <math.h>
#include <stdlib.h>

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00583a00 _$E563
// FUNCTION: STBC 0x00583a20 _$E562

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00583480 _$E36
// FUNCTION: STBC 0x00583490 _$E33
// FUNCTION: STBC 0x005834a0 _$E35
// FUNCTION: STBC 0x005834b0 _$E34
// FUNCTION: STBC 0x005834c0 _$E42
// FUNCTION: STBC 0x005834d0 _$E39
// FUNCTION: STBC 0x005834e0 _$E41
// FUNCTION: STBC 0x005834f0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00583500 _$E87
// FUNCTION: STBC 0x00583510 _$E86
// FUNCTION: STBC 0x00583520 _$E91
// FUNCTION: STBC 0x00583530 _$E90
// FUNCTION: STBC 0x00583540 _$E111
// FUNCTION: STBC 0x00583550 _$E110
// FUNCTION: STBC 0x00583560 _$E115
// FUNCTION: STBC 0x00583570 _$E114
// FUNCTION: STBC 0x00583580 _$E119
// FUNCTION: STBC 0x00583590 _$E118
// FUNCTION: STBC 0x005835a0 _$E123
// FUNCTION: STBC 0x005835b0 _$E122
// FUNCTION: STBC 0x005835c0 _$E129
// FUNCTION: STBC 0x005835d0 _$E128
// FUNCTION: STBC 0x005835e0 _$E140
// FUNCTION: STBC 0x005835f0 _$E139
// FUNCTION: STBC 0x00583600 _$E154
// FUNCTION: STBC 0x00583610 _$E153
// FUNCTION: STBC 0x00583620 _$E159
// FUNCTION: STBC 0x00583630 _$E158
// FUNCTION: STBC 0x00583640 _$E168
// FUNCTION: STBC 0x00583650 _$E167
// FUNCTION: STBC 0x00583660 _$E172
// FUNCTION: STBC 0x00583670 _$E171
// FUNCTION: STBC 0x00583680 _$E179
// FUNCTION: STBC 0x00583690 _$E178
// FUNCTION: STBC 0x005836a0 _$E186
// FUNCTION: STBC 0x005836b0 _$E185
// FUNCTION: STBC 0x005836c0 _$E196
// FUNCTION: STBC 0x005836d0 _$E195
// FUNCTION: STBC 0x005836e0 _$E200
// FUNCTION: STBC 0x005836f0 _$E199
// FUNCTION: STBC 0x00583700 _$E205
// FUNCTION: STBC 0x00583710 _$E204
// FUNCTION: STBC 0x00583720 _$E210
// FUNCTION: STBC 0x00583730 _$E209
// FUNCTION: STBC 0x00583740 _$E219
// FUNCTION: STBC 0x00583750 _$E218
// FUNCTION: STBC 0x00583760 _$E223
// FUNCTION: STBC 0x00583770 _$E222
// FUNCTION: STBC 0x00583780 _$E230
// FUNCTION: STBC 0x00583790 _$E229
// FUNCTION: STBC 0x005837a0 _$E234
// FUNCTION: STBC 0x005837b0 _$E233
// FUNCTION: STBC 0x005837c0 _$E240
// FUNCTION: STBC 0x005837d0 _$E239
// FUNCTION: STBC 0x005837e0 _$E244
// FUNCTION: STBC 0x005837f0 _$E243
// FUNCTION: STBC 0x00583800 _$E248
// FUNCTION: STBC 0x00583810 _$E247
// FUNCTION: STBC 0x00583820 _$E252
// FUNCTION: STBC 0x00583830 _$E251
// FUNCTION: STBC 0x00583840 _$E256
// FUNCTION: STBC 0x00583850 _$E255
// FUNCTION: STBC 0x00583860 _$E260
// FUNCTION: STBC 0x00583870 _$E259
// FUNCTION: STBC 0x00583880 _$E264
// FUNCTION: STBC 0x00583890 _$E263
// FUNCTION: STBC 0x005838a0 _$E268
// FUNCTION: STBC 0x005838b0 _$E267
// FUNCTION: STBC 0x005838c0 _$E272
// FUNCTION: STBC 0x005838d0 _$E271
// FUNCTION: STBC 0x005838e0 _$E276
// FUNCTION: STBC 0x005838f0 _$E275
// FUNCTION: STBC 0x00583900 _$E281
// FUNCTION: STBC 0x00583910 _$E280
// FUNCTION: STBC 0x00583920 _$E286
// FUNCTION: STBC 0x00583930 _$E285
// FUNCTION: STBC 0x00583940 _$E290
// FUNCTION: STBC 0x00583950 _$E289
// FUNCTION: STBC 0x00583960 _$E295
// FUNCTION: STBC 0x00583970 _$E294
// FUNCTION: STBC 0x00583980 _$E299
// FUNCTION: STBC 0x00583990 _$E298
// FUNCTION: STBC 0x005839a0 _$E303
// FUNCTION: STBC 0x005839b0 _$E302
// FUNCTION: STBC 0x005839c0 _$E307
// FUNCTION: STBC 0x005839d0 _$E306
// FUNCTION: STBC 0x005839e0 _$E311
// FUNCTION: STBC 0x005839f0 _$E310
// FUNCTION: STBC 0x00583a30 _$E316
// FUNCTION: STBC 0x00583a40 _$E315
// FUNCTION: STBC 0x00583a50 _$E320
// FUNCTION: STBC 0x00583a60 _$E319
// FUNCTION: STBC 0x00583a70 _$E324
// FUNCTION: STBC 0x00583a80 _$E323
// FUNCTION: STBC 0x00583a90 _$E328
// FUNCTION: STBC 0x00583aa0 _$E327
// FUNCTION: STBC 0x00583ab0 _$E334
// FUNCTION: STBC 0x00583ac0 _$E333
// FUNCTION: STBC 0x00583ad0 _$E339
// FUNCTION: STBC 0x00583ae0 _$E338
// FUNCTION: STBC 0x00583af0 _$E344
// FUNCTION: STBC 0x00583b00 _$E343
// FUNCTION: STBC 0x00583b10 _$E348
// FUNCTION: STBC 0x00583b20 _$E347
// FUNCTION: STBC 0x00583b30 _$E353
// FUNCTION: STBC 0x00583b40 _$E352
// FUNCTION: STBC 0x00583b50 _$E357
// FUNCTION: STBC 0x00583b60 _$E356
// FUNCTION: STBC 0x00583b70 _$E361
// FUNCTION: STBC 0x00583b80 _$E360
// FUNCTION: STBC 0x00583b90 _$E366
// FUNCTION: STBC 0x00583ba0 _$E365
// FUNCTION: STBC 0x00583bb0 _$E370
// FUNCTION: STBC 0x00583bc0 _$E369
// FUNCTION: STBC 0x00583bd0 _$E375
// FUNCTION: STBC 0x00583be0 _$E374
// FUNCTION: STBC 0x00583bf0 _$E379
// FUNCTION: STBC 0x00583c00 _$E378
// FUNCTION: STBC 0x00583c10 _$E383
// FUNCTION: STBC 0x00583c20 _$E382
// FUNCTION: STBC 0x00583c30 _$E388
// FUNCTION: STBC 0x00583c40 _$E387
// FUNCTION: STBC 0x00583c50 _$E393
// FUNCTION: STBC 0x00583c60 _$E392
// FUNCTION: STBC 0x00583c70 _$E397
// FUNCTION: STBC 0x00583c80 _$E396
// FUNCTION: STBC 0x00583c90 _$E401
// FUNCTION: STBC 0x00583ca0 _$E400
// FUNCTION: STBC 0x00583cb0 _$E406
// FUNCTION: STBC 0x00583cc0 _$E405
// FUNCTION: STBC 0x00583cd0 _$E410
// FUNCTION: STBC 0x00583ce0 _$E409
// FUNCTION: STBC 0x00583cf0 _$E414
// FUNCTION: STBC 0x00583d00 _$E413
// FUNCTION: STBC 0x00583d10 _$E418
// FUNCTION: STBC 0x00583d20 _$E417
// FUNCTION: STBC 0x00583d30 _$E422
// FUNCTION: STBC 0x00583d40 _$E421
// FUNCTION: STBC 0x00583d50 _$E431
// FUNCTION: STBC 0x00583d60 _$E430
// FUNCTION: STBC 0x00583d70 _$E436
// FUNCTION: STBC 0x00583d80 _$E435
// FUNCTION: STBC 0x00583d90 _$E440
// FUNCTION: STBC 0x00583da0 _$E439
// FUNCTION: STBC 0x00583db0 _$E445
// FUNCTION: STBC 0x00583dc0 _$E444
// FUNCTION: STBC 0x00583dd0 _$E450
// FUNCTION: STBC 0x00583de0 _$E449
// FUNCTION: STBC 0x00583df0 _$E520
// FUNCTION: STBC 0x00583e00 _$E519
// FUNCTION: STBC 0x00583e10 _$E525
// FUNCTION: STBC 0x00583e20 _$E524
// FUNCTION: STBC 0x00583e30 _$E529
// FUNCTION: STBC 0x00583e40 _$E528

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
// FUNCTION: STBC 0x005831b0 _$E552
// FUNCTION: STBC 0x005831c0 _$E548
// FUNCTION: STBC 0x005831d0 _$E551
// FUNCTION: STBC 0x005831e0 _$E549
// DATA: STBC 0x0098d1d0
TGEventHandlerTable Weapon::classHandlers;

// DATA: STBC 0x00893830
const float Weapon::FIRING_INTERVAL = 0.33f;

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
