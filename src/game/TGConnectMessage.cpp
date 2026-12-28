/*
===============================================================================

	TGConnectMessage.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGConnectMessage.h"
#include "TGNetwork.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006bead0 _$E438
// FUNCTION: STBC 0x006beaf0 _$E437

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006be950 _$E32
// FUNCTION: STBC 0x006be960 _$E29
// FUNCTION: STBC 0x006be970 _$E31
// FUNCTION: STBC 0x006be980 _$E30
// FUNCTION: STBC 0x006be990 _$E38
// FUNCTION: STBC 0x006be9a0 _$E35
// FUNCTION: STBC 0x006be9b0 _$E37
// FUNCTION: STBC 0x006be9c0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006be9d0 _$E82
// FUNCTION: STBC 0x006be9e0 _$E81
// FUNCTION: STBC 0x006be9f0 _$E86
// FUNCTION: STBC 0x006bea00 _$E85
// FUNCTION: STBC 0x006bea10 _$E90
// FUNCTION: STBC 0x006bea20 _$E89
// FUNCTION: STBC 0x006bea30 _$E94
// FUNCTION: STBC 0x006bea40 _$E93
// FUNCTION: STBC 0x006bea50 _$E98
// FUNCTION: STBC 0x006bea60 _$E97
// FUNCTION: STBC 0x006bea70 _$E102
// FUNCTION: STBC 0x006bea80 _$E101
// FUNCTION: STBC 0x006bea90 _$E124
// FUNCTION: STBC 0x006beaa0 _$E123
// FUNCTION: STBC 0x006beab0 _$E131
// FUNCTION: STBC 0x006beac0 _$E130
// FUNCTION: STBC 0x006beb00 _$E144
// FUNCTION: STBC 0x006beb10 _$E143
// FUNCTION: STBC 0x006beb20 _$E149
// FUNCTION: STBC 0x006beb30 _$E148
// FUNCTION: STBC 0x006beb40 _$E156
// FUNCTION: STBC 0x006beb50 _$E155
// FUNCTION: STBC 0x006beb60 _$E160
// FUNCTION: STBC 0x006beb70 _$E159
// FUNCTION: STBC 0x006beb80 _$E164
// FUNCTION: STBC 0x006beb90 _$E163
// FUNCTION: STBC 0x006beba0 _$E171
// FUNCTION: STBC 0x006bebb0 _$E170
// FUNCTION: STBC 0x006bebc0 _$E181
// FUNCTION: STBC 0x006bebd0 _$E180
// FUNCTION: STBC 0x006bebe0 _$E185
// FUNCTION: STBC 0x006bebf0 _$E184
// FUNCTION: STBC 0x006bec00 _$E190
// FUNCTION: STBC 0x006bec10 _$E189
// FUNCTION: STBC 0x006bec20 _$E202
// FUNCTION: STBC 0x006bec30 _$E201
// FUNCTION: STBC 0x006bec40 _$E206
// FUNCTION: STBC 0x006bec50 _$E205
// FUNCTION: STBC 0x006bec60 _$E210
// FUNCTION: STBC 0x006bec70 _$E209
// FUNCTION: STBC 0x006bec80 _$E217
// FUNCTION: STBC 0x006bec90 _$E216
// FUNCTION: STBC 0x006beca0 _$E221
// FUNCTION: STBC 0x006becb0 _$E220
// FUNCTION: STBC 0x006becc0 _$E227
// FUNCTION: STBC 0x006becd0 _$E226
// FUNCTION: STBC 0x006bece0 _$E231
// FUNCTION: STBC 0x006becf0 _$E230
// FUNCTION: STBC 0x006bed00 _$E235
// FUNCTION: STBC 0x006bed10 _$E234
// FUNCTION: STBC 0x006bed20 _$E239
// FUNCTION: STBC 0x006bed30 _$E238
// FUNCTION: STBC 0x006bed40 _$E243
// FUNCTION: STBC 0x006bed50 _$E242
// FUNCTION: STBC 0x006bed60 _$E247
// FUNCTION: STBC 0x006bed70 _$E246
// FUNCTION: STBC 0x006bed80 _$E251
// FUNCTION: STBC 0x006bed90 _$E250
// FUNCTION: STBC 0x006beda0 _$E255
// FUNCTION: STBC 0x006bedb0 _$E254
// FUNCTION: STBC 0x006bedc0 _$E259
// FUNCTION: STBC 0x006bedd0 _$E258
// FUNCTION: STBC 0x006bede0 _$E263
// FUNCTION: STBC 0x006bedf0 _$E262
// FUNCTION: STBC 0x006bee00 _$E267
// FUNCTION: STBC 0x006bee10 _$E266
// FUNCTION: STBC 0x006bee20 _$E272
// FUNCTION: STBC 0x006bee30 _$E271
// FUNCTION: STBC 0x006bee40 _$E276
// FUNCTION: STBC 0x006bee50 _$E275
// FUNCTION: STBC 0x006bee60 _$E281
// FUNCTION: STBC 0x006bee70 _$E280
// FUNCTION: STBC 0x006bee80 _$E285
// FUNCTION: STBC 0x006bee90 _$E284
// FUNCTION: STBC 0x006beea0 _$E289
// FUNCTION: STBC 0x006beeb0 _$E288
// FUNCTION: STBC 0x006beec0 _$E293
// FUNCTION: STBC 0x006beed0 _$E292
// FUNCTION: STBC 0x006beee0 _$E297
// FUNCTION: STBC 0x006beef0 _$E296
// FUNCTION: STBC 0x006bef00 _$E302
// FUNCTION: STBC 0x006bef10 _$E301
// FUNCTION: STBC 0x006bef20 _$E306
// FUNCTION: STBC 0x006bef30 _$E305
// FUNCTION: STBC 0x006bef40 _$E310
// FUNCTION: STBC 0x006bef50 _$E309
// FUNCTION: STBC 0x006bef60 _$E314
// FUNCTION: STBC 0x006bef70 _$E313
// FUNCTION: STBC 0x006bef80 _$E320
// FUNCTION: STBC 0x006bef90 _$E319
// FUNCTION: STBC 0x006befa0 _$E325
// FUNCTION: STBC 0x006befb0 _$E324
// FUNCTION: STBC 0x006befc0 _$E330
// FUNCTION: STBC 0x006befd0 _$E329
// FUNCTION: STBC 0x006befe0 _$E334
// FUNCTION: STBC 0x006beff0 _$E333
// FUNCTION: STBC 0x006bf000 _$E339
// FUNCTION: STBC 0x006bf010 _$E338
// FUNCTION: STBC 0x006bf020 _$E343
// FUNCTION: STBC 0x006bf030 _$E342
// FUNCTION: STBC 0x006bf040 _$E347
// FUNCTION: STBC 0x006bf050 _$E346
// FUNCTION: STBC 0x006bf060 _$E352
// FUNCTION: STBC 0x006bf070 _$E351
// FUNCTION: STBC 0x006bf080 _$E356
// FUNCTION: STBC 0x006bf090 _$E355
// FUNCTION: STBC 0x006bf0a0 _$E361
// FUNCTION: STBC 0x006bf0b0 _$E360
// FUNCTION: STBC 0x006bf0c0 _$E365
// FUNCTION: STBC 0x006bf0d0 _$E364
// FUNCTION: STBC 0x006bf0e0 _$E369
// FUNCTION: STBC 0x006bf0f0 _$E368
// FUNCTION: STBC 0x006bf100 _$E374
// FUNCTION: STBC 0x006bf110 _$E373
// FUNCTION: STBC 0x006bf120 _$E379
// FUNCTION: STBC 0x006bf130 _$E378
// FUNCTION: STBC 0x006bf140 _$E383
// FUNCTION: STBC 0x006bf150 _$E382
// FUNCTION: STBC 0x006bf160 _$E387
// FUNCTION: STBC 0x006bf170 _$E386
// FUNCTION: STBC 0x006bf180 _$E391
// FUNCTION: STBC 0x006bf190 _$E390
// FUNCTION: STBC 0x006bf1a0 _$E395
// FUNCTION: STBC 0x006bf1b0 _$E394
// FUNCTION: STBC 0x006bf1c0 _$E399
// FUNCTION: STBC 0x006bf1d0 _$E398
// FUNCTION: STBC 0x006bf1e0 _$E403
// FUNCTION: STBC 0x006bf1f0 _$E402
// FUNCTION: STBC 0x006bf200 _$E407
// FUNCTION: STBC 0x006bf210 _$E406
// FUNCTION: STBC 0x006bf220 _$E411
// FUNCTION: STBC 0x006bf230 _$E410
// FUNCTION: STBC 0x006bf240 _$E416
// FUNCTION: STBC 0x006bf250 _$E415
// FUNCTION: STBC 0x006bf260 _$E420
// FUNCTION: STBC 0x006bf270 _$E419
// FUNCTION: STBC 0x006bf280 _$E425
// FUNCTION: STBC 0x006bf290 _$E424
// FUNCTION: STBC 0x006bf2a0 _$E430
// FUNCTION: STBC 0x006bf2b0 _$E429

/*
================
TGConnectMessage::RegisterMessageType
================
*/
// FUNCTION: STBC 0x006be720
void TGConnectMessage::RegisterMessageType( void ) {
	TGNetwork::RegisterMessageType( TGCONNECTMESSAGE_TYPE, UnSerialize );
}

