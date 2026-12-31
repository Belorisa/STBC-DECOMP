/*
===============================================================================

	TGUITheme.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGUITheme.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00745340 _$E36
// FUNCTION: STBC 0x00745350 _$E33
// FUNCTION: STBC 0x00745360 _$E35
// FUNCTION: STBC 0x00745370 _$E34
// FUNCTION: STBC 0x00745380 _$E42
// FUNCTION: STBC 0x00745390 _$E39
// FUNCTION: STBC 0x007453a0 _$E41
// FUNCTION: STBC 0x007453b0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007453c0 _$E75
// FUNCTION: STBC 0x007453d0 _$E74
// FUNCTION: STBC 0x007453e0 _$E79
// FUNCTION: STBC 0x007453f0 _$E78
// FUNCTION: STBC 0x00745400 _$E99
// FUNCTION: STBC 0x00745410 _$E98
// FUNCTION: STBC 0x00745420 _$E103
// FUNCTION: STBC 0x00745430 _$E102
// FUNCTION: STBC 0x00745440 _$E107
// FUNCTION: STBC 0x00745450 _$E106
// FUNCTION: STBC 0x00745460 _$E111
// FUNCTION: STBC 0x00745470 _$E110
// FUNCTION: STBC 0x00745480 _$E117
// FUNCTION: STBC 0x00745490 _$E116
// FUNCTION: STBC 0x007454a0 _$E128
// FUNCTION: STBC 0x007454b0 _$E127
// FUNCTION: STBC 0x007454c0 _$E142
// FUNCTION: STBC 0x007454d0 _$E141
// FUNCTION: STBC 0x007454e0 _$E147
// FUNCTION: STBC 0x007454f0 _$E146
// FUNCTION: STBC 0x00745500 _$E156
// FUNCTION: STBC 0x00745510 _$E155
// FUNCTION: STBC 0x00745520 _$E160
// FUNCTION: STBC 0x00745530 _$E159
// FUNCTION: STBC 0x00745540 _$E167
// FUNCTION: STBC 0x00745550 _$E166
// FUNCTION: STBC 0x00745560 _$E174
// FUNCTION: STBC 0x00745570 _$E173
// FUNCTION: STBC 0x00745580 _$E184
// FUNCTION: STBC 0x00745590 _$E183
// FUNCTION: STBC 0x007455a0 _$E188
// FUNCTION: STBC 0x007455b0 _$E187
// FUNCTION: STBC 0x007455c0 _$E193
// FUNCTION: STBC 0x007455d0 _$E192
// FUNCTION: STBC 0x007455e0 _$E198
// FUNCTION: STBC 0x007455f0 _$E197
// FUNCTION: STBC 0x00745600 _$E207
// FUNCTION: STBC 0x00745610 _$E206
// FUNCTION: STBC 0x00745620 _$E211
// FUNCTION: STBC 0x00745630 _$E210
// FUNCTION: STBC 0x00745640 _$E218
// FUNCTION: STBC 0x00745650 _$E217
// FUNCTION: STBC 0x00745660 _$E222
// FUNCTION: STBC 0x00745670 _$E221
// FUNCTION: STBC 0x00745680 _$E228
// FUNCTION: STBC 0x00745690 _$E227
// FUNCTION: STBC 0x007456a0 _$E232
// FUNCTION: STBC 0x007456b0 _$E231
// FUNCTION: STBC 0x007456c0 _$E236
// FUNCTION: STBC 0x007456d0 _$E235
// FUNCTION: STBC 0x007456e0 _$E240
// FUNCTION: STBC 0x007456f0 _$E239
// FUNCTION: STBC 0x00745700 _$E244
// FUNCTION: STBC 0x00745710 _$E243
// FUNCTION: STBC 0x00745720 _$E248
// FUNCTION: STBC 0x00745730 _$E247
// FUNCTION: STBC 0x00745740 _$E252
// FUNCTION: STBC 0x00745750 _$E251
// FUNCTION: STBC 0x00745760 _$E256
// FUNCTION: STBC 0x00745770 _$E255
// FUNCTION: STBC 0x00745780 _$E260
// FUNCTION: STBC 0x00745790 _$E259
// FUNCTION: STBC 0x007457a0 _$E264
// FUNCTION: STBC 0x007457b0 _$E263
// FUNCTION: STBC 0x007457c0 _$E269
// FUNCTION: STBC 0x007457d0 _$E268
// FUNCTION: STBC 0x007457e0 _$E274
// FUNCTION: STBC 0x007457f0 _$E273
// FUNCTION: STBC 0x00745800 _$E278
// FUNCTION: STBC 0x00745810 _$E277
// FUNCTION: STBC 0x00745820 _$E283
// FUNCTION: STBC 0x00745830 _$E282
// FUNCTION: STBC 0x00745840 _$E287
// FUNCTION: STBC 0x00745850 _$E286
// FUNCTION: STBC 0x00745860 _$E291
// FUNCTION: STBC 0x00745870 _$E290
// FUNCTION: STBC 0x00745880 _$E295
// FUNCTION: STBC 0x00745890 _$E294
// FUNCTION: STBC 0x007458a0 _$E299
// FUNCTION: STBC 0x007458b0 _$E298
// FUNCTION: STBC 0x007458c0 _$E304
// FUNCTION: STBC 0x007458d0 _$E303
// FUNCTION: STBC 0x007458e0 _$E308
// FUNCTION: STBC 0x007458f0 _$E307
// FUNCTION: STBC 0x00745900 _$E312
// FUNCTION: STBC 0x00745910 _$E311
// FUNCTION: STBC 0x00745920 _$E316
// FUNCTION: STBC 0x00745930 _$E315
// FUNCTION: STBC 0x00745940 _$E322
// FUNCTION: STBC 0x00745950 _$E321
// FUNCTION: STBC 0x00745960 _$E327
// FUNCTION: STBC 0x00745970 _$E326
// FUNCTION: STBC 0x00745980 _$E332
// FUNCTION: STBC 0x00745990 _$E331
// FUNCTION: STBC 0x007459a0 _$E336
// FUNCTION: STBC 0x007459b0 _$E335
// FUNCTION: STBC 0x007459c0 _$E341
// FUNCTION: STBC 0x007459d0 _$E340
// FUNCTION: STBC 0x007459e0 _$E345
// FUNCTION: STBC 0x007459f0 _$E344
// FUNCTION: STBC 0x00745a00 _$E349
// FUNCTION: STBC 0x00745a10 _$E348
// FUNCTION: STBC 0x00745a20 _$E354
// FUNCTION: STBC 0x00745a30 _$E353
// FUNCTION: STBC 0x00745a40 _$E358
// FUNCTION: STBC 0x00745a50 _$E357
// FUNCTION: STBC 0x00745a60 _$E363
// FUNCTION: STBC 0x00745a70 _$E362
// FUNCTION: STBC 0x00745a80 _$E367
// FUNCTION: STBC 0x00745a90 _$E366
// FUNCTION: STBC 0x00745aa0 _$E371
// FUNCTION: STBC 0x00745ab0 _$E370
// FUNCTION: STBC 0x00745ac0 _$E376
// FUNCTION: STBC 0x00745ad0 _$E375
// FUNCTION: STBC 0x00745ae0 _$E381
// FUNCTION: STBC 0x00745af0 _$E380
// FUNCTION: STBC 0x00745b00 _$E385
// FUNCTION: STBC 0x00745b10 _$E384
// FUNCTION: STBC 0x00745b20 _$E389
// FUNCTION: STBC 0x00745b30 _$E388
// FUNCTION: STBC 0x00745b40 _$E394
// FUNCTION: STBC 0x00745b50 _$E393
// FUNCTION: STBC 0x00745b60 _$E398
// FUNCTION: STBC 0x00745b70 _$E397
// FUNCTION: STBC 0x00745b80 _$E402
// FUNCTION: STBC 0x00745b90 _$E401
// FUNCTION: STBC 0x00745ba0 _$E406
// FUNCTION: STBC 0x00745bb0 _$E405
// FUNCTION: STBC 0x00745bc0 _$E410
// FUNCTION: STBC 0x00745bd0 _$E409
// FUNCTION: STBC 0x00745be0 _$E419
// FUNCTION: STBC 0x00745bf0 _$E418
// FUNCTION: STBC 0x00745c00 _$E424
// FUNCTION: STBC 0x00745c10 _$E423
// FUNCTION: STBC 0x00745c20 _$E428
// FUNCTION: STBC 0x00745c30 _$E427
// FUNCTION: STBC 0x00745c40 _$E433
// FUNCTION: STBC 0x00745c50 _$E432
// FUNCTION: STBC 0x00745c60 _$E438
// FUNCTION: STBC 0x00745c70 _$E437

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x007461a0 _$E448
// FUNCTION: STBC 0x007461c0 _$E447

/*
================
TGUITheme::TGUITheme
================
*/
// FUNCTION: STBC 0x00745c80
TGUITheme::TGUITheme( char *name ) {
	themeName = NULL;
	windowFrameScale = 0.0f;
	windowFrameName = NULL;
	buttonFrameScale = 0.0f;
	buttonFrameName = NULL;
	dialogFrameScale = 0.0f;
	dialogFrameName = NULL;
	SetThemeName( name );
}

