/*
===============================================================================

	HullProperty.cpp

===============================================================================
*/

#include <iostream>

#include "HullProperty.h"
#include "TGStream.h"
#include "TGModelProperty.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00682560 _$E32
// FUNCTION: STBC 0x00682570 _$E29
// FUNCTION: STBC 0x00682580 _$E31
// FUNCTION: STBC 0x00682590 _$E30
// FUNCTION: STBC 0x006825a0 _$E38
// FUNCTION: STBC 0x006825b0 _$E35
// FUNCTION: STBC 0x006825c0 _$E37
// FUNCTION: STBC 0x006825d0 _$E36
// FUNCTION: STBC 0x006829c0 _$E449
// FUNCTION: STBC 0x006829e0 _$E448

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006825e0 _$E88
// FUNCTION: STBC 0x006825f0 _$E87
// FUNCTION: STBC 0x00682600 _$E92
// FUNCTION: STBC 0x00682610 _$E91
// FUNCTION: STBC 0x00682620 _$E96
// FUNCTION: STBC 0x00682630 _$E95
// FUNCTION: STBC 0x00682640 _$E100
// FUNCTION: STBC 0x00682650 _$E99
// FUNCTION: STBC 0x00682660 _$E104
// FUNCTION: STBC 0x00682670 _$E103
// FUNCTION: STBC 0x00682680 _$E108
// FUNCTION: STBC 0x00682690 _$E107
// FUNCTION: STBC 0x006826a0 _$E125
// FUNCTION: STBC 0x006826b0 _$E124
// FUNCTION: STBC 0x006826c0 _$E132
// FUNCTION: STBC 0x006826d0 _$E131
// FUNCTION: STBC 0x006826e0 _$E145
// FUNCTION: STBC 0x006826f0 _$E144
// FUNCTION: STBC 0x00682700 _$E150
// FUNCTION: STBC 0x00682710 _$E149
// FUNCTION: STBC 0x00682720 _$E157
// FUNCTION: STBC 0x00682730 _$E156
// FUNCTION: STBC 0x00682740 _$E161
// FUNCTION: STBC 0x00682750 _$E160
// FUNCTION: STBC 0x00682760 _$E165
// FUNCTION: STBC 0x00682770 _$E164
// FUNCTION: STBC 0x00682780 _$E172
// FUNCTION: STBC 0x00682790 _$E171
// FUNCTION: STBC 0x006827a0 _$E182
// FUNCTION: STBC 0x006827b0 _$E181
// FUNCTION: STBC 0x006827c0 _$E186
// FUNCTION: STBC 0x006827d0 _$E185
// FUNCTION: STBC 0x006827e0 _$E191
// FUNCTION: STBC 0x006827f0 _$E190
// FUNCTION: STBC 0x00682800 _$E200
// FUNCTION: STBC 0x00682810 _$E199
// FUNCTION: STBC 0x00682820 _$E204
// FUNCTION: STBC 0x00682830 _$E203
// FUNCTION: STBC 0x00682840 _$E208
// FUNCTION: STBC 0x00682850 _$E207
// FUNCTION: STBC 0x00682860 _$E215
// FUNCTION: STBC 0x00682870 _$E214
// FUNCTION: STBC 0x00682880 _$E219
// FUNCTION: STBC 0x00682890 _$E218
// FUNCTION: STBC 0x006828a0 _$E225
// FUNCTION: STBC 0x006828b0 _$E224
// FUNCTION: STBC 0x006828c0 _$E229
// FUNCTION: STBC 0x006828d0 _$E228
// FUNCTION: STBC 0x006828e0 _$E233
// FUNCTION: STBC 0x006828f0 _$E232
// FUNCTION: STBC 0x00682900 _$E237
// FUNCTION: STBC 0x00682910 _$E236
// FUNCTION: STBC 0x00682920 _$E241
// FUNCTION: STBC 0x00682930 _$E240
// FUNCTION: STBC 0x00682940 _$E245
// FUNCTION: STBC 0x00682950 _$E244
// FUNCTION: STBC 0x00682960 _$E249
// FUNCTION: STBC 0x00682970 _$E248
// FUNCTION: STBC 0x00682980 _$E253
// FUNCTION: STBC 0x00682990 _$E252
// FUNCTION: STBC 0x006829a0 _$E257
// FUNCTION: STBC 0x006829b0 _$E256
// FUNCTION: STBC 0x006829f0 _$E261
// FUNCTION: STBC 0x00682a00 _$E260
// FUNCTION: STBC 0x00682a10 _$E265
// FUNCTION: STBC 0x00682a20 _$E264
// FUNCTION: STBC 0x00682a30 _$E270
// FUNCTION: STBC 0x00682a40 _$E269
// FUNCTION: STBC 0x00682a50 _$E274
// FUNCTION: STBC 0x00682a60 _$E273
// FUNCTION: STBC 0x00682a70 _$E279
// FUNCTION: STBC 0x00682a80 _$E278
// FUNCTION: STBC 0x00682a90 _$E283
// FUNCTION: STBC 0x00682aa0 _$E282
// FUNCTION: STBC 0x00682ab0 _$E287
// FUNCTION: STBC 0x00682ac0 _$E286
// FUNCTION: STBC 0x00682ad0 _$E291
// FUNCTION: STBC 0x00682ae0 _$E290
// FUNCTION: STBC 0x00682af0 _$E295
// FUNCTION: STBC 0x00682b00 _$E294
// FUNCTION: STBC 0x00682b10 _$E300
// FUNCTION: STBC 0x00682b20 _$E299
// FUNCTION: STBC 0x00682b30 _$E304
// FUNCTION: STBC 0x00682b40 _$E303
// FUNCTION: STBC 0x00682b50 _$E308
// FUNCTION: STBC 0x00682b60 _$E307
// FUNCTION: STBC 0x00682b70 _$E312
// FUNCTION: STBC 0x00682b80 _$E311
// FUNCTION: STBC 0x00682b90 _$E318
// FUNCTION: STBC 0x00682ba0 _$E317
// FUNCTION: STBC 0x00682bb0 _$E323
// FUNCTION: STBC 0x00682bc0 _$E322
// FUNCTION: STBC 0x00682bd0 _$E328
// FUNCTION: STBC 0x00682be0 _$E327
// FUNCTION: STBC 0x00682bf0 _$E332
// FUNCTION: STBC 0x00682c00 _$E331
// FUNCTION: STBC 0x00682c10 _$E337
// FUNCTION: STBC 0x00682c20 _$E336
// FUNCTION: STBC 0x00682c30 _$E341
// FUNCTION: STBC 0x00682c40 _$E340
// FUNCTION: STBC 0x00682c50 _$E345
// FUNCTION: STBC 0x00682c60 _$E344
// FUNCTION: STBC 0x00682c70 _$E350
// FUNCTION: STBC 0x00682c80 _$E349
// FUNCTION: STBC 0x00682c90 _$E354
// FUNCTION: STBC 0x00682ca0 _$E353
// FUNCTION: STBC 0x00682cb0 _$E359
// FUNCTION: STBC 0x00682cc0 _$E358
// FUNCTION: STBC 0x00682cd0 _$E363
// FUNCTION: STBC 0x00682ce0 _$E362
// FUNCTION: STBC 0x00682cf0 _$E367
// FUNCTION: STBC 0x00682d00 _$E366
// FUNCTION: STBC 0x00682d10 _$E372
// FUNCTION: STBC 0x00682d20 _$E371
// FUNCTION: STBC 0x00682d30 _$E377
// FUNCTION: STBC 0x00682d40 _$E376
// FUNCTION: STBC 0x00682d50 _$E381
// FUNCTION: STBC 0x00682d60 _$E380
// FUNCTION: STBC 0x00682d70 _$E385
// FUNCTION: STBC 0x00682d80 _$E384
// FUNCTION: STBC 0x00682d90 _$E389
// FUNCTION: STBC 0x00682da0 _$E388
// FUNCTION: STBC 0x00682db0 _$E393
// FUNCTION: STBC 0x00682dc0 _$E392
// FUNCTION: STBC 0x00682dd0 _$E397
// FUNCTION: STBC 0x00682de0 _$E396
// FUNCTION: STBC 0x00682df0 _$E401
// FUNCTION: STBC 0x00682e00 _$E400
// FUNCTION: STBC 0x00682e10 _$E405
// FUNCTION: STBC 0x00682e20 _$E404
// FUNCTION: STBC 0x00682e30 _$E409
// FUNCTION: STBC 0x00682e40 _$E408
// FUNCTION: STBC 0x00682e50 _$E414
// FUNCTION: STBC 0x00682e60 _$E413
// FUNCTION: STBC 0x00682e70 _$E418
// FUNCTION: STBC 0x00682e80 _$E417
// FUNCTION: STBC 0x00682e90 _$E423
// FUNCTION: STBC 0x00682ea0 _$E422
// FUNCTION: STBC 0x00682eb0 _$E428
// FUNCTION: STBC 0x00682ec0 _$E427
// FUNCTION: STBC 0x00682ed0 _$E432
// FUNCTION: STBC 0x00682ee0 _$E431
// FUNCTION: STBC 0x00682ef0 _$E437
// FUNCTION: STBC 0x00682f00 _$E436
// FUNCTION: STBC 0x00682f10 _$E441
// FUNCTION: STBC 0x00682f20 _$E440

