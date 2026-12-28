/*
===============================================================================

	UtopiaApp.cpp

	The game's application: the display options, the renderer and the
	command line's game options.

===============================================================================
*/

// retail's run opens with its initialisers (0x8BC8A4), ahead of NiMain.h's classes
#include <iostream>
#include "NiMain.h"
#include "UtopiaApp.h"
#include "GraphicsMenu.h"
#include "GraphicsModeInfo.h"
#include "GameSpy.h"
#include "MainWindow.h"
#include "MultiplayerWindow.h"
#include "NiAlphaAccumulator.h"
#include "PyEmbed.h"
#include "NetFile.h"
#include "TGEvent.h"
#include "TGEventManager.h"
#include "TGString.h"
#include "TGSystemWrapperClass.h"
#include "TGTimerManager.h"
#include "TopWindow.h"
#include "VarManagerClass.h"
#include "NiAppWindow.h"
#include "NiCommand.h"
#include "NiRendererDialog.h"
#include "TGConfigMapping.h"
#include "TGModule.h"
#include "TGMovieManager.h"
#include "TGSoundManager.h"
#include "UtopiaModule.h"
#include "renderer/NiDirect3D.h"
#include "renderer/NiImage.h"
#include <mmsystem.h>
#include <stdio.h>
#include <string.h>
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00439010 _$E68
// FUNCTION: STBC 0x00439020 _$E67
// FUNCTION: STBC 0x00439030 _$E72
// FUNCTION: STBC 0x00439040 _$E71
// FUNCTION: STBC 0x00439050 _$E76
// FUNCTION: STBC 0x00439060 _$E75
// FUNCTION: STBC 0x00439070 _$E80
// FUNCTION: STBC 0x00439080 _$E79
// FUNCTION: STBC 0x00439090 _$E84
// FUNCTION: STBC 0x004390a0 _$E83
// FUNCTION: STBC 0x004390b0 _$E88
// FUNCTION: STBC 0x004390c0 _$E87
// FUNCTION: STBC 0x004390d0 _$E110
// FUNCTION: STBC 0x004390e0 _$E109
// FUNCTION: STBC 0x004390f0 _$E117
// FUNCTION: STBC 0x00439100 _$E116
// FUNCTION: STBC 0x00439110 _$E130
// FUNCTION: STBC 0x00439120 _$E129
// FUNCTION: STBC 0x00439130 _$E135
// FUNCTION: STBC 0x00439140 _$E134
// FUNCTION: STBC 0x00439170 _$E142
// FUNCTION: STBC 0x00439180 _$E141
// FUNCTION: STBC 0x00439190 _$E146
// FUNCTION: STBC 0x004391a0 _$E145
// FUNCTION: STBC 0x004391b0 _$E150
// FUNCTION: STBC 0x004391c0 _$E149
// FUNCTION: STBC 0x004391d0 _$E157
// FUNCTION: STBC 0x004391e0 _$E156
// FUNCTION: STBC 0x004391f0 _$E167
// FUNCTION: STBC 0x00439200 _$E166
// FUNCTION: STBC 0x00439250 _$E171
// FUNCTION: STBC 0x00439260 _$E170
// FUNCTION: STBC 0x00439270 _$E176
// FUNCTION: STBC 0x00439280 _$E175
// FUNCTION: STBC 0x00439340 _$E188
// FUNCTION: STBC 0x00439350 _$E187
// FUNCTION: STBC 0x00439360 _$E192
// FUNCTION: STBC 0x00439370 _$E191
// FUNCTION: STBC 0x00439380 _$E196
// FUNCTION: STBC 0x00439390 _$E195
// FUNCTION: STBC 0x004393a0 _$E203
// FUNCTION: STBC 0x004393b0 _$E202
// FUNCTION: STBC 0x004393c0 _$E207
// FUNCTION: STBC 0x004393d0 _$E206
// FUNCTION: STBC 0x004393e0 _$E213
// FUNCTION: STBC 0x004393f0 _$E212
// FUNCTION: STBC 0x00439400 _$E217
// FUNCTION: STBC 0x00439410 _$E216
// FUNCTION: STBC 0x00439420 _$E221
// FUNCTION: STBC 0x00439430 _$E220
// FUNCTION: STBC 0x00439440 _$E225
// FUNCTION: STBC 0x00439450 _$E224
// FUNCTION: STBC 0x00439460 _$E229
// FUNCTION: STBC 0x00439470 _$E228
// FUNCTION: STBC 0x00439480 _$E233
// FUNCTION: STBC 0x00439490 _$E232
// FUNCTION: STBC 0x004394a0 _$E237
// FUNCTION: STBC 0x004394b0 _$E236
// FUNCTION: STBC 0x004394c0 _$E241
// FUNCTION: STBC 0x004394d0 _$E240
// FUNCTION: STBC 0x004394e0 _$E245
// FUNCTION: STBC 0x004394f0 _$E244
// FUNCTION: STBC 0x00439500 _$E249
// FUNCTION: STBC 0x00439510 _$E248
// FUNCTION: STBC 0x00439520 _$E253
// FUNCTION: STBC 0x00439530 _$E252
// FUNCTION: STBC 0x00439540 _$E258
// FUNCTION: STBC 0x00439550 _$E257
// FUNCTION: STBC 0x00439560 _$E262
// FUNCTION: STBC 0x00439570 _$E261
// FUNCTION: STBC 0x00439580 _$E267
// FUNCTION: STBC 0x00439590 _$E266
// FUNCTION: STBC 0x004395a0 _$E271
// FUNCTION: STBC 0x004395b0 _$E270
// FUNCTION: STBC 0x004395c0 _$E275
// FUNCTION: STBC 0x004395d0 _$E274
// FUNCTION: STBC 0x004395e0 _$E279
// FUNCTION: STBC 0x004395f0 _$E278
// FUNCTION: STBC 0x00439600 _$E283
// FUNCTION: STBC 0x00439610 _$E282
// FUNCTION: STBC 0x00439620 _$E288
// FUNCTION: STBC 0x00439630 _$E287
// FUNCTION: STBC 0x00439640 _$E292
// FUNCTION: STBC 0x00439650 _$E291
// FUNCTION: STBC 0x00439660 _$E296
// FUNCTION: STBC 0x00439670 _$E295
// FUNCTION: STBC 0x00439680 _$E300
// FUNCTION: STBC 0x00439690 _$E299
// FUNCTION: STBC 0x004396a0 _$E306
// FUNCTION: STBC 0x004396b0 _$E305
// FUNCTION: STBC 0x004396e0 _$E311
// FUNCTION: STBC 0x004396f0 _$E310
// FUNCTION: STBC 0x00439700 _$E316
// FUNCTION: STBC 0x00439710 _$E315
// FUNCTION: STBC 0x004397e0 _$E320
// FUNCTION: STBC 0x004397f0 _$E319
// FUNCTION: STBC 0x00439800 _$E325
// FUNCTION: STBC 0x00439810 _$E324
// FUNCTION: STBC 0x00439820 _$E329
// FUNCTION: STBC 0x00439830 _$E328
// FUNCTION: STBC 0x00439840 _$E333
// FUNCTION: STBC 0x00439850 _$E332
// FUNCTION: STBC 0x00439860 _$E338
// FUNCTION: STBC 0x00439870 _$E337
// FUNCTION: STBC 0x00439880 _$E342
// FUNCTION: STBC 0x00439890 _$E341
// FUNCTION: STBC 0x004398a0 _$E347
// FUNCTION: STBC 0x004398b0 _$E346
// FUNCTION: STBC 0x004398c0 _$E351
// FUNCTION: STBC 0x004398d0 _$E350
// FUNCTION: STBC 0x004398e0 _$E355
// FUNCTION: STBC 0x004398f0 _$E354
// FUNCTION: STBC 0x00439900 _$E360
// FUNCTION: STBC 0x00439910 _$E359
// FUNCTION: STBC 0x00439920 _$E365
// FUNCTION: STBC 0x00439930 _$E364
// FUNCTION: STBC 0x00439970 _$E369
// FUNCTION: STBC 0x00439980 _$E368
// FUNCTION: STBC 0x00439990 _$E373
// FUNCTION: STBC 0x004399a0 _$E372
// FUNCTION: STBC 0x004399b0 _$E377
// FUNCTION: STBC 0x004399c0 _$E376
// FUNCTION: STBC 0x004399d0 _$E381
// FUNCTION: STBC 0x004399e0 _$E380
// FUNCTION: STBC 0x004399f0 _$E385
// FUNCTION: STBC 0x00439a00 _$E384
// FUNCTION: STBC 0x00439a10 _$E389
// FUNCTION: STBC 0x00439a20 _$E388
// FUNCTION: STBC 0x00439a30 _$E393
// FUNCTION: STBC 0x00439a40 _$E392
// FUNCTION: STBC 0x00439a50 _$E397
// FUNCTION: STBC 0x00439a60 _$E396
// FUNCTION: STBC 0x00439a70 _$E402
// FUNCTION: STBC 0x00439a80 _$E401
// FUNCTION: STBC 0x00439a90 _$E406
// FUNCTION: STBC 0x00439aa0 _$E405
// FUNCTION: STBC 0x00439ab0 _$E411
// FUNCTION: STBC 0x00439ac0 _$E410
// FUNCTION: STBC 0x00439ad0 _$E416
// FUNCTION: STBC 0x00439ae0 _$E415
// FUNCTION: STBC 0x00439b00 _$E504
// FUNCTION: STBC 0x00439b10 _$E503
// FUNCTION: STBC 0x00439b20 _$E509
// FUNCTION: STBC 0x00439b30 _$E508
// FUNCTION: STBC 0x00439b40 _$E513
// FUNCTION: STBC 0x00439b50 _$E512