/*
================
TGUITheme::~TGUITheme
================
*/
// FUNCTION: STBC 0x00745cd0
TGUITheme::~TGUITheme( void ) {
	// BUG: the theme's name is never freed
	if ( buttonFrameName ) {
		delete [] buttonFrameName;
		buttonFrameName = NULL;
	}
	if ( dialogFrameName ) {
		delete [] dialogFrameName;
		dialogFrameName = NULL;
	}
	if ( windowFrameName ) {
		delete [] windowFrameName;
		windowFrameName = NULL;
	}
}

/*
================
TGUITheme::SetWindowFrameName
================
*/
// FUNCTION: STBC 0x00745d20
void TGUITheme::SetWindowFrameName( char *name ) {
	if ( windowFrameName ) {
		delete [] windowFrameName;
		windowFrameName = NULL;
	}
	if ( name ) {
		windowFrameName = new char[strlen( name ) + 1];
		strcpy( windowFrameName, name );
	}
}

/*
================
TGUITheme::SetButtonFrameName
================
*/
// FUNCTION: STBC 0x00745d90
void TGUITheme::SetButtonFrameName( char *name ) {
	if ( buttonFrameName ) {
		delete [] buttonFrameName;
		buttonFrameName = NULL;
	}
	if ( name ) {
		buttonFrameName = new char[strlen( name ) + 1];
		strcpy( buttonFrameName, name );
	}
}

