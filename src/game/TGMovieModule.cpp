/*
===============================================================================

	TGMovieModule.cpp

	The movie module: the creators of the movie classes, the credits' clock
	and the movies' stop at the end. The unit's name is invented, after its
	invented class: retail's unit runs from its <iostream> quads at 0x6AD620,
	its NetImmerse registrations (0x6AD6A0-0x6ADF5F) and the module's static
	quad to its locale-id pair at 0x6AE2C0; TGMovieManager's unit follows.

===============================================================================
*/

#include <iostream>

#include "TGMovieModule.h"
#include "TGMovieManager.h"
#include "TGMovieAction.h"
#include "TGCreditAction.h"
#include "TGObject.h"
#include "UtopiaApp.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006ae2c0 _$E484
// FUNCTION: STBC 0x006ae2e0 _$E483

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ad620 _$E36
// FUNCTION: STBC 0x006ad630 _$E33
// FUNCTION: STBC 0x006ad640 _$E35
// FUNCTION: STBC 0x006ad650 _$E34
// FUNCTION: STBC 0x006ad660 _$E42
// FUNCTION: STBC 0x006ad670 _$E39
// FUNCTION: STBC 0x006ad680 _$E41
// FUNCTION: STBC 0x006ad690 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ad6a0 _$E91
// FUNCTION: STBC 0x006ad6b0 _$E90
// FUNCTION: STBC 0x006ad6c0 _$E95
// FUNCTION: STBC 0x006ad6d0 _$E94
// FUNCTION: STBC 0x006ad6e0 _$E102
// FUNCTION: STBC 0x006ad6f0 _$E101
// FUNCTION: STBC 0x006ad700 _$E116
// FUNCTION: STBC 0x006ad710 _$E115
// FUNCTION: STBC 0x006ad720 _$E136
// FUNCTION: STBC 0x006ad730 _$E135
// FUNCTION: STBC 0x006ad740 _$E140
// FUNCTION: STBC 0x006ad750 _$E139
// FUNCTION: STBC 0x006ad760 _$E144
// FUNCTION: STBC 0x006ad770 _$E143
// FUNCTION: STBC 0x006ad780 _$E148
// FUNCTION: STBC 0x006ad790 _$E147
// FUNCTION: STBC 0x006ad7a0 _$E154
// FUNCTION: STBC 0x006ad7b0 _$E153
// FUNCTION: STBC 0x006ad7c0 _$E159
// FUNCTION: STBC 0x006ad7d0 _$E158
// FUNCTION: STBC 0x006ad7e0 _$E168
// FUNCTION: STBC 0x006ad7f0 _$E167
// FUNCTION: STBC 0x006ad800 _$E177
// FUNCTION: STBC 0x006ad810 _$E176
// FUNCTION: STBC 0x006ad820 _$E184
// FUNCTION: STBC 0x006ad830 _$E183
// FUNCTION: STBC 0x006ad840 _$E191
// FUNCTION: STBC 0x006ad850 _$E190
// FUNCTION: STBC 0x006ad860 _$E201
// FUNCTION: STBC 0x006ad870 _$E200
// FUNCTION: STBC 0x006ad880 _$E205
// FUNCTION: STBC 0x006ad890 _$E204
// FUNCTION: STBC 0x006ad8a0 _$E210
// FUNCTION: STBC 0x006ad8b0 _$E209
// FUNCTION: STBC 0x006ad8c0 _$E215
// FUNCTION: STBC 0x006ad8d0 _$E214
// FUNCTION: STBC 0x006ad8e0 _$E224
// FUNCTION: STBC 0x006ad8f0 _$E223
// FUNCTION: STBC 0x006ad900 _$E228
// FUNCTION: STBC 0x006ad910 _$E227
// FUNCTION: STBC 0x006ad920 _$E235
// FUNCTION: STBC 0x006ad930 _$E234
// FUNCTION: STBC 0x006ad940 _$E239
// FUNCTION: STBC 0x006ad950 _$E238
// FUNCTION: STBC 0x006ad960 _$E245
// FUNCTION: STBC 0x006ad970 _$E244
// FUNCTION: STBC 0x006ad980 _$E249
// FUNCTION: STBC 0x006ad990 _$E248
// FUNCTION: STBC 0x006ad9a0 _$E253
// FUNCTION: STBC 0x006ad9b0 _$E252
// FUNCTION: STBC 0x006ad9c0 _$E257
// FUNCTION: STBC 0x006ad9d0 _$E256
// FUNCTION: STBC 0x006ad9e0 _$E261
// FUNCTION: STBC 0x006ad9f0 _$E260
// FUNCTION: STBC 0x006ada00 _$E265
// FUNCTION: STBC 0x006ada10 _$E264
// FUNCTION: STBC 0x006ada20 _$E269
// FUNCTION: STBC 0x006ada30 _$E268
// FUNCTION: STBC 0x006ada40 _$E273
// FUNCTION: STBC 0x006ada50 _$E272
// FUNCTION: STBC 0x006ada60 _$E277
// FUNCTION: STBC 0x006ada70 _$E276
// FUNCTION: STBC 0x006ada80 _$E281
// FUNCTION: STBC 0x006ada90 _$E280
// FUNCTION: STBC 0x006adaa0 _$E286
// FUNCTION: STBC 0x006adab0 _$E285
// FUNCTION: STBC 0x006adac0 _$E291
// FUNCTION: STBC 0x006adad0 _$E290
// FUNCTION: STBC 0x006adae0 _$E295
// FUNCTION: STBC 0x006adaf0 _$E294
// FUNCTION: STBC 0x006adb00 _$E300
// FUNCTION: STBC 0x006adb10 _$E299
// FUNCTION: STBC 0x006adb20 _$E304
// FUNCTION: STBC 0x006adb30 _$E303
// FUNCTION: STBC 0x006adb40 _$E308
// FUNCTION: STBC 0x006adb50 _$E307
// FUNCTION: STBC 0x006adb60 _$E312
// FUNCTION: STBC 0x006adb70 _$E311
// FUNCTION: STBC 0x006adb80 _$E316
// FUNCTION: STBC 0x006adb90 _$E315
// FUNCTION: STBC 0x006adba0 _$E321
// FUNCTION: STBC 0x006adbb0 _$E320
// FUNCTION: STBC 0x006adbc0 _$E325
// FUNCTION: STBC 0x006adbd0 _$E324
// FUNCTION: STBC 0x006adbe0 _$E329
// FUNCTION: STBC 0x006adbf0 _$E328
// FUNCTION: STBC 0x006adc00 _$E333
// FUNCTION: STBC 0x006adc10 _$E332
// FUNCTION: STBC 0x006adc20 _$E339
// FUNCTION: STBC 0x006adc30 _$E338
// FUNCTION: STBC 0x006adc40 _$E344
// FUNCTION: STBC 0x006adc50 _$E343
// FUNCTION: STBC 0x006adc60 _$E349
// FUNCTION: STBC 0x006adc70 _$E348
// FUNCTION: STBC 0x006adc80 _$E353
// FUNCTION: STBC 0x006adc90 _$E352
// FUNCTION: STBC 0x006adca0 _$E358
// FUNCTION: STBC 0x006adcb0 _$E357
// FUNCTION: STBC 0x006adcc0 _$E362
// FUNCTION: STBC 0x006adcd0 _$E361
// FUNCTION: STBC 0x006adce0 _$E366
// FUNCTION: STBC 0x006adcf0 _$E365
// FUNCTION: STBC 0x006add00 _$E371
// FUNCTION: STBC 0x006add10 _$E370
// FUNCTION: STBC 0x006add20 _$E375
// FUNCTION: STBC 0x006add30 _$E374
// FUNCTION: STBC 0x006add40 _$E380
// FUNCTION: STBC 0x006add50 _$E379
// FUNCTION: STBC 0x006add60 _$E384
// FUNCTION: STBC 0x006add70 _$E383
// FUNCTION: STBC 0x006add80 _$E388
// FUNCTION: STBC 0x006add90 _$E387
// FUNCTION: STBC 0x006adda0 _$E393
// FUNCTION: STBC 0x006addb0 _$E392
// FUNCTION: STBC 0x006addc0 _$E398
// FUNCTION: STBC 0x006addd0 _$E397
// FUNCTION: STBC 0x006adde0 _$E402
// FUNCTION: STBC 0x006addf0 _$E401
// FUNCTION: STBC 0x006ade00 _$E406
// FUNCTION: STBC 0x006ade10 _$E405
// FUNCTION: STBC 0x006ade20 _$E411
// FUNCTION: STBC 0x006ade30 _$E410
// FUNCTION: STBC 0x006ade40 _$E415
// FUNCTION: STBC 0x006ade50 _$E414
// FUNCTION: STBC 0x006ade60 _$E419
// FUNCTION: STBC 0x006ade70 _$E418
// FUNCTION: STBC 0x006ade80 _$E423
// FUNCTION: STBC 0x006ade90 _$E422
// FUNCTION: STBC 0x006adea0 _$E427
// FUNCTION: STBC 0x006adeb0 _$E426
// FUNCTION: STBC 0x006adec0 _$E436
// FUNCTION: STBC 0x006aded0 _$E435
// FUNCTION: STBC 0x006adee0 _$E441
// FUNCTION: STBC 0x006adef0 _$E440
// FUNCTION: STBC 0x006adf00 _$E445
// FUNCTION: STBC 0x006adf10 _$E444
// FUNCTION: STBC 0x006adf20 _$E450
// FUNCTION: STBC 0x006adf30 _$E449
// FUNCTION: STBC 0x006adf40 _$E455
// FUNCTION: STBC 0x006adf50 _$E454

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x006adf60 _$E474
// FUNCTION: STBC 0x006adf70 _$E471
// FUNCTION: STBC 0x006adf80 _$E473
// FUNCTION: STBC 0x006adf90 _$E472
// DATA: STBC 0x00995988
TGMovieModule g_kTGMovieModule;		// g_k and the class's name, which fits retail's .bss order

