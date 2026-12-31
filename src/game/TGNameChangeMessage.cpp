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
// FUNCTION: STBC 0x006bc910 _$E462
// FUNCTION: STBC 0x006bc930 _$E461

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bc790 _$E36
// FUNCTION: STBC 0x006bc7a0 _$E33
// FUNCTION: STBC 0x006bc7b0 _$E35
// FUNCTION: STBC 0x006bc7c0 _$E34
// FUNCTION: STBC 0x006bc7d0 _$E42
// FUNCTION: STBC 0x006bc7e0 _$E39
// FUNCTION: STBC 0x006bc7f0 _$E41
// FUNCTION: STBC 0x006bc800 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bc810 _$E89
// FUNCTION: STBC 0x006bc820 _$E88
// FUNCTION: STBC 0x006bc830 _$E93
// FUNCTION: STBC 0x006bc840 _$E92
// FUNCTION: STBC 0x006bc850 _$E113
// FUNCTION: STBC 0x006bc860 _$E112
// FUNCTION: STBC 0x006bc870 _$E117
// FUNCTION: STBC 0x006bc880 _$E116
// FUNCTION: STBC 0x006bc890 _$E121
// FUNCTION: STBC 0x006bc8a0 _$E120
// FUNCTION: STBC 0x006bc8b0 _$E125
// FUNCTION: STBC 0x006bc8c0 _$E124
// FUNCTION: STBC 0x006bc8d0 _$E131
// FUNCTION: STBC 0x006bc8e0 _$E130
// FUNCTION: STBC 0x006bc8f0 _$E142
// FUNCTION: STBC 0x006bc900 _$E141
// FUNCTION: STBC 0x006bc940 _$E156
// FUNCTION: STBC 0x006bc950 _$E155
// FUNCTION: STBC 0x006bc960 _$E161
// FUNCTION: STBC 0x006bc970 _$E160
// FUNCTION: STBC 0x006bc980 _$E170
// FUNCTION: STBC 0x006bc990 _$E169
// FUNCTION: STBC 0x006bc9a0 _$E174
// FUNCTION: STBC 0x006bc9b0 _$E173
// FUNCTION: STBC 0x006bc9c0 _$E181
// FUNCTION: STBC 0x006bc9d0 _$E180
// FUNCTION: STBC 0x006bc9e0 _$E188
// FUNCTION: STBC 0x006bc9f0 _$E187
// FUNCTION: STBC 0x006bca00 _$E198
// FUNCTION: STBC 0x006bca10 _$E197
// FUNCTION: STBC 0x006bca20 _$E202
// FUNCTION: STBC 0x006bca30 _$E201
// FUNCTION: STBC 0x006bca40 _$E207
// FUNCTION: STBC 0x006bca50 _$E206
// FUNCTION: STBC 0x006bca60 _$E212
// FUNCTION: STBC 0x006bca70 _$E211
// FUNCTION: STBC 0x006bca80 _$E221
// FUNCTION: STBC 0x006bca90 _$E220
// FUNCTION: STBC 0x006bcaa0 _$E225
// FUNCTION: STBC 0x006bcab0 _$E224
// FUNCTION: STBC 0x006bcac0 _$E232
// FUNCTION: STBC 0x006bcad0 _$E231
// FUNCTION: STBC 0x006bcae0 _$E236
// FUNCTION: STBC 0x006bcaf0 _$E235
// FUNCTION: STBC 0x006bcb00 _$E242
// FUNCTION: STBC 0x006bcb10 _$E241
// FUNCTION: STBC 0x006bcb20 _$E246
// FUNCTION: STBC 0x006bcb30 _$E245
// FUNCTION: STBC 0x006bcb40 _$E250
// FUNCTION: STBC 0x006bcb50 _$E249
// FUNCTION: STBC 0x006bcb60 _$E254
// FUNCTION: STBC 0x006bcb70 _$E253
// FUNCTION: STBC 0x006bcb80 _$E258
// FUNCTION: STBC 0x006bcb90 _$E257
// FUNCTION: STBC 0x006bcba0 _$E262
// FUNCTION: STBC 0x006bcbb0 _$E261
// FUNCTION: STBC 0x006bcbc0 _$E266
// FUNCTION: STBC 0x006bcbd0 _$E265
// FUNCTION: STBC 0x006bcbe0 _$E270
// FUNCTION: STBC 0x006bcbf0 _$E269
// FUNCTION: STBC 0x006bcc00 _$E274
// FUNCTION: STBC 0x006bcc10 _$E273
// FUNCTION: STBC 0x006bcc20 _$E278
// FUNCTION: STBC 0x006bcc30 _$E277
// FUNCTION: STBC 0x006bcc40 _$E283
// FUNCTION: STBC 0x006bcc50 _$E282
// FUNCTION: STBC 0x006bcc60 _$E288
// FUNCTION: STBC 0x006bcc70 _$E287
// FUNCTION: STBC 0x006bcc80 _$E292
// FUNCTION: STBC 0x006bcc90 _$E291
// FUNCTION: STBC 0x006bcca0 _$E297
// FUNCTION: STBC 0x006bccb0 _$E296
// FUNCTION: STBC 0x006bccc0 _$E301
// FUNCTION: STBC 0x006bccd0 _$E300
// FUNCTION: STBC 0x006bcce0 _$E305
// FUNCTION: STBC 0x006bccf0 _$E304
// FUNCTION: STBC 0x006bcd00 _$E309
// FUNCTION: STBC 0x006bcd10 _$E308
// FUNCTION: STBC 0x006bcd20 _$E313
// FUNCTION: STBC 0x006bcd30 _$E312
// FUNCTION: STBC 0x006bcd40 _$E318
// FUNCTION: STBC 0x006bcd50 _$E317
// FUNCTION: STBC 0x006bcd60 _$E322
// FUNCTION: STBC 0x006bcd70 _$E321
// FUNCTION: STBC 0x006bcd80 _$E326
// FUNCTION: STBC 0x006bcd90 _$E325
// FUNCTION: STBC 0x006bcda0 _$E330
// FUNCTION: STBC 0x006bcdb0 _$E329
// FUNCTION: STBC 0x006bcdc0 _$E336
// FUNCTION: STBC 0x006bcdd0 _$E335
// FUNCTION: STBC 0x006bcde0 _$E341
// FUNCTION: STBC 0x006bcdf0 _$E340
// FUNCTION: STBC 0x006bce00 _$E346
// FUNCTION: STBC 0x006bce10 _$E345
// FUNCTION: STBC 0x006bce20 _$E350
// FUNCTION: STBC 0x006bce30 _$E349
// FUNCTION: STBC 0x006bce40 _$E355
// FUNCTION: STBC 0x006bce50 _$E354
// FUNCTION: STBC 0x006bce60 _$E359
// FUNCTION: STBC 0x006bce70 _$E358
// FUNCTION: STBC 0x006bce80 _$E363
// FUNCTION: STBC 0x006bce90 _$E362
// FUNCTION: STBC 0x006bcea0 _$E368
// FUNCTION: STBC 0x006bceb0 _$E367
// FUNCTION: STBC 0x006bcec0 _$E372
// FUNCTION: STBC 0x006bced0 _$E371
// FUNCTION: STBC 0x006bcee0 _$E377
// FUNCTION: STBC 0x006bcef0 _$E376
// FUNCTION: STBC 0x006bcf00 _$E381
// FUNCTION: STBC 0x006bcf10 _$E380
// FUNCTION: STBC 0x006bcf20 _$E385
// FUNCTION: STBC 0x006bcf30 _$E384
// FUNCTION: STBC 0x006bcf40 _$E390
// FUNCTION: STBC 0x006bcf50 _$E389
// FUNCTION: STBC 0x006bcf60 _$E395
// FUNCTION: STBC 0x006bcf70 _$E394
// FUNCTION: STBC 0x006bcf80 _$E399
// FUNCTION: STBC 0x006bcf90 _$E398
// FUNCTION: STBC 0x006bcfa0 _$E403
// FUNCTION: STBC 0x006bcfb0 _$E402
// FUNCTION: STBC 0x006bcfc0 _$E408
// FUNCTION: STBC 0x006bcfd0 _$E407
// FUNCTION: STBC 0x006bcfe0 _$E412
// FUNCTION: STBC 0x006bcff0 _$E411
// FUNCTION: STBC 0x006bd000 _$E416
// FUNCTION: STBC 0x006bd010 _$E415
// FUNCTION: STBC 0x006bd020 _$E420
// FUNCTION: STBC 0x006bd030 _$E419
// FUNCTION: STBC 0x006bd040 _$E424
// FUNCTION: STBC 0x006bd050 _$E423
// FUNCTION: STBC 0x006bd060 _$E433
// FUNCTION: STBC 0x006bd070 _$E432
// FUNCTION: STBC 0x006bd080 _$E438
// FUNCTION: STBC 0x006bd090 _$E437
// FUNCTION: STBC 0x006bd0a0 _$E442
// FUNCTION: STBC 0x006bd0b0 _$E441
// FUNCTION: STBC 0x006bd0c0 _$E447
// FUNCTION: STBC 0x006bd0d0 _$E446
// FUNCTION: STBC 0x006bd0e0 _$E452
// FUNCTION: STBC 0x006bd0f0 _$E451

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