/*
================
HullProperty::Cast

The property as a HullProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00682f30 ?Cast@HullProperty@@SAPAV1@PAVTGModelProperty@@@Z
HullProperty *HullProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_HULL_PROPERTY ) ) {
		return (HullProperty *)property;
	}
	return NULL;
}

/*
================
HullProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00682f60
HullProperty *HullProperty::Create( char *name ) {
	HullProperty *property = new HullProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
HullProperty::HullProperty
================
*/
// FUNCTION: STBC 0x00682fb0
HullProperty::HullProperty( long id ) : SubsystemProperty( id ) {
}

/*
================
HullProperty::WriteScript

Writes "<variable> = App.HullProperty_Create("<name>")", the variable being the
name without its spaces, then the lines of WriteInit.
================
*/
// FUNCTION: STBC 0x00683050
void HullProperty::WriteScript( TGStream *stream ) {
	char *propertyName = name.GetCString();
	TGString variable( propertyName );
	int space;
	while ( ( space = variable.FindC( " " ) ) != -1 ) {
		variable.Remove( space, 1 );
	}
	char *variableName = variable.GetCString();

	stream->WriteCLine( variableName );
	stream->WriteCLine( " = App.HullProperty_Create(" );
	stream->WriteCLine( "\"" );
	stream->WriteCLine( propertyName );
	stream->WriteCLine( "\")\n\n" );
	WriteInit( stream, variableName );

	delete[] variableName;
	delete[] propertyName;
}

/*
================
HullProperty::~HullProperty
================
*/
// FUNCTION: STBC 0x00683180
HullProperty::~HullProperty( void ) {
}

/*
================
HullProperty::Copy
================
*/
// FUNCTION: STBC 0x00683190
bool HullProperty::Copy( TGModelProperty *property ) {
	HullProperty *hull = Cast( property );
	return SubsystemProperty::Copy( property );
}

/*
================
HullProperty::ShowDisplayModel
================
*/
// FUNCTION: STBC 0x006831b0
void HullProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	SubsystemProperty::ShowDisplayModel( show, viewer, parent );
}

/*
================
HullProperty::WriteInit
================
*/
// FUNCTION: STBC 0x006831d0
void HullProperty::WriteInit( TGStream *stream, char *variableName ) {
	SubsystemProperty::WriteInit( stream, variableName );
}
