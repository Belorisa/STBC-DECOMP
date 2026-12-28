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
// FUNCTION: STBC 0x006cefb0 _$E452
// FUNCTION: STBC 0x006cefd0 _$E451

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ce440 _$E32
// FUNCTION: STBC 0x006ce450 _$E29
// FUNCTION: STBC 0x006ce460 _$E31
// FUNCTION: STBC 0x006ce470 _$E30
// FUNCTION: STBC 0x006ce480 _$E38
// FUNCTION: STBC 0x006ce490 _$E35
// FUNCTION: STBC 0x006ce4a0 _$E37
// FUNCTION: STBC 0x006ce4b0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ce4c0 _$E70
// FUNCTION: STBC 0x006ce4d0 _$E69
// FUNCTION: STBC 0x006ce4e0 _$E74
// FUNCTION: STBC 0x006ce4f0 _$E73
// FUNCTION: STBC 0x006ce500 _$E78
// FUNCTION: STBC 0x006ce510 _$E77
// FUNCTION: STBC 0x006ce520 _$E82
// FUNCTION: STBC 0x006ce530 _$E81
// FUNCTION: STBC 0x006ce540 _$E86
// FUNCTION: STBC 0x006ce550 _$E85
// FUNCTION: STBC 0x006ce560 _$E90
// FUNCTION: STBC 0x006ce570 _$E89
// FUNCTION: STBC 0x006ce580 _$E112
// FUNCTION: STBC 0x006ce590 _$E111
// FUNCTION: STBC 0x006ce5a0 _$E119
// FUNCTION: STBC 0x006ce5b0 _$E118
// FUNCTION: STBC 0x006ce5c0 _$E132
// FUNCTION: STBC 0x006ce5d0 _$E131
// FUNCTION: STBC 0x006ce5e0 _$E137
// FUNCTION: STBC 0x006ce5f0 _$E136
// FUNCTION: STBC 0x006ce600 _$E144
// FUNCTION: STBC 0x006ce610 _$E143
// FUNCTION: STBC 0x006ce620 _$E148
// FUNCTION: STBC 0x006ce630 _$E147
// FUNCTION: STBC 0x006ce640 _$E152
// FUNCTION: STBC 0x006ce650 _$E151
// FUNCTION: STBC 0x006ce660 _$E159
// FUNCTION: STBC 0x006ce670 _$E158
// FUNCTION: STBC 0x006ce680 _$E169
// FUNCTION: STBC 0x006ce690 _$E168
// FUNCTION: STBC 0x006ce6a0 _$E173
// FUNCTION: STBC 0x006ce6b0 _$E172
// FUNCTION: STBC 0x006ce6c0 _$E178
// FUNCTION: STBC 0x006ce6d0 _$E177
// FUNCTION: STBC 0x006ce6e0 _$E190
// FUNCTION: STBC 0x006ce6f0 _$E189
// FUNCTION: STBC 0x006ce700 _$E194
// FUNCTION: STBC 0x006ce710 _$E193
// FUNCTION: STBC 0x006ce720 _$E198
// FUNCTION: STBC 0x006ce730 _$E197
// FUNCTION: STBC 0x006ce740 _$E205
// FUNCTION: STBC 0x006ce750 _$E204
// FUNCTION: STBC 0x006ce760 _$E209
// FUNCTION: STBC 0x006ce770 _$E208
// FUNCTION: STBC 0x006ce780 _$E215
// FUNCTION: STBC 0x006ce790 _$E214
// FUNCTION: STBC 0x006ce7a0 _$E219
// FUNCTION: STBC 0x006ce7b0 _$E218
// FUNCTION: STBC 0x006ce7c0 _$E223
// FUNCTION: STBC 0x006ce7d0 _$E222
// FUNCTION: STBC 0x006ce7e0 _$E227
// FUNCTION: STBC 0x006ce7f0 _$E226
// FUNCTION: STBC 0x006ce800 _$E231
// FUNCTION: STBC 0x006ce810 _$E230
// FUNCTION: STBC 0x006ce820 _$E235
// FUNCTION: STBC 0x006ce830 _$E234
// FUNCTION: STBC 0x006ce840 _$E239
// FUNCTION: STBC 0x006ce850 _$E238
// FUNCTION: STBC 0x006ce860 _$E243
// FUNCTION: STBC 0x006ce870 _$E242
// FUNCTION: STBC 0x006ce880 _$E247
// FUNCTION: STBC 0x006ce890 _$E246
// FUNCTION: STBC 0x006ce8a0 _$E251
// FUNCTION: STBC 0x006ce8b0 _$E250
// FUNCTION: STBC 0x006ce8c0 _$E255
// FUNCTION: STBC 0x006ce8d0 _$E254
// FUNCTION: STBC 0x006ce8e0 _$E260
// FUNCTION: STBC 0x006ce8f0 _$E259
// FUNCTION: STBC 0x006ce900 _$E264
// FUNCTION: STBC 0x006ce910 _$E263
// FUNCTION: STBC 0x006ce920 _$E269
// FUNCTION: STBC 0x006ce930 _$E268
// FUNCTION: STBC 0x006ce940 _$E273
// FUNCTION: STBC 0x006ce950 _$E272
// FUNCTION: STBC 0x006ce960 _$E277
// FUNCTION: STBC 0x006ce970 _$E276
// FUNCTION: STBC 0x006ce980 _$E281
// FUNCTION: STBC 0x006ce990 _$E280
// FUNCTION: STBC 0x006ce9a0 _$E285
// FUNCTION: STBC 0x006ce9b0 _$E284
// FUNCTION: STBC 0x006ce9c0 _$E290
// FUNCTION: STBC 0x006ce9d0 _$E289
// FUNCTION: STBC 0x006ce9e0 _$E294
// FUNCTION: STBC 0x006ce9f0 _$E293
// FUNCTION: STBC 0x006cea00 _$E298
// FUNCTION: STBC 0x006cea10 _$E297
// FUNCTION: STBC 0x006cea20 _$E302
// FUNCTION: STBC 0x006cea30 _$E301
// FUNCTION: STBC 0x006cea40 _$E308
// FUNCTION: STBC 0x006cea50 _$E307
// FUNCTION: STBC 0x006cea60 _$E313
// FUNCTION: STBC 0x006cea70 _$E312
// FUNCTION: STBC 0x006cea80 _$E318
// FUNCTION: STBC 0x006cea90 _$E317
// FUNCTION: STBC 0x006ceaa0 _$E322
// FUNCTION: STBC 0x006ceab0 _$E321
// FUNCTION: STBC 0x006ceac0 _$E327
// FUNCTION: STBC 0x006cead0 _$E326
// FUNCTION: STBC 0x006ceae0 _$E331
// FUNCTION: STBC 0x006ceaf0 _$E330
// FUNCTION: STBC 0x006ceb00 _$E335
// FUNCTION: STBC 0x006ceb10 _$E334
// FUNCTION: STBC 0x006ceb20 _$E340
// FUNCTION: STBC 0x006ceb30 _$E339
// FUNCTION: STBC 0x006ceb40 _$E344
// FUNCTION: STBC 0x006ceb50 _$E343
// FUNCTION: STBC 0x006ceb60 _$E349
// FUNCTION: STBC 0x006ceb70 _$E348
// FUNCTION: STBC 0x006ceb80 _$E353
// FUNCTION: STBC 0x006ceb90 _$E352
// FUNCTION: STBC 0x006ceba0 _$E357
// FUNCTION: STBC 0x006cebb0 _$E356
// FUNCTION: STBC 0x006cebc0 _$E362
// FUNCTION: STBC 0x006cebd0 _$E361
// FUNCTION: STBC 0x006cebe0 _$E367
// FUNCTION: STBC 0x006cebf0 _$E366
// FUNCTION: STBC 0x006cec00 _$E371
// FUNCTION: STBC 0x006cec10 _$E370
// FUNCTION: STBC 0x006cec20 _$E375
// FUNCTION: STBC 0x006cec30 _$E374
// FUNCTION: STBC 0x006cec40 _$E379
// FUNCTION: STBC 0x006cec50 _$E378
// FUNCTION: STBC 0x006cec60 _$E383
// FUNCTION: STBC 0x006cec70 _$E382
// FUNCTION: STBC 0x006cec80 _$E387
// FUNCTION: STBC 0x006cec90 _$E386
// FUNCTION: STBC 0x006ceca0 _$E391
// FUNCTION: STBC 0x006cecb0 _$E390
// FUNCTION: STBC 0x006cecc0 _$E395
// FUNCTION: STBC 0x006cecd0 _$E394
// FUNCTION: STBC 0x006cece0 _$E399
// FUNCTION: STBC 0x006cecf0 _$E398
// FUNCTION: STBC 0x006ced00 _$E404
// FUNCTION: STBC 0x006ced10 _$E403
// FUNCTION: STBC 0x006ced20 _$E408
// FUNCTION: STBC 0x006ced30 _$E407
// FUNCTION: STBC 0x006ced40 _$E413
// FUNCTION: STBC 0x006ced50 _$E412
// FUNCTION: STBC 0x006ced60 _$E418
// FUNCTION: STBC 0x006ced70 _$E417

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x006ced80 _$E444
// FUNCTION: STBC 0x006ced90 _$E441
// FUNCTION: STBC 0x006ceda0 _$E443
// FUNCTION: STBC 0x006cedb0 _$E442
// DATA: STBC 0x00997dd0
TGLocalizationModule localizationModule;		// invented name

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
