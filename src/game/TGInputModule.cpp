/*
===============================================================================

	TGInputModule.cpp

===============================================================================
*/

#include <iostream>
#include "TGGamepadEvent.h"
#include "TGIEvent.h"
#include "TGInputModule.h"
#include "TGInputManager.h"
#include "TGKeyboardEvent.h"
#include "TGMouseEvent.h"
#include "TGObject.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006e2fe0 _$E32
// FUNCTION: STBC 0x006e2ff0 _$E29
// FUNCTION: STBC 0x006e3000 _$E31
// FUNCTION: STBC 0x006e3010 _$E30
// FUNCTION: STBC 0x006e3020 _$E38
// FUNCTION: STBC 0x006e3030 _$E35
// FUNCTION: STBC 0x006e3040 _$E37
// FUNCTION: STBC 0x006e3050 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006e3060 _$E67
// FUNCTION: STBC 0x006e3070 _$E66
// FUNCTION: STBC 0x006e3080 _$E75
// FUNCTION: STBC 0x006e3090 _$E74
// FUNCTION: STBC 0x006e30a0 _$E79
// FUNCTION: STBC 0x006e30b0 _$E78
// FUNCTION: STBC 0x006e30c0 _$E83
// FUNCTION: STBC 0x006e30d0 _$E82
// FUNCTION: STBC 0x006e30e0 _$E87
// FUNCTION: STBC 0x006e30f0 _$E86
// FUNCTION: STBC 0x006e3100 _$E109
// FUNCTION: STBC 0x006e3110 _$E108
// FUNCTION: STBC 0x006e3120 _$E71
// FUNCTION: STBC 0x006e3130 _$E70
// FUNCTION: STBC 0x006e3140 _$E116
// FUNCTION: STBC 0x006e3150 _$E115
// FUNCTION: STBC 0x006e3160 _$E129
// FUNCTION: STBC 0x006e3170 _$E128
// FUNCTION: STBC 0x006e3180 _$E134
// FUNCTION: STBC 0x006e3190 _$E133
// FUNCTION: STBC 0x006e31a0 _$E221
// FUNCTION: STBC 0x006e31b0 _$E220
// FUNCTION: STBC 0x006e31c0 _$E225
// FUNCTION: STBC 0x006e31d0 _$E224
// FUNCTION: STBC 0x006e31e0 _$E229
// FUNCTION: STBC 0x006e31f0 _$E228
// FUNCTION: STBC 0x006e3200 _$E236
// FUNCTION: STBC 0x006e3210 _$E235
// FUNCTION: STBC 0x006e3220 _$E255
// FUNCTION: STBC 0x006e3230 _$E254
// FUNCTION: STBC 0x006e3240 _$E259
// FUNCTION: STBC 0x006e3250 _$E258
// FUNCTION: STBC 0x006e3260 _$E139
// FUNCTION: STBC 0x006e3270 _$E138
// FUNCTION: STBC 0x006e3280 _$E244
// FUNCTION: STBC 0x006e3290 _$E243
// FUNCTION: STBC 0x006e32a0 _$E248
// FUNCTION: STBC 0x006e32b0 _$E247
// FUNCTION: STBC 0x006e32c0 _$E271
// FUNCTION: STBC 0x006e32d0 _$E270
// FUNCTION: STBC 0x006e32e0 _$E278
// FUNCTION: STBC 0x006e32f0 _$E277
// FUNCTION: STBC 0x006e3300 _$E318
// FUNCTION: STBC 0x006e3310 _$E317
// FUNCTION: STBC 0x006e3320 _$E324
// FUNCTION: STBC 0x006e3330 _$E323
// FUNCTION: STBC 0x006e3340 _$E263
// FUNCTION: STBC 0x006e3350 _$E262
// FUNCTION: STBC 0x006e3360 _$E267
// FUNCTION: STBC 0x006e3370 _$E266
// FUNCTION: STBC 0x006e3380 _$E282
// FUNCTION: STBC 0x006e3390 _$E281
// FUNCTION: STBC 0x006e33a0 _$E286
// FUNCTION: STBC 0x006e33b0 _$E285
// FUNCTION: STBC 0x006e33c0 _$E290
// FUNCTION: STBC 0x006e33d0 _$E289
// FUNCTION: STBC 0x006e33e0 _$E294
// FUNCTION: STBC 0x006e33f0 _$E293
// FUNCTION: STBC 0x006e3400 _$E298
// FUNCTION: STBC 0x006e3410 _$E297
// FUNCTION: STBC 0x006e3420 _$E302
// FUNCTION: STBC 0x006e3430 _$E301
// FUNCTION: STBC 0x006e3440 _$E306
// FUNCTION: STBC 0x006e3450 _$E305
// FUNCTION: STBC 0x006e3460 _$E310
// FUNCTION: STBC 0x006e3470 _$E309
// FUNCTION: STBC 0x006e3480 _$E144
// FUNCTION: STBC 0x006e3490 _$E143
// FUNCTION: STBC 0x006e34a0 _$E314
// FUNCTION: STBC 0x006e34b0 _$E313
// FUNCTION: STBC 0x006e34c0 _$E149
// FUNCTION: STBC 0x006e34d0 _$E148
// FUNCTION: STBC 0x006e34e0 _$E328
// FUNCTION: STBC 0x006e34f0 _$E327
// FUNCTION: STBC 0x006e3500 _$E332
// FUNCTION: STBC 0x006e3510 _$E331
// FUNCTION: STBC 0x006e3520 _$E336
// FUNCTION: STBC 0x006e3530 _$E335
// FUNCTION: STBC 0x006e3540 _$E340
// FUNCTION: STBC 0x006e3550 _$E339
// FUNCTION: STBC 0x006e3560 _$E158
// FUNCTION: STBC 0x006e3570 _$E157
// FUNCTION: STBC 0x006e3580 _$E344
// FUNCTION: STBC 0x006e3590 _$E343
// FUNCTION: STBC 0x006e35a0 _$E348
// FUNCTION: STBC 0x006e35b0 _$E347
// FUNCTION: STBC 0x006e35c0 _$E352
// FUNCTION: STBC 0x006e35d0 _$E351
// FUNCTION: STBC 0x006e35e0 _$E164
// FUNCTION: STBC 0x006e35f0 _$E163
// FUNCTION: STBC 0x006e3600 _$E169
// FUNCTION: STBC 0x006e3610 _$E168
// FUNCTION: STBC 0x006e3620 _$E179
// FUNCTION: STBC 0x006e3630 _$E178
// FUNCTION: STBC 0x006e3640 _$E356
// FUNCTION: STBC 0x006e3650 _$E355
// FUNCTION: STBC 0x006e3660 _$E184
// FUNCTION: STBC 0x006e3670 _$E183
// FUNCTION: STBC 0x006e3680 _$E360
// FUNCTION: STBC 0x006e3690 _$E359
// FUNCTION: STBC 0x006e36a0 _$E364
// FUNCTION: STBC 0x006e36b0 _$E363
// FUNCTION: STBC 0x006e36c0 _$E189
// FUNCTION: STBC 0x006e36d0 _$E188
// FUNCTION: STBC 0x006e36e0 _$E368
// FUNCTION: STBC 0x006e36f0 _$E367
// FUNCTION: STBC 0x006e3700 _$E174
// FUNCTION: STBC 0x006e3710 _$E173
// FUNCTION: STBC 0x006e3720 _$E372
// FUNCTION: STBC 0x006e3730 _$E371
// FUNCTION: STBC 0x006e3740 _$E376
// FUNCTION: STBC 0x006e3750 _$E375
// FUNCTION: STBC 0x006e3760 _$E194
// FUNCTION: STBC 0x006e3770 _$E193
// FUNCTION: STBC 0x006e3780 _$E199
// FUNCTION: STBC 0x006e3790 _$E198
// FUNCTION: STBC 0x006e37a0 _$E380
// FUNCTION: STBC 0x006e37b0 _$E379
// FUNCTION: STBC 0x006e37c0 _$E384
// FUNCTION: STBC 0x006e37d0 _$E383
// FUNCTION: STBC 0x006e37e0 _$E388
// FUNCTION: STBC 0x006e37f0 _$E387
// FUNCTION: STBC 0x006e3800 _$E392
// FUNCTION: STBC 0x006e3810 _$E391
// FUNCTION: STBC 0x006e3820 _$E396
// FUNCTION: STBC 0x006e3830 _$E395
// FUNCTION: STBC 0x006e3840 _$E400
// FUNCTION: STBC 0x006e3850 _$E399
// FUNCTION: STBC 0x006e3860 _$E404
// FUNCTION: STBC 0x006e3870 _$E403
// FUNCTION: STBC 0x006e3880 _$E408
// FUNCTION: STBC 0x006e3890 _$E407
// FUNCTION: STBC 0x006e38a0 _$E204
// FUNCTION: STBC 0x006e38b0 _$E203
// FUNCTION: STBC 0x006e38c0 _$E412
// FUNCTION: STBC 0x006e38d0 _$E411
// FUNCTION: STBC 0x006e38e0 _$E209
// FUNCTION: STBC 0x006e38f0 _$E208
// FUNCTION: STBC 0x006e3900 _$E214
// FUNCTION: STBC 0x006e3910 _$E213

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006e3920 _$E417
// FUNCTION: STBC 0x006e3930 _$E414
// FUNCTION: STBC 0x006e3940 _$E416
// FUNCTION: STBC 0x006e3950 _$E415

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006e3e40 _$E425
// FUNCTION: STBC 0x006e3e60 _$E424
// DATA: STBC 0x009991d0
TGInputModule inputModule;		// invented name

