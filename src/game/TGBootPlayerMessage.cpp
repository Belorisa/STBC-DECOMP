/*
===============================================================================

	TGBootPlayerMessage.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGBootPlayerMessage.h"
#include "TGNetwork.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bb040 _$E462
// FUNCTION: STBC 0x006bb060 _$E461

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006baec0 _$E36
// FUNCTION: STBC 0x006baed0 _$E33
// FUNCTION: STBC 0x006baee0 _$E35
// FUNCTION: STBC 0x006baef0 _$E34
// FUNCTION: STBC 0x006baf00 _$E42
// FUNCTION: STBC 0x006baf10 _$E39
// FUNCTION: STBC 0x006baf20 _$E41
// FUNCTION: STBC 0x006baf30 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006baf40 _$E89
// FUNCTION: STBC 0x006baf50 _$E88
// FUNCTION: STBC 0x006baf60 _$E93
// FUNCTION: STBC 0x006baf70 _$E92
// FUNCTION: STBC 0x006baf80 _$E113
// FUNCTION: STBC 0x006baf90 _$E112
// FUNCTION: STBC 0x006bafa0 _$E117
// FUNCTION: STBC 0x006bafb0 _$E116
// FUNCTION: STBC 0x006bafc0 _$E121
// FUNCTION: STBC 0x006bafd0 _$E120
// FUNCTION: STBC 0x006bafe0 _$E125
// FUNCTION: STBC 0x006baff0 _$E124
// FUNCTION: STBC 0x006bb000 _$E131
// FUNCTION: STBC 0x006bb010 _$E130
// FUNCTION: STBC 0x006bb020 _$E142
// FUNCTION: STBC 0x006bb030 _$E141
// FUNCTION: STBC 0x006bb070 _$E156
// FUNCTION: STBC 0x006bb080 _$E155
// FUNCTION: STBC 0x006bb090 _$E161
// FUNCTION: STBC 0x006bb0a0 _$E160
// FUNCTION: STBC 0x006bb0b0 _$E170
// FUNCTION: STBC 0x006bb0c0 _$E169
// FUNCTION: STBC 0x006bb0d0 _$E174
// FUNCTION: STBC 0x006bb0e0 _$E173
// FUNCTION: STBC 0x006bb0f0 _$E181
// FUNCTION: STBC 0x006bb100 _$E180
// FUNCTION: STBC 0x006bb110 _$E188
// FUNCTION: STBC 0x006bb120 _$E187
// FUNCTION: STBC 0x006bb130 _$E198
// FUNCTION: STBC 0x006bb140 _$E197
// FUNCTION: STBC 0x006bb150 _$E202
// FUNCTION: STBC 0x006bb160 _$E201
// FUNCTION: STBC 0x006bb170 _$E207
// FUNCTION: STBC 0x006bb180 _$E206
// FUNCTION: STBC 0x006bb190 _$E212
// FUNCTION: STBC 0x006bb1a0 _$E211
// FUNCTION: STBC 0x006bb1b0 _$E221
// FUNCTION: STBC 0x006bb1c0 _$E220
// FUNCTION: STBC 0x006bb1d0 _$E225
// FUNCTION: STBC 0x006bb1e0 _$E224
// FUNCTION: STBC 0x006bb1f0 _$E232
// FUNCTION: STBC 0x006bb200 _$E231
// FUNCTION: STBC 0x006bb210 _$E236
// FUNCTION: STBC 0x006bb220 _$E235
// FUNCTION: STBC 0x006bb230 _$E242
// FUNCTION: STBC 0x006bb240 _$E241
// FUNCTION: STBC 0x006bb250 _$E246
// FUNCTION: STBC 0x006bb260 _$E245
// FUNCTION: STBC 0x006bb270 _$E250
// FUNCTION: STBC 0x006bb280 _$E249
// FUNCTION: STBC 0x006bb290 _$E254
// FUNCTION: STBC 0x006bb2a0 _$E253
// FUNCTION: STBC 0x006bb2b0 _$E258
// FUNCTION: STBC 0x006bb2c0 _$E257
// FUNCTION: STBC 0x006bb2d0 _$E262
// FUNCTION: STBC 0x006bb2e0 _$E261
// FUNCTION: STBC 0x006bb2f0 _$E266
// FUNCTION: STBC 0x006bb300 _$E265
// FUNCTION: STBC 0x006bb310 _$E270
// FUNCTION: STBC 0x006bb320 _$E269
// FUNCTION: STBC 0x006bb330 _$E274
// FUNCTION: STBC 0x006bb340 _$E273
// FUNCTION: STBC 0x006bb350 _$E278
// FUNCTION: STBC 0x006bb360 _$E277
// FUNCTION: STBC 0x006bb370 _$E283
// FUNCTION: STBC 0x006bb380 _$E282
// FUNCTION: STBC 0x006bb390 _$E288
// FUNCTION: STBC 0x006bb3a0 _$E287
// FUNCTION: STBC 0x006bb3b0 _$E292
// FUNCTION: STBC 0x006bb3c0 _$E291
// FUNCTION: STBC 0x006bb3d0 _$E297
// FUNCTION: STBC 0x006bb3e0 _$E296
// FUNCTION: STBC 0x006bb3f0 _$E301
// FUNCTION: STBC 0x006bb400 _$E300
// FUNCTION: STBC 0x006bb410 _$E305
// FUNCTION: STBC 0x006bb420 _$E304
// FUNCTION: STBC 0x006bb430 _$E309
// FUNCTION: STBC 0x006bb440 _$E308
// FUNCTION: STBC 0x006bb450 _$E313
// FUNCTION: STBC 0x006bb460 _$E312
// FUNCTION: STBC 0x006bb470 _$E318
// FUNCTION: STBC 0x006bb480 _$E317
// FUNCTION: STBC 0x006bb490 _$E322
// FUNCTION: STBC 0x006bb4a0 _$E321
// FUNCTION: STBC 0x006bb4b0 _$E326
// FUNCTION: STBC 0x006bb4c0 _$E325
// FUNCTION: STBC 0x006bb4d0 _$E330
// FUNCTION: STBC 0x006bb4e0 _$E329
// FUNCTION: STBC 0x006bb4f0 _$E336
// FUNCTION: STBC 0x006bb500 _$E335
// FUNCTION: STBC 0x006bb510 _$E341
// FUNCTION: STBC 0x006bb520 _$E340
// FUNCTION: STBC 0x006bb530 _$E346
// FUNCTION: STBC 0x006bb540 _$E345
// FUNCTION: STBC 0x006bb550 _$E350
// FUNCTION: STBC 0x006bb560 _$E349
// FUNCTION: STBC 0x006bb570 _$E355
// FUNCTION: STBC 0x006bb580 _$E354
// FUNCTION: STBC 0x006bb590 _$E359
// FUNCTION: STBC 0x006bb5a0 _$E358
// FUNCTION: STBC 0x006bb5b0 _$E363
// FUNCTION: STBC 0x006bb5c0 _$E362
// FUNCTION: STBC 0x006bb5d0 _$E368
// FUNCTION: STBC 0x006bb5e0 _$E367
// FUNCTION: STBC 0x006bb5f0 _$E372
// FUNCTION: STBC 0x006bb600 _$E371
// FUNCTION: STBC 0x006bb610 _$E377
// FUNCTION: STBC 0x006bb620 _$E376
// FUNCTION: STBC 0x006bb630 _$E381
// FUNCTION: STBC 0x006bb640 _$E380
// FUNCTION: STBC 0x006bb650 _$E385
// FUNCTION: STBC 0x006bb660 _$E384
// FUNCTION: STBC 0x006bb670 _$E390
// FUNCTION: STBC 0x006bb680 _$E389
// FUNCTION: STBC 0x006bb690 _$E395
// FUNCTION: STBC 0x006bb6a0 _$E394
// FUNCTION: STBC 0x006bb6b0 _$E399
// FUNCTION: STBC 0x006bb6c0 _$E398
// FUNCTION: STBC 0x006bb6d0 _$E403
// FUNCTION: STBC 0x006bb6e0 _$E402
// FUNCTION: STBC 0x006bb6f0 _$E408
// FUNCTION: STBC 0x006bb700 _$E407
// FUNCTION: STBC 0x006bb710 _$E412
// FUNCTION: STBC 0x006bb720 _$E411
// FUNCTION: STBC 0x006bb730 _$E416
// FUNCTION: STBC 0x006bb740 _$E415
// FUNCTION: STBC 0x006bb750 _$E420
// FUNCTION: STBC 0x006bb760 _$E419
// FUNCTION: STBC 0x006bb770 _$E424
// FUNCTION: STBC 0x006bb780 _$E423
// FUNCTION: STBC 0x006bb790 _$E433
// FUNCTION: STBC 0x006bb7a0 _$E432
// FUNCTION: STBC 0x006bb7b0 _$E438
// FUNCTION: STBC 0x006bb7c0 _$E437
// FUNCTION: STBC 0x006bb7d0 _$E442
// FUNCTION: STBC 0x006bb7e0 _$E441
// FUNCTION: STBC 0x006bb7f0 _$E447
// FUNCTION: STBC 0x006bb800 _$E446
// FUNCTION: STBC 0x006bb810 _$E452
// FUNCTION: STBC 0x006bb820 _$E451

/*
================
TGBootPlayerMessage::RegisterMessageType
================
*/
// FUNCTION: STBC 0x006bac60
void TGBootPlayerMessage::RegisterMessageType( void ) {
	TGNetwork::RegisterMessageType( TGBOOTPLAYERMESSAGE_TYPE, UnSerialize );
}