// <iostream>'s statics: the ios_base::Init and _Winit quads and the locale id pair.
// FUNCTION: STBC 0x00438820 _$E32
// FUNCTION: STBC 0x00438830 _$E29
// FUNCTION: STBC 0x00438840 _$E31
// FUNCTION: STBC 0x00438850 _$E30
// FUNCTION: STBC 0x00438860 _$E38
// FUNCTION: STBC 0x00438870 _$E35
// FUNCTION: STBC 0x00438880 _$E37
// FUNCTION: STBC 0x00438890 _$E36
// FUNCTION: STBC 0x00439940 _$E531
// FUNCTION: STBC 0x00439960 _$E530


// The shortest time between two idle turns while GameSpy runs: other
// programs get the rest (milliseconds) (name invented).
#define GAMESPY_IDLE_PERIOD		50

// The direct start's role (invented names).
enum hostMode_t {
	HOST_MODE_NONE,				// "Client": joins the game at "IP"
	HOST_MODE_LISTENER,			// "Listener": hosts and plays
	HOST_MODE_DEDICATED			// "Dedicated": hosts without playing
};

// TGAssert.cpp's setter (0x71E790; name invented), which TGAssert.h declares
// too; Initialize hands it the fullscreen flag.
void SetAssertFullscreen( bool fullscreen );

