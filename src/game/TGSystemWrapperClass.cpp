/*
===============================================================================

	TGSystemWrapperClass.cpp

===============================================================================
*/

#include <iostream>
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <direct.h>
#include <io.h>
#include <sys/stat.h>
#include <windows.h>

#include "TGSystemWrapperClass.h"
#include "TGDirectInput7.h"
#include "TGDirectory.h"
#include "ImageUtils.h"
#include "NiMain.h"
#include "NiRawImageData.h"
#include "renderer/NiDirect3D.h"
#include "NiApplication.h"
#include "AppConstants.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0071bd20 _$E36
// FUNCTION: STBC 0x0071bd30 _$E33
// FUNCTION: STBC 0x0071bd40 _$E35
// FUNCTION: STBC 0x0071bd50 _$E34
// FUNCTION: STBC 0x0071bd60 _$E42
// FUNCTION: STBC 0x0071bd70 _$E39
// FUNCTION: STBC 0x0071bd80 _$E41
// FUNCTION: STBC 0x0071bd90 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0071bda0 _$E75
// FUNCTION: STBC 0x0071bdb0 _$E74
// FUNCTION: STBC 0x0071bdc0 _$E79
// FUNCTION: STBC 0x0071bdd0 _$E78
// FUNCTION: STBC 0x0071bde0 _$E99
// FUNCTION: STBC 0x0071bdf0 _$E98
// FUNCTION: STBC 0x0071be00 _$E103
// FUNCTION: STBC 0x0071be10 _$E102
// FUNCTION: STBC 0x0071be20 _$E107
// FUNCTION: STBC 0x0071be30 _$E106
// FUNCTION: STBC 0x0071be40 _$E111
// FUNCTION: STBC 0x0071be50 _$E110
// FUNCTION: STBC 0x0071be60 _$E117
// FUNCTION: STBC 0x0071be70 _$E116
// FUNCTION: STBC 0x0071beb0 _$E128
// FUNCTION: STBC 0x0071bec0 _$E127
// FUNCTION: STBC 0x0071bed0 _$E142
// FUNCTION: STBC 0x0071bee0 _$E141
// FUNCTION: STBC 0x0071bef0 _$E147
// FUNCTION: STBC 0x0071bf00 _$E146
// FUNCTION: STBC 0x0071bf10 _$E156
// FUNCTION: STBC 0x0071bf20 _$E155
// FUNCTION: STBC 0x0071bf30 _$E160
// FUNCTION: STBC 0x0071bf40 _$E159
// FUNCTION: STBC 0x0071bf50 _$E167
// FUNCTION: STBC 0x0071bf60 _$E166
// FUNCTION: STBC 0x0071bf70 _$E174
// FUNCTION: STBC 0x0071bf80 _$E173
// FUNCTION: STBC 0x0071bf90 _$E184
// FUNCTION: STBC 0x0071bfa0 _$E183
// FUNCTION: STBC 0x0071bfb0 _$E188
// FUNCTION: STBC 0x0071bfc0 _$E187
// FUNCTION: STBC 0x0071bfd0 _$E193
// FUNCTION: STBC 0x0071bfe0 _$E192
// FUNCTION: STBC 0x0071bff0 _$E198
// FUNCTION: STBC 0x0071c000 _$E197
// FUNCTION: STBC 0x0071c010 _$E207
// FUNCTION: STBC 0x0071c020 _$E206
// FUNCTION: STBC 0x0071c030 _$E211
// FUNCTION: STBC 0x0071c040 _$E210
// FUNCTION: STBC 0x0071c050 _$E218
// FUNCTION: STBC 0x0071c060 _$E217
// FUNCTION: STBC 0x0071c070 _$E222
// FUNCTION: STBC 0x0071c080 _$E221
// FUNCTION: STBC 0x0071c090 _$E228
// FUNCTION: STBC 0x0071c0a0 _$E227
// FUNCTION: STBC 0x0071c0b0 _$E232
// FUNCTION: STBC 0x0071c0c0 _$E231
// FUNCTION: STBC 0x0071c0d0 _$E236
// FUNCTION: STBC 0x0071c0e0 _$E235
// FUNCTION: STBC 0x0071c0f0 _$E240
// FUNCTION: STBC 0x0071c100 _$E239
// FUNCTION: STBC 0x0071c110 _$E244
// FUNCTION: STBC 0x0071c120 _$E243
// FUNCTION: STBC 0x0071c130 _$E248
// FUNCTION: STBC 0x0071c140 _$E247
// FUNCTION: STBC 0x0071c150 _$E252
// FUNCTION: STBC 0x0071c160 _$E251
// FUNCTION: STBC 0x0071c170 _$E256
// FUNCTION: STBC 0x0071c180 _$E255
// FUNCTION: STBC 0x0071c190 _$E260
// FUNCTION: STBC 0x0071c1a0 _$E259
// FUNCTION: STBC 0x0071c1b0 _$E264
// FUNCTION: STBC 0x0071c1c0 _$E263
// FUNCTION: STBC 0x0071c1d0 _$E269
// FUNCTION: STBC 0x0071c1e0 _$E268
// FUNCTION: STBC 0x0071c1f0 _$E274
// FUNCTION: STBC 0x0071c200 _$E273
// FUNCTION: STBC 0x0071c210 _$E278
// FUNCTION: STBC 0x0071c220 _$E277
// FUNCTION: STBC 0x0071c230 _$E283
// FUNCTION: STBC 0x0071c240 _$E282
// FUNCTION: STBC 0x0071c250 _$E287
// FUNCTION: STBC 0x0071c260 _$E286
// FUNCTION: STBC 0x0071c270 _$E291
// FUNCTION: STBC 0x0071c280 _$E290
// FUNCTION: STBC 0x0071c290 _$E295
// FUNCTION: STBC 0x0071c2a0 _$E294
// FUNCTION: STBC 0x0071c2b0 _$E299
// FUNCTION: STBC 0x0071c2c0 _$E298
// FUNCTION: STBC 0x0071c2d0 _$E304
// FUNCTION: STBC 0x0071c2e0 _$E303
// FUNCTION: STBC 0x0071c2f0 _$E308
// FUNCTION: STBC 0x0071c300 _$E307
// FUNCTION: STBC 0x0071c310 _$E312
// FUNCTION: STBC 0x0071c320 _$E311
// FUNCTION: STBC 0x0071c330 _$E316
// FUNCTION: STBC 0x0071c340 _$E315
// FUNCTION: STBC 0x0071c350 _$E322
// FUNCTION: STBC 0x0071c360 _$E321
// FUNCTION: STBC 0x0071c370 _$E327
// FUNCTION: STBC 0x0071c380 _$E326
// FUNCTION: STBC 0x0071c390 _$E332
// FUNCTION: STBC 0x0071c3a0 _$E331
// FUNCTION: STBC 0x0071c3b0 _$E336
// FUNCTION: STBC 0x0071c3c0 _$E335
// FUNCTION: STBC 0x0071c3d0 _$E341
// FUNCTION: STBC 0x0071c3e0 _$E340
// FUNCTION: STBC 0x0071c3f0 _$E345
// FUNCTION: STBC 0x0071c400 _$E344
// FUNCTION: STBC 0x0071c410 _$E349
// FUNCTION: STBC 0x0071c420 _$E348
// FUNCTION: STBC 0x0071c430 _$E354
// FUNCTION: STBC 0x0071c440 _$E353
// FUNCTION: STBC 0x0071c450 _$E358
// FUNCTION: STBC 0x0071c460 _$E357
// FUNCTION: STBC 0x0071c470 _$E363
// FUNCTION: STBC 0x0071c480 _$E362
// FUNCTION: STBC 0x0071c490 _$E367
// FUNCTION: STBC 0x0071c4a0 _$E366
// FUNCTION: STBC 0x0071c4b0 _$E371
// FUNCTION: STBC 0x0071c4c0 _$E370
// FUNCTION: STBC 0x0071c4d0 _$E376
// FUNCTION: STBC 0x0071c4e0 _$E375
// FUNCTION: STBC 0x0071c4f0 _$E381
// FUNCTION: STBC 0x0071c500 _$E380
// FUNCTION: STBC 0x0071c510 _$E385
// FUNCTION: STBC 0x0071c520 _$E384
// FUNCTION: STBC 0x0071c530 _$E389
// FUNCTION: STBC 0x0071c540 _$E388
// FUNCTION: STBC 0x0071c550 _$E394
// FUNCTION: STBC 0x0071c560 _$E393
// FUNCTION: STBC 0x0071c570 _$E398
// FUNCTION: STBC 0x0071c580 _$E397
// FUNCTION: STBC 0x0071c590 _$E402
// FUNCTION: STBC 0x0071c5a0 _$E401
// FUNCTION: STBC 0x0071c5b0 _$E406
// FUNCTION: STBC 0x0071c5c0 _$E405
// FUNCTION: STBC 0x0071c5d0 _$E410
// FUNCTION: STBC 0x0071c5e0 _$E409
// FUNCTION: STBC 0x0071c5f0 _$E419
// FUNCTION: STBC 0x0071c600 _$E418
// FUNCTION: STBC 0x0071c610 _$E424
// FUNCTION: STBC 0x0071c620 _$E423
// FUNCTION: STBC 0x0071c630 _$E428
// FUNCTION: STBC 0x0071c640 _$E427
// FUNCTION: STBC 0x0071c650 _$E433
// FUNCTION: STBC 0x0071c660 _$E432
// FUNCTION: STBC 0x0071c670 _$E438
// FUNCTION: STBC 0x0071c680 _$E437

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0071be80 _$E472
// FUNCTION: STBC 0x0071bea0 _$E471

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x0071a8b0 _$E462
// FUNCTION: STBC 0x0071a8c0 _$E459
// FUNCTION: STBC 0x0071a8d0 _$E461
// FUNCTION: STBC 0x0071a8e0 _$E460
// DATA: STBC 0x0099c6b0
TGSystemWrapperClass g_kSystemWrapper;

