/*
===============================================================================

	CloakingSubsystemProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "CloakingSubsystemProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006805d0 _$E36
// FUNCTION: STBC 0x006805e0 _$E33
// FUNCTION: STBC 0x006805f0 _$E35
// FUNCTION: STBC 0x00680600 _$E34
// FUNCTION: STBC 0x00680610 _$E42
// FUNCTION: STBC 0x00680620 _$E39
// FUNCTION: STBC 0x00680630 _$E41
// FUNCTION: STBC 0x00680640 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00680650 _$E87
// FUNCTION: STBC 0x00680660 _$E86
// FUNCTION: STBC 0x00680670 _$E91
// FUNCTION: STBC 0x00680680 _$E90
// FUNCTION: STBC 0x00680690 _$E111
// FUNCTION: STBC 0x006806a0 _$E110
// FUNCTION: STBC 0x006806b0 _$E115
// FUNCTION: STBC 0x006806c0 _$E114
// FUNCTION: STBC 0x006806d0 _$E119
// FUNCTION: STBC 0x006806e0 _$E118
// FUNCTION: STBC 0x006806f0 _$E123
// FUNCTION: STBC 0x00680700 _$E122
// FUNCTION: STBC 0x00680710 _$E129
// FUNCTION: STBC 0x00680720 _$E128
// FUNCTION: STBC 0x00680730 _$E140
// FUNCTION: STBC 0x00680740 _$E139
// FUNCTION: STBC 0x00680750 _$E154
// FUNCTION: STBC 0x00680760 _$E153
// FUNCTION: STBC 0x00680770 _$E159
// FUNCTION: STBC 0x00680780 _$E158
// FUNCTION: STBC 0x00680790 _$E168
// FUNCTION: STBC 0x006807a0 _$E167
// FUNCTION: STBC 0x006807b0 _$E172
// FUNCTION: STBC 0x006807c0 _$E171
// FUNCTION: STBC 0x006807d0 _$E179
// FUNCTION: STBC 0x006807e0 _$E178
// FUNCTION: STBC 0x006807f0 _$E186
// FUNCTION: STBC 0x00680800 _$E185
// FUNCTION: STBC 0x00680810 _$E196
// FUNCTION: STBC 0x00680820 _$E195
// FUNCTION: STBC 0x00680830 _$E200
// FUNCTION: STBC 0x00680840 _$E199
// FUNCTION: STBC 0x00680850 _$E205
// FUNCTION: STBC 0x00680860 _$E204
// FUNCTION: STBC 0x00680870 _$E210
// FUNCTION: STBC 0x00680880 _$E209
// FUNCTION: STBC 0x00680890 _$E219
// FUNCTION: STBC 0x006808a0 _$E218
// FUNCTION: STBC 0x006808b0 _$E223
// FUNCTION: STBC 0x006808c0 _$E222
// FUNCTION: STBC 0x006808d0 _$E230
// FUNCTION: STBC 0x006808e0 _$E229
// FUNCTION: STBC 0x006808f0 _$E234
// FUNCTION: STBC 0x00680900 _$E233
// FUNCTION: STBC 0x00680910 _$E240
// FUNCTION: STBC 0x00680920 _$E239
// FUNCTION: STBC 0x00680930 _$E244
// FUNCTION: STBC 0x00680940 _$E243
// FUNCTION: STBC 0x00680950 _$E248
// FUNCTION: STBC 0x00680960 _$E247
// FUNCTION: STBC 0x00680970 _$E252
// FUNCTION: STBC 0x00680980 _$E251
// FUNCTION: STBC 0x00680990 _$E256
// FUNCTION: STBC 0x006809a0 _$E255
// FUNCTION: STBC 0x006809b0 _$E260
// FUNCTION: STBC 0x006809c0 _$E259
// FUNCTION: STBC 0x006809d0 _$E264
// FUNCTION: STBC 0x006809e0 _$E263
// FUNCTION: STBC 0x006809f0 _$E268
// FUNCTION: STBC 0x00680a00 _$E267
// FUNCTION: STBC 0x00680a10 _$E272
// FUNCTION: STBC 0x00680a20 _$E271
// FUNCTION: STBC 0x00680a30 _$E276
// FUNCTION: STBC 0x00680a40 _$E275
// FUNCTION: STBC 0x00680a80 _$E281
// FUNCTION: STBC 0x00680a90 _$E280
// FUNCTION: STBC 0x00680aa0 _$E286
// FUNCTION: STBC 0x00680ab0 _$E285
// FUNCTION: STBC 0x00680ac0 _$E290
// FUNCTION: STBC 0x00680ad0 _$E289
// FUNCTION: STBC 0x00680ae0 _$E295
// FUNCTION: STBC 0x00680af0 _$E294
// FUNCTION: STBC 0x00680b00 _$E299
// FUNCTION: STBC 0x00680b10 _$E298
// FUNCTION: STBC 0x00680b20 _$E303
// FUNCTION: STBC 0x00680b30 _$E302
// FUNCTION: STBC 0x00680b40 _$E307
// FUNCTION: STBC 0x00680b50 _$E306
// FUNCTION: STBC 0x00680b60 _$E311
// FUNCTION: STBC 0x00680b70 _$E310
// FUNCTION: STBC 0x00680b80 _$E316
// FUNCTION: STBC 0x00680b90 _$E315
// FUNCTION: STBC 0x00680ba0 _$E320
// FUNCTION: STBC 0x00680bb0 _$E319
// FUNCTION: STBC 0x00680bc0 _$E324
// FUNCTION: STBC 0x00680bd0 _$E323
// FUNCTION: STBC 0x00680be0 _$E328
// FUNCTION: STBC 0x00680bf0 _$E327
// FUNCTION: STBC 0x00680c00 _$E334
// FUNCTION: STBC 0x00680c10 _$E333
// FUNCTION: STBC 0x00680c20 _$E339
// FUNCTION: STBC 0x00680c30 _$E338
// FUNCTION: STBC 0x00680c40 _$E344
// FUNCTION: STBC 0x00680c50 _$E343
// FUNCTION: STBC 0x00680c60 _$E348
// FUNCTION: STBC 0x00680c70 _$E347
// FUNCTION: STBC 0x00680c80 _$E353
// FUNCTION: STBC 0x00680c90 _$E352
// FUNCTION: STBC 0x00680ca0 _$E357
// FUNCTION: STBC 0x00680cb0 _$E356
// FUNCTION: STBC 0x00680cc0 _$E361
// FUNCTION: STBC 0x00680cd0 _$E360
// FUNCTION: STBC 0x00680ce0 _$E366
// FUNCTION: STBC 0x00680cf0 _$E365
// FUNCTION: STBC 0x00680d00 _$E370
// FUNCTION: STBC 0x00680d10 _$E369
// FUNCTION: STBC 0x00680d20 _$E375
// FUNCTION: STBC 0x00680d30 _$E374
// FUNCTION: STBC 0x00680d40 _$E379
// FUNCTION: STBC 0x00680d50 _$E378
// FUNCTION: STBC 0x00680d60 _$E383
// FUNCTION: STBC 0x00680d70 _$E382
// FUNCTION: STBC 0x00680d80 _$E388
// FUNCTION: STBC 0x00680d90 _$E387
// FUNCTION: STBC 0x00680da0 _$E393
// FUNCTION: STBC 0x00680db0 _$E392
// FUNCTION: STBC 0x00680dc0 _$E397
// FUNCTION: STBC 0x00680dd0 _$E396
// FUNCTION: STBC 0x00680de0 _$E401
// FUNCTION: STBC 0x00680df0 _$E400
// FUNCTION: STBC 0x00680e00 _$E406
// FUNCTION: STBC 0x00680e10 _$E405
// FUNCTION: STBC 0x00680e20 _$E410
// FUNCTION: STBC 0x00680e30 _$E409
// FUNCTION: STBC 0x00680e40 _$E414
// FUNCTION: STBC 0x00680e50 _$E413
// FUNCTION: STBC 0x00680e60 _$E418
// FUNCTION: STBC 0x00680e70 _$E417
// FUNCTION: STBC 0x00680e80 _$E422
// FUNCTION: STBC 0x00680e90 _$E421
// FUNCTION: STBC 0x00680ea0 _$E431
// FUNCTION: STBC 0x00680eb0 _$E430
// FUNCTION: STBC 0x00680ec0 _$E436
// FUNCTION: STBC 0x00680ed0 _$E435
// FUNCTION: STBC 0x00680ee0 _$E440
// FUNCTION: STBC 0x00680ef0 _$E439
// FUNCTION: STBC 0x00680f00 _$E445
// FUNCTION: STBC 0x00680f10 _$E444
// FUNCTION: STBC 0x00680f20 _$E450
// FUNCTION: STBC 0x00680f30 _$E449
// FUNCTION: STBC 0x00680f40 _$E520
// FUNCTION: STBC 0x00680f50 _$E519
// FUNCTION: STBC 0x00680f60 _$E525
// FUNCTION: STBC 0x00680f70 _$E524
// FUNCTION: STBC 0x00680f80 _$E529
// FUNCTION: STBC 0x00680f90 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00680a50 _$E552
// FUNCTION: STBC 0x00680a70 _$E551

/*
================
CloakingSubsystemProperty::Cast

The property as a CloakingSubsystemProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00680270 ?Cast@CloakingSubsystemProperty@@SAPAV1@PAVTGModelProperty@@@Z
CloakingSubsystemProperty *CloakingSubsystemProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_CLOAKING_SUBSYSTEM_PROPERTY ) ) {
		return (CloakingSubsystemProperty *)property;
	}
	return NULL;
}

/*
================
CloakingSubsystemProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x006802a0
CloakingSubsystemProperty *CloakingSubsystemProperty::Create( char *name ) {
	CloakingSubsystemProperty *property = new CloakingSubsystemProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
CloakingSubsystemProperty::CloakingSubsystemProperty
================
*/
// FUNCTION: STBC 0x006802f0
CloakingSubsystemProperty::CloakingSubsystemProperty( long id ) : PoweredSubsystemProperty( id ) {
	cloakStrength = 0.0f;
}

