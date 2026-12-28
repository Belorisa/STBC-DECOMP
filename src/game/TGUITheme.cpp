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
// FUNCTION: STBC 0x00745340 _$E32
// FUNCTION: STBC 0x00745350 _$E29
// FUNCTION: STBC 0x00745360 _$E31
// FUNCTION: STBC 0x00745370 _$E30
// FUNCTION: STBC 0x00745380 _$E38
// FUNCTION: STBC 0x00745390 _$E35
// FUNCTION: STBC 0x007453a0 _$E37
// FUNCTION: STBC 0x007453b0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007453c0 _$E68
// FUNCTION: STBC 0x007453d0 _$E67
// FUNCTION: STBC 0x007453e0 _$E72
// FUNCTION: STBC 0x007453f0 _$E71
// FUNCTION: STBC 0x00745400 _$E76
// FUNCTION: STBC 0x00745410 _$E75
// FUNCTION: STBC 0x00745420 _$E80
// FUNCTION: STBC 0x00745430 _$E79
// FUNCTION: STBC 0x00745440 _$E84
// FUNCTION: STBC 0x00745450 _$E83
// FUNCTION: STBC 0x00745460 _$E88
// FUNCTION: STBC 0x00745470 _$E87
// FUNCTION: STBC 0x00745480 _$E110
// FUNCTION: STBC 0x00745490 _$E109
// FUNCTION: STBC 0x007454a0 _$E117
// FUNCTION: STBC 0x007454b0 _$E116
// FUNCTION: STBC 0x007454c0 _$E130
// FUNCTION: STBC 0x007454d0 _$E129
// FUNCTION: STBC 0x007454e0 _$E135
// FUNCTION: STBC 0x007454f0 _$E134
// FUNCTION: STBC 0x00745500 _$E142
// FUNCTION: STBC 0x00745510 _$E141
// FUNCTION: STBC 0x00745520 _$E146
// FUNCTION: STBC 0x00745530 _$E145
// FUNCTION: STBC 0x00745540 _$E150
// FUNCTION: STBC 0x00745550 _$E149
// FUNCTION: STBC 0x00745560 _$E157
// FUNCTION: STBC 0x00745570 _$E156
// FUNCTION: STBC 0x00745580 _$E167
// FUNCTION: STBC 0x00745590 _$E166
// FUNCTION: STBC 0x007455a0 _$E171
// FUNCTION: STBC 0x007455b0 _$E170
// FUNCTION: STBC 0x007455c0 _$E176
// FUNCTION: STBC 0x007455d0 _$E175
// FUNCTION: STBC 0x007455e0 _$E188
// FUNCTION: STBC 0x007455f0 _$E187
// FUNCTION: STBC 0x00745600 _$E192
// FUNCTION: STBC 0x00745610 _$E191
// FUNCTION: STBC 0x00745620 _$E196
// FUNCTION: STBC 0x00745630 _$E195
// FUNCTION: STBC 0x00745640 _$E203
// FUNCTION: STBC 0x00745650 _$E202
// FUNCTION: STBC 0x00745660 _$E207
// FUNCTION: STBC 0x00745670 _$E206
// FUNCTION: STBC 0x00745680 _$E213
// FUNCTION: STBC 0x00745690 _$E212
// FUNCTION: STBC 0x007456a0 _$E217
// FUNCTION: STBC 0x007456b0 _$E216
// FUNCTION: STBC 0x007456c0 _$E221
// FUNCTION: STBC 0x007456d0 _$E220
// FUNCTION: STBC 0x007456e0 _$E225
// FUNCTION: STBC 0x007456f0 _$E224
// FUNCTION: STBC 0x00745700 _$E229
// FUNCTION: STBC 0x00745710 _$E228
// FUNCTION: STBC 0x00745720 _$E233
// FUNCTION: STBC 0x00745730 _$E232
// FUNCTION: STBC 0x00745740 _$E237
// FUNCTION: STBC 0x00745750 _$E236
// FUNCTION: STBC 0x00745760 _$E241
// FUNCTION: STBC 0x00745770 _$E240
// FUNCTION: STBC 0x00745780 _$E245
// FUNCTION: STBC 0x00745790 _$E244
// FUNCTION: STBC 0x007457a0 _$E249
// FUNCTION: STBC 0x007457b0 _$E248
// FUNCTION: STBC 0x007457c0 _$E253
// FUNCTION: STBC 0x007457d0 _$E252
// FUNCTION: STBC 0x007457e0 _$E258
// FUNCTION: STBC 0x007457f0 _$E257
// FUNCTION: STBC 0x00745800 _$E262
// FUNCTION: STBC 0x00745810 _$E261
// FUNCTION: STBC 0x00745820 _$E267
// FUNCTION: STBC 0x00745830 _$E266
// FUNCTION: STBC 0x00745840 _$E271
// FUNCTION: STBC 0x00745850 _$E270
// FUNCTION: STBC 0x00745860 _$E275
// FUNCTION: STBC 0x00745870 _$E274
// FUNCTION: STBC 0x00745880 _$E279
// FUNCTION: STBC 0x00745890 _$E278
// FUNCTION: STBC 0x007458a0 _$E283
// FUNCTION: STBC 0x007458b0 _$E282
// FUNCTION: STBC 0x007458c0 _$E288
// FUNCTION: STBC 0x007458d0 _$E287
// FUNCTION: STBC 0x007458e0 _$E292
// FUNCTION: STBC 0x007458f0 _$E291
// FUNCTION: STBC 0x00745900 _$E296
// FUNCTION: STBC 0x00745910 _$E295
// FUNCTION: STBC 0x00745920 _$E300
// FUNCTION: STBC 0x00745930 _$E299
// FUNCTION: STBC 0x00745940 _$E306
// FUNCTION: STBC 0x00745950 _$E305
// FUNCTION: STBC 0x00745960 _$E311
// FUNCTION: STBC 0x00745970 _$E310
// FUNCTION: STBC 0x00745980 _$E316
// FUNCTION: STBC 0x00745990 _$E315
// FUNCTION: STBC 0x007459a0 _$E320
// FUNCTION: STBC 0x007459b0 _$E319
// FUNCTION: STBC 0x007459c0 _$E325
// FUNCTION: STBC 0x007459d0 _$E324
// FUNCTION: STBC 0x007459e0 _$E329
// FUNCTION: STBC 0x007459f0 _$E328
// FUNCTION: STBC 0x00745a00 _$E333
// FUNCTION: STBC 0x00745a10 _$E332
// FUNCTION: STBC 0x00745a20 _$E338
// FUNCTION: STBC 0x00745a30 _$E337
// FUNCTION: STBC 0x00745a40 _$E342
// FUNCTION: STBC 0x00745a50 _$E341
// FUNCTION: STBC 0x00745a60 _$E347
// FUNCTION: STBC 0x00745a70 _$E346
// FUNCTION: STBC 0x00745a80 _$E351
// FUNCTION: STBC 0x00745a90 _$E350
// FUNCTION: STBC 0x00745aa0 _$E355
// FUNCTION: STBC 0x00745ab0 _$E354
// FUNCTION: STBC 0x00745ac0 _$E360
// FUNCTION: STBC 0x00745ad0 _$E359
// FUNCTION: STBC 0x00745ae0 _$E365
// FUNCTION: STBC 0x00745af0 _$E364
// FUNCTION: STBC 0x00745b00 _$E369
// FUNCTION: STBC 0x00745b10 _$E368
// FUNCTION: STBC 0x00745b20 _$E373
// FUNCTION: STBC 0x00745b30 _$E372
// FUNCTION: STBC 0x00745b40 _$E377
// FUNCTION: STBC 0x00745b50 _$E376
// FUNCTION: STBC 0x00745b60 _$E381
// FUNCTION: STBC 0x00745b70 _$E380
// FUNCTION: STBC 0x00745b80 _$E385
// FUNCTION: STBC 0x00745b90 _$E384
// FUNCTION: STBC 0x00745ba0 _$E389
// FUNCTION: STBC 0x00745bb0 _$E388
// FUNCTION: STBC 0x00745bc0 _$E393
// FUNCTION: STBC 0x00745bd0 _$E392
// FUNCTION: STBC 0x00745be0 _$E397
// FUNCTION: STBC 0x00745bf0 _$E396
// FUNCTION: STBC 0x00745c00 _$E402
// FUNCTION: STBC 0x00745c10 _$E401
// FUNCTION: STBC 0x00745c20 _$E406
// FUNCTION: STBC 0x00745c30 _$E405
// FUNCTION: STBC 0x00745c40 _$E411
// FUNCTION: STBC 0x00745c50 _$E410
// FUNCTION: STBC 0x00745c60 _$E416
// FUNCTION: STBC 0x00745c70 _$E415

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x007461a0 _$E424
// FUNCTION: STBC 0x007461c0 _$E423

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