// The framework's event manager (the SWIG variable g_kEventManager).
// FUNCTION: STBC 0x00437eb0 _$E518
// FUNCTION: STBC 0x00437ec0 _$E515
// FUNCTION: STBC 0x00437ed0 _$E517
// FUNCTION: STBC 0x00437ee0 _$E516
// DATA: STBC 0x0097f838
TGEventManager	g_kEventManager;

// The timer managers of game time and of real time (the SWIG variables
// g_kTimerManager and g_kRealtimeTimerManager), constructed after the event
// manager their timers' events go to. Declared together: one initialiser
// constructs both (0x437F00) and one exit-time function destroys both.
// FUNCTION: STBC 0x00437ef0 _$E523
// FUNCTION: STBC 0x00437f00 _$E520
// FUNCTION: STBC 0x00437f20 _$E522
// FUNCTION: STBC 0x00437f30 _$E521
// DATA: STBC 0x0097f898 ?g_kTimerManager@@3VTGTimerManager@@A
// DATA: STBC 0x0097f810 ?g_kRealtimeTimerManager@@3VTGTimerManager@@A
TGTimerManager	g_kTimerManager, g_kRealtimeTimerManager;

// The "SkipChecksum" command-line switch (NetFile.h).
// DATA: STBC 0x0097f94c
bool skipChecksum;

// When the last idle turn ran, while GameSpy runs (timeGetTime) (name invented).
// DATA: STBC 0x0097f950
static DWORD lastIdleTime;