/*
================
TGSystemWrapperClass::TGSystemWrapperClass
================
*/
// FUNCTION: STBC 0x0071a8f0
TGSystemWrapperClass::TGSystemWrapperClass( void ) {
	window = NULL;
	firstUpdate = true;
	startTick = 0;
	renderer = NULL;
	timeInMilliseconds = 0;
	timeInSeconds = 0.0f;
	timeElapsedInMilliseconds = 0;
	timeElapsedInSeconds = 0.0f;
	if ( QueryPerformanceFrequency( (LARGE_INTEGER *)&countFrequency ) ) {
		usePerformanceCounter = true;
		frameStartCount = 0;
	} else {
		usePerformanceCounter = false;
	}
	updateNumber = 0;
	profileID = PFID_INVALID;
	defaultScreenShotPath = NULL;
	directInput = NULL;
	for ( int i = 0; i < MAX_JOYSTICKS; i++ ) {
		joysticks[i].capsRead = false;
	}
	numJoysticks = (unsigned int)-1;
}

/*
================
TGSystemWrapperClass::~TGSystemWrapperClass
================
*/
// FUNCTION: STBC 0x0071a960
TGSystemWrapperClass::~TGSystemWrapperClass( void ) {
}

/*
================
TGSystemWrapperClass::Initialize
================
*/
// FUNCTION: STBC 0x0071a970
void TGSystemWrapperClass::Initialize( HWND window_, NiRender *renderer_ ) {
	window = window_;
	renderer = renderer_;
	GetDirectInput();
}

