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
// FUNCTION: STBC 0x006bb040 _$E438
// FUNCTION: STBC 0x006bb060 _$E437

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006baec0 _$E32
// FUNCTION: STBC 0x006baed0 _$E29
// FUNCTION: STBC 0x006baee0 _$E31
// FUNCTION: STBC 0x006baef0 _$E30
// FUNCTION: STBC 0x006baf00 _$E38
// FUNCTION: STBC 0x006baf10 _$E35
// FUNCTION: STBC 0x006baf20 _$E37
// FUNCTION: STBC 0x006baf30 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006baf40 _$E82
// FUNCTION: STBC 0x006baf50 _$E81
// FUNCTION: STBC 0x006baf60 _$E86
// FUNCTION: STBC 0x006baf70 _$E85
// FUNCTION: STBC 0x006baf80 _$E90
// FUNCTION: STBC 0x006baf90 _$E89
// FUNCTION: STBC 0x006bafa0 _$E94
// FUNCTION: STBC 0x006bafb0 _$E93
// FUNCTION: STBC 0x006bafc0 _$E98
// FUNCTION: STBC 0x006bafd0 _$E97
// FUNCTION: STBC 0x006bafe0 _$E102
// FUNCTION: STBC 0x006baff0 _$E101
// FUNCTION: STBC 0x006bb000 _$E124
// FUNCTION: STBC 0x006bb010 _$E123
// FUNCTION: STBC 0x006bb020 _$E131
// FUNCTION: STBC 0x006bb030 _$E130
// FUNCTION: STBC 0x006bb070 _$E144
// FUNCTION: STBC 0x006bb080 _$E143
// FUNCTION: STBC 0x006bb090 _$E149
// FUNCTION: STBC 0x006bb0a0 _$E148
// FUNCTION: STBC 0x006bb0b0 _$E156
// FUNCTION: STBC 0x006bb0c0 _$E155
// FUNCTION: STBC 0x006bb0d0 _$E160
// FUNCTION: STBC 0x006bb0e0 _$E159
// FUNCTION: STBC 0x006bb0f0 _$E164
// FUNCTION: STBC 0x006bb100 _$E163
// FUNCTION: STBC 0x006bb110 _$E171
// FUNCTION: STBC 0x006bb120 _$E170
// FUNCTION: STBC 0x006bb130 _$E181
// FUNCTION: STBC 0x006bb140 _$E180
// FUNCTION: STBC 0x006bb150 _$E185
// FUNCTION: STBC 0x006bb160 _$E184
// FUNCTION: STBC 0x006bb170 _$E190
// FUNCTION: STBC 0x006bb180 _$E189
// FUNCTION: STBC 0x006bb190 _$E202
// FUNCTION: STBC 0x006bb1a0 _$E201
// FUNCTION: STBC 0x006bb1b0 _$E206
// FUNCTION: STBC 0x006bb1c0 _$E205
// FUNCTION: STBC 0x006bb1d0 _$E210
// FUNCTION: STBC 0x006bb1e0 _$E209
// FUNCTION: STBC 0x006bb1f0 _$E217
// FUNCTION: STBC 0x006bb200 _$E216
// FUNCTION: STBC 0x006bb210 _$E221
// FUNCTION: STBC 0x006bb220 _$E220
// FUNCTION: STBC 0x006bb230 _$E227
// FUNCTION: STBC 0x006bb240 _$E226
// FUNCTION: STBC 0x006bb250 _$E231
// FUNCTION: STBC 0x006bb260 _$E230
// FUNCTION: STBC 0x006bb270 _$E235
// FUNCTION: STBC 0x006bb280 _$E234
// FUNCTION: STBC 0x006bb290 _$E239
// FUNCTION: STBC 0x006bb2a0 _$E238
// FUNCTION: STBC 0x006bb2b0 _$E243
// FUNCTION: STBC 0x006bb2c0 _$E242
// FUNCTION: STBC 0x006bb2d0 _$E247
// FUNCTION: STBC 0x006bb2e0 _$E246
// FUNCTION: STBC 0x006bb2f0 _$E251
// FUNCTION: STBC 0x006bb300 _$E250
// FUNCTION: STBC 0x006bb310 _$E255
// FUNCTION: STBC 0x006bb320 _$E254
// FUNCTION: STBC 0x006bb330 _$E259
// FUNCTION: STBC 0x006bb340 _$E258
// FUNCTION: STBC 0x006bb350 _$E263
// FUNCTION: STBC 0x006bb360 _$E262
// FUNCTION: STBC 0x006bb370 _$E267
// FUNCTION: STBC 0x006bb380 _$E266
// FUNCTION: STBC 0x006bb390 _$E272
// FUNCTION: STBC 0x006bb3a0 _$E271
// FUNCTION: STBC 0x006bb3b0 _$E276
// FUNCTION: STBC 0x006bb3c0 _$E275
// FUNCTION: STBC 0x006bb3d0 _$E281
// FUNCTION: STBC 0x006bb3e0 _$E280
// FUNCTION: STBC 0x006bb3f0 _$E285
// FUNCTION: STBC 0x006bb400 _$E284
// FUNCTION: STBC 0x006bb410 _$E289
// FUNCTION: STBC 0x006bb420 _$E288
// FUNCTION: STBC 0x006bb430 _$E293
// FUNCTION: STBC 0x006bb440 _$E292
// FUNCTION: STBC 0x006bb450 _$E297
// FUNCTION: STBC 0x006bb460 _$E296
// FUNCTION: STBC 0x006bb470 _$E302
// FUNCTION: STBC 0x006bb480 _$E301
// FUNCTION: STBC 0x006bb490 _$E306
// FUNCTION: STBC 0x006bb4a0 _$E305
// FUNCTION: STBC 0x006bb4b0 _$E310
// FUNCTION: STBC 0x006bb4c0 _$E309
// FUNCTION: STBC 0x006bb4d0 _$E314
// FUNCTION: STBC 0x006bb4e0 _$E313
// FUNCTION: STBC 0x006bb4f0 _$E320
// FUNCTION: STBC 0x006bb500 _$E319
// FUNCTION: STBC 0x006bb510 _$E325
// FUNCTION: STBC 0x006bb520 _$E324
// FUNCTION: STBC 0x006bb530 _$E330
// FUNCTION: STBC 0x006bb540 _$E329
// FUNCTION: STBC 0x006bb550 _$E334
// FUNCTION: STBC 0x006bb560 _$E333
// FUNCTION: STBC 0x006bb570 _$E339
// FUNCTION: STBC 0x006bb580 _$E338
// FUNCTION: STBC 0x006bb590 _$E343
// FUNCTION: STBC 0x006bb5a0 _$E342
// FUNCTION: STBC 0x006bb5b0 _$E347
// FUNCTION: STBC 0x006bb5c0 _$E346
// FUNCTION: STBC 0x006bb5d0 _$E352
// FUNCTION: STBC 0x006bb5e0 _$E351
// FUNCTION: STBC 0x006bb5f0 _$E356
// FUNCTION: STBC 0x006bb600 _$E355
// FUNCTION: STBC 0x006bb610 _$E361
// FUNCTION: STBC 0x006bb620 _$E360
// FUNCTION: STBC 0x006bb630 _$E365
// FUNCTION: STBC 0x006bb640 _$E364
// FUNCTION: STBC 0x006bb650 _$E369
// FUNCTION: STBC 0x006bb660 _$E368
// FUNCTION: STBC 0x006bb670 _$E374
// FUNCTION: STBC 0x006bb680 _$E373
// FUNCTION: STBC 0x006bb690 _$E379
// FUNCTION: STBC 0x006bb6a0 _$E378
// FUNCTION: STBC 0x006bb6b0 _$E383
// FUNCTION: STBC 0x006bb6c0 _$E382
// FUNCTION: STBC 0x006bb6d0 _$E387
// FUNCTION: STBC 0x006bb6e0 _$E386
// FUNCTION: STBC 0x006bb6f0 _$E391
// FUNCTION: STBC 0x006bb700 _$E390
// FUNCTION: STBC 0x006bb710 _$E395
// FUNCTION: STBC 0x006bb720 _$E394
// FUNCTION: STBC 0x006bb730 _$E399
// FUNCTION: STBC 0x006bb740 _$E398
// FUNCTION: STBC 0x006bb750 _$E403
// FUNCTION: STBC 0x006bb760 _$E402
// FUNCTION: STBC 0x006bb770 _$E407
// FUNCTION: STBC 0x006bb780 _$E406
// FUNCTION: STBC 0x006bb790 _$E411
// FUNCTION: STBC 0x006bb7a0 _$E410
// FUNCTION: STBC 0x006bb7b0 _$E416
// FUNCTION: STBC 0x006bb7c0 _$E415
// FUNCTION: STBC 0x006bb7d0 _$E420
// FUNCTION: STBC 0x006bb7e0 _$E419
// FUNCTION: STBC 0x006bb7f0 _$E425
// FUNCTION: STBC 0x006bb800 _$E424
// FUNCTION: STBC 0x006bb810 _$E430
// FUNCTION: STBC 0x006bb820 _$E429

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
