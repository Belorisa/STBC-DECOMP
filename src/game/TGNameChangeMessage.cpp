/*
===============================================================================

	TGNameChangeMessage.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGNameChangeMessage.h"
#include "TGNetwork.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bc910 _$E438
// FUNCTION: STBC 0x006bc930 _$E437

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bc790 _$E32
// FUNCTION: STBC 0x006bc7a0 _$E29
// FUNCTION: STBC 0x006bc7b0 _$E31
// FUNCTION: STBC 0x006bc7c0 _$E30
// FUNCTION: STBC 0x006bc7d0 _$E38
// FUNCTION: STBC 0x006bc7e0 _$E35
// FUNCTION: STBC 0x006bc7f0 _$E37
// FUNCTION: STBC 0x006bc800 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bc810 _$E82
// FUNCTION: STBC 0x006bc820 _$E81
// FUNCTION: STBC 0x006bc830 _$E86
// FUNCTION: STBC 0x006bc840 _$E85
// FUNCTION: STBC 0x006bc850 _$E90
// FUNCTION: STBC 0x006bc860 _$E89
// FUNCTION: STBC 0x006bc870 _$E94
// FUNCTION: STBC 0x006bc880 _$E93
// FUNCTION: STBC 0x006bc890 _$E98
// FUNCTION: STBC 0x006bc8a0 _$E97
// FUNCTION: STBC 0x006bc8b0 _$E102
// FUNCTION: STBC 0x006bc8c0 _$E101
// FUNCTION: STBC 0x006bc8d0 _$E124
// FUNCTION: STBC 0x006bc8e0 _$E123
// FUNCTION: STBC 0x006bc8f0 _$E131
// FUNCTION: STBC 0x006bc900 _$E130
// FUNCTION: STBC 0x006bc940 _$E144
// FUNCTION: STBC 0x006bc950 _$E143
// FUNCTION: STBC 0x006bc960 _$E149
// FUNCTION: STBC 0x006bc970 _$E148
// FUNCTION: STBC 0x006bc980 _$E156
// FUNCTION: STBC 0x006bc990 _$E155
// FUNCTION: STBC 0x006bc9a0 _$E160
// FUNCTION: STBC 0x006bc9b0 _$E159
// FUNCTION: STBC 0x006bc9c0 _$E164
// FUNCTION: STBC 0x006bc9d0 _$E163
// FUNCTION: STBC 0x006bc9e0 _$E171
// FUNCTION: STBC 0x006bc9f0 _$E170
// FUNCTION: STBC 0x006bca00 _$E181
// FUNCTION: STBC 0x006bca10 _$E180
// FUNCTION: STBC 0x006bca20 _$E185
// FUNCTION: STBC 0x006bca30 _$E184
// FUNCTION: STBC 0x006bca40 _$E190
// FUNCTION: STBC 0x006bca50 _$E189
// FUNCTION: STBC 0x006bca60 _$E202
// FUNCTION: STBC 0x006bca70 _$E201
// FUNCTION: STBC 0x006bca80 _$E206
// FUNCTION: STBC 0x006bca90 _$E205
// FUNCTION: STBC 0x006bcaa0 _$E210
// FUNCTION: STBC 0x006bcab0 _$E209
// FUNCTION: STBC 0x006bcac0 _$E217
// FUNCTION: STBC 0x006bcad0 _$E216
// FUNCTION: STBC 0x006bcae0 _$E221
// FUNCTION: STBC 0x006bcaf0 _$E220
// FUNCTION: STBC 0x006bcb00 _$E227
// FUNCTION: STBC 0x006bcb10 _$E226
// FUNCTION: STBC 0x006bcb20 _$E231
// FUNCTION: STBC 0x006bcb30 _$E230
// FUNCTION: STBC 0x006bcb40 _$E235
// FUNCTION: STBC 0x006bcb50 _$E234
// FUNCTION: STBC 0x006bcb60 _$E239
// FUNCTION: STBC 0x006bcb70 _$E238
// FUNCTION: STBC 0x006bcb80 _$E243
// FUNCTION: STBC 0x006bcb90 _$E242
// FUNCTION: STBC 0x006bcba0 _$E247
// FUNCTION: STBC 0x006bcbb0 _$E246
// FUNCTION: STBC 0x006bcbc0 _$E251
// FUNCTION: STBC 0x006bcbd0 _$E250
// FUNCTION: STBC 0x006bcbe0 _$E255
// FUNCTION: STBC 0x006bcbf0 _$E254
// FUNCTION: STBC 0x006bcc00 _$E259
// FUNCTION: STBC 0x006bcc10 _$E258
// FUNCTION: STBC 0x006bcc20 _$E263
// FUNCTION: STBC 0x006bcc30 _$E262
// FUNCTION: STBC 0x006bcc40 _$E267
// FUNCTION: STBC 0x006bcc50 _$E266
// FUNCTION: STBC 0x006bcc60 _$E272
// FUNCTION: STBC 0x006bcc70 _$E271
// FUNCTION: STBC 0x006bcc80 _$E276
// FUNCTION: STBC 0x006bcc90 _$E275
// FUNCTION: STBC 0x006bcca0 _$E281
// FUNCTION: STBC 0x006bccb0 _$E280
// FUNCTION: STBC 0x006bccc0 _$E285
// FUNCTION: STBC 0x006bccd0 _$E284
// FUNCTION: STBC 0x006bcce0 _$E289
// FUNCTION: STBC 0x006bccf0 _$E288
// FUNCTION: STBC 0x006bcd00 _$E293
// FUNCTION: STBC 0x006bcd10 _$E292
// FUNCTION: STBC 0x006bcd20 _$E297
// FUNCTION: STBC 0x006bcd30 _$E296
// FUNCTION: STBC 0x006bcd40 _$E302
// FUNCTION: STBC 0x006bcd50 _$E301
// FUNCTION: STBC 0x006bcd60 _$E306
// FUNCTION: STBC 0x006bcd70 _$E305
// FUNCTION: STBC 0x006bcd80 _$E310
// FUNCTION: STBC 0x006bcd90 _$E309
// FUNCTION: STBC 0x006bcda0 _$E314
// FUNCTION: STBC 0x006bcdb0 _$E313
// FUNCTION: STBC 0x006bcdc0 _$E320
// FUNCTION: STBC 0x006bcdd0 _$E319
// FUNCTION: STBC 0x006bcde0 _$E325
// FUNCTION: STBC 0x006bcdf0 _$E324
// FUNCTION: STBC 0x006bce00 _$E330
// FUNCTION: STBC 0x006bce10 _$E329
// FUNCTION: STBC 0x006bce20 _$E334
// FUNCTION: STBC 0x006bce30 _$E333
// FUNCTION: STBC 0x006bce40 _$E339
// FUNCTION: STBC 0x006bce50 _$E338
// FUNCTION: STBC 0x006bce60 _$E343
// FUNCTION: STBC 0x006bce70 _$E342
// FUNCTION: STBC 0x006bce80 _$E347
// FUNCTION: STBC 0x006bce90 _$E346
// FUNCTION: STBC 0x006bcea0 _$E352
// FUNCTION: STBC 0x006bceb0 _$E351
// FUNCTION: STBC 0x006bcec0 _$E356
// FUNCTION: STBC 0x006bced0 _$E355
// FUNCTION: STBC 0x006bcee0 _$E361
// FUNCTION: STBC 0x006bcef0 _$E360
// FUNCTION: STBC 0x006bcf00 _$E365
// FUNCTION: STBC 0x006bcf10 _$E364
// FUNCTION: STBC 0x006bcf20 _$E369
// FUNCTION: STBC 0x006bcf30 _$E368
// FUNCTION: STBC 0x006bcf40 _$E374
// FUNCTION: STBC 0x006bcf50 _$E373
// FUNCTION: STBC 0x006bcf60 _$E379
// FUNCTION: STBC 0x006bcf70 _$E378
// FUNCTION: STBC 0x006bcf80 _$E383
// FUNCTION: STBC 0x006bcf90 _$E382
// FUNCTION: STBC 0x006bcfa0 _$E387
// FUNCTION: STBC 0x006bcfb0 _$E386
// FUNCTION: STBC 0x006bcfc0 _$E391
// FUNCTION: STBC 0x006bcfd0 _$E390
// FUNCTION: STBC 0x006bcfe0 _$E395
// FUNCTION: STBC 0x006bcff0 _$E394
// FUNCTION: STBC 0x006bd000 _$E399
// FUNCTION: STBC 0x006bd010 _$E398
// FUNCTION: STBC 0x006bd020 _$E403
// FUNCTION: STBC 0x006bd030 _$E402
// FUNCTION: STBC 0x006bd040 _$E407
// FUNCTION: STBC 0x006bd050 _$E406
// FUNCTION: STBC 0x006bd060 _$E411
// FUNCTION: STBC 0x006bd070 _$E410
// FUNCTION: STBC 0x006bd080 _$E416
// FUNCTION: STBC 0x006bd090 _$E415
// FUNCTION: STBC 0x006bd0a0 _$E420
// FUNCTION: STBC 0x006bd0b0 _$E419
// FUNCTION: STBC 0x006bd0c0 _$E425
// FUNCTION: STBC 0x006bd0d0 _$E424
// FUNCTION: STBC 0x006bd0e0 _$E430
// FUNCTION: STBC 0x006bd0f0 _$E429

// The size field of a message without the multi-part flag (name invented).
#define NAMECHANGE_SIZE_MASK	0x3FFF

/*
================
TGNameChangeMessage::RegisterMessageType
================
*/
// FUNCTION: STBC 0x006bc5a0
void TGNameChangeMessage::RegisterMessageType( void ) {
	TGNetwork::RegisterMessageType( TGNAMECHANGEMESSAGE_TYPE, UnSerialize );
}

