/*
===============================================================================

	TGDisconnectMessage.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGDisconnectMessage.h"
#include "TGNetwork.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bf680 _$E462
// FUNCTION: STBC 0x006bf6a0 _$E461

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bf500 _$E36
// FUNCTION: STBC 0x006bf510 _$E33
// FUNCTION: STBC 0x006bf520 _$E35
// FUNCTION: STBC 0x006bf530 _$E34
// FUNCTION: STBC 0x006bf540 _$E42
// FUNCTION: STBC 0x006bf550 _$E39
// FUNCTION: STBC 0x006bf560 _$E41
// FUNCTION: STBC 0x006bf570 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bf580 _$E89
// FUNCTION: STBC 0x006bf590 _$E88
// FUNCTION: STBC 0x006bf5a0 _$E93
// FUNCTION: STBC 0x006bf5b0 _$E92
// FUNCTION: STBC 0x006bf5c0 _$E113
// FUNCTION: STBC 0x006bf5d0 _$E112
// FUNCTION: STBC 0x006bf5e0 _$E117
// FUNCTION: STBC 0x006bf5f0 _$E116
// FUNCTION: STBC 0x006bf600 _$E121
// FUNCTION: STBC 0x006bf610 _$E120
// FUNCTION: STBC 0x006bf620 _$E125
// FUNCTION: STBC 0x006bf630 _$E124
// FUNCTION: STBC 0x006bf640 _$E131
// FUNCTION: STBC 0x006bf650 _$E130
// FUNCTION: STBC 0x006bf660 _$E142
// FUNCTION: STBC 0x006bf670 _$E141
// FUNCTION: STBC 0x006bf6b0 _$E156
// FUNCTION: STBC 0x006bf6c0 _$E155
// FUNCTION: STBC 0x006bf6d0 _$E161
// FUNCTION: STBC 0x006bf6e0 _$E160
// FUNCTION: STBC 0x006bf6f0 _$E170
// FUNCTION: STBC 0x006bf700 _$E169
// FUNCTION: STBC 0x006bf710 _$E174
// FUNCTION: STBC 0x006bf720 _$E173
// FUNCTION: STBC 0x006bf730 _$E181
// FUNCTION: STBC 0x006bf740 _$E180
// FUNCTION: STBC 0x006bf750 _$E188
// FUNCTION: STBC 0x006bf760 _$E187
// FUNCTION: STBC 0x006bf770 _$E198
// FUNCTION: STBC 0x006bf780 _$E197
// FUNCTION: STBC 0x006bf790 _$E202
// FUNCTION: STBC 0x006bf7a0 _$E201
// FUNCTION: STBC 0x006bf7b0 _$E207
// FUNCTION: STBC 0x006bf7c0 _$E206
// FUNCTION: STBC 0x006bf7d0 _$E212
// FUNCTION: STBC 0x006bf7e0 _$E211
// FUNCTION: STBC 0x006bf7f0 _$E221
// FUNCTION: STBC 0x006bf800 _$E220
// FUNCTION: STBC 0x006bf810 _$E225
// FUNCTION: STBC 0x006bf820 _$E224
// FUNCTION: STBC 0x006bf830 _$E232
// FUNCTION: STBC 0x006bf840 _$E231
// FUNCTION: STBC 0x006bf850 _$E236
// FUNCTION: STBC 0x006bf860 _$E235
// FUNCTION: STBC 0x006bf870 _$E242
// FUNCTION: STBC 0x006bf880 _$E241
// FUNCTION: STBC 0x006bf890 _$E246
// FUNCTION: STBC 0x006bf8a0 _$E245
// FUNCTION: STBC 0x006bf8b0 _$E250
// FUNCTION: STBC 0x006bf8c0 _$E249
// FUNCTION: STBC 0x006bf8d0 _$E254
// FUNCTION: STBC 0x006bf8e0 _$E253
// FUNCTION: STBC 0x006bf8f0 _$E258
// FUNCTION: STBC 0x006bf900 _$E257
// FUNCTION: STBC 0x006bf910 _$E262
// FUNCTION: STBC 0x006bf920 _$E261
// FUNCTION: STBC 0x006bf930 _$E266
// FUNCTION: STBC 0x006bf940 _$E265
// FUNCTION: STBC 0x006bf950 _$E270
// FUNCTION: STBC 0x006bf960 _$E269
// FUNCTION: STBC 0x006bf970 _$E274
// FUNCTION: STBC 0x006bf980 _$E273
// FUNCTION: STBC 0x006bf990 _$E278
// FUNCTION: STBC 0x006bf9a0 _$E277
// FUNCTION: STBC 0x006bf9b0 _$E283
// FUNCTION: STBC 0x006bf9c0 _$E282
// FUNCTION: STBC 0x006bf9d0 _$E288
// FUNCTION: STBC 0x006bf9e0 _$E287
// FUNCTION: STBC 0x006bf9f0 _$E292
// FUNCTION: STBC 0x006bfa00 _$E291
// FUNCTION: STBC 0x006bfa10 _$E297
// FUNCTION: STBC 0x006bfa20 _$E296
// FUNCTION: STBC 0x006bfa30 _$E301
// FUNCTION: STBC 0x006bfa40 _$E300
// FUNCTION: STBC 0x006bfa50 _$E305
// FUNCTION: STBC 0x006bfa60 _$E304
// FUNCTION: STBC 0x006bfa70 _$E309
// FUNCTION: STBC 0x006bfa80 _$E308
// FUNCTION: STBC 0x006bfa90 _$E313
// FUNCTION: STBC 0x006bfaa0 _$E312
// FUNCTION: STBC 0x006bfab0 _$E318
// FUNCTION: STBC 0x006bfac0 _$E317
// FUNCTION: STBC 0x006bfad0 _$E322
// FUNCTION: STBC 0x006bfae0 _$E321
// FUNCTION: STBC 0x006bfaf0 _$E326
// FUNCTION: STBC 0x006bfb00 _$E325
// FUNCTION: STBC 0x006bfb10 _$E330
// FUNCTION: STBC 0x006bfb20 _$E329
// FUNCTION: STBC 0x006bfb30 _$E336
// FUNCTION: STBC 0x006bfb40 _$E335
// FUNCTION: STBC 0x006bfb50 _$E341
// FUNCTION: STBC 0x006bfb60 _$E340
// FUNCTION: STBC 0x006bfb70 _$E346
// FUNCTION: STBC 0x006bfb80 _$E345
// FUNCTION: STBC 0x006bfb90 _$E350
// FUNCTION: STBC 0x006bfba0 _$E349
// FUNCTION: STBC 0x006bfbb0 _$E355
// FUNCTION: STBC 0x006bfbc0 _$E354
// FUNCTION: STBC 0x006bfbd0 _$E359
// FUNCTION: STBC 0x006bfbe0 _$E358
// FUNCTION: STBC 0x006bfbf0 _$E363
// FUNCTION: STBC 0x006bfc00 _$E362
// FUNCTION: STBC 0x006bfc10 _$E368
// FUNCTION: STBC 0x006bfc20 _$E367
// FUNCTION: STBC 0x006bfc30 _$E372
// FUNCTION: STBC 0x006bfc40 _$E371
// FUNCTION: STBC 0x006bfc50 _$E377
// FUNCTION: STBC 0x006bfc60 _$E376
// FUNCTION: STBC 0x006bfc70 _$E381
// FUNCTION: STBC 0x006bfc80 _$E380
// FUNCTION: STBC 0x006bfc90 _$E385
// FUNCTION: STBC 0x006bfca0 _$E384
// FUNCTION: STBC 0x006bfcb0 _$E390
// FUNCTION: STBC 0x006bfcc0 _$E389
// FUNCTION: STBC 0x006bfcd0 _$E395
// FUNCTION: STBC 0x006bfce0 _$E394
// FUNCTION: STBC 0x006bfcf0 _$E399
// FUNCTION: STBC 0x006bfd00 _$E398
// FUNCTION: STBC 0x006bfd10 _$E403
// FUNCTION: STBC 0x006bfd20 _$E402
// FUNCTION: STBC 0x006bfd30 _$E408
// FUNCTION: STBC 0x006bfd40 _$E407
// FUNCTION: STBC 0x006bfd50 _$E412
// FUNCTION: STBC 0x006bfd60 _$E411
// FUNCTION: STBC 0x006bfd70 _$E416
// FUNCTION: STBC 0x006bfd80 _$E415
// FUNCTION: STBC 0x006bfd90 _$E420
// FUNCTION: STBC 0x006bfda0 _$E419
// FUNCTION: STBC 0x006bfdb0 _$E424
// FUNCTION: STBC 0x006bfdc0 _$E423
// FUNCTION: STBC 0x006bfdd0 _$E433
// FUNCTION: STBC 0x006bfde0 _$E432
// FUNCTION: STBC 0x006bfdf0 _$E438
// FUNCTION: STBC 0x006bfe00 _$E437
// FUNCTION: STBC 0x006bfe10 _$E442
// FUNCTION: STBC 0x006bfe20 _$E441
// FUNCTION: STBC 0x006bfe30 _$E447
// FUNCTION: STBC 0x006bfe40 _$E446
// FUNCTION: STBC 0x006bfe50 _$E452
// FUNCTION: STBC 0x006bfe60 _$E451

/*
================
TGDisconnectMessage::RegisterMessageType
================
*/
// FUNCTION: STBC 0x006bf2d0
void TGDisconnectMessage::RegisterMessageType( void ) {
	TGNetwork::RegisterMessageType( TGDISCONNECTMESSAGE_TYPE, UnSerialize );
}