/*
================
TGBootPlayerMessage::TGBootPlayerMessage
================
*/
// FUNCTION: STBC 0x006bac70 ??0TGBootPlayerMessage@@QAE@XZ
TGBootPlayerMessage::TGBootPlayerMessage( void ) {
	// BUG: redundant: builds and destroys a second TGMessage that is never used (the base constructor already ran)
	TGMessage();
	SetGuaranteed( true );
	SetHighPriority( true );
	bootReason = 0;
}

/*
================
TGBootPlayerMessage::~TGBootPlayerMessage
================
*/
// FUNCTION: STBC 0x006bad10
TGBootPlayerMessage::~TGBootPlayerMessage( void ) {
}

/*
================
TGBootPlayerMessage::Serialize

Writes the message into buffer, the boot reason before the data; 0 when it
doesn't fit.
================
*/
// FUNCTION: STBC 0x006bad20
int TGBootPlayerMessage::Serialize( char *buffer, int bufferSize ) {
	if ( bufferSize < GetBufferSpaceRequired() ) {
		return 0;
	}

	*buffer++ = GetType();
	unsigned short *header = (unsigned short *)buffer;
	buffer += sizeof( unsigned short );
	int size = MESSAGE_HEADER_SIZE;
	if ( IsGuaranteed() ) {
		*(unsigned short *)buffer = GetSequenceNumber();
		buffer += sizeof( unsigned short );
		size = MESSAGE_HEADER_SIZE + sizeof( unsigned short );
	}
	*buffer++ = bootReason;
	memcpy( buffer, data, GetDataLength() );
	size += GetDataLength() + 1;

	unsigned short flags = size & 0x3FFF;
	if ( IsGuaranteed() ) {
		flags |= MESSAGE_GUARANTEED;
	}
	if ( IsHighPriority() ) {
		flags |= MESSAGE_HIGH_PRIORITY;
	}
	*header = flags;
	return size;
}

