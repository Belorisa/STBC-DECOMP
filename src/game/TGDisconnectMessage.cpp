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
// FUNCTION: STBC 0x006bf680 _$E438
// FUNCTION: STBC 0x006bf6a0 _$E437

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006bf500 _$E32
// FUNCTION: STBC 0x006bf510 _$E29
// FUNCTION: STBC 0x006bf520 _$E31
// FUNCTION: STBC 0x006bf530 _$E30
// FUNCTION: STBC 0x006bf540 _$E38
// FUNCTION: STBC 0x006bf550 _$E35
// FUNCTION: STBC 0x006bf560 _$E37
// FUNCTION: STBC 0x006bf570 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006bf580 _$E82
// FUNCTION: STBC 0x006bf590 _$E81
// FUNCTION: STBC 0x006bf5a0 _$E86
// FUNCTION: STBC 0x006bf5b0 _$E85
// FUNCTION: STBC 0x006bf5c0 _$E90
// FUNCTION: STBC 0x006bf5d0 _$E89
// FUNCTION: STBC 0x006bf5e0 _$E94
// FUNCTION: STBC 0x006bf5f0 _$E93
// FUNCTION: STBC 0x006bf600 _$E98
// FUNCTION: STBC 0x006bf610 _$E97
// FUNCTION: STBC 0x006bf620 _$E102
// FUNCTION: STBC 0x006bf630 _$E101
// FUNCTION: STBC 0x006bf640 _$E124
// FUNCTION: STBC 0x006bf650 _$E123
// FUNCTION: STBC 0x006bf660 _$E131
// FUNCTION: STBC 0x006bf670 _$E130
// FUNCTION: STBC 0x006bf6b0 _$E144
// FUNCTION: STBC 0x006bf6c0 _$E143
// FUNCTION: STBC 0x006bf6d0 _$E149
// FUNCTION: STBC 0x006bf6e0 _$E148
// FUNCTION: STBC 0x006bf6f0 _$E156
// FUNCTION: STBC 0x006bf700 _$E155
// FUNCTION: STBC 0x006bf710 _$E160
// FUNCTION: STBC 0x006bf720 _$E159
// FUNCTION: STBC 0x006bf730 _$E164
// FUNCTION: STBC 0x006bf740 _$E163
// FUNCTION: STBC 0x006bf750 _$E171
// FUNCTION: STBC 0x006bf760 _$E170
// FUNCTION: STBC 0x006bf770 _$E181
// FUNCTION: STBC 0x006bf780 _$E180
// FUNCTION: STBC 0x006bf790 _$E185
// FUNCTION: STBC 0x006bf7a0 _$E184
// FUNCTION: STBC 0x006bf7b0 _$E190
// FUNCTION: STBC 0x006bf7c0 _$E189
// FUNCTION: STBC 0x006bf7d0 _$E202
// FUNCTION: STBC 0x006bf7e0 _$E201
// FUNCTION: STBC 0x006bf7f0 _$E206
// FUNCTION: STBC 0x006bf800 _$E205
// FUNCTION: STBC 0x006bf810 _$E210
// FUNCTION: STBC 0x006bf820 _$E209
// FUNCTION: STBC 0x006bf830 _$E217
// FUNCTION: STBC 0x006bf840 _$E216
// FUNCTION: STBC 0x006bf850 _$E221
// FUNCTION: STBC 0x006bf860 _$E220
// FUNCTION: STBC 0x006bf870 _$E227
// FUNCTION: STBC 0x006bf880 _$E226
// FUNCTION: STBC 0x006bf890 _$E231
// FUNCTION: STBC 0x006bf8a0 _$E230
// FUNCTION: STBC 0x006bf8b0 _$E235
// FUNCTION: STBC 0x006bf8c0 _$E234
// FUNCTION: STBC 0x006bf8d0 _$E239
// FUNCTION: STBC 0x006bf8e0 _$E238
// FUNCTION: STBC 0x006bf8f0 _$E243
// FUNCTION: STBC 0x006bf900 _$E242
// FUNCTION: STBC 0x006bf910 _$E247
// FUNCTION: STBC 0x006bf920 _$E246
// FUNCTION: STBC 0x006bf930 _$E251
// FUNCTION: STBC 0x006bf940 _$E250
// FUNCTION: STBC 0x006bf950 _$E255
// FUNCTION: STBC 0x006bf960 _$E254
// FUNCTION: STBC 0x006bf970 _$E259
// FUNCTION: STBC 0x006bf980 _$E258
// FUNCTION: STBC 0x006bf990 _$E263
// FUNCTION: STBC 0x006bf9a0 _$E262
// FUNCTION: STBC 0x006bf9b0 _$E267
// FUNCTION: STBC 0x006bf9c0 _$E266
// FUNCTION: STBC 0x006bf9d0 _$E272
// FUNCTION: STBC 0x006bf9e0 _$E271
// FUNCTION: STBC 0x006bf9f0 _$E276
// FUNCTION: STBC 0x006bfa00 _$E275
// FUNCTION: STBC 0x006bfa10 _$E281
// FUNCTION: STBC 0x006bfa20 _$E280
// FUNCTION: STBC 0x006bfa30 _$E285
// FUNCTION: STBC 0x006bfa40 _$E284
// FUNCTION: STBC 0x006bfa50 _$E289
// FUNCTION: STBC 0x006bfa60 _$E288
// FUNCTION: STBC 0x006bfa70 _$E293
// FUNCTION: STBC 0x006bfa80 _$E292
// FUNCTION: STBC 0x006bfa90 _$E297
// FUNCTION: STBC 0x006bfaa0 _$E296
// FUNCTION: STBC 0x006bfab0 _$E302
// FUNCTION: STBC 0x006bfac0 _$E301
// FUNCTION: STBC 0x006bfad0 _$E306
// FUNCTION: STBC 0x006bfae0 _$E305
// FUNCTION: STBC 0x006bfaf0 _$E310
// FUNCTION: STBC 0x006bfb00 _$E309
// FUNCTION: STBC 0x006bfb10 _$E314
// FUNCTION: STBC 0x006bfb20 _$E313
// FUNCTION: STBC 0x006bfb30 _$E320
// FUNCTION: STBC 0x006bfb40 _$E319
// FUNCTION: STBC 0x006bfb50 _$E325
// FUNCTION: STBC 0x006bfb60 _$E324
// FUNCTION: STBC 0x006bfb70 _$E330
// FUNCTION: STBC 0x006bfb80 _$E329
// FUNCTION: STBC 0x006bfb90 _$E334
// FUNCTION: STBC 0x006bfba0 _$E333
// FUNCTION: STBC 0x006bfbb0 _$E339
// FUNCTION: STBC 0x006bfbc0 _$E338
// FUNCTION: STBC 0x006bfbd0 _$E343
// FUNCTION: STBC 0x006bfbe0 _$E342
// FUNCTION: STBC 0x006bfbf0 _$E347
// FUNCTION: STBC 0x006bfc00 _$E346
// FUNCTION: STBC 0x006bfc10 _$E352
// FUNCTION: STBC 0x006bfc20 _$E351
// FUNCTION: STBC 0x006bfc30 _$E356
// FUNCTION: STBC 0x006bfc40 _$E355
// FUNCTION: STBC 0x006bfc50 _$E361
// FUNCTION: STBC 0x006bfc60 _$E360
// FUNCTION: STBC 0x006bfc70 _$E365
// FUNCTION: STBC 0x006bfc80 _$E364
// FUNCTION: STBC 0x006bfc90 _$E369
// FUNCTION: STBC 0x006bfca0 _$E368
// FUNCTION: STBC 0x006bfcb0 _$E374
// FUNCTION: STBC 0x006bfcc0 _$E373
// FUNCTION: STBC 0x006bfcd0 _$E379
// FUNCTION: STBC 0x006bfce0 _$E378
// FUNCTION: STBC 0x006bfcf0 _$E383
// FUNCTION: STBC 0x006bfd00 _$E382
// FUNCTION: STBC 0x006bfd10 _$E387
// FUNCTION: STBC 0x006bfd20 _$E386
// FUNCTION: STBC 0x006bfd30 _$E391
// FUNCTION: STBC 0x006bfd40 _$E390
// FUNCTION: STBC 0x006bfd50 _$E395
// FUNCTION: STBC 0x006bfd60 _$E394
// FUNCTION: STBC 0x006bfd70 _$E399
// FUNCTION: STBC 0x006bfd80 _$E398
// FUNCTION: STBC 0x006bfd90 _$E403
// FUNCTION: STBC 0x006bfda0 _$E402
// FUNCTION: STBC 0x006bfdb0 _$E407
// FUNCTION: STBC 0x006bfdc0 _$E406
// FUNCTION: STBC 0x006bfdd0 _$E411
// FUNCTION: STBC 0x006bfde0 _$E410
// FUNCTION: STBC 0x006bfdf0 _$E416
// FUNCTION: STBC 0x006bfe00 _$E415
// FUNCTION: STBC 0x006bfe10 _$E420
// FUNCTION: STBC 0x006bfe20 _$E419
// FUNCTION: STBC 0x006bfe30 _$E425
// FUNCTION: STBC 0x006bfe40 _$E424
// FUNCTION: STBC 0x006bfe50 _$E430
// FUNCTION: STBC 0x006bfe60 _$E429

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