/*
================
TGInputModule::Initialize

The startup: the input event classes, then the input manager.
================
*/
// FUNCTION: STBC 0x006e3990
void TGInputModule::Initialize( void ) {
	RegisterClasses();
	RegisterHandlerNames();
	g_kInputManager.Initialize( 7 );
}

/*
================
TGInputModule::Load

At each game load: the input handlers (none) and Unknown6E3E30, which is
empty.
================
*/
// FUNCTION: STBC 0x006e39b0
void TGInputModule::Load( void ) {
	RegisterHandlers();
	Unknown6E3E30();
}

/*
================
TGInputModule::Update

Each frame: the mouse cursor follows the mouse.
================
*/
// FUNCTION: STBC 0x006e39d0
void TGInputModule::Update( void ) {
	g_kInputManager.UpdateMouseCursorMove();
}

/*
================
TGInputModule::Unload

Nothing to do at the unload.
================
*/
// FUNCTION: STBC 0x006e39e0
void TGInputModule::Unload( void ) {
}

/*
================
TGInputModule::Terminate

At the shutdown: the input manager lets the devices go.
================
*/
// FUNCTION: STBC 0x006e39f0
void TGInputModule::Terminate( void ) {
	g_kInputManager.Terminate();
}

/*
================
TGInputModule::RegisterClasses

Files the creators of the input event classes by their class types.
================
*/
// FUNCTION: STBC 0x006e3a00
void TGInputModule::RegisterClasses( void ) {
	TGObject::RegisterCreator( CT_TG_I_EVENT, CreateTGIEvent );
	TGObject::RegisterCreator( CT_TG_KEYBOARD_EVENT, CreateTGKeyboardEvent );
	TGObject::RegisterCreator( CT_TG_MOUSE_EVENT, CreateTGMouseEvent );
	TGObject::RegisterCreator( CT_TG_GAMEPAD_EVENT, CreateTGGamepadEvent );
}

