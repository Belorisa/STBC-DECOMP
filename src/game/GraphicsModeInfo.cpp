/*
===============================================================================

	GraphicsModeInfo.cpp

	The graphics mode in use and the LCARS icon groups drawn at each resolution.

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "GraphicsModeInfo.h"
#include "PyEmbed.h"
#include "renderer/NiDirect3D.h"
#include "UtopiaApp.h"
#include "NiApplication.h"
#include "renderer/DDDevice.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00462d40 _$E499
// FUNCTION: STBC 0x00462d60 _$E498

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00462a10 _$E36
// FUNCTION: STBC 0x00462a20 _$E33
// FUNCTION: STBC 0x00462a30 _$E35
// FUNCTION: STBC 0x00462a40 _$E34
// FUNCTION: STBC 0x00462a50 _$E42
// FUNCTION: STBC 0x00462a60 _$E39
// FUNCTION: STBC 0x00462a70 _$E41
// FUNCTION: STBC 0x00462a80 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00462c00 _$E101
// FUNCTION: STBC 0x00462c10 _$E100
// FUNCTION: STBC 0x00462c20 _$E105
// FUNCTION: STBC 0x00462c30 _$E104
// FUNCTION: STBC 0x00462d00 _$E116
// FUNCTION: STBC 0x00462d10 _$E115
// FUNCTION: STBC 0x00462d20 _$E130
// FUNCTION: STBC 0x00462d30 _$E129
// FUNCTION: STBC 0x00462d70 _$E150
// FUNCTION: STBC 0x00462d80 _$E149
// FUNCTION: STBC 0x00462d90 _$E154
// FUNCTION: STBC 0x00462da0 _$E153
// FUNCTION: STBC 0x00462db0 _$E158
// FUNCTION: STBC 0x00462dc0 _$E157
// FUNCTION: STBC 0x00462dd0 _$E162
// FUNCTION: STBC 0x00462de0 _$E161
// FUNCTION: STBC 0x00462df0 _$E168
// FUNCTION: STBC 0x00462e00 _$E167
// FUNCTION: STBC 0x00462e10 _$E173
// FUNCTION: STBC 0x00462e20 _$E172
// FUNCTION: STBC 0x00462e30 _$E182
// FUNCTION: STBC 0x00462e40 _$E181
// FUNCTION: STBC 0x00462e50 _$E191
// FUNCTION: STBC 0x00462e60 _$E190
// FUNCTION: STBC 0x00462e70 _$E198
// FUNCTION: STBC 0x00462e80 _$E197
// FUNCTION: STBC 0x00462e90 _$E205
// FUNCTION: STBC 0x00462ea0 _$E204
// FUNCTION: STBC 0x00462eb0 _$E215
// FUNCTION: STBC 0x00462ec0 _$E214
// FUNCTION: STBC 0x00462ed0 _$E219
// FUNCTION: STBC 0x00462ee0 _$E218
// FUNCTION: STBC 0x00462ef0 _$E224
// FUNCTION: STBC 0x00462f00 _$E223
// FUNCTION: STBC 0x00462f10 _$E229
// FUNCTION: STBC 0x00462f20 _$E228
// FUNCTION: STBC 0x00462f30 _$E238
// FUNCTION: STBC 0x00462f40 _$E237
// FUNCTION: STBC 0x00462f50 _$E242
// FUNCTION: STBC 0x00462f60 _$E241
// FUNCTION: STBC 0x00462f70 _$E249
// FUNCTION: STBC 0x00462f80 _$E248
// FUNCTION: STBC 0x00462f90 _$E253
// FUNCTION: STBC 0x00462fa0 _$E252
// FUNCTION: STBC 0x00462fb0 _$E259
// FUNCTION: STBC 0x00462fc0 _$E258
// FUNCTION: STBC 0x00462fd0 _$E263
// FUNCTION: STBC 0x00462fe0 _$E262
// FUNCTION: STBC 0x00462ff0 _$E267
// FUNCTION: STBC 0x00463000 _$E266
// FUNCTION: STBC 0x00463010 _$E271
// FUNCTION: STBC 0x00463020 _$E270
// FUNCTION: STBC 0x00463030 _$E275
// FUNCTION: STBC 0x00463040 _$E274
// FUNCTION: STBC 0x00463050 _$E279
// FUNCTION: STBC 0x00463060 _$E278
// FUNCTION: STBC 0x00463070 _$E283
// FUNCTION: STBC 0x00463080 _$E282
// FUNCTION: STBC 0x00463090 _$E287
// FUNCTION: STBC 0x004630a0 _$E286
// FUNCTION: STBC 0x004630b0 _$E291
// FUNCTION: STBC 0x004630c0 _$E290
// FUNCTION: STBC 0x004630d0 _$E295
// FUNCTION: STBC 0x004630e0 _$E294
// FUNCTION: STBC 0x004630f0 _$E300
// FUNCTION: STBC 0x00463100 _$E299
// FUNCTION: STBC 0x00463110 _$E305
// FUNCTION: STBC 0x00463120 _$E304
// FUNCTION: STBC 0x00463130 _$E309
// FUNCTION: STBC 0x00463140 _$E308
// FUNCTION: STBC 0x00463150 _$E314
// FUNCTION: STBC 0x00463160 _$E313
// FUNCTION: STBC 0x00463170 _$E318
// FUNCTION: STBC 0x00463180 _$E317
// FUNCTION: STBC 0x00463190 _$E322
// FUNCTION: STBC 0x004631a0 _$E321
// FUNCTION: STBC 0x004631b0 _$E326
// FUNCTION: STBC 0x004631c0 _$E325
// FUNCTION: STBC 0x004631d0 _$E330
// FUNCTION: STBC 0x004631e0 _$E329
// FUNCTION: STBC 0x004631f0 _$E335
// FUNCTION: STBC 0x00463200 _$E334
// FUNCTION: STBC 0x00463210 _$E339
// FUNCTION: STBC 0x00463220 _$E338
// FUNCTION: STBC 0x00463230 _$E343
// FUNCTION: STBC 0x00463240 _$E342
// FUNCTION: STBC 0x00463250 _$E347
// FUNCTION: STBC 0x00463260 _$E346
// FUNCTION: STBC 0x00463270 _$E353
// FUNCTION: STBC 0x00463280 _$E352
// FUNCTION: STBC 0x00463290 _$E358
// FUNCTION: STBC 0x004632a0 _$E357
// FUNCTION: STBC 0x004632b0 _$E363
// FUNCTION: STBC 0x004632c0 _$E362
// FUNCTION: STBC 0x004632d0 _$E367
// FUNCTION: STBC 0x004632e0 _$E366
// FUNCTION: STBC 0x004632f0 _$E372
// FUNCTION: STBC 0x00463300 _$E371
// FUNCTION: STBC 0x00463310 _$E376
// FUNCTION: STBC 0x00463320 _$E375
// FUNCTION: STBC 0x00463330 _$E380
// FUNCTION: STBC 0x00463340 _$E379
// FUNCTION: STBC 0x00463350 _$E385
// FUNCTION: STBC 0x00463360 _$E384
// FUNCTION: STBC 0x00463370 _$E389
// FUNCTION: STBC 0x00463380 _$E388
// FUNCTION: STBC 0x00463390 _$E394
// FUNCTION: STBC 0x004633a0 _$E393
// FUNCTION: STBC 0x004633b0 _$E398
// FUNCTION: STBC 0x004633c0 _$E397
// FUNCTION: STBC 0x004633d0 _$E402
// FUNCTION: STBC 0x004633e0 _$E401
// FUNCTION: STBC 0x004633f0 _$E407
// FUNCTION: STBC 0x00463400 _$E406
// FUNCTION: STBC 0x00463410 _$E412
// FUNCTION: STBC 0x00463420 _$E411
// FUNCTION: STBC 0x00463430 _$E416
// FUNCTION: STBC 0x00463440 _$E415
// FUNCTION: STBC 0x00463450 _$E420
// FUNCTION: STBC 0x00463460 _$E419
// FUNCTION: STBC 0x00463470 _$E425
// FUNCTION: STBC 0x00463480 _$E424
// FUNCTION: STBC 0x00463490 _$E429
// FUNCTION: STBC 0x004634a0 _$E428
// FUNCTION: STBC 0x004634b0 _$E433
// FUNCTION: STBC 0x004634c0 _$E432
// FUNCTION: STBC 0x004634d0 _$E437
// FUNCTION: STBC 0x004634e0 _$E436
// FUNCTION: STBC 0x004634f0 _$E441
// FUNCTION: STBC 0x00463500 _$E440
// FUNCTION: STBC 0x00463510 _$E450
// FUNCTION: STBC 0x00463520 _$E449
// FUNCTION: STBC 0x00463530 _$E455
// FUNCTION: STBC 0x00463540 _$E454
// FUNCTION: STBC 0x00463550 _$E459
// FUNCTION: STBC 0x00463560 _$E458
// FUNCTION: STBC 0x00463570 _$E464
// FUNCTION: STBC 0x00463580 _$E463
// FUNCTION: STBC 0x00463590 _$E469
// FUNCTION: STBC 0x004635a0 _$E468

// DATA: STBC 0x0088b9ec
const int GraphicsModeInfo::DEFAULT_COLOR_DEPTH = 16;
// DATA: STBC 0x0088b9f0
const int GraphicsModeInfo::DEFAULT_WIDTH = 640;
// DATA: STBC 0x0088b9f4
const int GraphicsModeInfo::DEFAULT_HEIGHT = 480;

// DATA: STBC 0x0098131c
GraphicsModeInfo *GraphicsModeInfo::currentMode;

// DATA: STBC 0x008db068
char *GraphicsModeInfo::lcarsStrings[] = {
	"LCARS_640",
	"LCARS_800",
	"LCARS_1024",
	"LCARS_1280",
	"LCARS_1600"
};

// DATA: STBC 0x008db07c
char *GraphicsModeInfo::lcarsModules[] = {
	"Icons.LCARS_640",
	"Icons.LCARS_800",
	"Icons.LCARS_1024",
	"Icons.LCARS_1280",
	"Icons.LCARS_1600"
};

/*
================
GraphicsModeInfo::GraphicsModeInfo

No device, full screen at 640 by 480 and 16 bits.
================
*/
// FUNCTION: STBC 0x004621e0
GraphicsModeInfo::GraphicsModeInfo( void ) {
	device = NULL;
	desc = NULL;
	windowed = false;
	width = DEFAULT_WIDTH;
	height = DEFAULT_HEIGHT;
	colorDepth = DEFAULT_COLOR_DEPTH;
	highZBuffer = false;
}

