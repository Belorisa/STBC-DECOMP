/*
===============================================================================

	TGLocalizationModule.cpp

===============================================================================
*/

#include <iostream>

#include "TGLocalizationModule.h"
#include "NiMain.h"
#include "PyEmbed.h"
#include "TGLocalizationDatabase.h"
#include "TGLocalizationManager.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006cefb0 _$E476
// FUNCTION: STBC 0x006cefd0 _$E475

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ce440 _$E36
// FUNCTION: STBC 0x006ce450 _$E33
// FUNCTION: STBC 0x006ce460 _$E35
// FUNCTION: STBC 0x006ce470 _$E34
// FUNCTION: STBC 0x006ce480 _$E42
// FUNCTION: STBC 0x006ce490 _$E39
// FUNCTION: STBC 0x006ce4a0 _$E41
// FUNCTION: STBC 0x006ce4b0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ce4c0 _$E77
// FUNCTION: STBC 0x006ce4d0 _$E76
// FUNCTION: STBC 0x006ce4e0 _$E81
// FUNCTION: STBC 0x006ce4f0 _$E80
// FUNCTION: STBC 0x006ce500 _$E101
// FUNCTION: STBC 0x006ce510 _$E100
// FUNCTION: STBC 0x006ce520 _$E105
// FUNCTION: STBC 0x006ce530 _$E104
// FUNCTION: STBC 0x006ce540 _$E109
// FUNCTION: STBC 0x006ce550 _$E108
// FUNCTION: STBC 0x006ce560 _$E113
// FUNCTION: STBC 0x006ce570 _$E112
// FUNCTION: STBC 0x006ce580 _$E119
// FUNCTION: STBC 0x006ce590 _$E118
// FUNCTION: STBC 0x006ce5a0 _$E130
// FUNCTION: STBC 0x006ce5b0 _$E129
// FUNCTION: STBC 0x006ce5c0 _$E144
// FUNCTION: STBC 0x006ce5d0 _$E143
// FUNCTION: STBC 0x006ce5e0 _$E149
// FUNCTION: STBC 0x006ce5f0 _$E148
// FUNCTION: STBC 0x006ce600 _$E158
// FUNCTION: STBC 0x006ce610 _$E157
// FUNCTION: STBC 0x006ce620 _$E162
// FUNCTION: STBC 0x006ce630 _$E161
// FUNCTION: STBC 0x006ce640 _$E169
// FUNCTION: STBC 0x006ce650 _$E168
// FUNCTION: STBC 0x006ce660 _$E176
// FUNCTION: STBC 0x006ce670 _$E175
// FUNCTION: STBC 0x006ce680 _$E186
// FUNCTION: STBC 0x006ce690 _$E185
// FUNCTION: STBC 0x006ce6a0 _$E190
// FUNCTION: STBC 0x006ce6b0 _$E189
// FUNCTION: STBC 0x006ce6c0 _$E195
// FUNCTION: STBC 0x006ce6d0 _$E194
// FUNCTION: STBC 0x006ce6e0 _$E200
// FUNCTION: STBC 0x006ce6f0 _$E199
// FUNCTION: STBC 0x006ce700 _$E209
// FUNCTION: STBC 0x006ce710 _$E208
// FUNCTION: STBC 0x006ce720 _$E213
// FUNCTION: STBC 0x006ce730 _$E212
// FUNCTION: STBC 0x006ce740 _$E220
// FUNCTION: STBC 0x006ce750 _$E219
// FUNCTION: STBC 0x006ce760 _$E224
// FUNCTION: STBC 0x006ce770 _$E223
// FUNCTION: STBC 0x006ce780 _$E230
// FUNCTION: STBC 0x006ce790 _$E229
// FUNCTION: STBC 0x006ce7a0 _$E234
// FUNCTION: STBC 0x006ce7b0 _$E233
// FUNCTION: STBC 0x006ce7c0 _$E238
// FUNCTION: STBC 0x006ce7d0 _$E237
// FUNCTION: STBC 0x006ce7e0 _$E242
// FUNCTION: STBC 0x006ce7f0 _$E241
// FUNCTION: STBC 0x006ce800 _$E246
// FUNCTION: STBC 0x006ce810 _$E245
// FUNCTION: STBC 0x006ce820 _$E250
// FUNCTION: STBC 0x006ce830 _$E249
// FUNCTION: STBC 0x006ce840 _$E254
// FUNCTION: STBC 0x006ce850 _$E253
// FUNCTION: STBC 0x006ce860 _$E258
// FUNCTION: STBC 0x006ce870 _$E257
// FUNCTION: STBC 0x006ce880 _$E262
// FUNCTION: STBC 0x006ce890 _$E261
// FUNCTION: STBC 0x006ce8a0 _$E266
// FUNCTION: STBC 0x006ce8b0 _$E265
// FUNCTION: STBC 0x006ce8c0 _$E271
// FUNCTION: STBC 0x006ce8d0 _$E270
// FUNCTION: STBC 0x006ce8e0 _$E276
// FUNCTION: STBC 0x006ce8f0 _$E275
// FUNCTION: STBC 0x006ce900 _$E280
// FUNCTION: STBC 0x006ce910 _$E279
// FUNCTION: STBC 0x006ce920 _$E285
// FUNCTION: STBC 0x006ce930 _$E284
// FUNCTION: STBC 0x006ce940 _$E289
// FUNCTION: STBC 0x006ce950 _$E288
// FUNCTION: STBC 0x006ce960 _$E293
// FUNCTION: STBC 0x006ce970 _$E292
// FUNCTION: STBC 0x006ce980 _$E297
// FUNCTION: STBC 0x006ce990 _$E296
// FUNCTION: STBC 0x006ce9a0 _$E301
// FUNCTION: STBC 0x006ce9b0 _$E300
// FUNCTION: STBC 0x006ce9c0 _$E306
// FUNCTION: STBC 0x006ce9d0 _$E305
// FUNCTION: STBC 0x006ce9e0 _$E310
// FUNCTION: STBC 0x006ce9f0 _$E309
// FUNCTION: STBC 0x006cea00 _$E314
// FUNCTION: STBC 0x006cea10 _$E313
// FUNCTION: STBC 0x006cea20 _$E318
// FUNCTION: STBC 0x006cea30 _$E317
// FUNCTION: STBC 0x006cea40 _$E324
// FUNCTION: STBC 0x006cea50 _$E323
// FUNCTION: STBC 0x006cea60 _$E329
// FUNCTION: STBC 0x006cea70 _$E328
// FUNCTION: STBC 0x006cea80 _$E334
// FUNCTION: STBC 0x006cea90 _$E333
// FUNCTION: STBC 0x006ceaa0 _$E338
// FUNCTION: STBC 0x006ceab0 _$E337
// FUNCTION: STBC 0x006ceac0 _$E343
// FUNCTION: STBC 0x006cead0 _$E342
// FUNCTION: STBC 0x006ceae0 _$E347
// FUNCTION: STBC 0x006ceaf0 _$E346
// FUNCTION: STBC 0x006ceb00 _$E351
// FUNCTION: STBC 0x006ceb10 _$E350
// FUNCTION: STBC 0x006ceb20 _$E356
// FUNCTION: STBC 0x006ceb30 _$E355
// FUNCTION: STBC 0x006ceb40 _$E360
// FUNCTION: STBC 0x006ceb50 _$E359
// FUNCTION: STBC 0x006ceb60 _$E365
// FUNCTION: STBC 0x006ceb70 _$E364
// FUNCTION: STBC 0x006ceb80 _$E369
// FUNCTION: STBC 0x006ceb90 _$E368
// FUNCTION: STBC 0x006ceba0 _$E373
// FUNCTION: STBC 0x006cebb0 _$E372
// FUNCTION: STBC 0x006cebc0 _$E378
// FUNCTION: STBC 0x006cebd0 _$E377
// FUNCTION: STBC 0x006cebe0 _$E383
// FUNCTION: STBC 0x006cebf0 _$E382
// FUNCTION: STBC 0x006cec00 _$E387
// FUNCTION: STBC 0x006cec10 _$E386
// FUNCTION: STBC 0x006cec20 _$E391
// FUNCTION: STBC 0x006cec30 _$E390
// FUNCTION: STBC 0x006cec40 _$E396
// FUNCTION: STBC 0x006cec50 _$E395
// FUNCTION: STBC 0x006cec60 _$E400
// FUNCTION: STBC 0x006cec70 _$E399
// FUNCTION: STBC 0x006cec80 _$E404
// FUNCTION: STBC 0x006cec90 _$E403
// FUNCTION: STBC 0x006ceca0 _$E408
// FUNCTION: STBC 0x006cecb0 _$E407
// FUNCTION: STBC 0x006cecc0 _$E412
// FUNCTION: STBC 0x006cecd0 _$E411
// FUNCTION: STBC 0x006cece0 _$E421
// FUNCTION: STBC 0x006cecf0 _$E420
// FUNCTION: STBC 0x006ced00 _$E426
// FUNCTION: STBC 0x006ced10 _$E425
// FUNCTION: STBC 0x006ced20 _$E430
// FUNCTION: STBC 0x006ced30 _$E429
// FUNCTION: STBC 0x006ced40 _$E435
// FUNCTION: STBC 0x006ced50 _$E434
// FUNCTION: STBC 0x006ced60 _$E440
// FUNCTION: STBC 0x006ced70 _$E439

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x006ced80 _$E466
// FUNCTION: STBC 0x006ced90 _$E463
// FUNCTION: STBC 0x006ceda0 _$E465
// FUNCTION: STBC 0x006cedb0 _$E464
// DATA: STBC 0x00997dd0
TGLocalizationModule localizationModule;		// invented name