/*
================
TGInputModule::CreateTGIEvent
================
*/
// FUNCTION: STBC 0x006e3cd0
TGObject *TGInputModule::CreateTGIEvent( long id ) {
	return new TGIEvent( id );
}

/*
================
TGInputModule::CreateTGMouseEvent
================
*/
// FUNCTION: STBC 0x006e3d20
TGObject *TGInputModule::CreateTGMouseEvent( long id ) {
	return new TGMouseEvent( id );
}

/*
================
TGInputModule::CreateTGKeyboardEvent
================
*/
// FUNCTION: STBC 0x006e3d70
TGObject *TGInputModule::CreateTGKeyboardEvent( long id ) {
	return new TGKeyboardEvent( id );
}

/*
================
TGInputModule::CreateTGGamepadEvent
================
*/
// FUNCTION: STBC 0x006e3dc0
TGObject *TGInputModule::CreateTGGamepadEvent( long id ) {
	return new TGGamepadEvent( id );
}

/*
================
TGInputModule::RegisterHandlerNames

The input module has no handlers of its own.
================
*/
// FUNCTION: STBC 0x006e3e10
void TGInputModule::RegisterHandlerNames( void ) {
}

/*
================
TGInputModule::RegisterHandlers
================
*/
// FUNCTION: STBC 0x006e3e20
void TGInputModule::RegisterHandlers( void ) {
}

/*
================
TGInputModule::Unknown6E3E30

Empty in this release; Load calls it.
================
*/
// FUNCTION: STBC 0x006e3e30
void TGInputModule::Unknown6E3E30( void ) {
}