/*
================
TGSystemWrapperClass::ReleaseDirectInput
================
*/
// FUNCTION: STBC 0x0071a990
void TGSystemWrapperClass::ReleaseDirectInput( void ) {
	if ( directInput != NULL ) {
		directInput->Release();
	}
	directInput = NULL;
}

/*
================
TGSystemWrapperClass::GetDirectInput

NULL when DirectInput 7 can't be created.
================
*/
// FUNCTION: STBC 0x0071a9b0
IDirectInput7A *TGSystemWrapperClass::GetDirectInput( void ) {
	if ( directInput == NULL ) {
		DirectInputCreateEx( NiApplication::GetInstanceReference(), DIRECTINPUT_VERSION, IID_IDirectInput7A, (void **)&directInput, NULL );
		return directInput;
	}
	return directInput;
}

/*
================
TGSystemWrapperClass::UpdateTime

Advances the game clocks to the current tick count and counts the update. The
first update starts the millisecond clock.
================
*/
// FUNCTION: STBC 0x0071a9e0 ?UpdateTime@TGSystemWrapperClass@@QAEXXZ
void TGSystemWrapperClass::UpdateTime( void ) {
	updateNumber++;
	if ( firstUpdate ) {
		firstUpdate = false;
		startTick = timeGetTime();
	}

	unsigned long now = timeGetTime();
	__int64 elapsed = now - startTick;
	startTick = now;
	timeInMilliseconds += elapsed;
	timeElapsedInMilliseconds = elapsed;
	timeElapsedInSeconds = elapsed / 1000.0f;
	timeInSeconds += timeElapsedInSeconds;
	if ( usePerformanceCounter ) {
		QueryPerformanceCounter( (LARGE_INTEGER *)&frameStartCount );
	}
}

