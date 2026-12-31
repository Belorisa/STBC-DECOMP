/*
===============================================================================

	TGMouseEvent.cpp

	TGMouseEvent, TGKeyboardEvent and TGGamepadEvent. Retail keeps the three
	classes in one object: one .CRT$XCU list (entries 22304-22376) holds the
	<iostream> quad and the registrations, and the locale-id pair that
	closes it (0x6E88E0) follows the three classes' code (0x6E8630-
	0x6E88DF), as a unit's own pair follows its code. The file's name is
	invented (unit name invented), after the first class it defines.

===============================================================================
*/

#include <iostream>
#include "TGMouseEvent.h"
#include "TGKeyboardEvent.h"
#include "TGGamepadEvent.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006e7cf0 _$E36
// FUNCTION: STBC 0x006e7d00 _$E33
// FUNCTION: STBC 0x006e7d10 _$E35
// FUNCTION: STBC 0x006e7d20 _$E34
// FUNCTION: STBC 0x006e7d30 _$E42
// FUNCTION: STBC 0x006e7d40 _$E39
// FUNCTION: STBC 0x006e7d50 _$E41
// FUNCTION: STBC 0x006e7d60 _$E40

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration,
// after the unit's code.
// FUNCTION: STBC 0x006e88e0 _$E457
// FUNCTION: STBC 0x006e8900 _$E456

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006e7d70 _$E103
// FUNCTION: STBC 0x006e7d80 _$E102
// FUNCTION: STBC 0x006e7d90 _$E107
// FUNCTION: STBC 0x006e7da0 _$E106
// FUNCTION: STBC 0x006e7db0 _$E111
// FUNCTION: STBC 0x006e7dc0 _$E110
// FUNCTION: STBC 0x006e7dd0 _$E115
// FUNCTION: STBC 0x006e7de0 _$E114
// FUNCTION: STBC 0x006e7df0 _$E119
// FUNCTION: STBC 0x006e7e00 _$E118
// FUNCTION: STBC 0x006e7e10 _$E125
// FUNCTION: STBC 0x006e7e20 _$E124
// FUNCTION: STBC 0x006e7e30 _$E129
// FUNCTION: STBC 0x006e7e40 _$E128
// FUNCTION: STBC 0x006e7e50 _$E140
// FUNCTION: STBC 0x006e7e60 _$E139
// FUNCTION: STBC 0x006e7e70 _$E154
// FUNCTION: STBC 0x006e7e80 _$E153
// FUNCTION: STBC 0x006e7e90 _$E159
// FUNCTION: STBC 0x006e7ea0 _$E158
// FUNCTION: STBC 0x006e7eb0 _$E168
// FUNCTION: STBC 0x006e7ec0 _$E167
// FUNCTION: STBC 0x006e7ed0 _$E172
// FUNCTION: STBC 0x006e7ee0 _$E171
// FUNCTION: STBC 0x006e7ef0 _$E176
// FUNCTION: STBC 0x006e7f00 _$E175
// FUNCTION: STBC 0x006e7f10 _$E183
// FUNCTION: STBC 0x006e7f20 _$E182
// FUNCTION: STBC 0x006e7f30 _$E193
// FUNCTION: STBC 0x006e7f40 _$E192
// FUNCTION: STBC 0x006e7f50 _$E197
// FUNCTION: STBC 0x006e7f60 _$E196
// FUNCTION: STBC 0x006e7f70 _$E202
// FUNCTION: STBC 0x006e7f80 _$E201
// FUNCTION: STBC 0x006e7f90 _$E207
// FUNCTION: STBC 0x006e7fa0 _$E206
// FUNCTION: STBC 0x006e7fb0 _$E216
// FUNCTION: STBC 0x006e7fc0 _$E215
// FUNCTION: STBC 0x006e7fd0 _$E220
// FUNCTION: STBC 0x006e7fe0 _$E219
// FUNCTION: STBC 0x006e7ff0 _$E227
// FUNCTION: STBC 0x006e8000 _$E226
// FUNCTION: STBC 0x006e8010 _$E231
// FUNCTION: STBC 0x006e8020 _$E230
// FUNCTION: STBC 0x006e8030 _$E237
// FUNCTION: STBC 0x006e8040 _$E236
// FUNCTION: STBC 0x006e8050 _$E241
// FUNCTION: STBC 0x006e8060 _$E240
// FUNCTION: STBC 0x006e8070 _$E245
// FUNCTION: STBC 0x006e8080 _$E244
// FUNCTION: STBC 0x006e8090 _$E249
// FUNCTION: STBC 0x006e80a0 _$E248
// FUNCTION: STBC 0x006e80b0 _$E253
// FUNCTION: STBC 0x006e80c0 _$E252
// FUNCTION: STBC 0x006e80d0 _$E257
// FUNCTION: STBC 0x006e80e0 _$E256
// FUNCTION: STBC 0x006e80f0 _$E261
// FUNCTION: STBC 0x006e8100 _$E260
// FUNCTION: STBC 0x006e8110 _$E265
// FUNCTION: STBC 0x006e8120 _$E264
// FUNCTION: STBC 0x006e8130 _$E269
// FUNCTION: STBC 0x006e8140 _$E268
// FUNCTION: STBC 0x006e8150 _$E273
// FUNCTION: STBC 0x006e8160 _$E272
// FUNCTION: STBC 0x006e8170 _$E278
// FUNCTION: STBC 0x006e8180 _$E277
// FUNCTION: STBC 0x006e8190 _$E283
// FUNCTION: STBC 0x006e81a0 _$E282
// FUNCTION: STBC 0x006e81b0 _$E287
// FUNCTION: STBC 0x006e81c0 _$E286
// FUNCTION: STBC 0x006e81d0 _$E292
// FUNCTION: STBC 0x006e81e0 _$E291
// FUNCTION: STBC 0x006e81f0 _$E296
// FUNCTION: STBC 0x006e8200 _$E295
// FUNCTION: STBC 0x006e8210 _$E300
// FUNCTION: STBC 0x006e8220 _$E299
// FUNCTION: STBC 0x006e8230 _$E304
// FUNCTION: STBC 0x006e8240 _$E303
// FUNCTION: STBC 0x006e8250 _$E308
// FUNCTION: STBC 0x006e8260 _$E307
// FUNCTION: STBC 0x006e8270 _$E313
// FUNCTION: STBC 0x006e8280 _$E312
// FUNCTION: STBC 0x006e8290 _$E317
// FUNCTION: STBC 0x006e82a0 _$E316
// FUNCTION: STBC 0x006e82b0 _$E321
// FUNCTION: STBC 0x006e82c0 _$E320
// FUNCTION: STBC 0x006e82d0 _$E325
// FUNCTION: STBC 0x006e82e0 _$E324
// FUNCTION: STBC 0x006e82f0 _$E331
// FUNCTION: STBC 0x006e8300 _$E330
// FUNCTION: STBC 0x006e8310 _$E336
// FUNCTION: STBC 0x006e8320 _$E335
// FUNCTION: STBC 0x006e8330 _$E341
// FUNCTION: STBC 0x006e8340 _$E340
// FUNCTION: STBC 0x006e8350 _$E345
// FUNCTION: STBC 0x006e8360 _$E344
// FUNCTION: STBC 0x006e8370 _$E350
// FUNCTION: STBC 0x006e8380 _$E349
// FUNCTION: STBC 0x006e8390 _$E354
// FUNCTION: STBC 0x006e83a0 _$E353
// FUNCTION: STBC 0x006e83b0 _$E358
// FUNCTION: STBC 0x006e83c0 _$E357
// FUNCTION: STBC 0x006e83d0 _$E363
// FUNCTION: STBC 0x006e83e0 _$E362
// FUNCTION: STBC 0x006e83f0 _$E367
// FUNCTION: STBC 0x006e8400 _$E366
// FUNCTION: STBC 0x006e8410 _$E372
// FUNCTION: STBC 0x006e8420 _$E371
// FUNCTION: STBC 0x006e8430 _$E376
// FUNCTION: STBC 0x006e8440 _$E375
// FUNCTION: STBC 0x006e8450 _$E380
// FUNCTION: STBC 0x006e8460 _$E379
// FUNCTION: STBC 0x006e8470 _$E385
// FUNCTION: STBC 0x006e8480 _$E384
// FUNCTION: STBC 0x006e8490 _$E390
// FUNCTION: STBC 0x006e84a0 _$E389
// FUNCTION: STBC 0x006e84b0 _$E394
// FUNCTION: STBC 0x006e84c0 _$E393
// FUNCTION: STBC 0x006e84d0 _$E398
// FUNCTION: STBC 0x006e84e0 _$E397
// FUNCTION: STBC 0x006e84f0 _$E403
// FUNCTION: STBC 0x006e8500 _$E402
// FUNCTION: STBC 0x006e8510 _$E407
// FUNCTION: STBC 0x006e8520 _$E406
// FUNCTION: STBC 0x006e8530 _$E411
// FUNCTION: STBC 0x006e8540 _$E410
// FUNCTION: STBC 0x006e8550 _$E415
// FUNCTION: STBC 0x006e8560 _$E414
// FUNCTION: STBC 0x006e8570 _$E419
// FUNCTION: STBC 0x006e8580 _$E418
// FUNCTION: STBC 0x006e8590 _$E428
// FUNCTION: STBC 0x006e85a0 _$E427
// FUNCTION: STBC 0x006e85b0 _$E433
// FUNCTION: STBC 0x006e85c0 _$E432
// FUNCTION: STBC 0x006e85d0 _$E437
// FUNCTION: STBC 0x006e85e0 _$E436
// FUNCTION: STBC 0x006e85f0 _$E442
// FUNCTION: STBC 0x006e8600 _$E441
// FUNCTION: STBC 0x006e8610 _$E447
// FUNCTION: STBC 0x006e8620 _$E446