/*
================
NiApplication::Create

The framework's main function creates the application through it.
================
*/
// FUNCTION: STBC 0x00437f50
NiApplication *NiApplication::Create() {
	return new UtopiaApp;
}

/*
================
UtopiaApp::UtopiaApp

Reads the display options, and lets the command line force the window
mode. The width is one of the supported modes, each with its height.
================
*/
// FUNCTION: STBC 0x00437fb0
UtopiaApp::UtopiaApp( void ) : TGApplication( "Bridge Commander", 800, 600, 0, 0, 0 ) {
	deviceDesc = NULL;
	rendererDialog = false;
	directStart = false;
	testMenuState = 0;
	multitexture = true;
	backgroundColor = NiColor::BLACK;
	minFramePeriod = 1.0f / 60.0f;
	SetTimeRate( 0.25f );
	fullscreen = true;
	hardware = true;
	width = 800;
	height = 600;
	bitDepth = 16;

	if ( g_kConfigMapping.LoadConfigFile( "Options.cfg" ) ) {
		if ( g_kConfigMapping.HasValue( "Graphics Options", "Fullscreen Mode" ) ) {
			fullscreen = g_kConfigMapping.GetIntValue( "Graphics Options", "Fullscreen Mode" ) != 0;
		}
		if ( g_kConfigMapping.HasValue( "Graphics Options", "Display Width" ) ) {
			width = g_kConfigMapping.GetIntValue( "Graphics Options", "Display Width" );
		}
		if ( g_kConfigMapping.HasValue( "Graphics Options", "Display Height" ) ) {
			height = g_kConfigMapping.GetIntValue( "Graphics Options", "Display Height" );
		}
		if ( g_kConfigMapping.HasValue( "Graphics Options", "Display Depth" ) ) {
			bitDepth = g_kConfigMapping.GetIntValue( "Graphics Options", "Display Depth" );
		}
	}

	NiCommand *commandLine = command;
	if ( commandLine->Boolean( "ForceWindowed" ) ) {
		fullscreen = false;
	}
	if ( commandLine->Boolean( "ForceFullscreen" ) ) {
		fullscreen = true;
	}

	GetAppWindow()->SetWindowStyle( WS_POPUP );
	SnapToMode();

	if ( fullscreen ) {
		GetAppWindow()->SetHeight( GetSystemMetrics( SM_CYFULLSCREEN ) );
		GetAppWindow()->SetWidth( GetSystemMetrics( SM_CXFULLSCREEN ) );
	} else {
		GetAppWindow()->SetHeight( height );
		GetAppWindow()->SetWidth( width );
	}
}