/*
================
TGNameChangeMessage::TGNameChangeMessage
================
*/
// FUNCTION: STBC 0x006bc5b0 ??0TGNameChangeMessage@@QAE@XZ
TGNameChangeMessage::TGNameChangeMessage( void ) {
	SetGuaranteed( true );
	SetHighPriority( true );
}

/*
================
TGNameChangeMessage::~TGNameChangeMessage
================
*/
// FUNCTION: STBC 0x006bc600
// FUNCTION: STBC 0x006bc5d0 ??_GTGNameChangeMessage@@UAEPAXI@Z
TGNameChangeMessage::~TGNameChangeMessage( void ) {
}

/*
================
TGNameChangeMessage::Serialize

Writes the message into buffer; 0 when it doesn't fit.
================
*/
// FUNCTION: STBC 0x006bc610
int TGNameChangeMessage::Serialize( char *buffer, int bufferSize ) {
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
	memcpy( buffer, data, GetDataLength() );
	size += GetDataLength();

	unsigned short flags = size & NAMECHANGE_SIZE_MASK;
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
TGNameChangeMessage::UnSerialize

Reads a message Serialize wrote.
================
*/
// FUNCTION: STBC 0x006bc6a0
TGMessage *TGNameChangeMessage::UnSerialize( char *buffer ) {
	TGNameChangeMessage *message = new TGNameChangeMessage;
	unsigned short sequenceNumber = 0;

	buffer++;
	unsigned short flags = *(unsigned short *)buffer;
	buffer += sizeof( unsigned short );
	bool guaranteed = ( flags >> 15 ) & 1;
	bool highPriority = ( flags >> 14 ) & 1;
	int length = ( flags & NAMECHANGE_SIZE_MASK ) - MESSAGE_HEADER_SIZE;
	if ( guaranteed ) {
		sequenceNumber = *(unsigned short *)buffer;
		buffer += sizeof( unsigned short );
		length -= sizeof( unsigned short );
	}

	message->SetGuaranteed(guaranteed);
	message->SetHighPriority(highPriority);
	message->SetSequenceNumber(sequenceNumber);
	message->SetData( buffer, length );
	return message;
}

/*
================
TGNameChangeMessage::TGNameChangeMessage
================
*/
// FUNCTION: STBC 0x006bc720 ??0TGNameChangeMessage@@QAE@ABV0@@Z
TGNameChangeMessage::TGNameChangeMessage( const TGNameChangeMessage &message ) : TGMessage( message ) {
}

/*
================
TGNameChangeMessage::Copy
================
*/
// FUNCTION: STBC 0x006bc740
TGMessage *TGNameChangeMessage::Copy( void ) {
	return new TGNameChangeMessage( *this );
}

/*
================
TGNameChangeMessage::GetBufferSpaceRequired

The size Serialize writes.
================
*/
// FUNCTION: STBC 0x006bc770
int TGNameChangeMessage::GetBufferSpaceRequired( void ) {
	int size = GetDataLength() + MESSAGE_HEADER_SIZE;
	if ( IsGuaranteed() ) {
		size += sizeof( unsigned short );
	}
	return size;
}
