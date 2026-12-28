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
// FUNCTION: STBC 0x006ae2c0 _$E447
// FUNCTION: STBC 0x006ae2e0 _$E446

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ad620 _$E32
// FUNCTION: STBC 0x006ad630 _$E29
// FUNCTION: STBC 0x006ad640 _$E31
// FUNCTION: STBC 0x006ad650 _$E30
// FUNCTION: STBC 0x006ad660 _$E38
// FUNCTION: STBC 0x006ad670 _$E35
// FUNCTION: STBC 0x006ad680 _$E37
// FUNCTION: STBC 0x006ad690 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ad6a0 _$E84
// FUNCTION: STBC 0x006ad6b0 _$E83
// FUNCTION: STBC 0x006ad6c0 _$E135
// FUNCTION: STBC 0x006ad6d0 _$E134
// FUNCTION: STBC 0x006ad6e0 _$E142
// FUNCTION: STBC 0x006ad6f0 _$E141
// FUNCTION: STBC 0x006ad700 _$E155
// FUNCTION: STBC 0x006ad710 _$E154
// FUNCTION: STBC 0x006ad720 _$E88
// FUNCTION: STBC 0x006ad730 _$E87
// FUNCTION: STBC 0x006ad740 _$E92
// FUNCTION: STBC 0x006ad750 _$E91
// FUNCTION: STBC 0x006ad760 _$E96
// FUNCTION: STBC 0x006ad770 _$E95
// FUNCTION: STBC 0x006ad780 _$E100
// FUNCTION: STBC 0x006ad790 _$E99
// FUNCTION: STBC 0x006ad7a0 _$E122
// FUNCTION: STBC 0x006ad7b0 _$E121
// FUNCTION: STBC 0x006ad7c0 _$E127
// FUNCTION: STBC 0x006ad7d0 _$E126
// FUNCTION: STBC 0x006ad7e0 _$E162
// FUNCTION: STBC 0x006ad7f0 _$E161
// FUNCTION: STBC 0x006ad800 _$E131
// FUNCTION: STBC 0x006ad810 _$E130
// FUNCTION: STBC 0x006ad820 _$E166
// FUNCTION: STBC 0x006ad830 _$E165
// FUNCTION: STBC 0x006ad840 _$E173
// FUNCTION: STBC 0x006ad850 _$E172
// FUNCTION: STBC 0x006ad860 _$E189
// FUNCTION: STBC 0x006ad870 _$E188
// FUNCTION: STBC 0x006ad880 _$E193
// FUNCTION: STBC 0x006ad890 _$E192
// FUNCTION: STBC 0x006ad8a0 _$E198
// FUNCTION: STBC 0x006ad8b0 _$E197
// FUNCTION: STBC 0x006ad8c0 _$E206
// FUNCTION: STBC 0x006ad8d0 _$E205
// FUNCTION: STBC 0x006ad8e0 _$E210
// FUNCTION: STBC 0x006ad8f0 _$E209
// FUNCTION: STBC 0x006ad900 _$E214
// FUNCTION: STBC 0x006ad910 _$E213
// FUNCTION: STBC 0x006ad920 _$E221
// FUNCTION: STBC 0x006ad930 _$E220
// FUNCTION: STBC 0x006ad940 _$E225
// FUNCTION: STBC 0x006ad950 _$E224
// FUNCTION: STBC 0x006ad960 _$E231
// FUNCTION: STBC 0x006ad970 _$E230
// FUNCTION: STBC 0x006ad980 _$E235
// FUNCTION: STBC 0x006ad990 _$E234
// FUNCTION: STBC 0x006ad9a0 _$E239
// FUNCTION: STBC 0x006ad9b0 _$E238
// FUNCTION: STBC 0x006ad9c0 _$E243
// FUNCTION: STBC 0x006ad9d0 _$E242
// FUNCTION: STBC 0x006ad9e0 _$E247
// FUNCTION: STBC 0x006ad9f0 _$E246
// FUNCTION: STBC 0x006ada00 _$E251
// FUNCTION: STBC 0x006ada10 _$E250
// FUNCTION: STBC 0x006ada20 _$E255
// FUNCTION: STBC 0x006ada30 _$E254
// FUNCTION: STBC 0x006ada40 _$E259
// FUNCTION: STBC 0x006ada50 _$E258
// FUNCTION: STBC 0x006ada60 _$E263
// FUNCTION: STBC 0x006ada70 _$E262
// FUNCTION: STBC 0x006ada80 _$E267
// FUNCTION: STBC 0x006ada90 _$E266
// FUNCTION: STBC 0x006adaa0 _$E271
// FUNCTION: STBC 0x006adab0 _$E270
// FUNCTION: STBC 0x006adac0 _$E276
// FUNCTION: STBC 0x006adad0 _$E275
// FUNCTION: STBC 0x006adae0 _$E280
// FUNCTION: STBC 0x006adaf0 _$E279
// FUNCTION: STBC 0x006adb00 _$E285
// FUNCTION: STBC 0x006adb10 _$E284
// FUNCTION: STBC 0x006adb20 _$E289
// FUNCTION: STBC 0x006adb30 _$E288
// FUNCTION: STBC 0x006adb40 _$E293
// FUNCTION: STBC 0x006adb50 _$E292
// FUNCTION: STBC 0x006adb60 _$E297
// FUNCTION: STBC 0x006adb70 _$E296
// FUNCTION: STBC 0x006adb80 _$E301
// FUNCTION: STBC 0x006adb90 _$E300
// FUNCTION: STBC 0x006adba0 _$E306
// FUNCTION: STBC 0x006adbb0 _$E305
// FUNCTION: STBC 0x006adbc0 _$E310
// FUNCTION: STBC 0x006adbd0 _$E309
// FUNCTION: STBC 0x006adbe0 _$E314
// FUNCTION: STBC 0x006adbf0 _$E313
// FUNCTION: STBC 0x006adc00 _$E318
// FUNCTION: STBC 0x006adc10 _$E317
// FUNCTION: STBC 0x006adc20 _$E324
// FUNCTION: STBC 0x006adc30 _$E323
// FUNCTION: STBC 0x006adc40 _$E329
// FUNCTION: STBC 0x006adc50 _$E328
// FUNCTION: STBC 0x006adc60 _$E334
// FUNCTION: STBC 0x006adc70 _$E333
// FUNCTION: STBC 0x006adc80 _$E338
// FUNCTION: STBC 0x006adc90 _$E337
// FUNCTION: STBC 0x006adca0 _$E343
// FUNCTION: STBC 0x006adcb0 _$E342
// FUNCTION: STBC 0x006adcc0 _$E347
// FUNCTION: STBC 0x006adcd0 _$E346
// FUNCTION: STBC 0x006adce0 _$E351
// FUNCTION: STBC 0x006adcf0 _$E350
// FUNCTION: STBC 0x006add00 _$E356
// FUNCTION: STBC 0x006add10 _$E355
// FUNCTION: STBC 0x006add20 _$E360
// FUNCTION: STBC 0x006add30 _$E359
// FUNCTION: STBC 0x006add40 _$E365
// FUNCTION: STBC 0x006add50 _$E364
// FUNCTION: STBC 0x006add60 _$E369
// FUNCTION: STBC 0x006add70 _$E368
// FUNCTION: STBC 0x006add80 _$E373
// FUNCTION: STBC 0x006add90 _$E372
// FUNCTION: STBC 0x006adda0 _$E378
// FUNCTION: STBC 0x006addb0 _$E377
// FUNCTION: STBC 0x006addc0 _$E383
// FUNCTION: STBC 0x006addd0 _$E382
// FUNCTION: STBC 0x006adde0 _$E387
// FUNCTION: STBC 0x006addf0 _$E386
// FUNCTION: STBC 0x006ade00 _$E391
// FUNCTION: STBC 0x006ade10 _$E390
// FUNCTION: STBC 0x006ade20 _$E395
// FUNCTION: STBC 0x006ade30 _$E394
// FUNCTION: STBC 0x006ade40 _$E399
// FUNCTION: STBC 0x006ade50 _$E398
// FUNCTION: STBC 0x006ade60 _$E403
// FUNCTION: STBC 0x006ade70 _$E402
// FUNCTION: STBC 0x006ade80 _$E407
// FUNCTION: STBC 0x006ade90 _$E406
// FUNCTION: STBC 0x006adea0 _$E411
// FUNCTION: STBC 0x006adeb0 _$E410
// FUNCTION: STBC 0x006adec0 _$E415
// FUNCTION: STBC 0x006aded0 _$E414
// FUNCTION: STBC 0x006adee0 _$E420
// FUNCTION: STBC 0x006adef0 _$E419
// FUNCTION: STBC 0x006adf00 _$E424
// FUNCTION: STBC 0x006adf10 _$E423
// FUNCTION: STBC 0x006adf20 _$E429
// FUNCTION: STBC 0x006adf30 _$E428
// FUNCTION: STBC 0x006adf40 _$E434
// FUNCTION: STBC 0x006adf50 _$E433

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x006adf60 _$E439
// FUNCTION: STBC 0x006adf70 _$E436
// FUNCTION: STBC 0x006adf80 _$E438
// FUNCTION: STBC 0x006adf90 _$E437
// DATA: STBC 0x00995988
TGMovieModule movieModule;		// invented name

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