/*
================
CloakingSubsystemProperty::~CloakingSubsystemProperty
================
*/
// FUNCTION: STBC 0x006804c0
CloakingSubsystemProperty::~CloakingSubsystemProperty( void ) {
}

/*
================
CloakingSubsystemProperty::Copy
================
*/
// FUNCTION: STBC 0x006804d0
bool CloakingSubsystemProperty::Copy( TGModelProperty *property ) {
	CloakingSubsystemProperty *cloakingSubsystem = Cast( property );
	bool copied = PoweredSubsystemProperty::Copy( property );
	if ( copied == true ) {
		SetCloakStrength( cloakingSubsystem->GetCloakStrength() );
	}
	return copied;
}

/*
================
CloakingSubsystemProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x00680500
void CloakingSubsystemProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	PoweredSubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
CloakingSubsystemProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00680520
void CloakingSubsystemProperty::WriteInit( TGStream *stream, char *variableName ) {
	PoweredSubsystemProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%s.SetCloakStrength(%f)\n", variableName, GetCloakStrength() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
CloakingSubsystemProperty::Serialize
================
*/
// FUNCTION: STBC 0x00680570
bool CloakingSubsystemProperty::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( cloakStrength );
	return true;
}

/*
================
CloakingSubsystemProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x006805a0
bool CloakingSubsystemProperty::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystemProperty::UnSerialize( stream ) ) {
		return false;
	}
	cloakStrength = stream->ReadFloat();
	return true;
}
