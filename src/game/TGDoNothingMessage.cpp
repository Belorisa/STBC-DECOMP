/*
===============================================================================

	TGDoNothingMessage.cpp

===============================================================================
*/

#include <iostream>
#include "TGDoNothingMessage.h"
#include "TGNetwork.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bdf20 _$E462
// FUNCTION: STBC 0x006bdf40 _$E461

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bdda0 _$E36
// FUNCTION: STBC 0x006bddb0 _$E33
// FUNCTION: STBC 0x006bddc0 _$E35
// FUNCTION: STBC 0x006bddd0 _$E34
// FUNCTION: STBC 0x006bdde0 _$E42
// FUNCTION: STBC 0x006bddf0 _$E39
// FUNCTION: STBC 0x006bde00 _$E41
// FUNCTION: STBC 0x006bde10 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bde20 _$E89
// FUNCTION: STBC 0x006bde30 _$E88
// FUNCTION: STBC 0x006bde40 _$E93
// FUNCTION: STBC 0x006bde50 _$E92
// FUNCTION: STBC 0x006bde60 _$E113
// FUNCTION: STBC 0x006bde70 _$E112
// FUNCTION: STBC 0x006bde80 _$E117
// FUNCTION: STBC 0x006bde90 _$E116
// FUNCTION: STBC 0x006bdea0 _$E121
// FUNCTION: STBC 0x006bdeb0 _$E120
// FUNCTION: STBC 0x006bdec0 _$E125
// FUNCTION: STBC 0x006bded0 _$E124
// FUNCTION: STBC 0x006bdee0 _$E131
// FUNCTION: STBC 0x006bdef0 _$E130
// FUNCTION: STBC 0x006bdf00 _$E142
// FUNCTION: STBC 0x006bdf10 _$E141
// FUNCTION: STBC 0x006bdf50 _$E156
// FUNCTION: STBC 0x006bdf60 _$E155
// FUNCTION: STBC 0x006bdf70 _$E161
// FUNCTION: STBC 0x006bdf80 _$E160
// FUNCTION: STBC 0x006bdf90 _$E170
// FUNCTION: STBC 0x006bdfa0 _$E169
// FUNCTION: STBC 0x006bdfb0 _$E174
// FUNCTION: STBC 0x006bdfc0 _$E173
// FUNCTION: STBC 0x006bdfd0 _$E181
// FUNCTION: STBC 0x006bdfe0 _$E180
// FUNCTION: STBC 0x006bdff0 _$E188
// FUNCTION: STBC 0x006be000 _$E187
// FUNCTION: STBC 0x006be010 _$E198
// FUNCTION: STBC 0x006be020 _$E197
// FUNCTION: STBC 0x006be030 _$E202
// FUNCTION: STBC 0x006be040 _$E201
// FUNCTION: STBC 0x006be050 _$E207
// FUNCTION: STBC 0x006be060 _$E206
// FUNCTION: STBC 0x006be070 _$E212
// FUNCTION: STBC 0x006be080 _$E211
// FUNCTION: STBC 0x006be090 _$E221
// FUNCTION: STBC 0x006be0a0 _$E220
// FUNCTION: STBC 0x006be0b0 _$E225
// FUNCTION: STBC 0x006be0c0 _$E224
// FUNCTION: STBC 0x006be0d0 _$E232
// FUNCTION: STBC 0x006be0e0 _$E231
// FUNCTION: STBC 0x006be0f0 _$E236
// FUNCTION: STBC 0x006be100 _$E235
// FUNCTION: STBC 0x006be110 _$E242
// FUNCTION: STBC 0x006be120 _$E241
// FUNCTION: STBC 0x006be130 _$E246
// FUNCTION: STBC 0x006be140 _$E245
// FUNCTION: STBC 0x006be150 _$E250
// FUNCTION: STBC 0x006be160 _$E249
// FUNCTION: STBC 0x006be170 _$E254
// FUNCTION: STBC 0x006be180 _$E253
// FUNCTION: STBC 0x006be190 _$E258
// FUNCTION: STBC 0x006be1a0 _$E257
// FUNCTION: STBC 0x006be1b0 _$E262
// FUNCTION: STBC 0x006be1c0 _$E261
// FUNCTION: STBC 0x006be1d0 _$E266
// FUNCTION: STBC 0x006be1e0 _$E265
// FUNCTION: STBC 0x006be1f0 _$E270
// FUNCTION: STBC 0x006be200 _$E269
// FUNCTION: STBC 0x006be210 _$E274
// FUNCTION: STBC 0x006be220 _$E273
// FUNCTION: STBC 0x006be230 _$E278
// FUNCTION: STBC 0x006be240 _$E277
// FUNCTION: STBC 0x006be250 _$E283
// FUNCTION: STBC 0x006be260 _$E282
// FUNCTION: STBC 0x006be270 _$E288
// FUNCTION: STBC 0x006be280 _$E287
// FUNCTION: STBC 0x006be290 _$E292
// FUNCTION: STBC 0x006be2a0 _$E291
// FUNCTION: STBC 0x006be2b0 _$E297
// FUNCTION: STBC 0x006be2c0 _$E296
// FUNCTION: STBC 0x006be2d0 _$E301
// FUNCTION: STBC 0x006be2e0 _$E300
// FUNCTION: STBC 0x006be2f0 _$E305
// FUNCTION: STBC 0x006be300 _$E304
// FUNCTION: STBC 0x006be310 _$E309
// FUNCTION: STBC 0x006be320 _$E308
// FUNCTION: STBC 0x006be330 _$E313
// FUNCTION: STBC 0x006be340 _$E312
// FUNCTION: STBC 0x006be350 _$E318
// FUNCTION: STBC 0x006be360 _$E317
// FUNCTION: STBC 0x006be370 _$E322
// FUNCTION: STBC 0x006be380 _$E321
// FUNCTION: STBC 0x006be390 _$E326
// FUNCTION: STBC 0x006be3a0 _$E325
// FUNCTION: STBC 0x006be3b0 _$E330
// FUNCTION: STBC 0x006be3c0 _$E329
// FUNCTION: STBC 0x006be3d0 _$E336
// FUNCTION: STBC 0x006be3e0 _$E335
// FUNCTION: STBC 0x006be3f0 _$E341
// FUNCTION: STBC 0x006be400 _$E340
// FUNCTION: STBC 0x006be410 _$E346
// FUNCTION: STBC 0x006be420 _$E345
// FUNCTION: STBC 0x006be430 _$E350
// FUNCTION: STBC 0x006be440 _$E349
// FUNCTION: STBC 0x006be450 _$E355
// FUNCTION: STBC 0x006be460 _$E354
// FUNCTION: STBC 0x006be470 _$E359
// FUNCTION: STBC 0x006be480 _$E358
// FUNCTION: STBC 0x006be490 _$E363
// FUNCTION: STBC 0x006be4a0 _$E362
// FUNCTION: STBC 0x006be4b0 _$E368
// FUNCTION: STBC 0x006be4c0 _$E367
// FUNCTION: STBC 0x006be4d0 _$E372
// FUNCTION: STBC 0x006be4e0 _$E371
// FUNCTION: STBC 0x006be4f0 _$E377
// FUNCTION: STBC 0x006be500 _$E376
// FUNCTION: STBC 0x006be510 _$E381
// FUNCTION: STBC 0x006be520 _$E380
// FUNCTION: STBC 0x006be530 _$E385
// FUNCTION: STBC 0x006be540 _$E384
// FUNCTION: STBC 0x006be550 _$E390
// FUNCTION: STBC 0x006be560 _$E389
// FUNCTION: STBC 0x006be570 _$E395
// FUNCTION: STBC 0x006be580 _$E394
// FUNCTION: STBC 0x006be590 _$E399
// FUNCTION: STBC 0x006be5a0 _$E398
// FUNCTION: STBC 0x006be5b0 _$E403
// FUNCTION: STBC 0x006be5c0 _$E402
// FUNCTION: STBC 0x006be5d0 _$E408
// FUNCTION: STBC 0x006be5e0 _$E407
// FUNCTION: STBC 0x006be5f0 _$E412
// FUNCTION: STBC 0x006be600 _$E411
// FUNCTION: STBC 0x006be610 _$E416
// FUNCTION: STBC 0x006be620 _$E415
// FUNCTION: STBC 0x006be630 _$E420
// FUNCTION: STBC 0x006be640 _$E419
// FUNCTION: STBC 0x006be650 _$E424
// FUNCTION: STBC 0x006be660 _$E423
// FUNCTION: STBC 0x006be670 _$E433
// FUNCTION: STBC 0x006be680 _$E432
// FUNCTION: STBC 0x006be690 _$E438
// FUNCTION: STBC 0x006be6a0 _$E437
// FUNCTION: STBC 0x006be6b0 _$E442
// FUNCTION: STBC 0x006be6c0 _$E441
// FUNCTION: STBC 0x006be6d0 _$E447
// FUNCTION: STBC 0x006be6e0 _$E446
// FUNCTION: STBC 0x006be6f0 _$E452
// FUNCTION: STBC 0x006be700 _$E451

