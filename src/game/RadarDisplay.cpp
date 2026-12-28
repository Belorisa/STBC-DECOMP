/*
===============================================================================

	RadarDisplay.cpp

===============================================================================
*/

#include <iostream>
#include "RadarDisplay.h"
#include "Game.h"
#include "InterfaceModule.h"
#include "PyEmbed.h"
#include "RadarScope.h"
#include "STColors.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGMouseEvent.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00542da0 _$E494
// FUNCTION: STBC 0x00542dc0 _$E493

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005424e0 _$E80
// FUNCTION: STBC 0x005424f0 _$E79
// FUNCTION: STBC 0x005425c0 _$E84
// FUNCTION: STBC 0x005425d0 _$E83
// FUNCTION: STBC 0x00542660 _$E88
// FUNCTION: STBC 0x00542670 _$E87
// FUNCTION: STBC 0x00542680 _$E92
// FUNCTION: STBC 0x00542690 _$E91
// FUNCTION: STBC 0x005426a0 _$E96
// FUNCTION: STBC 0x005426b0 _$E95
// FUNCTION: STBC 0x005426c0 _$E100
// FUNCTION: STBC 0x005426d0 _$E99
// FUNCTION: STBC 0x005426e0 _$E122
// FUNCTION: STBC 0x005426f0 _$E121
// FUNCTION: STBC 0x00542700 _$E129
// FUNCTION: STBC 0x00542710 _$E128
// FUNCTION: STBC 0x00542720 _$E142
// FUNCTION: STBC 0x00542730 _$E141
// FUNCTION: STBC 0x00542740 _$E147
// FUNCTION: STBC 0x00542750 _$E146
// FUNCTION: STBC 0x00542760 _$E154
// FUNCTION: STBC 0x00542770 _$E153
// FUNCTION: STBC 0x00542780 _$E158
// FUNCTION: STBC 0x00542790 _$E157
// FUNCTION: STBC 0x005427a0 _$E162
// FUNCTION: STBC 0x005427b0 _$E161
// FUNCTION: STBC 0x005427c0 _$E169
// FUNCTION: STBC 0x005427d0 _$E168
// FUNCTION: STBC 0x005427e0 _$E225
// FUNCTION: STBC 0x005427f0 _$E224
// FUNCTION: STBC 0x00542800 _$E229
// FUNCTION: STBC 0x00542810 _$E228
// FUNCTION: STBC 0x00542820 _$E234
// FUNCTION: STBC 0x00542830 _$E233
// FUNCTION: STBC 0x00542840 _$E239
// FUNCTION: STBC 0x00542850 _$E238
// FUNCTION: STBC 0x00542860 _$E243
// FUNCTION: STBC 0x00542870 _$E242
// FUNCTION: STBC 0x00542880 _$E247
// FUNCTION: STBC 0x00542890 _$E246
// FUNCTION: STBC 0x005428a0 _$E254
// FUNCTION: STBC 0x005428b0 _$E253
// FUNCTION: STBC 0x005428c0 _$E258
// FUNCTION: STBC 0x005428d0 _$E257
// FUNCTION: STBC 0x005428e0 _$E264
// FUNCTION: STBC 0x005428f0 _$E263
// FUNCTION: STBC 0x00542900 _$E268
// FUNCTION: STBC 0x00542910 _$E267
// FUNCTION: STBC 0x00542920 _$E272
// FUNCTION: STBC 0x00542930 _$E271
// FUNCTION: STBC 0x00542940 _$E276
// FUNCTION: STBC 0x00542950 _$E275
// FUNCTION: STBC 0x00542960 _$E280
// FUNCTION: STBC 0x00542970 _$E279
// FUNCTION: STBC 0x00542980 _$E284
// FUNCTION: STBC 0x00542990 _$E283
// FUNCTION: STBC 0x005429a0 _$E288
// FUNCTION: STBC 0x005429b0 _$E287
// FUNCTION: STBC 0x005429c0 _$E292
// FUNCTION: STBC 0x005429d0 _$E291
// FUNCTION: STBC 0x005429e0 _$E296
// FUNCTION: STBC 0x005429f0 _$E295
// FUNCTION: STBC 0x00542a00 _$E300
// FUNCTION: STBC 0x00542a10 _$E299
// FUNCTION: STBC 0x00542a20 _$E304
// FUNCTION: STBC 0x00542a30 _$E303
// FUNCTION: STBC 0x00542a40 _$E309
// FUNCTION: STBC 0x00542a50 _$E308
// FUNCTION: STBC 0x00542a60 _$E313
// FUNCTION: STBC 0x00542a70 _$E312
// FUNCTION: STBC 0x00542a80 _$E318
// FUNCTION: STBC 0x00542a90 _$E317
// FUNCTION: STBC 0x00542aa0 _$E322
// FUNCTION: STBC 0x00542ab0 _$E321
// FUNCTION: STBC 0x00542ac0 _$E326
// FUNCTION: STBC 0x00542ad0 _$E325
// FUNCTION: STBC 0x00542ae0 _$E330
// FUNCTION: STBC 0x00542af0 _$E329
// FUNCTION: STBC 0x00542b00 _$E334
// FUNCTION: STBC 0x00542b10 _$E333
// FUNCTION: STBC 0x00542b20 _$E339
// FUNCTION: STBC 0x00542b30 _$E338
// FUNCTION: STBC 0x00542b40 _$E343
// FUNCTION: STBC 0x00542b50 _$E342
// FUNCTION: STBC 0x00542b60 _$E347
// FUNCTION: STBC 0x00542b70 _$E346
// FUNCTION: STBC 0x00542b80 _$E351
// FUNCTION: STBC 0x00542b90 _$E350
// FUNCTION: STBC 0x00542ba0 _$E357
// FUNCTION: STBC 0x00542bb0 _$E356
// FUNCTION: STBC 0x00542bc0 _$E362
// FUNCTION: STBC 0x00542bd0 _$E361
// FUNCTION: STBC 0x00542be0 _$E367
// FUNCTION: STBC 0x00542bf0 _$E366
// FUNCTION: STBC 0x00542c00 _$E371
// FUNCTION: STBC 0x00542c10 _$E370
// FUNCTION: STBC 0x00542c20 _$E376
// FUNCTION: STBC 0x00542c30 _$E375
// FUNCTION: STBC 0x00542c40 _$E380
// FUNCTION: STBC 0x00542c50 _$E379
// FUNCTION: STBC 0x00542c60 _$E384
// FUNCTION: STBC 0x00542c70 _$E383
// FUNCTION: STBC 0x00542c80 _$E389
// FUNCTION: STBC 0x00542c90 _$E388
// FUNCTION: STBC 0x00542ca0 _$E393
// FUNCTION: STBC 0x00542cb0 _$E392
// FUNCTION: STBC 0x00542cc0 _$E398
// FUNCTION: STBC 0x00542cd0 _$E397
// FUNCTION: STBC 0x00542ce0 _$E402
// FUNCTION: STBC 0x00542cf0 _$E401
// FUNCTION: STBC 0x00542d00 _$E406
// FUNCTION: STBC 0x00542d10 _$E405
// FUNCTION: STBC 0x00542d20 _$E411
// FUNCTION: STBC 0x00542d30 _$E410
// FUNCTION: STBC 0x00542d40 _$E416
// FUNCTION: STBC 0x00542d50 _$E415
// FUNCTION: STBC 0x00542d60 _$E420
// FUNCTION: STBC 0x00542d70 _$E419
// FUNCTION: STBC 0x00542d80 _$E424
// FUNCTION: STBC 0x00542d90 _$E423
// FUNCTION: STBC 0x00542dd0 _$E428
// FUNCTION: STBC 0x00542de0 _$E427
// FUNCTION: STBC 0x00542df0 _$E432
// FUNCTION: STBC 0x00542e00 _$E431
// FUNCTION: STBC 0x00542e10 _$E436
// FUNCTION: STBC 0x00542e20 _$E435
// FUNCTION: STBC 0x00542e30 _$E440
// FUNCTION: STBC 0x00542e40 _$E439
// FUNCTION: STBC 0x00542e50 _$E444
// FUNCTION: STBC 0x00542e60 _$E443
// FUNCTION: STBC 0x00542e70 _$E448
// FUNCTION: STBC 0x00542e80 _$E447
// FUNCTION: STBC 0x00542e90 _$E453
// FUNCTION: STBC 0x00542ea0 _$E452
// FUNCTION: STBC 0x00542eb0 _$E457
// FUNCTION: STBC 0x00542ec0 _$E456
// FUNCTION: STBC 0x00542ed0 _$E462
// FUNCTION: STBC 0x00542ee0 _$E461
// FUNCTION: STBC 0x00542ef0 _$E467
// FUNCTION: STBC 0x00542f00 _$E466
// FUNCTION: STBC 0x00542f10 _$E471
// FUNCTION: STBC 0x00542f20 _$E470
// FUNCTION: STBC 0x00542f30 _$E476
// FUNCTION: STBC 0x00542f40 _$E475
// FUNCTION: STBC 0x00542f50 _$E480
// FUNCTION: STBC 0x00542f60 _$E479

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00542210 _$E32
// FUNCTION: STBC 0x00542220 _$E29
// FUNCTION: STBC 0x00542230 _$E31
// FUNCTION: STBC 0x00542240 _$E30
// FUNCTION: STBC 0x00542250 _$E38
// FUNCTION: STBC 0x00542260 _$E35
// FUNCTION: STBC 0x00542270 _$E37
// FUNCTION: STBC 0x00542280 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00542290 _$E486
// FUNCTION: STBC 0x005422a0 _$E482
// FUNCTION: STBC 0x005422b0 _$E485
// FUNCTION: STBC 0x005422c0 _$E483
// DATA: STBC 0x0098a608
TGEventHandlerTable RadarDisplay::classHandlers;