/*
================
UtopiaApp::CreateRenderer

Creates the Direct3D renderer on the device the options name (the first
fullscreen device, else), at the options' size when fullscreen, and a
camera that clears the screen once.
================
*/
// FUNCTION: STBC 0x00438290
bool UtopiaApp::CreateRenderer() {
	char *deviceName = NULL;
	if ( g_kConfigMapping.HasValue( "Graphics Options", "Display Device" ) ) {
		deviceName = g_kConfigMapping.GetStringValue( "Graphics Options", "Display Device" );
	}

	HWND window = fullscreen ? appWindow->GetWindow() : appWindow->GetRenderWindow();
	char errorText[512];

	NiImage::defMipmap = true;
	unknown9A09CC = true;

	if ( fullscreen ) {
		if ( g_kConfigMapping.HasValue( "Graphics Options", "Display Width" ) &&
			 g_kConfigMapping.HasValue( "Graphics Options", "Display Height" ) ) {
			width = g_kConfigMapping.GetIntValue( "Graphics Options", "Display Width" );
			height = g_kConfigMapping.GetIntValue( "Graphics Options", "Display Height" );
		} else {
			width = 800;
			height = 600;
		}
	}

	if ( bitDepth != 0 ) {
		unsigned int flags = 1;
		if ( bitDepth == 32 ) {
			flags = 2;
		}
		if ( stencil ) {
			flags |= 4;
		}
		// MATCH-PENDING: R17, declared in this block, not at the function's top: only the registers show the place, and three places in the block give the same bytes
		Ni3DDeviceDesc *device = NULL;
		if ( hardware ) {
			if ( deviceName == NULL ) {
				if ( fullscreen ) {
					device = NiD3DRender::GetDefaultFullscreenDeviceDesc();
				} else {
					device = NiD3DRender::GetDefaultWindowedDeviceDesc();
				}
			} else {
				NiTList<Ni3DDeviceDesc *> *devices = NiD3DRender::GetDeviceDescriptions();
				NiTListIterator pos = devices->GetHeadPos();
				while ( pos != NULL && device == NULL ) {
					Ni3DDeviceDesc *candidate = devices->GetNext( pos );
					if ( candidate != NULL && candidate->name != NULL && strcmp( candidate->name, deviceName ) == 0 ) {
						device = candidate;
					}
				}
				if ( device == NULL ) {
					device = NiD3DRender::GetDefaultFullscreenDeviceDesc();
				}
			}
		} else {
			device = NiD3DRender::GetDefaultSoftwareDeviceDesc();
		}

		if ( device != NULL ) {
			if ( device->GetName() != NULL ) {
				deviceDesc = new char[strlen( device->GetName() ) + 1];
				strcpy( deviceDesc, device->GetName() );
			}
			if ( !multitexture ) {
				flags |= 0x40;
			}
			if ( bitDepth == 16 || bitDepth == 32 ) {
				if ( bitDepth == 16 ) {
					flags |= 8;
				} else {
					flags |= 0x10;
				}
			}
			if ( fullscreen ) {
				renderer = NiD3DRender::Create( 1, width, height, flags, window, 0, device );
			} else {
				// the window's client area takes the display size
				RECT rect;
				rect.left = 0;
				rect.top = 0;
				rect.right = width;
				rect.bottom = height;
				DWORD style = GetWindowLong( application->GetWindowReference(), GWL_STYLE );
				AdjustWindowRectEx( &rect, style, FALSE, GetWindowLong( application->GetWindowReference(), GWL_EXSTYLE ) );
				MoveWindow( application->GetWindowReference(), 0, 0, rect.right - rect.left, rect.bottom - rect.top, TRUE );
				renderer = NiD3DRender::Create( 0, width, height, flags, window, 0, device );
			}
		} else {
			sprintf( errorText, "D3D Render Creation Error\nCan't find a D3D Device\n" );
		}
		if ( !renderer ) {
			sprintf( errorText, "D3D Render Creation Error\nError string from renderer was:\n\"%s\"\n", NiD3DRender::errorString );
		}
	} else {
		NiPointer<NiD3DRender> selected = NiD3DSelect::CreateRenderer( appWindow->GetWindow(), appWindow->GetRenderWindow(), stencil, fullscreen );
		renderer = selected;
		if ( !renderer ) {
			return false;
		}
	}
	if ( renderer ) {
		if ( renderer->GetFlags() & 8 ) {
			hardware = true;
		} else {
			hardware = false;
		}
		NiImage::AddRendererToPreloadList( renderer );
		renderer->SetBackgroundColor( NiColor::BLACK );

		NiPointer<NiCamera> clearCamera = new NiCamera;
		clearCamera->SetRenderer( renderer );
		clearCamera->Clear( 1 );
		clearCamera->Click();
		clearCamera->SwapBuffers();
		return true;
	}
	NiMessageBox( errorText, "Renderer Creation Failure" );
	return false;
}