/*
================
TGUITheme::SetDialogFrameName
================
*/
// FUNCTION: STBC 0x00745e00
void TGUITheme::SetDialogFrameName( char *name ) {
	if ( dialogFrameName ) {
		delete [] dialogFrameName;
		dialogFrameName = NULL;
	}
	if ( name ) {
		dialogFrameName = new char[strlen( name ) + 1];
		strcpy( dialogFrameName, name );
	}
}

/*
================
TGUITheme::Copy

Takes the other theme's frames and sizes, and its name.
================
*/
// FUNCTION: STBC 0x00745e70
void TGUITheme::Copy( TGUITheme *other ) {
	SetButtonFrameName( other->buttonFrameName );
	buttonFrameScale = other->GetButtonFrameScale();
	SetDialogFrameName( other->dialogFrameName );
	dialogFrameScale = other->GetDialogFrameScale();
	SetWindowFrameName( other->windowFrameName );
	windowFrameScale = other->GetWindowFrameScale();
	SetThemeName( other->themeName );
}

/*
================
TGUITheme::SetThemeName
================
*/
// FUNCTION: STBC 0x00745ec0
void TGUITheme::SetThemeName( char *name ) {
	if ( themeName ) {
		delete [] themeName;
		themeName = NULL;
	}
	if ( name ) {
		themeName = new char[strlen( name ) + 1];
		strcpy( themeName, name );
	}
}

/*
================
TGUITheme::Create
================
*/
// FUNCTION: STBC 0x00745f30
TGUITheme *TGUITheme::Create( char *name ) {
	return new TGUITheme( name );
}

/*
================
TGUITheme::Serialize

Each string is its length, then its characters with the terminator (a
length of 0 for none); each size follows its frame's name.
================
*/
// FUNCTION: STBC 0x00745f90
bool TGUITheme::Serialize( TGStream *stream ) {
	if ( themeName ) {
		stream->WriteLong( strlen( themeName ) );
		stream->Write( themeName, strlen( themeName ) + 1 );
	} else {
		stream->WriteLong( 0 );
	}
	stream->WriteFloat( windowFrameScale );
	if ( windowFrameName ) {
		stream->WriteLong( strlen( windowFrameName ) );
		stream->Write( windowFrameName, strlen( windowFrameName ) + 1 );
	} else {
		stream->WriteLong( 0 );
	}
	stream->WriteFloat( buttonFrameScale );
	if ( buttonFrameName ) {
		stream->WriteLong( strlen( buttonFrameName ) );
		stream->Write( buttonFrameName, strlen( buttonFrameName ) + 1 );
	} else {
		stream->WriteLong( 0 );
	}
	stream->WriteFloat( dialogFrameScale );
	if ( dialogFrameName ) {
		stream->WriteLong( strlen( dialogFrameName ) );
		stream->Write( dialogFrameName, strlen( dialogFrameName ) + 1 );
	} else {
		stream->WriteLong( 0 );
	}
	return true;
}

/*
================
TGUITheme::UnSerialize
================
*/
// FUNCTION: STBC 0x007460c0
bool TGUITheme::UnSerialize( TGStream *stream ) {
	long length;

	length = stream->ReadLong();
	if ( length != 0 ) {
		themeName = new char[length + 1];
		stream->Read( themeName, length + 1 );
	} else {
		themeName = NULL;
	}
	windowFrameScale = stream->ReadFloat();
	length = stream->ReadLong();
	if ( length != 0 ) {
		windowFrameName = new char[length + 1];
		stream->Read( windowFrameName, length + 1 );
	} else {
		windowFrameName = NULL;
	}
	buttonFrameScale = stream->ReadFloat();
	length = stream->ReadLong();
	if ( length != 0 ) {
		buttonFrameName = new char[length + 1];
		stream->Read( buttonFrameName, length + 1 );
	} else {
		buttonFrameName = NULL;
	}
	dialogFrameScale = stream->ReadFloat();
	length = stream->ReadLong();
	if ( length != 0 ) {
		dialogFrameName = new char[length + 1];
		stream->Read( dialogFrameName, length + 1 );
	} else {
		dialogFrameName = NULL;
	}
	return true;
}
