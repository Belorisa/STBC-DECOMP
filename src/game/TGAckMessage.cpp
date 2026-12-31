/*
===============================================================================

	TGAckMessage.cpp

===============================================================================
*/

#include <iostream>
#include "TGAckMessage.h"
#include "TGNetwork.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bd430 _$E462
// FUNCTION: STBC 0x006bd450 _$E461

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bd2b0 _$E36
// FUNCTION: STBC 0x006bd2c0 _$E33
// FUNCTION: STBC 0x006bd2d0 _$E35
// FUNCTION: STBC 0x006bd2e0 _$E34
// FUNCTION: STBC 0x006bd2f0 _$E42
// FUNCTION: STBC 0x006bd300 _$E39
// FUNCTION: STBC 0x006bd310 _$E41
// FUNCTION: STBC 0x006bd320 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bd330 _$E89
// FUNCTION: STBC 0x006bd340 _$E88
// FUNCTION: STBC 0x006bd350 _$E93
// FUNCTION: STBC 0x006bd360 _$E92
// FUNCTION: STBC 0x006bd370 _$E113
// FUNCTION: STBC 0x006bd380 _$E112
// FUNCTION: STBC 0x006bd390 _$E117
// FUNCTION: STBC 0x006bd3a0 _$E116
// FUNCTION: STBC 0x006bd3b0 _$E121
// FUNCTION: STBC 0x006bd3c0 _$E120
// FUNCTION: STBC 0x006bd3d0 _$E125
// FUNCTION: STBC 0x006bd3e0 _$E124
// FUNCTION: STBC 0x006bd3f0 _$E131
// FUNCTION: STBC 0x006bd400 _$E130
// FUNCTION: STBC 0x006bd410 _$E142
// FUNCTION: STBC 0x006bd420 _$E141
// FUNCTION: STBC 0x006bd460 _$E156
// FUNCTION: STBC 0x006bd470 _$E155
// FUNCTION: STBC 0x006bd480 _$E161
// FUNCTION: STBC 0x006bd490 _$E160
// FUNCTION: STBC 0x006bd4a0 _$E170
// FUNCTION: STBC 0x006bd4b0 _$E169
// FUNCTION: STBC 0x006bd4c0 _$E174
// FUNCTION: STBC 0x006bd4d0 _$E173
// FUNCTION: STBC 0x006bd4e0 _$E181
// FUNCTION: STBC 0x006bd4f0 _$E180
// FUNCTION: STBC 0x006bd500 _$E188
// FUNCTION: STBC 0x006bd510 _$E187
// FUNCTION: STBC 0x006bd520 _$E198
// FUNCTION: STBC 0x006bd530 _$E197
// FUNCTION: STBC 0x006bd540 _$E202
// FUNCTION: STBC 0x006bd550 _$E201
// FUNCTION: STBC 0x006bd560 _$E207
// FUNCTION: STBC 0x006bd570 _$E206
// FUNCTION: STBC 0x006bd580 _$E212
// FUNCTION: STBC 0x006bd590 _$E211
// FUNCTION: STBC 0x006bd5a0 _$E221
// FUNCTION: STBC 0x006bd5b0 _$E220
// FUNCTION: STBC 0x006bd5c0 _$E225
// FUNCTION: STBC 0x006bd5d0 _$E224
// FUNCTION: STBC 0x006bd5e0 _$E232
// FUNCTION: STBC 0x006bd5f0 _$E231
// FUNCTION: STBC 0x006bd600 _$E236
// FUNCTION: STBC 0x006bd610 _$E235
// FUNCTION: STBC 0x006bd620 _$E242
// FUNCTION: STBC 0x006bd630 _$E241
// FUNCTION: STBC 0x006bd640 _$E246
// FUNCTION: STBC 0x006bd650 _$E245
// FUNCTION: STBC 0x006bd660 _$E250
// FUNCTION: STBC 0x006bd670 _$E249
// FUNCTION: STBC 0x006bd680 _$E254
// FUNCTION: STBC 0x006bd690 _$E253
// FUNCTION: STBC 0x006bd6a0 _$E258
// FUNCTION: STBC 0x006bd6b0 _$E257
// FUNCTION: STBC 0x006bd6c0 _$E262
// FUNCTION: STBC 0x006bd6d0 _$E261
// FUNCTION: STBC 0x006bd6e0 _$E266
// FUNCTION: STBC 0x006bd6f0 _$E265
// FUNCTION: STBC 0x006bd700 _$E270
// FUNCTION: STBC 0x006bd710 _$E269
// FUNCTION: STBC 0x006bd720 _$E274
// FUNCTION: STBC 0x006bd730 _$E273
// FUNCTION: STBC 0x006bd740 _$E278
// FUNCTION: STBC 0x006bd750 _$E277
// FUNCTION: STBC 0x006bd760 _$E283
// FUNCTION: STBC 0x006bd770 _$E282
// FUNCTION: STBC 0x006bd780 _$E288
// FUNCTION: STBC 0x006bd790 _$E287
// FUNCTION: STBC 0x006bd7a0 _$E292
// FUNCTION: STBC 0x006bd7b0 _$E291
// FUNCTION: STBC 0x006bd7c0 _$E297
// FUNCTION: STBC 0x006bd7d0 _$E296
// FUNCTION: STBC 0x006bd7e0 _$E301
// FUNCTION: STBC 0x006bd7f0 _$E300
// FUNCTION: STBC 0x006bd800 _$E305
// FUNCTION: STBC 0x006bd810 _$E304
// FUNCTION: STBC 0x006bd820 _$E309
// FUNCTION: STBC 0x006bd830 _$E308
// FUNCTION: STBC 0x006bd840 _$E313
// FUNCTION: STBC 0x006bd850 _$E312
// FUNCTION: STBC 0x006bd860 _$E318
// FUNCTION: STBC 0x006bd870 _$E317
// FUNCTION: STBC 0x006bd880 _$E322
// FUNCTION: STBC 0x006bd890 _$E321
// FUNCTION: STBC 0x006bd8a0 _$E326
// FUNCTION: STBC 0x006bd8b0 _$E325
// FUNCTION: STBC 0x006bd8c0 _$E330
// FUNCTION: STBC 0x006bd8d0 _$E329
// FUNCTION: STBC 0x006bd8e0 _$E336
// FUNCTION: STBC 0x006bd8f0 _$E335
// FUNCTION: STBC 0x006bd900 _$E341
// FUNCTION: STBC 0x006bd910 _$E340
// FUNCTION: STBC 0x006bd920 _$E346
// FUNCTION: STBC 0x006bd930 _$E345
// FUNCTION: STBC 0x006bd940 _$E350
// FUNCTION: STBC 0x006bd950 _$E349
// FUNCTION: STBC 0x006bd960 _$E355
// FUNCTION: STBC 0x006bd970 _$E354
// FUNCTION: STBC 0x006bd980 _$E359
// FUNCTION: STBC 0x006bd990 _$E358
// FUNCTION: STBC 0x006bd9a0 _$E363
// FUNCTION: STBC 0x006bd9b0 _$E362
// FUNCTION: STBC 0x006bd9c0 _$E368
// FUNCTION: STBC 0x006bd9d0 _$E367
// FUNCTION: STBC 0x006bd9e0 _$E372
// FUNCTION: STBC 0x006bd9f0 _$E371
// FUNCTION: STBC 0x006bda00 _$E377
// FUNCTION: STBC 0x006bda10 _$E376
// FUNCTION: STBC 0x006bda20 _$E381
// FUNCTION: STBC 0x006bda30 _$E380
// FUNCTION: STBC 0x006bda40 _$E385
// FUNCTION: STBC 0x006bda50 _$E384
// FUNCTION: STBC 0x006bda60 _$E390
// FUNCTION: STBC 0x006bda70 _$E389
// FUNCTION: STBC 0x006bda80 _$E395
// FUNCTION: STBC 0x006bda90 _$E394
// FUNCTION: STBC 0x006bdaa0 _$E399
// FUNCTION: STBC 0x006bdab0 _$E398
// FUNCTION: STBC 0x006bdac0 _$E403
// FUNCTION: STBC 0x006bdad0 _$E402
// FUNCTION: STBC 0x006bdae0 _$E408
// FUNCTION: STBC 0x006bdaf0 _$E407
// FUNCTION: STBC 0x006bdb00 _$E412
// FUNCTION: STBC 0x006bdb10 _$E411
// FUNCTION: STBC 0x006bdb20 _$E416
// FUNCTION: STBC 0x006bdb30 _$E415
// FUNCTION: STBC 0x006bdb40 _$E420
// FUNCTION: STBC 0x006bdb50 _$E419
// FUNCTION: STBC 0x006bdb60 _$E424
// FUNCTION: STBC 0x006bdb70 _$E423
// FUNCTION: STBC 0x006bdb80 _$E433
// FUNCTION: STBC 0x006bdb90 _$E432
// FUNCTION: STBC 0x006bdba0 _$E438
// FUNCTION: STBC 0x006bdbb0 _$E437
// FUNCTION: STBC 0x006bdbc0 _$E442
// FUNCTION: STBC 0x006bdbd0 _$E441
// FUNCTION: STBC 0x006bdbe0 _$E447
// FUNCTION: STBC 0x006bdbf0 _$E446
// FUNCTION: STBC 0x006bdc00 _$E452
// FUNCTION: STBC 0x006bdc10 _$E451

