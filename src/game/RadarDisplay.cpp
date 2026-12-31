/*
===============================================================================

	RadarDisplay.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "RadarDisplay.h"
#include "Game.h"
#include "InterfaceModule.h"
#include "PyEmbed.h"
#include "RadarScope.h"
#include "STColors.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00542da0 _$E590
// FUNCTION: STBC 0x00542dc0 _$E589

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005424e0 _$E87
// FUNCTION: STBC 0x005424f0 _$E86
// FUNCTION: STBC 0x005425c0 _$E91
// FUNCTION: STBC 0x005425d0 _$E90
// FUNCTION: STBC 0x00542660 _$E111
// FUNCTION: STBC 0x00542670 _$E110
// FUNCTION: STBC 0x00542680 _$E115
// FUNCTION: STBC 0x00542690 _$E114
// FUNCTION: STBC 0x005426a0 _$E119
// FUNCTION: STBC 0x005426b0 _$E118
// FUNCTION: STBC 0x005426c0 _$E123
// FUNCTION: STBC 0x005426d0 _$E122
// FUNCTION: STBC 0x005426e0 _$E129
// FUNCTION: STBC 0x005426f0 _$E128
// FUNCTION: STBC 0x00542700 _$E140
// FUNCTION: STBC 0x00542710 _$E139
// FUNCTION: STBC 0x00542720 _$E154
// FUNCTION: STBC 0x00542730 _$E153
// FUNCTION: STBC 0x00542740 _$E159
// FUNCTION: STBC 0x00542750 _$E158
// FUNCTION: STBC 0x00542760 _$E168
// FUNCTION: STBC 0x00542770 _$E167
// FUNCTION: STBC 0x00542780 _$E172
// FUNCTION: STBC 0x00542790 _$E171
// FUNCTION: STBC 0x005427a0 _$E179
// FUNCTION: STBC 0x005427b0 _$E178
// FUNCTION: STBC 0x005427c0 _$E186
// FUNCTION: STBC 0x005427d0 _$E185
// FUNCTION: STBC 0x005427e0 _$E196
// FUNCTION: STBC 0x005427f0 _$E195
// FUNCTION: STBC 0x00542800 _$E200
// FUNCTION: STBC 0x00542810 _$E199
// FUNCTION: STBC 0x00542820 _$E205
// FUNCTION: STBC 0x00542830 _$E204
// FUNCTION: STBC 0x00542840 _$E210
// FUNCTION: STBC 0x00542850 _$E209
// FUNCTION: STBC 0x00542860 _$E219
// FUNCTION: STBC 0x00542870 _$E218
// FUNCTION: STBC 0x00542880 _$E223
// FUNCTION: STBC 0x00542890 _$E222
// FUNCTION: STBC 0x005428a0 _$E230
// FUNCTION: STBC 0x005428b0 _$E229
// FUNCTION: STBC 0x005428c0 _$E234
// FUNCTION: STBC 0x005428d0 _$E233
// FUNCTION: STBC 0x005428e0 _$E240
// FUNCTION: STBC 0x005428f0 _$E239
// FUNCTION: STBC 0x00542900 _$E244
// FUNCTION: STBC 0x00542910 _$E243
// FUNCTION: STBC 0x00542920 _$E248
// FUNCTION: STBC 0x00542930 _$E247
// FUNCTION: STBC 0x00542940 _$E252
// FUNCTION: STBC 0x00542950 _$E251
// FUNCTION: STBC 0x00542960 _$E256
// FUNCTION: STBC 0x00542970 _$E255
// FUNCTION: STBC 0x00542980 _$E260
// FUNCTION: STBC 0x00542990 _$E259
// FUNCTION: STBC 0x005429a0 _$E264
// FUNCTION: STBC 0x005429b0 _$E263
// FUNCTION: STBC 0x005429c0 _$E268
// FUNCTION: STBC 0x005429d0 _$E267
// FUNCTION: STBC 0x005429e0 _$E272
// FUNCTION: STBC 0x005429f0 _$E271
// FUNCTION: STBC 0x00542a00 _$E276
// FUNCTION: STBC 0x00542a10 _$E275
// FUNCTION: STBC 0x00542a20 _$E281
// FUNCTION: STBC 0x00542a30 _$E280
// FUNCTION: STBC 0x00542a40 _$E286
// FUNCTION: STBC 0x00542a50 _$E285
// FUNCTION: STBC 0x00542a60 _$E290
// FUNCTION: STBC 0x00542a70 _$E289
// FUNCTION: STBC 0x00542a80 _$E295
// FUNCTION: STBC 0x00542a90 _$E294
// FUNCTION: STBC 0x00542aa0 _$E299
// FUNCTION: STBC 0x00542ab0 _$E298
// FUNCTION: STBC 0x00542ac0 _$E303
// FUNCTION: STBC 0x00542ad0 _$E302
// FUNCTION: STBC 0x00542ae0 _$E307
// FUNCTION: STBC 0x00542af0 _$E306
// FUNCTION: STBC 0x00542b00 _$E311
// FUNCTION: STBC 0x00542b10 _$E310
// FUNCTION: STBC 0x00542b20 _$E316
// FUNCTION: STBC 0x00542b30 _$E315
// FUNCTION: STBC 0x00542b40 _$E320
// FUNCTION: STBC 0x00542b50 _$E319
// FUNCTION: STBC 0x00542b60 _$E324
// FUNCTION: STBC 0x00542b70 _$E323
// FUNCTION: STBC 0x00542b80 _$E328
// FUNCTION: STBC 0x00542b90 _$E327
// FUNCTION: STBC 0x00542ba0 _$E334
// FUNCTION: STBC 0x00542bb0 _$E333
// FUNCTION: STBC 0x00542bc0 _$E339
// FUNCTION: STBC 0x00542bd0 _$E338
// FUNCTION: STBC 0x00542be0 _$E344
// FUNCTION: STBC 0x00542bf0 _$E343
// FUNCTION: STBC 0x00542c00 _$E348
// FUNCTION: STBC 0x00542c10 _$E347
// FUNCTION: STBC 0x00542c20 _$E353
// FUNCTION: STBC 0x00542c30 _$E352
// FUNCTION: STBC 0x00542c40 _$E357
// FUNCTION: STBC 0x00542c50 _$E356
// FUNCTION: STBC 0x00542c60 _$E361
// FUNCTION: STBC 0x00542c70 _$E360
// FUNCTION: STBC 0x00542c80 _$E366
// FUNCTION: STBC 0x00542c90 _$E365
// FUNCTION: STBC 0x00542ca0 _$E370
// FUNCTION: STBC 0x00542cb0 _$E369
// FUNCTION: STBC 0x00542cc0 _$E375
// FUNCTION: STBC 0x00542cd0 _$E374
// FUNCTION: STBC 0x00542ce0 _$E379
// FUNCTION: STBC 0x00542cf0 _$E378
// FUNCTION: STBC 0x00542d00 _$E383
// FUNCTION: STBC 0x00542d10 _$E382
// FUNCTION: STBC 0x00542d20 _$E388
// FUNCTION: STBC 0x00542d30 _$E387
// FUNCTION: STBC 0x00542d40 _$E393
// FUNCTION: STBC 0x00542d50 _$E392
// FUNCTION: STBC 0x00542d60 _$E397
// FUNCTION: STBC 0x00542d70 _$E396
// FUNCTION: STBC 0x00542d80 _$E401
// FUNCTION: STBC 0x00542d90 _$E400
// FUNCTION: STBC 0x00542dd0 _$E406
// FUNCTION: STBC 0x00542de0 _$E405
// FUNCTION: STBC 0x00542df0 _$E410
// FUNCTION: STBC 0x00542e00 _$E409
// FUNCTION: STBC 0x00542e10 _$E414
// FUNCTION: STBC 0x00542e20 _$E413
// FUNCTION: STBC 0x00542e30 _$E418
// FUNCTION: STBC 0x00542e40 _$E417
// FUNCTION: STBC 0x00542e50 _$E422
// FUNCTION: STBC 0x00542e60 _$E421
// FUNCTION: STBC 0x00542e70 _$E431
// FUNCTION: STBC 0x00542e80 _$E430
// FUNCTION: STBC 0x00542e90 _$E436
// FUNCTION: STBC 0x00542ea0 _$E435
// FUNCTION: STBC 0x00542eb0 _$E440
// FUNCTION: STBC 0x00542ec0 _$E439
// FUNCTION: STBC 0x00542ed0 _$E445
// FUNCTION: STBC 0x00542ee0 _$E444
// FUNCTION: STBC 0x00542ef0 _$E450
// FUNCTION: STBC 0x00542f00 _$E449
// FUNCTION: STBC 0x00542f10 _$E520
// FUNCTION: STBC 0x00542f20 _$E519
// FUNCTION: STBC 0x00542f30 _$E525
// FUNCTION: STBC 0x00542f40 _$E524
// FUNCTION: STBC 0x00542f50 _$E529
// FUNCTION: STBC 0x00542f60 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00542210 _$E36
// FUNCTION: STBC 0x00542220 _$E33
// FUNCTION: STBC 0x00542230 _$E35
// FUNCTION: STBC 0x00542240 _$E34
// FUNCTION: STBC 0x00542250 _$E42
// FUNCTION: STBC 0x00542260 _$E39
// FUNCTION: STBC 0x00542270 _$E41
// FUNCTION: STBC 0x00542280 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00542290 _$E579
// FUNCTION: STBC 0x005422a0 _$E575
// FUNCTION: STBC 0x005422b0 _$E578
// FUNCTION: STBC 0x005422c0 _$E576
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