/*
================
TGMovieModule::TGMovieModule
================
*/
// FUNCTION: STBC 0x006adfb0
TGMovieModule::TGMovieModule( void ) : TGModule( 0x80000000 ) {
}

/*
================
TGMovieModule::Terminate
================
*/
// FUNCTION: STBC 0x006adfd0
void TGMovieModule::Terminate( void ) {
}

/*
================
TGMovieModule::Initialize

The startup: the creators of the movie classes.
================
*/
// FUNCTION: STBC 0x006adfe0
void TGMovieModule::Initialize( void ) {
	TGObject::RegisterCreator( CT_TG_MOVIE_ACTION, CreateTGMovieAction );
	TGObject::RegisterCreator( CT_TG_CREDIT_ACTION, CreateTGCreditAction );
}

/*
================
TGMovieModule::CreateTGMovieAction
================
*/
// FUNCTION: STBC 0x006ae150
TGObject *TGMovieModule::CreateTGMovieAction( long id ) {
	return new TGMovieAction( id );
}

/*
================
TGMovieModule::CreateTGCreditAction
================
*/
// FUNCTION: STBC 0x006ae250
TGObject *TGMovieModule::CreateTGCreditAction( long id ) {
	return new TGCreditAction( id );
}

/*
================
TGMovieModule::Update

Each frame the credits move on to the application's clock.
================
*/
// FUNCTION: STBC 0x006ae280
void TGMovieModule::Update( void ) {
	TGCreditAction::UpdateFades( NiApplication::application->GetCurrentTime() );
}

/*
================
TGMovieModule::Unload

The movies stop, and the display mode comes back.
================
*/
// FUNCTION: STBC 0x006ae2a0
void TGMovieModule::Unload( void ) {
	g_kMovieManager.StopAllMovies();
	g_kMovieManager.SwitchOutOfMovieMode();
}