/*
================
TGLocalizationModule::TGLocalizationModule
================
*/
// FUNCTION: STBC 0x006cedd0
TGLocalizationModule::TGLocalizationModule( void ) : TGModule( (unsigned int)-1 ) {
}

/*
================
TGLocalizationModule::Initialize

The startup: the databases' state functions.
================
*/
// FUNCTION: STBC 0x006cedf0
void TGLocalizationModule::Initialize( void ) {
	RegisterStateFunctions();
}

/*
================
TGLocalizationModule::Load
================
*/
// FUNCTION: STBC 0x006cee00
void TGLocalizationModule::Load( void ) {
}

/*
================
TGLocalizationModule::Unload

Drops every database the manager holds.
================
*/
// FUNCTION: STBC 0x006cee10
void TGLocalizationModule::Unload( void ) {
	g_kLocalizationManager.DeleteAll();
	g_kLocalizationManager.Purge();
}

/*
================
TGLocalizationModule::Terminate
================
*/
// FUNCTION: STBC 0x006cee30
void TGLocalizationModule::Terminate( void ) {
}

/*
================
TGLocalizationModule::RegisterStateFunctions
================
*/
// FUNCTION: STBC 0x006cee40
void TGLocalizationModule::RegisterStateFunctions( void ) {
	PyEmbed::AddGetStateFunction( TGLocDBWrapperSerialize, "TGLocalizationDatabase" );
	PyEmbed::AddSetStateFunction( TGLocDBWrapperUnserialize, "TGLocalizationDatabase" );
}