// An acknowledgement's size: the type, the sequence number and the flag byte;
// a part of a multi-part message adds its position byte (name invented).
#define ACK_SIZE	4

/*
================
TGAckMessage::RegisterMessageType
================
*/
// FUNCTION: STBC 0x006bd110
void TGAckMessage::RegisterMessageType( void ) {
	TGNetwork::RegisterMessageType( TGACKMESSAGE_TYPE, UnSerialize );
}

/*
================
TGAckMessage::TGAckMessage
================
*/
// FUNCTION: STBC 0x006bd120 ??0TGAckMessage@@QAE@XZ
TGAckMessage::TGAckMessage( void ) {
	SetFirstResendTime(0.0f);
	SetBackoffType(TGMESSAGE_SAME_BACKOFF);
	SetBackoffFactor(0.6666f);
	systemMessage = true;
}

/*
================
TGAckMessage::~TGAckMessage
================
*/
// FUNCTION: STBC 0x006bd180
TGAckMessage::~TGAckMessage( void ) {
}

/*
================
TGAckMessage::Serialize

Writes the acknowledgement into buffer: the type, the acknowledged sequence
number, a flag byte (multi-part, system message) and, for a part of a
multi-part message, its position; 0 when it doesn't fit.
================
*/
// FUNCTION: STBC 0x006bd190
int TGAckMessage::Serialize( char *buffer, int bufferSize ) {
	if ( bufferSize < GetBufferSpaceRequired() ) {
		return 0;
	}

	*buffer++ = GetType();
	*(unsigned short *)buffer = GetSequenceNumber();
	buffer += sizeof( unsigned short );
	unsigned char flags = 0;
	if ( IsMultiPart() ) {
		flags = 1;
	}
	if ( systemMessage ) {
		flags |= 2;
	}
	*buffer = flags;

	int size = ACK_SIZE;
	if ( IsMultiPart() ) {
		buffer[1] = GetMultiPartSequenceNumber();
		size = ACK_SIZE + 1;
	}
	return size;
}