/*
================
UtopiaApp::Initialize

Reads the command line's game options: a direct start into a multiplayer
game ("Client" with "IP" and "Name", or "Listener" or "Dedicated" with
"Mission", each with an optional "Password"), "SkipChecksum" and the test
menu switches. Then hides the cursor, sorts the renderer's geometry by
alpha, starts the modules and the clocks, and for a direct start sets the
multiplayer options and opens the multiplayer pane.
================
*/
// FUNCTION: STBC 0x004388a0
bool UtopiaApp::Initialize() {
	char password[256];
	char mission[256];
	char name[256];
	char address[256];
	char missionScript[1024];

	if ( !NiApplication::Initialize() ) {
		return false;
	}
	SetCapture( appWindow->GetWindow() );

	NiCommand *commandLine = command;
	int hostMode = HOST_MODE_NONE;
	if ( commandLine != NULL ) {
		if ( commandLine->Boolean( "Client" ) && commandLine->String( "IP", address ) && commandLine->String( "Name", name ) ) {
			password[0] = '\0';
			commandLine->String( "Password", password );
			directStart = true;
		}
		if ( commandLine->Boolean( "Listener" ) ) {
			hostMode = HOST_MODE_LISTENER;
		} else if ( commandLine->Boolean( "Dedicated" ) ) {
			hostMode = HOST_MODE_DEDICATED;
		}
		if ( hostMode != HOST_MODE_NONE && commandLine->String( "Mission", mission ) ) {
				password[0] = '\0';
				commandLine->String( "Password", password );
				directStart = true;
		}
		if ( commandLine->Boolean( "SkipChecksum" ) ) {
			skipChecksum = true;
		}
		if ( commandLine->Boolean( "TestMode" ) ) {
			testMenuState = 2;
		}
		if ( commandLine->Boolean( "TestMenu" ) ) {
			testMenuState = 0;
		}
		if ( commandLine->Boolean( "TestGurus" ) ) {
			testMenuState = 3;
		}
	}

	while ( ShowCursor( FALSE ) >= 0 ) {
	}

	SetAssertFullscreen( GetFullscreen() );

	NiAlphaAccumulator *sorter = new NiAlphaAccumulator;
	GetRenderer()->SetSorter( sorter );

	TGModule::CallInitialize();
	TGModule::CallLoad();

	PyEmbed::useExceptionConsole = !GetFullscreen();

	// drop the keys pressed while loading
	MSG message;
	while ( PeekMessage( &message, NULL, WM_KEYFIRST, WM_KEYLAST, PM_REMOVE ) ) {
	}

	MeasureTime();
	g_kRealtimeTimerManager.RebaseTime( GetCurrentTime() );

	if ( directStart ) {
		TGString value;
		// the player name is cut to 32 characters
		name[32] = '\0';
		if ( hostMode == HOST_MODE_NONE ) {
			g_kConfigMapping.SetIntValue( "Multiplayer Options", "Internet Client", 1 );
			g_kConfigMapping.SetIntValue( "Multiplayer Options", "Internet Host", 0 );
			value.SetString( address );
			g_kConfigMapping.SetTGStringValue( "Multiplayer Options", "Direct Join Address", &value );
			value.SetString( name );
			g_kConfigMapping.SetTGStringValue( "Multiplayer Options", "Player Name", &value );
		} else {
			// MATCH-PENDING: R17, the flag: the compiler threads it away, and only the place of the dedicated arm (retail
			// 0x438D35, behind the next unconditional jump) shows that a test of a value the arms set follows them
			bool dedicated;
			if ( hostMode == HOST_MODE_LISTENER ) {
				g_kConfigMapping.SetIntValue( "Multiplayer Options", "Internet Client", 0 );
				g_kConfigMapping.SetIntValue( "Multiplayer Options", "Internet Host", 1 );
				dedicated = false;
			} else {
				g_kConfigMapping.SetIntValue( "Multiplayer Options", "Internet Client", 0 );
				g_kConfigMapping.SetIntValue( "Multiplayer Options", "Internet Host", 1 );
				dedicated = true;
			}
			if ( dedicated ) {
				g_kConfigMapping.SetIntValue( "Multiplayer Options", "Dedicated Server", 1 );
			} else {
				g_kConfigMapping.SetIntValue( "Multiplayer Options", "Dedicated Server", 0 );
			}
			sprintf( missionScript, "Multiplayer.Episode.%s.%s", mission, mission );
			g_kVarManager.SetStringVariable( "Multiplayer", "Mission", missionScript );
		}
		value.SetString( password );
		g_kConfigMapping.SetTGStringValue( "Multiplayer Options", "Password", &value );

		MultiplayerWindow *window = (MultiplayerWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_MULTIPLAYER );
		if ( window != NULL && hostMode == HOST_MODE_NONE ) {
			window->SetDirectJoin( true );
		}
		PyEmbed::CallFunction( "MainMenu.mainmenu", "BuildInterface", "", NULL, "()" );
		PyEmbed::CallFunction( "MainMenu.mainmenu", "SwitchMiddlePane", "", NULL, "(s)", "Multiplayer" );

		if ( hostMode == HOST_MODE_NONE ) {
			g_kUtopiaModule.SetMultiplayer( true );
			g_kUtopiaModule.SetIsClient( true );
			g_kUtopiaModule.SetIsHost( false );
		} else if ( hostMode == HOST_MODE_LISTENER ) {
			g_kUtopiaModule.SetMultiplayer( true );
			g_kUtopiaModule.SetIsClient( true );
			g_kUtopiaModule.SetIsHost( true );
		} else {
			g_kUtopiaModule.SetMultiplayer( true );
			g_kUtopiaModule.SetIsClient( false );
			g_kUtopiaModule.SetIsHost( true );
		}

		if ( window != NULL ) {
			TGEvent *event = new TGEvent;
			event->SetEventType( ET_START );
			event->SetDestination( window );
			g_kEventManager.AddEvent( event );
		}
	}

	g_kSystemWrapper.SetDefaultScreenShotPath( "Screen Shots" );
	return true;
}