/*
================
TGSystemWrapperClass::FileOpen
================
*/
// FUNCTION: STBC 0x0071aa60 ?FileOpen@TGSystemWrapperClass@@QAEPAU_iobuf@@PAD0@Z
FILE *TGSystemWrapperClass::FileOpen( char *name, char *mode ) {
	return fopen( name, mode );
}

/*
================
TGSystemWrapperClass::FileExists
================
*/
// FUNCTION: STBC 0x0071aa80
bool TGSystemWrapperClass::FileExists( char *name ) {
	FILE *file = FileOpen( name, "rb" );
	if ( file != NULL ) {
		FileClose( file );
		return true;
	}
	return false;
}

/*
================
TGSystemWrapperClass::GetWorkingDirectory
================
*/
// FUNCTION: STBC 0x0071aab0 ?GetWorkingDirectory@TGSystemWrapperClass@@QAEPADPADH@Z
char *TGSystemWrapperClass::GetWorkingDirectory( char *buffer, int size ) {
	return _getcwd( buffer, size );
}

/*
================
TGSystemWrapperClass::SetWorkingDirectory
================
*/
// FUNCTION: STBC 0x0071aad0 ?SetWorkingDirectory@TGSystemWrapperClass@@QAE_NPAD@Z
bool TGSystemWrapperClass::SetWorkingDirectory( char *directory ) {
	return _chdir( directory ) ? false : true;
}

/*
================
TGSystemWrapperClass::MakeDirectory
================
*/
// FUNCTION: STBC 0x0071aaf0
bool TGSystemWrapperClass::MakeDirectory( char *name ) {
	return CreateDirectory( name, NULL ) != 0;
}

/*
================
TGSystemWrapperClass::BuildPath
================
*/
// FUNCTION: STBC 0x0071ab10
void TGSystemWrapperClass::BuildPath( char *path, char *first, ... ) {
	strcpy( path, first );
	va_list parts;
	va_start( parts, path );
	// MATCH-PENDING: R17, the discarded va_arg only skips first; the original's spelling of starting the list on path is unshown
	va_arg( parts, char * );
	char *part = va_arg( parts, char * );
	while ( part != NULL ) {
		char last = path[strlen( path ) - 1];
		if ( last != '/' && last != '\\' ) {
			strcat( path, strchr( path, '\\' ) != NULL ? "\\" : "/" );
		}
		strcat( path, part );
		part = va_arg( parts, char * );
	}
	va_end( parts );
}

/*
================
TGSystemWrapperClass::SetFileReadOnly
================
*/
// FUNCTION: STBC 0x0071abf0
void TGSystemWrapperClass::SetFileReadOnly( char *name, bool readOnly ) {
	if ( readOnly ) {
		_chmod( name, _S_IREAD );
	} else {
		_chmod( name, _S_IWRITE );
	}
}

/*
================
TGSystemWrapperClass::SplitPath
================
*/
// FUNCTION: STBC 0x0071ac30
void TGSystemWrapperClass::SplitPath( char *path, char *directory, char *file ) {
	char drive[_MAX_DRIVE + 1];
	char extension[_MAX_EXT];
	char name[_MAX_FNAME];
	char dir[_MAX_DIR];
	_splitpath( path, drive, dir, name, extension );
	if ( file != NULL ) {
		sprintf( file, "%s%s", name, extension );
	}
	if ( directory != NULL ) {
		sprintf( directory, "%s%s", drive, dir );
	}
}

/*
================
TGSystemWrapperClass::GetTimeSinceFrameStart

Seconds since the frame began, from the performance counter when there is
one and the millisecond tick count otherwise.
================
*/
// FUNCTION: STBC 0x0071acc0 ?GetTimeSinceFrameStart@TGSystemWrapperClass@@QAENXZ
double TGSystemWrapperClass::GetTimeSinceFrameStart( void ) {
	if ( usePerformanceCounter ) {
		__int64 now;
		QueryPerformanceCounter( (LARGE_INTEGER *)&now );
		__int64 elapsed = now - frameStartCount;
		return (double)elapsed / (double)countFrequency;
	}
	__int64 elapsed = timeGetTime() - startTick;
	return elapsed * 0.001;
}

/*
================
TGSystemWrapperClass::FileRead
================
*/
// FUNCTION: STBC 0x0071ad30 ?FileRead@TGSystemWrapperClass@@QAE_NPAU_iobuf@@PADH@Z
bool TGSystemWrapperClass::FileRead( FILE *file, char *buffer, int length ) {
	return fread( buffer, 1, length, file ) == length ? true : false;
}

