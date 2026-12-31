/*
===============================================================================

	TGNetPlayer.cpp

===============================================================================
*/

#include <iostream>
#include "TGNetPlayer.h"
#include "TGAckMessage.h"
#include "TGMessage.h"
#include "TGSystemWrapperClass.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006c0f30 _$E450
// FUNCTION: STBC 0x006c0f50 _$E449

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006c0d90 _$E36
// FUNCTION: STBC 0x006c0da0 _$E33
// FUNCTION: STBC 0x006c0db0 _$E35
// FUNCTION: STBC 0x006c0dc0 _$E34
// FUNCTION: STBC 0x006c0dd0 _$E42
// FUNCTION: STBC 0x006c0de0 _$E39
// FUNCTION: STBC 0x006c0df0 _$E41
// FUNCTION: STBC 0x006c0e00 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006c0e10 _$E77
// FUNCTION: STBC 0x006c0e20 _$E76
// FUNCTION: STBC 0x006c0e30 _$E81
// FUNCTION: STBC 0x006c0e40 _$E80
// FUNCTION: STBC 0x006c0e50 _$E101
// FUNCTION: STBC 0x006c0e60 _$E100
// FUNCTION: STBC 0x006c0e70 _$E105
// FUNCTION: STBC 0x006c0e80 _$E104
// FUNCTION: STBC 0x006c0e90 _$E109
// FUNCTION: STBC 0x006c0ea0 _$E108
// FUNCTION: STBC 0x006c0eb0 _$E113
// FUNCTION: STBC 0x006c0ec0 _$E112
// FUNCTION: STBC 0x006c0ed0 _$E119
// FUNCTION: STBC 0x006c0ee0 _$E118
// FUNCTION: STBC 0x006c0ef0 _$E130
// FUNCTION: STBC 0x006c0f00 _$E129
// FUNCTION: STBC 0x006c0f10 _$E144
// FUNCTION: STBC 0x006c0f20 _$E143
// FUNCTION: STBC 0x006c0f60 _$E149
// FUNCTION: STBC 0x006c0f70 _$E148
// FUNCTION: STBC 0x006c0f80 _$E158
// FUNCTION: STBC 0x006c0f90 _$E157
// FUNCTION: STBC 0x006c0fa0 _$E162
// FUNCTION: STBC 0x006c0fb0 _$E161
// FUNCTION: STBC 0x006c0fc0 _$E169
// FUNCTION: STBC 0x006c0fd0 _$E168
// FUNCTION: STBC 0x006c0fe0 _$E176
// FUNCTION: STBC 0x006c0ff0 _$E175
// FUNCTION: STBC 0x006c1000 _$E186
// FUNCTION: STBC 0x006c1010 _$E185
// FUNCTION: STBC 0x006c1020 _$E190
// FUNCTION: STBC 0x006c1030 _$E189
// FUNCTION: STBC 0x006c1040 _$E195
// FUNCTION: STBC 0x006c1050 _$E194
// FUNCTION: STBC 0x006c1060 _$E200
// FUNCTION: STBC 0x006c1070 _$E199
// FUNCTION: STBC 0x006c1080 _$E209
// FUNCTION: STBC 0x006c1090 _$E208
// FUNCTION: STBC 0x006c10a0 _$E213
// FUNCTION: STBC 0x006c10b0 _$E212
// FUNCTION: STBC 0x006c10c0 _$E220
// FUNCTION: STBC 0x006c10d0 _$E219
// FUNCTION: STBC 0x006c10e0 _$E224
// FUNCTION: STBC 0x006c10f0 _$E223
// FUNCTION: STBC 0x006c1100 _$E230
// FUNCTION: STBC 0x006c1110 _$E229
// FUNCTION: STBC 0x006c1120 _$E234
// FUNCTION: STBC 0x006c1130 _$E233
// FUNCTION: STBC 0x006c1140 _$E238
// FUNCTION: STBC 0x006c1150 _$E237
// FUNCTION: STBC 0x006c1160 _$E242
// FUNCTION: STBC 0x006c1170 _$E241
// FUNCTION: STBC 0x006c1180 _$E246
// FUNCTION: STBC 0x006c1190 _$E245
// FUNCTION: STBC 0x006c11a0 _$E250
// FUNCTION: STBC 0x006c11b0 _$E249
// FUNCTION: STBC 0x006c11c0 _$E254
// FUNCTION: STBC 0x006c11d0 _$E253
// FUNCTION: STBC 0x006c11e0 _$E258
// FUNCTION: STBC 0x006c11f0 _$E257
// FUNCTION: STBC 0x006c1200 _$E262
// FUNCTION: STBC 0x006c1210 _$E261
// FUNCTION: STBC 0x006c1220 _$E266
// FUNCTION: STBC 0x006c1230 _$E265
// FUNCTION: STBC 0x006c1240 _$E271
// FUNCTION: STBC 0x006c1250 _$E270
// FUNCTION: STBC 0x006c1260 _$E276
// FUNCTION: STBC 0x006c1270 _$E275
// FUNCTION: STBC 0x006c1280 _$E280
// FUNCTION: STBC 0x006c1290 _$E279
// FUNCTION: STBC 0x006c12a0 _$E285
// FUNCTION: STBC 0x006c12b0 _$E284
// FUNCTION: STBC 0x006c12c0 _$E289
// FUNCTION: STBC 0x006c12d0 _$E288
// FUNCTION: STBC 0x006c12e0 _$E293
// FUNCTION: STBC 0x006c12f0 _$E292
// FUNCTION: STBC 0x006c1300 _$E297
// FUNCTION: STBC 0x006c1310 _$E296
// FUNCTION: STBC 0x006c1320 _$E301
// FUNCTION: STBC 0x006c1330 _$E300
// FUNCTION: STBC 0x006c1340 _$E306
// FUNCTION: STBC 0x006c1350 _$E305
// FUNCTION: STBC 0x006c1360 _$E310
// FUNCTION: STBC 0x006c1370 _$E309
// FUNCTION: STBC 0x006c1380 _$E314
// FUNCTION: STBC 0x006c1390 _$E313
// FUNCTION: STBC 0x006c13a0 _$E318
// FUNCTION: STBC 0x006c13b0 _$E317
// FUNCTION: STBC 0x006c13c0 _$E324
// FUNCTION: STBC 0x006c13d0 _$E323
// FUNCTION: STBC 0x006c13e0 _$E329
// FUNCTION: STBC 0x006c13f0 _$E328
// FUNCTION: STBC 0x006c1400 _$E334
// FUNCTION: STBC 0x006c1410 _$E333
// FUNCTION: STBC 0x006c1420 _$E338
// FUNCTION: STBC 0x006c1430 _$E337
// FUNCTION: STBC 0x006c1440 _$E343
// FUNCTION: STBC 0x006c1450 _$E342
// FUNCTION: STBC 0x006c1460 _$E347
// FUNCTION: STBC 0x006c1470 _$E346
// FUNCTION: STBC 0x006c1480 _$E351
// FUNCTION: STBC 0x006c1490 _$E350
// FUNCTION: STBC 0x006c14a0 _$E356
// FUNCTION: STBC 0x006c14b0 _$E355
// FUNCTION: STBC 0x006c14c0 _$E360
// FUNCTION: STBC 0x006c14d0 _$E359
// FUNCTION: STBC 0x006c14e0 _$E365
// FUNCTION: STBC 0x006c14f0 _$E364
// FUNCTION: STBC 0x006c1500 _$E369
// FUNCTION: STBC 0x006c1510 _$E368
// FUNCTION: STBC 0x006c1520 _$E373
// FUNCTION: STBC 0x006c1530 _$E372
// FUNCTION: STBC 0x006c1540 _$E378
// FUNCTION: STBC 0x006c1550 _$E377
// FUNCTION: STBC 0x006c1560 _$E383
// FUNCTION: STBC 0x006c1570 _$E382
// FUNCTION: STBC 0x006c1580 _$E387
// FUNCTION: STBC 0x006c1590 _$E386
// FUNCTION: STBC 0x006c15a0 _$E391
// FUNCTION: STBC 0x006c15b0 _$E390
// FUNCTION: STBC 0x006c15c0 _$E396
// FUNCTION: STBC 0x006c15d0 _$E395
// FUNCTION: STBC 0x006c15e0 _$E400
// FUNCTION: STBC 0x006c15f0 _$E399
// FUNCTION: STBC 0x006c1600 _$E404
// FUNCTION: STBC 0x006c1610 _$E403
// FUNCTION: STBC 0x006c1620 _$E408
// FUNCTION: STBC 0x006c1630 _$E407
// FUNCTION: STBC 0x006c1640 _$E412
// FUNCTION: STBC 0x006c1650 _$E411
// FUNCTION: STBC 0x006c1660 _$E421
// FUNCTION: STBC 0x006c1670 _$E420
// FUNCTION: STBC 0x006c1680 _$E426
// FUNCTION: STBC 0x006c1690 _$E425
// FUNCTION: STBC 0x006c16a0 _$E430
// FUNCTION: STBC 0x006c16b0 _$E429
// FUNCTION: STBC 0x006c16c0 _$E435
// FUNCTION: STBC 0x006c16d0 _$E434
// FUNCTION: STBC 0x006c16e0 _$E440
// FUNCTION: STBC 0x006c16f0 _$E439

