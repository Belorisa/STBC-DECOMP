/*
===============================================================================

	RasConnection.cpp

	The dial-up check behind UtopiaModule::DetermineModemConnection. The
	unit's name is invented; the function is the only code of its unit
	before the static initialisers of the headers it includes.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <windows.h>
#include <ras.h>

#include "UtopiaModule.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006a8600 _$E555
// FUNCTION: STBC 0x006a8620 _$E554

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006a8280 _$E36
// FUNCTION: STBC 0x006a8290 _$E33
// FUNCTION: STBC 0x006a82a0 _$E35
// FUNCTION: STBC 0x006a82b0 _$E34
// FUNCTION: STBC 0x006a82c0 _$E42
// FUNCTION: STBC 0x006a82d0 _$E39
// FUNCTION: STBC 0x006a82e0 _$E41
// FUNCTION: STBC 0x006a82f0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006a8420 _$E159
// FUNCTION: STBC 0x006a8430 _$E158
// FUNCTION: STBC 0x006a84c0 _$E196
// FUNCTION: STBC 0x006a84d0 _$E195
// FUNCTION: STBC 0x006a84e0 _$E200
// FUNCTION: STBC 0x006a84f0 _$E199
// FUNCTION: STBC 0x006a8520 _$E210
// FUNCTION: STBC 0x006a8530 _$E209
// FUNCTION: STBC 0x006a8540 _$E219
// FUNCTION: STBC 0x006a8550 _$E218
// FUNCTION: STBC 0x006a8560 _$E223
// FUNCTION: STBC 0x006a8570 _$E222
// FUNCTION: STBC 0x006a8580 _$E230
// FUNCTION: STBC 0x006a8590 _$E229
// FUNCTION: STBC 0x006a85a0 _$E234
// FUNCTION: STBC 0x006a85b0 _$E233
// FUNCTION: STBC 0x006a85c0 _$E240
// FUNCTION: STBC 0x006a85d0 _$E239
// FUNCTION: STBC 0x006a85e0 _$E244
// FUNCTION: STBC 0x006a85f0 _$E243
// FUNCTION: STBC 0x006a8630 _$E248
// FUNCTION: STBC 0x006a8640 _$E247
// FUNCTION: STBC 0x006a8650 _$E252
// FUNCTION: STBC 0x006a8660 _$E251
// FUNCTION: STBC 0x006a8670 _$E256
// FUNCTION: STBC 0x006a8680 _$E255
// FUNCTION: STBC 0x006a8690 _$E260
// FUNCTION: STBC 0x006a86a0 _$E259
// FUNCTION: STBC 0x006a86b0 _$E264
// FUNCTION: STBC 0x006a86c0 _$E263
// FUNCTION: STBC 0x006a86d0 _$E268
// FUNCTION: STBC 0x006a86e0 _$E267
// FUNCTION: STBC 0x006a86f0 _$E272
// FUNCTION: STBC 0x006a8700 _$E271
// FUNCTION: STBC 0x006a8710 _$E276
// FUNCTION: STBC 0x006a8720 _$E275
// FUNCTION: STBC 0x006a8730 _$E281
// FUNCTION: STBC 0x006a8740 _$E280
// FUNCTION: STBC 0x006a8770 _$E290
// FUNCTION: STBC 0x006a8780 _$E289
// FUNCTION: STBC 0x006a87b0 _$E299
// FUNCTION: STBC 0x006a87c0 _$E298
// FUNCTION: STBC 0x006a87d0 _$E303
// FUNCTION: STBC 0x006a87e0 _$E302
// FUNCTION: STBC 0x006a87f0 _$E307
// FUNCTION: STBC 0x006a8800 _$E306
// FUNCTION: STBC 0x006a8810 _$E311
// FUNCTION: STBC 0x006a8820 _$E310
// FUNCTION: STBC 0x006a8850 _$E320
// FUNCTION: STBC 0x006a8860 _$E319
// FUNCTION: STBC 0x006a8870 _$E324
// FUNCTION: STBC 0x006a8880 _$E323
// FUNCTION: STBC 0x006a8890 _$E328
// FUNCTION: STBC 0x006a88a0 _$E327
// FUNCTION: STBC 0x006a8910 _$E348
// FUNCTION: STBC 0x006a8920 _$E347
// FUNCTION: STBC 0x006a8950 _$E357
// FUNCTION: STBC 0x006a8960 _$E356
// FUNCTION: STBC 0x006a8970 _$E361
// FUNCTION: STBC 0x006a8980 _$E360
// FUNCTION: STBC 0x006a89b0 _$E370
// FUNCTION: STBC 0x006a89c0 _$E369
// FUNCTION: STBC 0x006a89f0 _$E379
// FUNCTION: STBC 0x006a8a00 _$E378
// FUNCTION: STBC 0x006a8a10 _$E383
// FUNCTION: STBC 0x006a8a20 _$E382
// FUNCTION: STBC 0x006a8a70 _$E397
// FUNCTION: STBC 0x006a8a80 _$E396
// FUNCTION: STBC 0x006a8a90 _$E401
// FUNCTION: STBC 0x006a8aa0 _$E400
// FUNCTION: STBC 0x006a8ab0 _$E406
// FUNCTION: STBC 0x006a8ac0 _$E405
// FUNCTION: STBC 0x006a8ad0 _$E410
// FUNCTION: STBC 0x006a8ae0 _$E409
// FUNCTION: STBC 0x006a8af0 _$E414
// FUNCTION: STBC 0x006a8b00 _$E413
// FUNCTION: STBC 0x006a8b10 _$E418
// FUNCTION: STBC 0x006a8b20 _$E417
// FUNCTION: STBC 0x006a8b30 _$E422
// FUNCTION: STBC 0x006a8b40 _$E421
// FUNCTION: STBC 0x006a8b50 _$E431
// FUNCTION: STBC 0x006a8b60 _$E430
// FUNCTION: STBC 0x006a8b90 _$E440
// FUNCTION: STBC 0x006a8ba0 _$E439
// FUNCTION: STBC 0x006a8300 _$E87
// FUNCTION: STBC 0x006a8310 _$E86
// FUNCTION: STBC 0x006a8320 _$E91
// FUNCTION: STBC 0x006a8330 _$E90
// FUNCTION: STBC 0x006a8340 _$E111
// FUNCTION: STBC 0x006a8350 _$E110
// FUNCTION: STBC 0x006a8360 _$E115
// FUNCTION: STBC 0x006a8370 _$E114
// FUNCTION: STBC 0x006a8380 _$E119
// FUNCTION: STBC 0x006a8390 _$E118
// FUNCTION: STBC 0x006a83a0 _$E123
// FUNCTION: STBC 0x006a83b0 _$E122
// FUNCTION: STBC 0x006a83c0 _$E129
// FUNCTION: STBC 0x006a83d0 _$E128
// FUNCTION: STBC 0x006a83e0 _$E140
// FUNCTION: STBC 0x006a83f0 _$E139
// FUNCTION: STBC 0x006a8400 _$E154
// FUNCTION: STBC 0x006a8410 _$E153
// FUNCTION: STBC 0x006a8440 _$E168
// FUNCTION: STBC 0x006a8450 _$E167
// FUNCTION: STBC 0x006a8460 _$E172
// FUNCTION: STBC 0x006a8470 _$E171
// FUNCTION: STBC 0x006a8480 _$E179
// FUNCTION: STBC 0x006a8490 _$E178
// FUNCTION: STBC 0x006a84a0 _$E186
// FUNCTION: STBC 0x006a84b0 _$E185
// FUNCTION: STBC 0x006a8500 _$E205
// FUNCTION: STBC 0x006a8510 _$E204
// FUNCTION: STBC 0x006a8750 _$E286
// FUNCTION: STBC 0x006a8760 _$E285
// FUNCTION: STBC 0x006a8790 _$E295
// FUNCTION: STBC 0x006a87a0 _$E294
// FUNCTION: STBC 0x006a8830 _$E316
// FUNCTION: STBC 0x006a8840 _$E315
// FUNCTION: STBC 0x006a88b0 _$E334
// FUNCTION: STBC 0x006a88c0 _$E333
// FUNCTION: STBC 0x006a88d0 _$E339
// FUNCTION: STBC 0x006a88e0 _$E338
// FUNCTION: STBC 0x006a88f0 _$E344
// FUNCTION: STBC 0x006a8900 _$E343
// FUNCTION: STBC 0x006a8930 _$E353
// FUNCTION: STBC 0x006a8940 _$E352
// FUNCTION: STBC 0x006a8990 _$E366
// FUNCTION: STBC 0x006a89a0 _$E365
// FUNCTION: STBC 0x006a89d0 _$E375
// FUNCTION: STBC 0x006a89e0 _$E374
// FUNCTION: STBC 0x006a8a30 _$E388
// FUNCTION: STBC 0x006a8a40 _$E387
// FUNCTION: STBC 0x006a8a50 _$E393
// FUNCTION: STBC 0x006a8a60 _$E392
// FUNCTION: STBC 0x006a8b70 _$E436
// FUNCTION: STBC 0x006a8b80 _$E435
// FUNCTION: STBC 0x006a8bb0 _$E445
// FUNCTION: STBC 0x006a8bc0 _$E444
// FUNCTION: STBC 0x006a8bd0 _$E450
// FUNCTION: STBC 0x006a8be0 _$E449
// FUNCTION: STBC 0x006a8bf0 _$E520
// FUNCTION: STBC 0x006a8c00 _$E519
// FUNCTION: STBC 0x006a8c10 _$E525
// FUNCTION: STBC 0x006a8c20 _$E524
// FUNCTION: STBC 0x006a8c30 _$E529
// FUNCTION: STBC 0x006a8c40 _$E528

typedef DWORD ( APIENTRY *RasGetConnectStatusFunction )( HRASCONN, LPRASCONNSTATUSA );
typedef DWORD ( APIENTRY *RasEnumConnectionsFunction )( LPRASCONNA, LPDWORD, LPDWORD );

/*
================
GetRasConnectionStatus

0 when a dial-up connection is connected, 1 when none is, 2 when the RAS
library can't be loaded and 3 when the connections can't be listed.
Only the first connection fits the buffer.
================
*/
// FUNCTION: STBC 0x006a8170
int GetRasConnectionStatus( void ) {
	RasGetConnectStatusFunction getConnectStatus;
	RasEnumConnectionsFunction enumConnections;

	HINSTANCE library = LoadLibraryA( "RASAPI32.DLL" );
	if ( library != NULL ) {
		getConnectStatus = (RasGetConnectStatusFunction)GetProcAddress( library, "RasGetConnectStatusA" );
		enumConnections = (RasEnumConnectionsFunction)GetProcAddress( library, "RasEnumConnectionsA" );
	}
	// BUG: without the library both pointers are read uninitialised.
	if ( getConnectStatus == NULL || enumConnections == NULL ) {
		return 2;
	}

	DWORD count = 0;
	DWORD size = sizeof( RASCONNA );
	RASCONNA *connection = (RASCONNA *)GlobalAlloc( GPTR, sizeof( RASCONNA ) );
	connection->dwSize = size;
	RASCONNSTATUSA *status = NULL;
	int result = 1;
	if ( enumConnections( connection, &size, &count ) == 0 ) {
		status = (RASCONNSTATUSA *)GlobalAlloc( GPTR, sizeof( RASCONNSTATUSA ) );
		for ( DWORD i = 0; i < count; i++, connection++ ) {
			status->dwSize = sizeof( RASCONNSTATUSA );
			if ( getConnectStatus( connection->hrasconn, status ) == 0 && status->dwError == 0 && status->rasconnstate == RASCS_Connected ) {
				result = 0;
				break;
			}
		}
	} else {
		result = 3;
	}
	GlobalFree( status );
	// BUG: after the walk this frees an advanced pointer, not the block.
	GlobalFree( connection );
	return result;
}