/*
================
GraphicsModeInfo::~GraphicsModeInfo

Frees the device name and deletes the device description.
================
*/
// FUNCTION: STBC 0x00462210
GraphicsModeInfo::~GraphicsModeInfo( void ) {
	if ( device != NULL ) {
		delete [] device;
		device = NULL;
	}
	if ( desc != NULL ) {
		delete desc;
		desc = NULL;
	}
}

/*
================
GraphicsModeInfo::operator=

Copies the device name, the window flag, the screen size, the colour depth
and the Z buffer depth.
================
*/
// FUNCTION: STBC 0x00462240 ??4GraphicsModeInfo@@QAEAAV0@ABV0@@Z
GraphicsModeInfo &GraphicsModeInfo::operator=( const GraphicsModeInfo &mode ) {
	// MATCH-PENDING: R17, exact only through the invented setters SetWindowed/SetWidth/SetHeight/SetColorDepth/SetHighZBuffer (GraphicsModeInfo.h); no evidence shows them (user's ruling, 2026-11-18)
	SetDevice( mode.GetDevice() );
	// BUG: the local hides the member: the copied description is never
	// stored and leaks, and the mode keeps its old description
	Ni3DDeviceDesc *desc = new Ni3DDeviceDesc;
	*desc = *mode.GetDesc();
	SetWindowed( mode.IsWindowed() );
	SetWidth( mode.GetWidth() );
	SetHeight( mode.GetHeight() );
	SetColorDepth( mode.GetColorDepth() );
	SetHighZBuffer( mode.IsHighZBuffer() );
	return *this;
}