/*
================
TGSystemWrapperClass::FileWrite
================
*/
// FUNCTION: STBC 0x0071ad60
bool TGSystemWrapperClass::FileWrite( FILE *file, char *buffer, int length ) {
	return fwrite( buffer, 1, length, file ) == length ? true : false;
}

/*
================
TGSystemWrapperClass::FileSeek

False when the seek fails or the origin is not a fileSeekOrigin_t.
================
*/
// FUNCTION: STBC 0x0071ad90
bool TGSystemWrapperClass::FileSeek( FILE *file, long offset, int origin ) {
	int result = 1;
	switch ( origin ) {
	case FILE_SEEK_BEGIN:
		result = fseek( file, offset, SEEK_SET );
		break;
	case FILE_SEEK_END:
		result = fseek( file, offset, SEEK_END );
		break;
	case FILE_SEEK_CURRENT:
		result = fseek( file, offset, SEEK_CUR );
		break;
	}
	return result == 0;
}

/*
================
TGSystemWrapperClass::FileLength

The length of the file; the position is left where it was.
================
*/
// FUNCTION: STBC 0x0071ae10 ?FileLength@TGSystemWrapperClass@@QAEHPAU_iobuf@@@Z
int TGSystemWrapperClass::FileLength( FILE *file ) {
	if ( file ) {
		long position = ftell( file );
		if ( fseek( file, 0, SEEK_END ) == 0 ) {
			long length = ftell( file );
			fseek( file, position, SEEK_SET );
			return length;
		}
	}
	return 0;
}

/*
================
TGSystemWrapperClass::FileClose
================
*/
// FUNCTION: STBC 0x0071ae60 ?FileClose@TGSystemWrapperClass@@QAEXPAU_iobuf@@@Z
void TGSystemWrapperClass::FileClose( FILE *file ) {
	fclose( file );
}

/*
================
TGSystemWrapperClass::IsForeground

True when the game's window, or a child of it, is the foreground window.
================
*/
// FUNCTION: STBC 0x0071ae70 ?IsForeground@TGSystemWrapperClass@@QAE_NXZ
bool TGSystemWrapperClass::IsForeground( void ) {
	return GetForegroundWindow() == GetWindowHandle() || IsChild( GetWindowHandle(), GetForegroundWindow() ) || IsChild( GetForegroundWindow(), GetWindowHandle() );
}

/*
================
TGSystemWrapperClass::GetRandomNumber

A number from 0 up to, not including, the limit.
================
*/
// FUNCTION: STBC 0x0071aec0 ?GetRandomNumber@TGSystemWrapperClass@@QAEHH@Z
int TGSystemWrapperClass::GetRandomNumber( int limit ) {
	return (unsigned int)rand() % (unsigned int)limit;
}

/*
================
TGSystemWrapperClass::SetRandomSeed
================
*/
// FUNCTION: STBC 0x0071aed0 ?SetRandomSeed@TGSystemWrapperClass@@QAEXH@Z
void TGSystemWrapperClass::SetRandomSeed( int seed ) {
	srand( seed );
}

