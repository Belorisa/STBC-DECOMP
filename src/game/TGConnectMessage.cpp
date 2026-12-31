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
// FUNCTION: STBC 0x006bead0 _$E462
// FUNCTION: STBC 0x006beaf0 _$E461

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006be950 _$E36
// FUNCTION: STBC 0x006be960 _$E33
// FUNCTION: STBC 0x006be970 _$E35
// FUNCTION: STBC 0x006be980 _$E34
// FUNCTION: STBC 0x006be990 _$E42
// FUNCTION: STBC 0x006be9a0 _$E39
// FUNCTION: STBC 0x006be9b0 _$E41
// FUNCTION: STBC 0x006be9c0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006be9d0 _$E89
// FUNCTION: STBC 0x006be9e0 _$E88
// FUNCTION: STBC 0x006be9f0 _$E93
// FUNCTION: STBC 0x006bea00 _$E92
// FUNCTION: STBC 0x006bea10 _$E113
// FUNCTION: STBC 0x006bea20 _$E112
// FUNCTION: STBC 0x006bea30 _$E117
// FUNCTION: STBC 0x006bea40 _$E116
// FUNCTION: STBC 0x006bea50 _$E121
// FUNCTION: STBC 0x006bea60 _$E120
// FUNCTION: STBC 0x006bea70 _$E125
// FUNCTION: STBC 0x006bea80 _$E124
// FUNCTION: STBC 0x006bea90 _$E131
// FUNCTION: STBC 0x006beaa0 _$E130
// FUNCTION: STBC 0x006beab0 _$E142
// FUNCTION: STBC 0x006beac0 _$E141
// FUNCTION: STBC 0x006beb00 _$E156
// FUNCTION: STBC 0x006beb10 _$E155
// FUNCTION: STBC 0x006beb20 _$E161
// FUNCTION: STBC 0x006beb30 _$E160
// FUNCTION: STBC 0x006beb40 _$E170
// FUNCTION: STBC 0x006beb50 _$E169
// FUNCTION: STBC 0x006beb60 _$E174
// FUNCTION: STBC 0x006beb70 _$E173
// FUNCTION: STBC 0x006beb80 _$E181
// FUNCTION: STBC 0x006beb90 _$E180
// FUNCTION: STBC 0x006beba0 _$E188
// FUNCTION: STBC 0x006bebb0 _$E187
// FUNCTION: STBC 0x006bebc0 _$E198
// FUNCTION: STBC 0x006bebd0 _$E197
// FUNCTION: STBC 0x006bebe0 _$E202
// FUNCTION: STBC 0x006bebf0 _$E201
// FUNCTION: STBC 0x006bec00 _$E207
// FUNCTION: STBC 0x006bec10 _$E206
// FUNCTION: STBC 0x006bec20 _$E212
// FUNCTION: STBC 0x006bec30 _$E211
// FUNCTION: STBC 0x006bec40 _$E221
// FUNCTION: STBC 0x006bec50 _$E220
// FUNCTION: STBC 0x006bec60 _$E225
// FUNCTION: STBC 0x006bec70 _$E224
// FUNCTION: STBC 0x006bec80 _$E232
// FUNCTION: STBC 0x006bec90 _$E231
// FUNCTION: STBC 0x006beca0 _$E236
// FUNCTION: STBC 0x006becb0 _$E235
// FUNCTION: STBC 0x006becc0 _$E242
// FUNCTION: STBC 0x006becd0 _$E241
// FUNCTION: STBC 0x006bece0 _$E246
// FUNCTION: STBC 0x006becf0 _$E245
// FUNCTION: STBC 0x006bed00 _$E250
// FUNCTION: STBC 0x006bed10 _$E249
// FUNCTION: STBC 0x006bed20 _$E254
// FUNCTION: STBC 0x006bed30 _$E253
// FUNCTION: STBC 0x006bed40 _$E258
// FUNCTION: STBC 0x006bed50 _$E257
// FUNCTION: STBC 0x006bed60 _$E262
// FUNCTION: STBC 0x006bed70 _$E261
// FUNCTION: STBC 0x006bed80 _$E266
// FUNCTION: STBC 0x006bed90 _$E265
// FUNCTION: STBC 0x006beda0 _$E270
// FUNCTION: STBC 0x006bedb0 _$E269
// FUNCTION: STBC 0x006bedc0 _$E274
// FUNCTION: STBC 0x006bedd0 _$E273
// FUNCTION: STBC 0x006bede0 _$E278
// FUNCTION: STBC 0x006bedf0 _$E277
// FUNCTION: STBC 0x006bee00 _$E283
// FUNCTION: STBC 0x006bee10 _$E282
// FUNCTION: STBC 0x006bee20 _$E288
// FUNCTION: STBC 0x006bee30 _$E287
// FUNCTION: STBC 0x006bee40 _$E292
// FUNCTION: STBC 0x006bee50 _$E291
// FUNCTION: STBC 0x006bee60 _$E297
// FUNCTION: STBC 0x006bee70 _$E296
// FUNCTION: STBC 0x006bee80 _$E301
// FUNCTION: STBC 0x006bee90 _$E300
// FUNCTION: STBC 0x006beea0 _$E305
// FUNCTION: STBC 0x006beeb0 _$E304
// FUNCTION: STBC 0x006beec0 _$E309
// FUNCTION: STBC 0x006beed0 _$E308
// FUNCTION: STBC 0x006beee0 _$E313
// FUNCTION: STBC 0x006beef0 _$E312
// FUNCTION: STBC 0x006bef00 _$E318
// FUNCTION: STBC 0x006bef10 _$E317
// FUNCTION: STBC 0x006bef20 _$E322
// FUNCTION: STBC 0x006bef30 _$E321
// FUNCTION: STBC 0x006bef40 _$E326
// FUNCTION: STBC 0x006bef50 _$E325
// FUNCTION: STBC 0x006bef60 _$E330
// FUNCTION: STBC 0x006bef70 _$E329
// FUNCTION: STBC 0x006bef80 _$E336
// FUNCTION: STBC 0x006bef90 _$E335
// FUNCTION: STBC 0x006befa0 _$E341
// FUNCTION: STBC 0x006befb0 _$E340
// FUNCTION: STBC 0x006befc0 _$E346
// FUNCTION: STBC 0x006befd0 _$E345
// FUNCTION: STBC 0x006befe0 _$E350
// FUNCTION: STBC 0x006beff0 _$E349
// FUNCTION: STBC 0x006bf000 _$E355
// FUNCTION: STBC 0x006bf010 _$E354
// FUNCTION: STBC 0x006bf020 _$E359
// FUNCTION: STBC 0x006bf030 _$E358
// FUNCTION: STBC 0x006bf040 _$E363
// FUNCTION: STBC 0x006bf050 _$E362
// FUNCTION: STBC 0x006bf060 _$E368
// FUNCTION: STBC 0x006bf070 _$E367
// FUNCTION: STBC 0x006bf080 _$E372
// FUNCTION: STBC 0x006bf090 _$E371
// FUNCTION: STBC 0x006bf0a0 _$E377
// FUNCTION: STBC 0x006bf0b0 _$E376
// FUNCTION: STBC 0x006bf0c0 _$E381
// FUNCTION: STBC 0x006bf0d0 _$E380
// FUNCTION: STBC 0x006bf0e0 _$E385
// FUNCTION: STBC 0x006bf0f0 _$E384
// FUNCTION: STBC 0x006bf100 _$E390
// FUNCTION: STBC 0x006bf110 _$E389
// FUNCTION: STBC 0x006bf120 _$E395
// FUNCTION: STBC 0x006bf130 _$E394
// FUNCTION: STBC 0x006bf140 _$E399
// FUNCTION: STBC 0x006bf150 _$E398
// FUNCTION: STBC 0x006bf160 _$E403
// FUNCTION: STBC 0x006bf170 _$E402
// FUNCTION: STBC 0x006bf180 _$E408
// FUNCTION: STBC 0x006bf190 _$E407
// FUNCTION: STBC 0x006bf1a0 _$E412
// FUNCTION: STBC 0x006bf1b0 _$E411
// FUNCTION: STBC 0x006bf1c0 _$E416
// FUNCTION: STBC 0x006bf1d0 _$E415
// FUNCTION: STBC 0x006bf1e0 _$E420
// FUNCTION: STBC 0x006bf1f0 _$E419
// FUNCTION: STBC 0x006bf200 _$E424
// FUNCTION: STBC 0x006bf210 _$E423
// FUNCTION: STBC 0x006bf220 _$E433
// FUNCTION: STBC 0x006bf230 _$E432
// FUNCTION: STBC 0x006bf240 _$E438
// FUNCTION: STBC 0x006bf250 _$E437
// FUNCTION: STBC 0x006bf260 _$E442
// FUNCTION: STBC 0x006bf270 _$E441
// FUNCTION: STBC 0x006bf280 _$E447
// FUNCTION: STBC 0x006bf290 _$E446
// FUNCTION: STBC 0x006bf2a0 _$E452
// FUNCTION: STBC 0x006bf2b0 _$E451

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