/*
================
TGDisconnectMessage::TGDisconnectMessage
================
*/
// FUNCTION: STBC 0x006bf2e0 ??0TGDisconnectMessage@@QAE@XZ
TGDisconnectMessage::TGDisconnectMessage( void ) {
	// BUG: redundant: builds and destroys a second TGMessage that is never used (the base constructor already ran)
	TGMessage();
	SetGuaranteed( true );
	SetHighPriority( true );
}

/*
================
TGDisconnectMessage::~TGDisconnectMessage
================
*/
// FUNCTION: STBC 0x006bf370
TGDisconnectMessage::~TGDisconnectMessage( void ) {
}

/*
================
TGDisconnectMessage::Serialize

Writes the message into buffer; 0 when it doesn't fit.
================
*/
// FUNCTION: STBC 0x006bf380
int TGDisconnectMessage::Serialize( char *buffer, int bufferSize ) {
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
TGDisconnectMessage::UnSerialize

Reads a message Serialize wrote.
================
*/
// FUNCTION: STBC 0x006bf410
TGMessage *TGDisconnectMessage::UnSerialize( char *buffer ) {
	TGDisconnectMessage *message = new TGDisconnectMessage;
	unsigned short sequenceNumber = 0;

	buffer++;
	unsigned short flags = *(unsigned short *)buffer;
	buffer += sizeof( unsigned short );
	bool guaranteed = ( flags >> 15 ) & 1;
	bool highPriority = ( flags >> 14 ) & 1;
	int length = ( flags & 0x3FFF ) - MESSAGE_HEADER_SIZE;
	if ( guaranteed ) {
		sequenceNumber = *(unsigned short *)buffer;
		buffer += sizeof( unsigned short );
		length -= sizeof( unsigned short );
	}

	message->SetGuaranteed( guaranteed );
	message->SetHighPriority( highPriority );
	message->SetSequenceNumber( sequenceNumber );
	message->SetData( buffer, length );
	return message;
}

/*
================
TGDisconnectMessage::TGDisconnectMessage
================
*/
// FUNCTION: STBC 0x006bf490 ??0TGDisconnectMessage@@QAE@ABV0@@Z
TGDisconnectMessage::TGDisconnectMessage( const TGDisconnectMessage &message ) : TGMessage( message ) {
}

/*
================
TGDisconnectMessage::Copy
================
*/
// FUNCTION: STBC 0x006bf4b0
TGMessage *TGDisconnectMessage::Copy( void ) {
	return new TGDisconnectMessage( *this );
}

/*
================
TGDisconnectMessage::GetBufferSpaceRequired

The size Serialize writes.
================
*/
// FUNCTION: STBC 0x006bf4e0
int TGDisconnectMessage::GetBufferSpaceRequired( void ) {
	int size = GetDataLength() + MESSAGE_HEADER_SIZE;
	if ( IsGuaranteed() ) {
		size += sizeof( unsigned short );
	}
	return size;
}
