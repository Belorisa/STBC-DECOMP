/*
===============================================================================

	RasConnection.cpp

	The dial-up check behind UtopiaModule::DetermineModemConnection. The
	unit's name is invented; the function is the only code of its unit
	before the static initialisers of the headers it includes.

===============================================================================
*/

#include <iostream>
#include <windows.h>
#include <ras.h>

#include "NiMain.h"
#include "UtopiaModule.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006a8600 _$E449
// FUNCTION: STBC 0x006a8620 _$E448

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006a8280 _$E32
// FUNCTION: STBC 0x006a8290 _$E29
// FUNCTION: STBC 0x006a82a0 _$E31
// FUNCTION: STBC 0x006a82b0 _$E30
// FUNCTION: STBC 0x006a82c0 _$E38
// FUNCTION: STBC 0x006a82d0 _$E35
// FUNCTION: STBC 0x006a82e0 _$E37
// FUNCTION: STBC 0x006a82f0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006a8420 _$E135
// FUNCTION: STBC 0x006a8430 _$E134
// FUNCTION: STBC 0x006a84c0 _$E167
// FUNCTION: STBC 0x006a84d0 _$E166
// FUNCTION: STBC 0x006a84e0 _$E171
// FUNCTION: STBC 0x006a84f0 _$E170
// FUNCTION: STBC 0x006a8520 _$E188
// FUNCTION: STBC 0x006a8530 _$E187
// FUNCTION: STBC 0x006a8540 _$E192
// FUNCTION: STBC 0x006a8550 _$E191
// FUNCTION: STBC 0x006a8560 _$E196
// FUNCTION: STBC 0x006a8570 _$E195
// FUNCTION: STBC 0x006a8580 _$E203
// FUNCTION: STBC 0x006a8590 _$E202
// FUNCTION: STBC 0x006a85a0 _$E207
// FUNCTION: STBC 0x006a85b0 _$E206
// FUNCTION: STBC 0x006a85c0 _$E213
// FUNCTION: STBC 0x006a85d0 _$E212
// FUNCTION: STBC 0x006a85e0 _$E217
// FUNCTION: STBC 0x006a85f0 _$E216
// FUNCTION: STBC 0x006a8630 _$E221
// FUNCTION: STBC 0x006a8640 _$E220
// FUNCTION: STBC 0x006a8650 _$E225
// FUNCTION: STBC 0x006a8660 _$E224
// FUNCTION: STBC 0x006a8670 _$E229
// FUNCTION: STBC 0x006a8680 _$E228
// FUNCTION: STBC 0x006a8690 _$E233
// FUNCTION: STBC 0x006a86a0 _$E232
// FUNCTION: STBC 0x006a86b0 _$E237
// FUNCTION: STBC 0x006a86c0 _$E236
// FUNCTION: STBC 0x006a86d0 _$E241
// FUNCTION: STBC 0x006a86e0 _$E240
// FUNCTION: STBC 0x006a86f0 _$E245
// FUNCTION: STBC 0x006a8700 _$E244
// FUNCTION: STBC 0x006a8710 _$E249
// FUNCTION: STBC 0x006a8720 _$E248
// FUNCTION: STBC 0x006a8730 _$E253
// FUNCTION: STBC 0x006a8740 _$E252
// FUNCTION: STBC 0x006a8770 _$E262
// FUNCTION: STBC 0x006a8780 _$E261
// FUNCTION: STBC 0x006a87b0 _$E271
// FUNCTION: STBC 0x006a87c0 _$E270
// FUNCTION: STBC 0x006a87d0 _$E275
// FUNCTION: STBC 0x006a87e0 _$E274
// FUNCTION: STBC 0x006a87f0 _$E279
// FUNCTION: STBC 0x006a8800 _$E278
// FUNCTION: STBC 0x006a8810 _$E283
// FUNCTION: STBC 0x006a8820 _$E282
// FUNCTION: STBC 0x006a8850 _$E292
// FUNCTION: STBC 0x006a8860 _$E291
// FUNCTION: STBC 0x006a8870 _$E296
// FUNCTION: STBC 0x006a8880 _$E295
// FUNCTION: STBC 0x006a8890 _$E300
// FUNCTION: STBC 0x006a88a0 _$E299
// FUNCTION: STBC 0x006a8910 _$E320
// FUNCTION: STBC 0x006a8920 _$E319
// FUNCTION: STBC 0x006a8950 _$E329
// FUNCTION: STBC 0x006a8960 _$E328
// FUNCTION: STBC 0x006a8970 _$E333
// FUNCTION: STBC 0x006a8980 _$E332
// FUNCTION: STBC 0x006a89b0 _$E342
// FUNCTION: STBC 0x006a89c0 _$E341
// FUNCTION: STBC 0x006a89f0 _$E351
// FUNCTION: STBC 0x006a8a00 _$E350
// FUNCTION: STBC 0x006a8a10 _$E355
// FUNCTION: STBC 0x006a8a20 _$E354
// FUNCTION: STBC 0x006a8a70 _$E369
// FUNCTION: STBC 0x006a8a80 _$E368
// FUNCTION: STBC 0x006a8a90 _$E373
// FUNCTION: STBC 0x006a8aa0 _$E372
// FUNCTION: STBC 0x006a8ab0 _$E377
// FUNCTION: STBC 0x006a8ac0 _$E376
// FUNCTION: STBC 0x006a8ad0 _$E381
// FUNCTION: STBC 0x006a8ae0 _$E380
// FUNCTION: STBC 0x006a8af0 _$E385
// FUNCTION: STBC 0x006a8b00 _$E384
// FUNCTION: STBC 0x006a8b10 _$E389
// FUNCTION: STBC 0x006a8b20 _$E388
// FUNCTION: STBC 0x006a8b30 _$E393
// FUNCTION: STBC 0x006a8b40 _$E392
// FUNCTION: STBC 0x006a8b50 _$E397
// FUNCTION: STBC 0x006a8b60 _$E396
// FUNCTION: STBC 0x006a8b90 _$E406
// FUNCTION: STBC 0x006a8ba0 _$E405
// FUNCTION: STBC 0x006a8300 _$E68
// FUNCTION: STBC 0x006a8310 _$E67
// FUNCTION: STBC 0x006a8320 _$E72
// FUNCTION: STBC 0x006a8330 _$E71
// FUNCTION: STBC 0x006a8340 _$E76
// FUNCTION: STBC 0x006a8350 _$E75
// FUNCTION: STBC 0x006a8360 _$E80
// FUNCTION: STBC 0x006a8370 _$E79
// FUNCTION: STBC 0x006a8380 _$E84
// FUNCTION: STBC 0x006a8390 _$E83
// FUNCTION: STBC 0x006a83a0 _$E88
// FUNCTION: STBC 0x006a83b0 _$E87
// FUNCTION: STBC 0x006a83c0 _$E110
// FUNCTION: STBC 0x006a83d0 _$E109
// FUNCTION: STBC 0x006a83e0 _$E117
// FUNCTION: STBC 0x006a83f0 _$E116
// FUNCTION: STBC 0x006a8400 _$E130
// FUNCTION: STBC 0x006a8410 _$E129
// FUNCTION: STBC 0x006a8440 _$E142
// FUNCTION: STBC 0x006a8450 _$E141
// FUNCTION: STBC 0x006a8460 _$E146
// FUNCTION: STBC 0x006a8470 _$E145
// FUNCTION: STBC 0x006a8480 _$E150
// FUNCTION: STBC 0x006a8490 _$E149
// FUNCTION: STBC 0x006a84a0 _$E157
// FUNCTION: STBC 0x006a84b0 _$E156
// FUNCTION: STBC 0x006a8500 _$E176
// FUNCTION: STBC 0x006a8510 _$E175
// FUNCTION: STBC 0x006a8750 _$E258
// FUNCTION: STBC 0x006a8760 _$E257
// FUNCTION: STBC 0x006a8790 _$E267
// FUNCTION: STBC 0x006a87a0 _$E266
// FUNCTION: STBC 0x006a8830 _$E288
// FUNCTION: STBC 0x006a8840 _$E287
// FUNCTION: STBC 0x006a88b0 _$E306
// FUNCTION: STBC 0x006a88c0 _$E305
// FUNCTION: STBC 0x006a88d0 _$E311
// FUNCTION: STBC 0x006a88e0 _$E310
// FUNCTION: STBC 0x006a88f0 _$E316
// FUNCTION: STBC 0x006a8900 _$E315
// FUNCTION: STBC 0x006a8930 _$E325
// FUNCTION: STBC 0x006a8940 _$E324
// FUNCTION: STBC 0x006a8990 _$E338
// FUNCTION: STBC 0x006a89a0 _$E337
// FUNCTION: STBC 0x006a89d0 _$E347
// FUNCTION: STBC 0x006a89e0 _$E346
// FUNCTION: STBC 0x006a8a30 _$E360
// FUNCTION: STBC 0x006a8a40 _$E359
// FUNCTION: STBC 0x006a8a50 _$E365
// FUNCTION: STBC 0x006a8a60 _$E364
// FUNCTION: STBC 0x006a8b70 _$E402
// FUNCTION: STBC 0x006a8b80 _$E401
// FUNCTION: STBC 0x006a8bb0 _$E411
// FUNCTION: STBC 0x006a8bc0 _$E410
// FUNCTION: STBC 0x006a8bd0 _$E416
// FUNCTION: STBC 0x006a8be0 _$E415
// FUNCTION: STBC 0x006a8bf0 _$E432
// FUNCTION: STBC 0x006a8c00 _$E431
// FUNCTION: STBC 0x006a8c10 _$E437
// FUNCTION: STBC 0x006a8c20 _$E436
// FUNCTION: STBC 0x006a8c30 _$E441
// FUNCTION: STBC 0x006a8c40 _$E440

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