/*
================
RadarDisplay::Cast

The object as a RadarDisplay; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005422E0
RadarDisplay *RadarDisplay::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_RADAR_DISPLAY ) ) {
		return (RadarDisplay *)object;
	}
	return NULL;
}

/*
================
RadarDisplay::RadarDisplay

A radar window of the given size; the scripts build the scope in it.
================
*/
// FUNCTION: STBC 0x00542310 ??0RadarDisplay@@QAE@MM@Z
RadarDisplay::RadarDisplay( float width, float height ) : STStylizedWindow( "StylizedWindow", "Radar", NULL, 0.0f, 0.0f, NULL, false, 0.0f, 0.0f, &g_kInterfaceBorderColor ) {
	Resize( width, height, false );
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.RadarDisplay", "Create", NULL, NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
RadarDisplay::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x005424c0
void RadarDisplay::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&RadarDisplay::MouseHandler, "RadarDisplay::MouseHandler" );
}

/*
================
RadarDisplay::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00542500
void RadarDisplay::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_MOUSE, "RadarDisplay::MouseHandler" );
}

/*
================
RadarDisplay::ResizeUI

Has the scripts redo the display's sizes.
================
*/
// FUNCTION: STBC 0x00542520
void RadarDisplay::ResizeUI( void ) {
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.RadarDisplay", "ResizeUI", NULL, NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
RadarDisplay::RepositionUI

Has the scripts redo the display's layout.
================
*/
// FUNCTION: STBC 0x00542560
void RadarDisplay::RepositionUI( void ) {
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.RadarDisplay", "RepositionUI", NULL, NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
RadarDisplay::MouseHandler

Lets the mouse events through to the scope's handlers, and takes them as
handled.
================
*/
// FUNCTION: STBC 0x005425a0
void RadarDisplay::MouseHandler( TGMouseEvent *event ) {
	CallNextHandler( event );
	event->SetHandled();
}

/*
================
RadarDisplay::Update

The scope, the first child, redraws.
================
*/
// FUNCTION: STBC 0x005425e0
void RadarDisplay::Update( void ) {
	( (RadarScope *)GetNthChild( 0 ) )->Update();
}

/*
================
RadarDisplay::SetHighlighted
================
*/
// FUNCTION: STBC 0x00542600
void RadarDisplay::SetHighlighted( bool layout ) {
	if ( !( GetFlags() & TGUIO_HIGHLIGHTED ) ) {
		STStylizedWindow::SetHighlighted( layout );
		SetColorBasedOnFlags();
		g_kInterfaceModule.playClickSound = true;
	}
}

/*
================
RadarDisplay::SetNotHighlighted
================
*/
// FUNCTION: STBC 0x00542630
void RadarDisplay::SetNotHighlighted( bool layout ) {
	if ( GetFlags() & TGUIO_HIGHLIGHTED ) {
		STStylizedWindow::SetNotHighlighted( layout );
		SetColorBasedOnFlags();
	}
}

/*
================
RadarDisplay::SetColorBasedOnFlags

Empty in retail.
================
*/
// FUNCTION: STBC 0x00542650
void RadarDisplay::SetColorBasedOnFlags( void ) {
}