/*
================
TGConnectMessage::TGConnectMessage
================
*/
// FUNCTION: STBC 0x006be730 ??0TGConnectMessage@@QAE@XZ
TGConnectMessage::TGConnectMessage( void ) {
	// BUG: redundant: builds and destroys a second TGMessage that is never used (the base constructor already ran)
	TGMessage();
	SetGuaranteed(true);
	SetHighPriority(true);
}

/*
================
TGConnectMessage::~TGConnectMessage
================
*/
// FUNCTION: STBC 0x006be7c0
TGConnectMessage::~TGConnectMessage( void ) {
}

/*
================
TGConnectMessage::Serialize

Writes the message into buffer; 0 when it doesn't fit.
================
*/
// FUNCTION: STBC 0x006be7d0
int TGConnectMessage::Serialize( char *buffer, int bufferSize ) {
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
TGConnectMessage::UnSerialize

Reads a message Serialize wrote.
================
*/
// FUNCTION: STBC 0x006be860
TGMessage *TGConnectMessage::UnSerialize( char *buffer ) {
	TGConnectMessage *message = new TGConnectMessage;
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

	message->SetGuaranteed(guaranteed);
	message->SetHighPriority(highPriority);
	message->SetSequenceNumber(sequenceNumber);
	message->SetData( buffer, length );
	return message;
}

/*
================
TGConnectMessage::TGConnectMessage
================
*/
// FUNCTION: STBC 0x006be8e0 ??0TGConnectMessage@@QAE@ABV0@@Z
TGConnectMessage::TGConnectMessage( const TGConnectMessage &message ) : TGMessage( message ) {
}

/*
================
TGConnectMessage::Copy
================
*/
// FUNCTION: STBC 0x006be900
TGMessage *TGConnectMessage::Copy( void ) {
	return new TGConnectMessage( *this );
}

/*
================
TGConnectMessage::GetBufferSpaceRequired

The size Serialize writes.
================
*/
// FUNCTION: STBC 0x006be930
int TGConnectMessage::GetBufferSpaceRequired( void ) {
	int size = GetDataLength() + MESSAGE_HEADER_SIZE;
	if ( IsGuaranteed() ) {
		size += sizeof( unsigned short );
	}
	return size;
}