/*
================
TGNetPlayer::TGNetPlayer
================
*/
// FUNCTION: STBC 0x006c08d0 ??0TGNetPlayer@@QAE@XZ
TGNetPlayer::TGNetPlayer( void ) {
	name.AssignC( "Unknown" );
	netID = -1;
	address = 0;
	connectUID = 0;
	connectAddress = 0;
	expectedSequence = 0;
	nextSequence = 0;
	expectedSystemSequence = 0;
	nextSystemSequence = 0;
	lastReceiveTime = g_kSystemWrapper.GetTimeInSeconds();
	lastSendTime = g_kSystemWrapper.GetTimeInSeconds();
	bytesReceived = 0;
	sampleBytesReceived = 0;
	bytesReceivedWithHeaders = 0;
	sampleBytesReceivedWithHeaders = 0;
	bytesSent = 0;
	sampleBytesSent = 0;
	bytesSentWithHeaders = 0;
	numSamples = 0;
	sampleBytesSentWithHeaders = 0;
	bytesPerSecondTo = 0;
	bytesPerSecondFrom = 0;
	lastSampleTime = 0;
	disconnected = false;
	disconnectTime = 0.0f;
}

/*
================
TGNetPlayer::~TGNetPlayer
================
*/
// FUNCTION: STBC 0x006c0a10
// FUNCTION: STBC 0x006c09f0 ??_GTGNetPlayer@@UAEPAXI@Z
TGNetPlayer::~TGNetPlayer( void ) {
}