/*
================
UtopiaApp::Terminate
================
*/
// FUNCTION: STBC 0x00438e00
void UtopiaApp::Terminate() {
	TGModule::CallPreUnloadAndUnload();
	TGModule::CallTerminate();
	NiApplication::Terminate();
}

/*
================
UtopiaApp::OnIdle

While GameSpy runs, an idle turn comes at most every 50 milliseconds.
================
*/
// FUNCTION: STBC 0x00438e20
void UtopiaApp::OnIdle() {
	GameSpy *gameSpy = g_kUtopiaModule.GetGameSpy();
	if ( gameSpy != NULL && !gameSpy->IsListIdle() ) {
		DWORD now = timeGetTime();
		if ( now - lastIdleTime < GAMESPY_IDLE_PERIOD ) {
			return;
		}
		lastIdleTime = now;
	}
	TGApplication::OnIdle();
	TGModule::CallUpdate();
}

/*
================
UtopiaApp::Pause

The sounds pause with the game.
================
*/
// FUNCTION: STBC 0x00438e60
void UtopiaApp::Pause( bool pause ) {
	TGApplication::Pause( pause );
	if ( pause ) {
		g_kSoundManager.PauseAllSounds();
	} else {
		g_kSoundManager.UnpauseAllSounds();
	}
}

/*
================
UtopiaApp::OnUnpause

The first frame after the pause advances no game time.
================
*/
// FUNCTION: STBC 0x00438e90
void UtopiaApp::OnUnpause() {
	SetGameFrameTime( 0.0f );
}

/*
================
UtopiaApp::OnWindowResize

Takes the graphics menu's chosen width (or the window's), snapped to a
supported mode, and the current mode's window state and depth.
================
*/
// FUNCTION: STBC 0x00438ea0
bool UtopiaApp::OnWindowResize( int width_, int height_, unsigned int sizeType, HWND window ) {
	bool result = TGApplication::OnWindowResize( width_, height_, sizeType, window );
	if ( result == true ) {
		if ( graphicsMenuInfo != NULL && graphicsMenuInfo->graphicsMenu != NULL ) {
			width = graphicsMenuInfo->graphicsMenu->GetChosenModeWidth();
		} else {
			width = width_;
		}
		SnapToMode();
		if ( GraphicsModeInfo::GetCurrentMode() != NULL ) {
			fullscreen = !GraphicsModeInfo::GetCurrentMode()->IsWindowed();
			bitDepth = GraphicsModeInfo::GetCurrentMode()->GetColorDepth();
		}
	}
	return result;
}

/*
================
UtopiaApp::OnDefault

The application's activation (WM_ACTIVATEAPP): the window takes the
mouse and the movies play while it is active.
================
*/
// FUNCTION: STBC 0x00438fb0
bool UtopiaApp::OnDefault( NiEventRecord *event ) {
	if ( event->uiMsg != WM_ACTIVATEAPP ) {
		return false;
	}
	if ( event->wParam ) {
		SetCapture( event->hWnd );
		g_kMovieManager.SetPlayMovies( true );
		return true;
	}
	ReleaseCapture();
	g_kMovieManager.SetPlayMovies( false );
	return true;
}