/*
================
TGMouseEvent::Copy

Copies the event's state, and the position.
================
*/
// FUNCTION: STBC 0x006e8630
bool TGMouseEvent::Copy( TGEvent *event ) {
	if ( TGEvent::Copy( event ) == true ) {
		TGMouseEvent *other = (TGMouseEvent *)event;
		position.x = other->position.x;
		position.y = other->position.y;
	}
	return true;
}

/*
================
TGMouseEvent::GetPickRay

The ray through the camera from the event's position (y counted up from
the bottom of the screen); nothing when the point maps outside the view.
================
*/
// FUNCTION: STBC 0x006e8660
bool TGMouseEvent::GetPickRay( NiPoint3 *origin, NiPoint3 *direction, NiCamera *camera ) {
	float viewX;
	float viewY;
	if ( !camera->MapBufferPointToViewPoint( position.x, 1.0f - position.y, viewX, viewY ) ) {
		return false;
	}
	return camera->ViewPointToRay( viewX, viewY, *origin, *direction );
}

/*
================
TGMouseEvent::Serialize
================
*/
// FUNCTION: STBC 0x006e86c0
bool TGMouseEvent::Serialize( TGStream *stream ) {
	if ( !TGEvent::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( position.x );
	stream->WriteFloat( position.y );
	return true;
}

/*
================
TGMouseEvent::UnSerialize
================
*/
// FUNCTION: STBC 0x006e8700
bool TGMouseEvent::UnSerialize( TGStream *stream ) {
	if ( !TGEvent::UnSerialize( stream ) ) {
		return false;
	}
	position.x = stream->ReadFloat();
	position.y = stream->ReadFloat();
	return true;
}

/*
================
TGKeyboardEvent::Copy

Copies the event's state, and the character, key data and key state.
================
*/
// FUNCTION: STBC 0x006e8740
bool TGKeyboardEvent::Copy( TGEvent *event ) {
	if ( TGEvent::Copy( event ) == true ) {
		TGKeyboardEvent *other = (TGKeyboardEvent *)event;
		unicode = other->unicode;
		keyData = other->keyData;
		keyState = other->keyState;
	}
	return true;
}

/*
================
TGKeyboardEvent::Serialize
================
*/
// FUNCTION: STBC 0x006e8770
bool TGKeyboardEvent::Serialize( TGStream *stream ) {
	if ( !TGEvent::Serialize( stream ) ) {
		return false;
	}
	stream->WriteWChar( unicode );
	stream->WriteLong( keyData );
	stream->WriteLong( keyState );
	return true;
}

/*
================
TGKeyboardEvent::UnSerialize
================
*/
// FUNCTION: STBC 0x006e87b0
bool TGKeyboardEvent::UnSerialize( TGStream *stream ) {
	if ( !TGEvent::UnSerialize( stream ) ) {
		return false;
	}
	unicode = (unsigned short)stream->ReadWChar();
	keyData = stream->ReadLong();
	keyState = stream->ReadLong();
	return true;
}

/*
================
TGGamepadEvent::Copy

Copies the event's state, and the values.
================
*/
// FUNCTION: STBC 0x006e8800
bool TGGamepadEvent::Copy( TGEvent *event ) {
	if ( TGEvent::Copy( event ) == true ) {
		TGGamepadEvent *other = (TGGamepadEvent *)event;
		control = other->control;
		value = other->value;
		state = other->state;
		device = other->device;
	}
	return true;
}

/*
================
TGGamepadEvent::Serialize
================
*/
// FUNCTION: STBC 0x006e8840
bool TGGamepadEvent::Serialize( TGStream *stream ) {
	if ( !TGEvent::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( value );
	stream->WriteInt( device );
	stream->WriteInt( control );
	stream->WriteLong( state );
	return true;
}

/*
================
TGGamepadEvent::UnSerialize
================
*/
// FUNCTION: STBC 0x006e8890
bool TGGamepadEvent::UnSerialize( TGStream *stream ) {
	if ( !TGEvent::UnSerialize( stream ) ) {
		return false;
	}
	value = stream->ReadFloat();
	device = stream->ReadInt();
	control = stream->ReadInt();
	state = stream->ReadLong();
	return true;
}