/*
================
TGNetPlayer::SetName
================
*/
// FUNCTION: STBC 0x006c0b50
void TGNetPlayer::SetName( TGString *newName ) {
	name = *newName;
}

/*
================
TGNetPlayer::TGNetPlayer

The copy: the members' own constructors run, and nothing of the player is
taken over.
================
*/
// FUNCTION: STBC 0x006c0b60 ??0TGNetPlayer@@QAE@ABV0@@Z
// BUG: copies none of the player's state: the copy has an empty name and none of its counts
TGNetPlayer::TGNetPlayer( const TGNetPlayer &player ) {
}

/*
================
TGNetPlayer::UpdateProfile

Moves each whole second of the sample counts into the totals: the part of
the counts that falls before the second's end goes in, the rest stays in
the sample.
================
*/
// FUNCTION: STBC 0x006c0be0
void TGNetPlayer::UpdateProfile( float time ) {
	while ( true ) {
		float elapsed = time - lastSampleTime;
		if ( elapsed < 1.0f ) {
			break;
		}
		float later = ( elapsed - 1.0f ) / elapsed;
		// retail loads the received count onto the FPU before it computes
		// sampled, and multiplies that one copy by both fractions
		// MATCH-PENDING: R17, the received local only places the count's fild before sampled's computation (x87 input order); no copy of its own in retail
		float received = sampleBytesReceived;
		float sampled = 1.0f - later;

		bytesReceived += (int)( received * sampled );
		sampleBytesReceived = (int)( received * later );

		bytesPerSecondFrom = (int)( sampleBytesReceivedWithHeaders * sampled );
		bytesReceivedWithHeaders += bytesPerSecondFrom;
		sampleBytesReceivedWithHeaders = (int)( sampleBytesReceivedWithHeaders * later );

		bytesSent += (int)( sampleBytesSent * sampled );
		sampleBytesSent = (int)( sampleBytesSent * later );

		bytesPerSecondTo = (int)( sampleBytesSentWithHeaders * sampled );
		bytesSentWithHeaders += bytesPerSecondTo;
		sampleBytesSentWithHeaders = (int)( sampleBytesSentWithHeaders * later );

		lastSampleTime += 1.0f;
		numSamples++;
	}
}

/*
================
TGNetPlayer::WriteProfile
================
*/
// FUNCTION: STBC 0x006c0cc0
void TGNetPlayer::WriteProfile( FILE *file ) {
	if ( numSamples != 0 ) {
		char *playerName = name.GetCString();
		fprintf( file, "--------------------------------------------\n" );
		fprintf( file, "Network info for player: %s\n", playerName );
		fprintf( file, "--------------------------------------------\n" );
		fprintf( file, "Sent BPS: %d\t\tSent Plus Header BPS: %d\n", bytesSent / numSamples, bytesSentWithHeaders / numSamples );
		fprintf( file, "Received BPS: %d\t\tReceived Plus Header BPS: %d\n", bytesReceived / numSamples, bytesReceivedWithHeaders / numSamples );
		fprintf( file, "Num samples %d\n", numSamples );
		fprintf( file, "--------------------------------------------\n" );
	}
}

/*
================
TGNetPlayer::GetBytesPerSecondTo
================
*/
// FUNCTION: STBC 0x006c0d70
int TGNetPlayer::GetBytesPerSecondTo( void ) {
	return bytesPerSecondTo;
}

/*
================
TGNetPlayer::GetBytesPerSecondFrom
================
*/
// FUNCTION: STBC 0x006c0d80
int TGNetPlayer::GetBytesPerSecondFrom( void ) {
	return bytesPerSecondFrom;
}

/*
================
TGNetPlayer::Copy
================
*/
// FUNCTION: STBC 0x006c1700
TGNetPlayer *TGNetPlayer::Copy( void ) {
	return new TGNetPlayer( *this );
}