/*
================
TGAckMessage::UnSerialize

Reads an acknowledgement: the acknowledged sequence number, then a flag byte
(multi-part, system message) and the multi-part position.
================
*/
// FUNCTION: STBC 0x006bd1f0
TGMessage *TGAckMessage::UnSerialize( char *buffer ) {
	TGAckMessage *message = new TGAckMessage;

	buffer++;
	message->SetSequenceNumber(*(unsigned short *)buffer);
	buffer += sizeof( unsigned short );
	unsigned char flags = *buffer;
	message->SetMultiPart(flags & 1);
	message->systemMessage = ( flags >> 1 ) & 1;
	if ( message->IsMultiPart() ) {
		message->SetMultiPartSequenceNumber(buffer[1]);
	}
	return message;
}

/*
================
TGAckMessage::TGAckMessage
================
*/
// FUNCTION: STBC 0x006bd250 ??0TGAckMessage@@QAE@ABV0@@Z
// BUG: systemMessage isn't copied, so a copy always reads as a user message's acknowledgement
TGAckMessage::TGAckMessage( const TGAckMessage &message ) : TGMessage( message ) {
}

/*
================
TGAckMessage::Copy
================
*/
// FUNCTION: STBC 0x006bd270
TGMessage *TGAckMessage::Copy( void ) {
	return new TGAckMessage( *this );
}

/*
================
TGAckMessage::GetBufferSpaceRequired

The size Serialize writes.
================
*/
// FUNCTION: STBC 0x006bd2a0
int TGAckMessage::GetBufferSpaceRequired( void ) {
	return IsMultiPart() ? ACK_SIZE + 1 : ACK_SIZE;
}