/*
================
GraphicsModeInfo::GetCurrentResolution

The index of the screen width among the LCARS resolutions: 640, 800, 1024,
1280 and 1600 pixels wide are 0 to 4; any other width counts as 640.
================
*/
// FUNCTION: STBC 0x004624a0
int GraphicsModeInfo::GetCurrentResolution( void ) {
	switch ( width ) {
		case 640:
			return 0;
		case 800:
			return 1;
		case 1024:
			return 2;
		case 1280:
			return 3;
		case 1600:
			return 4;
		default:
			return 0;
	}
}

/*
================
GraphicsModeInfo::UpdateCurrentMode

Makes the current mode anew: the renderer's device, colour depth, window
and screen size, or 640 by 480 in 16 bits full screen without a renderer.
Then loads the LCARS icon group of the resolution.
================
*/
// FUNCTION: STBC 0x004624f0
void GraphicsModeInfo::UpdateCurrentMode( void ) {
	// MATCH-PENDING: R17, exact only through the invented setters SetWindowed/SetWidth/SetHeight/SetColorDepth/SetHighZBuffer (GraphicsModeInfo.h); no evidence shows them (user's ruling, 2026-11-18)
	if ( currentMode != NULL ) {
		delete currentMode;
	}
	currentMode = new GraphicsModeInfo;
	currentMode->SetDesc( new Ni3DDeviceDesc );

	NiD3DRender *renderer = (NiD3DRender *)(NiRender *)UtopiaApp::GetRenderer();
	if ( renderer != NULL ) {
		*currentMode->desc = *renderer->GetCurrentDeviceDesc();
		if ( renderer->GetFlags() & 0x100 ) {
			currentMode->SetColorDepth( 32 );
		} else {
			currentMode->SetColorDepth( 16 );
		}
		if ( NiApplication::application->GetFullscreen() ) {
			currentMode->SetWindowed( false );
		} else {
			currentMode->SetWindowed( true );
		}
		if ( renderer->GetFlags() & 0x100 ) {
			currentMode->SetHighZBuffer( true );
		} else {
			currentMode->SetHighZBuffer( false );
		}
		currentMode->SetWidth( renderer->GetBackbufferWidth() );
		currentMode->SetHeight( renderer->GetBackbufferHeight() );
	} else {
		currentMode->SetColorDepth( DEFAULT_COLOR_DEPTH );
		currentMode->SetWindowed( false );
		currentMode->SetHighZBuffer( false );
		currentMode->SetWidth( DEFAULT_WIDTH );
		currentMode->SetHeight( DEFAULT_HEIGHT );
	}
	PyEmbed::GetModule( currentMode->GetLcarsString(), false );
}

/*
================
GraphicsModeInfo::DeleteCurrentMode

Frees the current mode at shutdown; UtopiaModule calls it.
================
*/
// FUNCTION: STBC 0x00462870
void GraphicsModeInfo::DeleteCurrentMode( void ) {
	if ( currentMode != NULL ) {
		delete currentMode;
	}
}

/*
================
GraphicsModeInfo::SetDevice

Frees the device name and stores a copy of the new one; NULL only frees it.
================
*/
// FUNCTION: STBC 0x00462890
void GraphicsModeInfo::SetDevice( const char *newDevice ) {
	if ( device != NULL ) {
		delete [] device;
		device = NULL;
	}
	if ( newDevice != NULL ) {
		device = new char[strlen( newDevice ) + 1];
		strcpy( device, newDevice );
	}
}

/*
================
GraphicsModeInfo::SetDesc

Deletes the device description and stores the new one; NULL only deletes it.
================
*/
// FUNCTION: STBC 0x004628f0
void GraphicsModeInfo::SetDesc( Ni3DDeviceDesc *newDesc ) {
	if ( desc != NULL ) {
		delete desc;
		desc = NULL;
	}
	if ( newDesc != NULL ) {
		desc = newDesc;
	}
}