/*
================
TGBootPlayerMessage::UnSerialize

Reads a message Serialize wrote: the boot reason is the first data byte.
================
*/
// FUNCTION: STBC 0x006badb0
TGMessage *TGBootPlayerMessage::UnSerialize( char *buffer ) {
	// MATCH-PENDING: R17, the part after the flags is read through a second pointer, `cursor`, as TGMessage::UnSerialize reads it: only the registers show it here (retail keeps the message in esi and the pointer in edi, 0x6BADD9; one pointer 74.2)
	TGBootPlayerMessage *message = new TGBootPlayerMessage;
	unsigned short sequenceNumber = 0;

	buffer++;
	unsigned short flags = *(unsigned short *)buffer;
	buffer += sizeof( unsigned short );
	bool guaranteed = ( flags >> 15 ) & 1;
	bool highPriority = ( flags >> 14 ) & 1;
	int length = ( flags & 0x3FFF ) - MESSAGE_HEADER_SIZE;
	char *cursor = buffer;
	if ( guaranteed ) {
		sequenceNumber = *(unsigned short *)cursor;
		cursor += sizeof( unsigned short );
		length -= sizeof( unsigned short );
	}

	message->SetBootReason( *cursor++ );
	length--;
	message->SetGuaranteed( guaranteed );
	message->SetHighPriority( highPriority );
	message->SetSequenceNumber( sequenceNumber );
	message->SetData( cursor, length );
	return message;
}

/*
================
TGBootPlayerMessage::TGBootPlayerMessage
================
*/
// FUNCTION: STBC 0x006bae40 ??0TGBootPlayerMessage@@QAE@ABV0@@Z
TGBootPlayerMessage::TGBootPlayerMessage( const TGBootPlayerMessage &message ) : TGMessage( message ) {
}

/*
================
TGBootPlayerMessage::Copy
================
*/
// FUNCTION: STBC 0x006bae60
TGMessage *TGBootPlayerMessage::Copy( void ) {
	TGBootPlayerMessage *message = new TGBootPlayerMessage( *this );
	message->bootReason = bootReason;
	return message;
}

/*
================
TGBootPlayerMessage::GetBufferSpaceRequired

The size Serialize writes.
================
*/
// FUNCTION: STBC 0x006baea0
int TGBootPlayerMessage::GetBufferSpaceRequired( void ) {
	int size = GetDataLength() + MESSAGE_HEADER_SIZE;
	if ( IsGuaranteed() ) {
		size += sizeof( unsigned short );
	}
	return size + 1;
}