/*
================
TGSystemWrapperClass::PollJoystick

Reads the joystick's caps the first time, then its position.
================
*/
// FUNCTION: STBC 0x0071aee0
bool TGSystemWrapperClass::PollJoystick( unsigned int index ) {
	if ( numJoysticks == (unsigned int)-1 ) {
		numJoysticks = joyGetNumDevs();
	}
	if ( index < MAX_JOYSTICKS ) {
		if ( !joysticks[index].capsRead ) {
			joysticks[index].capsRead = true;
			JOYCAPS caps;
			// BUG: the caps read are always the first joystick's, whatever the index
			if ( joyGetDevCaps( JOYSTICKID1, &caps, sizeof( caps ) ) != JOYERR_NOERROR ) {
				return false;
			}
			joysticks[index].xCenter = ( caps.wXmax - caps.wXmin ) >> 1;
			joysticks[index].yCenter = ( caps.wYmax - caps.wYmin ) >> 1;
			joysticks[index].zCenter = ( caps.wCaps & JOYCAPS_HASZ ) ? ( caps.wZmax - caps.wZmin ) >> 1 : 0;
			joysticks[index].rCenter = ( caps.wCaps & JOYCAPS_HASR ) ? ( caps.wRmax - caps.wRmin ) >> 1 : 0;
			joysticks[index].uCenter = ( caps.wCaps & JOYCAPS_HASU ) ? ( caps.wUmax - caps.wUmin ) >> 1 : 0;
			joysticks[index].vCenter = ( caps.wCaps & JOYCAPS_HASV ) ? ( caps.wVmax - caps.wVmin ) >> 1 : 0;
			joysticks[index].hasPOV = ( caps.wCaps & JOYCAPS_HASPOV ) != 0;
		}
		if ( index < numJoysticks ) {
			JOYINFOEX info;
			info.dwSize = sizeof( info );
			info.dwFlags = JOY_RETURNALL | JOY_USEDEADZONE;
			if ( joyGetPosEx( index, &info ) == JOYERR_NOERROR ) {
				joysticks[index].x = info.dwXpos - joysticks[index].xCenter;
				joysticks[index].y = info.dwYpos - joysticks[index].yCenter;
				joysticks[index].z = info.dwZpos - joysticks[index].zCenter;
				joysticks[index].r = info.dwRpos - joysticks[index].rCenter;
				joysticks[index].u = info.dwUpos - joysticks[index].uCenter;
				joysticks[index].v = info.dwVpos - joysticks[index].vCenter;
				if ( joysticks[index].hasPOV && info.dwPOV != JOY_POVCENTERED ) {
					joysticks[index].pov = info.dwPOV / 100;
				} else {
					joysticks[index].pov = -1;
				}
				joysticks[index].buttons = info.dwButtons;
				return true;
			}
			joysticks[index].x = 0;
			joysticks[index].y = 0;
			joysticks[index].z = 0;
			joysticks[index].r = 0;
			joysticks[index].u = 0;
			joysticks[index].v = 0;
			joysticks[index].pov = -1;
			joysticks[index].buttons = 0;
		}
	}
	return false;
}

/*
================
TGSystemWrapperClass::GetVerticalAspectRatio

The width of the window's client area over its height, or 1 without a window.
================
*/
// FUNCTION: STBC 0x0071b100 ?GetVerticalAspectRatio@TGSystemWrapperClass@@QAEMXZ
float TGSystemWrapperClass::GetVerticalAspectRatio( void ) {
	if ( window != NULL ) {
		RECT client;
		GetClientRect( window, &client );
		float width = (float)( client.right - client.left );
		float height = (float)( client.bottom - client.top );
		return width / height;
	}
	return 1.0f;
}

/*
================
TGSystemWrapperClass::TakeScreenshot

Saves the renderer's back buffer as a TGA or BMP file: under the name given,
in the default screenshot path when there is one, or else under the first
ScreenShot%03i name no file has yet.
================
*/
// FUNCTION: STBC 0x0071b150
void TGSystemWrapperClass::TakeScreenshot( int format, char *fileName ) {
	NiD3DRender *d3dRenderer = NiDynamicCast( NiD3DRender, renderer );
	if ( d3dRenderer == NULL ) {
		return;
	}

	NiPointer<NiRawImageData> image = d3dRenderer->ScreenshotCurrentFramebuffer();
	char name[MAX_PATH];
	if ( fileName != NULL ) {
		switch ( format ) {
			case IMAGE_FORMAT_TGA:
				if ( defaultScreenShotPath != NULL ) {
					sprintf( name, "%s/%s", defaultScreenShotPath, fileName );
				} else {
					sprintf( name, "%s", fileName );
				}
				SaveTGAFile( name, image );
				break;
			case IMAGE_FORMAT_BMP:
				if ( defaultScreenShotPath != NULL ) {
					sprintf( name, "%s/%s", defaultScreenShotPath, fileName );
				} else {
					sprintf( name, "%s", fileName );
				}
				SaveBMPFile( name, image );
				break;
		}
	} else {
		int number = 0;
		FILE *file;
		do {
			memset( name, 0, sizeof( name ) );
			switch ( format ) {
				case IMAGE_FORMAT_TGA:
					if ( defaultScreenShotPath != NULL ) {
						sprintf( name, "%s/ScreenShot%03i.tga", defaultScreenShotPath, number++ );
					} else {
						sprintf( name, "ScreenShot%03i.tga", number++ );
					}
					break;
				case IMAGE_FORMAT_BMP:
					if ( defaultScreenShotPath != NULL ) {
						sprintf( name, "%s/ScreenShot%03i.bmp", defaultScreenShotPath, number++ );
					} else {
						sprintf( name, "ScreenShot%03i.bmp", number++ );
					}
					break;
			}
			file = fopen( name, "r" );
			if ( file != NULL ) {
				fclose( file );
			}
		} while ( file != NULL );

		switch ( format ) {
			case IMAGE_FORMAT_TGA:
				SaveTGAFile( name, image );
				break;
			case IMAGE_FORMAT_BMP:
				SaveBMPFile( name, image );
				break;
		}
	}
}