/*
================
TGDoNothingMessage::RegisterMessageType
================
*/
// FUNCTION: STBC 0x006bdc30
void TGDoNothingMessage::RegisterMessageType( void ) {
	TGNetwork::RegisterMessageType( TGDONOTHINGMESSAGE_TYPE, UnSerialize );
}

/*
================
TGDoNothingMessage::TGDoNothingMessage
================
*/
// FUNCTION: STBC 0x006bdc40 ??0TGDoNothingMessage@@QAE@XZ
TGDoNothingMessage::TGDoNothingMessage( void ) {
	// BUG: redundant: builds and destroys a second TGMessage that is never used (the base constructor already ran)
	TGMessage message;
}

/*
================
TGDoNothingMessage::~TGDoNothingMessage
================
*/
// FUNCTION: STBC 0x006bdcd0
TGDoNothingMessage::~TGDoNothingMessage( void ) {
}

/*
================
TGDoNothingMessage::Serialize

Writes the type byte, all the message holds; 0 when it doesn't fit.
================
*/
// FUNCTION: STBC 0x006bdce0
int TGDoNothingMessage::Serialize( char *buffer, int bufferSize ) {
	if ( bufferSize < GetBufferSpaceRequired() ) {
		return 0;
	}

	*buffer = GetType();
	return sizeof( char );
}

/*
================
TGDoNothingMessage::UnSerialize

The message carries nothing, so there is nothing to read.
================
*/
// FUNCTION: STBC 0x006bdd10
TGMessage *TGDoNothingMessage::UnSerialize( char *buffer ) {
	return new TGDoNothingMessage;
}

/*
================
TGDoNothingMessage::TGDoNothingMessage
================
*/
// FUNCTION: STBC 0x006bdd40 ??0TGDoNothingMessage@@QAE@ABV0@@Z
TGDoNothingMessage::TGDoNothingMessage( const TGDoNothingMessage &message ) : TGMessage( message ) {
}

/*
================
TGDoNothingMessage::Copy
================
*/
// FUNCTION: STBC 0x006bdd60
TGMessage *TGDoNothingMessage::Copy( void ) {
	return new TGDoNothingMessage( *this );
}

/*
================
TGDoNothingMessage::GetBufferSpaceRequired

The size Serialize writes.
================
*/
// FUNCTION: STBC 0x006bdd90
int TGDoNothingMessage::GetBufferSpaceRequired( void ) {
	return sizeof( char );
}