/*
================
TGSystemWrapperClass::SetDefaultScreenShotPath
================
*/
// FUNCTION: STBC 0x0071b390 ?SetDefaultScreenShotPath@TGSystemWrapperClass@@QAEXPAD@Z
void TGSystemWrapperClass::SetDefaultScreenShotPath( char *path ) {
	if ( defaultScreenShotPath ) {
		delete defaultScreenShotPath;
	}
	defaultScreenShotPath = NULL;
	if ( path ) {
		defaultScreenShotPath = new char[ strlen( path ) + 1 ];
		strcpy( defaultScreenShotPath, path );
	}
}

/*
================
TGSystemWrapperClass::GetIniInt

The integer the key holds in the section of the INI file, or the default
when the file, the section or the key is missing.
================
*/
// FUNCTION: STBC 0x0071b400 ?GetIniInt@TGSystemWrapperClass@@QAEHPAD0H0@Z
int TGSystemWrapperClass::GetIniInt( char *section, char *key, int defaultValue, char *fileName ) {
	char value[256];
	FILE *file = FileOpen( fileName, "r" );
	if ( file ) {
		if ( FindIniValue( file, section, key, value, sizeof( value ) ) ) {
			FileClose( file );
			return atoi( value );
		}
		FileClose( file );
	}
	return defaultValue;
}

/*
================
TGSystemWrapperClass::GetIniFloat

The float the key holds in the section of the INI file, or the default
when the file, the section or the key is missing.
================
*/
// FUNCTION: STBC 0x0071b480 ?GetIniFloat@TGSystemWrapperClass@@QAEMPAD0M0@Z
float TGSystemWrapperClass::GetIniFloat( char *section, char *key, float defaultValue, char *fileName ) {
	char value[256];
	FILE *file = FileOpen( fileName, "r" );
	if ( file ) {
		if ( FindIniValue( file, section, key, value, sizeof( value ) ) ) {
			FileClose( file );
			return (float)atof( value );
		}
		FileClose( file );
	}
	return defaultValue;
}

/*
================
TGSystemWrapperClass::GetIniString

Copies the string the key holds in the section of the INI file, or the
default when the file, the section or the key is missing, to the buffer;
true when it was found.
================
*/
// FUNCTION: STBC 0x0071b500 ?GetIniString@TGSystemWrapperClass@@QAE_NPAD000H0@Z
bool TGSystemWrapperClass::GetIniString( char *section, char *key, char *defaultValue, char *buffer, int size, char *fileName ) {
	FILE *file = FileOpen( fileName, "r" );
	if ( file ) {
		if ( FindIniValue( file, section, key, buffer, size ) ) {
			FileClose( file );
			return true;
		}
		FileClose( file );
		strcpy( buffer, defaultValue );
		return false;
	}
	strcpy( buffer, defaultValue );
	return false;
}

/*
================
TGSystemWrapperClass::FindIniValue

Reads the whole file, finds the "[section]" line (names compare without
regard to case), then the "key=value" line under it, and copies the value to
the buffer, cut to the size. Lines that start with ';' are skipped.
================
*/
// FUNCTION: STBC 0x0071b5b0 ?FindIniValue@TGSystemWrapperClass@@IAE_NPAU_iobuf@@PAD11H@Z
bool TGSystemWrapperClass::FindIniValue( FILE *file, char *section, char *key, char *buffer, int size ) {
	int length = FileLength( file );
	char *text = new char[ length + 1 ];
	if ( text == NULL ) {
		return false;
	}
	FileRead( file, text, length );
	int i = 0;
	if ( length <= 0 ) {
		delete text;
		return false;
	}
	for ( ;; ) {
		// the next "[name]"
		while ( text[i] != '[' && i <= length ) {
			i++;
		}
		if ( text[i] != '[' ) {
			delete text;
			return false;
		}
		int nameStart = i + 1;
		while ( true ) {
			if ( i > length ) {
				break;
			}
			i++;
			if ( text[i] == ']' ) {
				break;
			}
		}
		if ( text[i] == ']' && _strnicmp( text + nameStart, section, i - nameStart - 1 ) == 0 ) {
			break;
		}
		if ( i >= length ) {
			delete text;
			return false;
		}
	}
	i++;
	while ( i <= length && ( text[i] == '\t' || text[i] == '\n' || text[i] == '\r' ) ) {
		i++;
	}
	for ( ;; ) {
		int keyStart = i;
		while ( i <= length && text[i] != '=' && text[i] != '[' && text[i] != ']' && text[i] != '\n' && text[i] != '\r' && text[i] != '\t' ) {
			i++;
		}
		if ( text[i] != '=' && text[keyStart] != ';' ) {
			delete text;
			return false;
		}
		if ( _strnicmp( text + keyStart, key, i - keyStart ) == 0 ) {
			break;
		}
		// next line
		if ( i > length ) {
			delete text;
			return false;
		}
		while ( i <= length && text[i] != '\n' && text[i] != '\t' && text[i] != '\r' ) {
			i++;
		}
		if ( i >= length ) {
			delete text;
			return false;
		}
		while ( i <= length && ( text[i] == '\n' || text[i] == '\t' || text[i] == '\r' || text[i] == ' ' ) ) {
			i++;
		}
		if ( i >= length ) {
			delete text;
			return false;
		}
	}
	i++;
	if ( i > length ) {
		*buffer = '\0';
		delete text;
		return true;
	}
	int valueStart = i;
	while ( i <= length && text[i] != '\n' && text[i] != '\t' && text[i] != '\r' ) {
		i++;
	}
	int valueLength = i - valueStart;
	int most = size - 1;
	int count = valueLength;
	if ( count >= most ) {
		count = most;
	}
	strncpy( buffer, text + valueStart, count );
	if ( valueLength >= most ) {
		valueLength = most;
	}
	buffer[valueLength] = '\0';
	delete text;
	return true;
}

/*
================
TGSystemWrapperClass::DeleteDirectoryContents

Deletes the directory's subdirectories, its files (made writable first) and
then the directory itself.
================
*/
// FUNCTION: STBC 0x0071b780
bool TGSystemWrapperClass::DeleteDirectoryContents( char *path ) {
	TGDirectory directory;
	directory.Read( path, NULL, true );

	char name[256];
	for ( TGDirectory *subdirectory = directory.GetSubdirectories(); subdirectory != NULL; subdirectory = subdirectory->GetNext() ) {
		char *subdirectoryName = subdirectory->GetName();
		strcpy( name, path );
		strcat( name, "/" );
		strcat( name, subdirectoryName );
		DeleteDirectoryContents( name );
	}

	TGDirectoryFile *file = directory.GetFiles();
	while ( file != NULL ) {
		TGDirectoryFile *next = file->next;
		strcpy( name, path );
		strcat( name, "/" );
		strcat( name, file->name );
		SetFileAttributes( name, FILE_ATTRIBUTE_NORMAL );
		DeleteFile( name );
		file = next;
	}

	// BUG: redundant: builds the directory's name with a separator and then
	// removes the directory by path.
	strcpy( name, path );
	strcat( name, "/" );
	RemoveDirectory( path );
	return true;
}

/*
================
TGSystemWrapperClass::CopyDirectory

Copies the source directory's tree into the destination, creating the
destination's directories; files already there are kept. Nothing happens
when both are the same path.
================
*/
// FUNCTION: STBC 0x0071b9d0
bool TGSystemWrapperClass::CopyDirectory( char *destination, char *source ) {
	if ( strcmp( destination, source ) != 0 ) {
		TGDirectory directory;
		directory.Read( source, NULL, true );
		TGDirectory *subdirectory = directory.GetSubdirectories();
		CreateDirectory( destination, NULL );

		char destinationName[256];
		char sourceName[256];
		for ( ; subdirectory != NULL; subdirectory = subdirectory->GetNext() ) {
			char *subdirectoryName = subdirectory->GetName();
			strcpy( destinationName, destination );
			strcat( destinationName, "/" );
			strcat( destinationName, subdirectoryName );
			strcpy( sourceName, source );
			strcat( sourceName, "/" );
			strcat( sourceName, subdirectoryName );
			CopyDirectory( destinationName, sourceName );
		}

		TGDirectoryFile *file = directory.GetFiles();
		while ( file != NULL ) {
			TGDirectoryFile *next = file->next;
			strcpy( sourceName, source );
			strcat( sourceName, "/" );
			strcat( sourceName, file->name );
			strcpy( destinationName, destination );
			strcat( destinationName, "/" );
			strcat( destinationName, file->name );
			CopyFile( sourceName, destinationName, TRUE );
			SetFileAttributes( destinationName, FILE_ATTRIBUTE_NORMAL );
			file = next;
		}
	}
	return true;
}
