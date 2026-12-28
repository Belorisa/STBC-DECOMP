/*
===============================================================================

	TGUIThemeManager.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>
#include <new>

#include "TGUIThemeManager.h"
#include "TGUITheme.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x007461d0 _$E32
// FUNCTION: STBC 0x007461e0 _$E29
// FUNCTION: STBC 0x007461f0 _$E31
// FUNCTION: STBC 0x00746200 _$E30
// FUNCTION: STBC 0x00746210 _$E38
// FUNCTION: STBC 0x00746220 _$E35
// FUNCTION: STBC 0x00746230 _$E37
// FUNCTION: STBC 0x00746240 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00746250 _$E68
// FUNCTION: STBC 0x00746260 _$E67
// FUNCTION: STBC 0x00746270 _$E72
// FUNCTION: STBC 0x00746280 _$E71
// FUNCTION: STBC 0x00746290 _$E76
// FUNCTION: STBC 0x007462a0 _$E75
// FUNCTION: STBC 0x007462b0 _$E80
// FUNCTION: STBC 0x007462c0 _$E79
// FUNCTION: STBC 0x007462d0 _$E84
// FUNCTION: STBC 0x007462e0 _$E83
// FUNCTION: STBC 0x007462f0 _$E88
// FUNCTION: STBC 0x00746300 _$E87
// FUNCTION: STBC 0x00746310 _$E110
// FUNCTION: STBC 0x00746320 _$E109
// FUNCTION: STBC 0x00746330 _$E117
// FUNCTION: STBC 0x00746340 _$E116
// FUNCTION: STBC 0x00746350 _$E130
// FUNCTION: STBC 0x00746360 _$E129
// FUNCTION: STBC 0x00746370 _$E135
// FUNCTION: STBC 0x00746380 _$E134
// FUNCTION: STBC 0x00746390 _$E142
// FUNCTION: STBC 0x007463a0 _$E141
// FUNCTION: STBC 0x007463b0 _$E146
// FUNCTION: STBC 0x007463c0 _$E145
// FUNCTION: STBC 0x007463d0 _$E150
// FUNCTION: STBC 0x007463e0 _$E149
// FUNCTION: STBC 0x007463f0 _$E157
// FUNCTION: STBC 0x00746400 _$E156
// FUNCTION: STBC 0x00746410 _$E167
// FUNCTION: STBC 0x00746420 _$E166
// FUNCTION: STBC 0x00746430 _$E171
// FUNCTION: STBC 0x00746440 _$E170
// FUNCTION: STBC 0x00746450 _$E176
// FUNCTION: STBC 0x00746460 _$E175
// FUNCTION: STBC 0x00746470 _$E188
// FUNCTION: STBC 0x00746480 _$E187
// FUNCTION: STBC 0x00746490 _$E192
// FUNCTION: STBC 0x007464a0 _$E191
// FUNCTION: STBC 0x007464b0 _$E196
// FUNCTION: STBC 0x007464c0 _$E195
// FUNCTION: STBC 0x007464d0 _$E203
// FUNCTION: STBC 0x007464e0 _$E202
// FUNCTION: STBC 0x007464f0 _$E207
// FUNCTION: STBC 0x00746500 _$E206
// FUNCTION: STBC 0x00746510 _$E213
// FUNCTION: STBC 0x00746520 _$E212
// FUNCTION: STBC 0x00746530 _$E217
// FUNCTION: STBC 0x00746540 _$E216
// FUNCTION: STBC 0x00746550 _$E221
// FUNCTION: STBC 0x00746560 _$E220
// FUNCTION: STBC 0x00746570 _$E225
// FUNCTION: STBC 0x00746580 _$E224
// FUNCTION: STBC 0x00746590 _$E229
// FUNCTION: STBC 0x007465a0 _$E228
// FUNCTION: STBC 0x007465b0 _$E233
// FUNCTION: STBC 0x007465c0 _$E232
// FUNCTION: STBC 0x007465d0 _$E237
// FUNCTION: STBC 0x007465e0 _$E236
// FUNCTION: STBC 0x007465f0 _$E241
// FUNCTION: STBC 0x00746600 _$E240
// FUNCTION: STBC 0x00746610 _$E245
// FUNCTION: STBC 0x00746620 _$E244
// FUNCTION: STBC 0x00746630 _$E249
// FUNCTION: STBC 0x00746640 _$E248
// FUNCTION: STBC 0x00746650 _$E253
// FUNCTION: STBC 0x00746660 _$E252
// FUNCTION: STBC 0x00746670 _$E258
// FUNCTION: STBC 0x00746680 _$E257
// FUNCTION: STBC 0x00746690 _$E262
// FUNCTION: STBC 0x007466a0 _$E261
// FUNCTION: STBC 0x007466b0 _$E267
// FUNCTION: STBC 0x007466c0 _$E266
// FUNCTION: STBC 0x007466d0 _$E271
// FUNCTION: STBC 0x007466e0 _$E270
// FUNCTION: STBC 0x007466f0 _$E275
// FUNCTION: STBC 0x00746700 _$E274
// FUNCTION: STBC 0x00746710 _$E279
// FUNCTION: STBC 0x00746720 _$E278
// FUNCTION: STBC 0x00746730 _$E283
// FUNCTION: STBC 0x00746740 _$E282
// FUNCTION: STBC 0x00746750 _$E288
// FUNCTION: STBC 0x00746760 _$E287
// FUNCTION: STBC 0x00746770 _$E292
// FUNCTION: STBC 0x00746780 _$E291
// FUNCTION: STBC 0x00746790 _$E296
// FUNCTION: STBC 0x007467a0 _$E295
// FUNCTION: STBC 0x007467b0 _$E300
// FUNCTION: STBC 0x007467c0 _$E299
// FUNCTION: STBC 0x007467d0 _$E306
// FUNCTION: STBC 0x007467e0 _$E305
// FUNCTION: STBC 0x007467f0 _$E311
// FUNCTION: STBC 0x00746800 _$E310
// FUNCTION: STBC 0x00746810 _$E316
// FUNCTION: STBC 0x00746820 _$E315
// FUNCTION: STBC 0x00746830 _$E320
// FUNCTION: STBC 0x00746840 _$E319
// FUNCTION: STBC 0x00746850 _$E325
// FUNCTION: STBC 0x00746860 _$E324
// FUNCTION: STBC 0x00746870 _$E329
// FUNCTION: STBC 0x00746880 _$E328
// FUNCTION: STBC 0x00746890 _$E333
// FUNCTION: STBC 0x007468a0 _$E332
// FUNCTION: STBC 0x007468b0 _$E338
// FUNCTION: STBC 0x007468c0 _$E337
// FUNCTION: STBC 0x007468d0 _$E342
// FUNCTION: STBC 0x007468e0 _$E341
// FUNCTION: STBC 0x007468f0 _$E347
// FUNCTION: STBC 0x00746900 _$E346
// FUNCTION: STBC 0x00746910 _$E351
// FUNCTION: STBC 0x00746920 _$E350
// FUNCTION: STBC 0x00746930 _$E355
// FUNCTION: STBC 0x00746940 _$E354
// FUNCTION: STBC 0x00746950 _$E360
// FUNCTION: STBC 0x00746960 _$E359
// FUNCTION: STBC 0x00746970 _$E365
// FUNCTION: STBC 0x00746980 _$E364
// FUNCTION: STBC 0x00746990 _$E369
// FUNCTION: STBC 0x007469a0 _$E368
// FUNCTION: STBC 0x007469b0 _$E373
// FUNCTION: STBC 0x007469c0 _$E372
// FUNCTION: STBC 0x007469d0 _$E377
// FUNCTION: STBC 0x007469e0 _$E376
// FUNCTION: STBC 0x007469f0 _$E381
// FUNCTION: STBC 0x00746a00 _$E380
// FUNCTION: STBC 0x00746a10 _$E385
// FUNCTION: STBC 0x00746a20 _$E384
// FUNCTION: STBC 0x00746a30 _$E389
// FUNCTION: STBC 0x00746a40 _$E388
// FUNCTION: STBC 0x00746a50 _$E393
// FUNCTION: STBC 0x00746a60 _$E392
// FUNCTION: STBC 0x00746a70 _$E397
// FUNCTION: STBC 0x00746a80 _$E396
// FUNCTION: STBC 0x00746a90 _$E402
// FUNCTION: STBC 0x00746aa0 _$E401
// FUNCTION: STBC 0x00746ab0 _$E406
// FUNCTION: STBC 0x00746ac0 _$E405
// FUNCTION: STBC 0x00746ad0 _$E411
// FUNCTION: STBC 0x00746ae0 _$E410
// FUNCTION: STBC 0x00746af0 _$E416
// FUNCTION: STBC 0x00746b00 _$E415

// The list's destructor, emitted for the EH unwind of the manager's

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00747020 _$E429
// FUNCTION: STBC 0x00747040 _$E428
// destructor (0x880F90 calls it); the body is NiTList.h's.
// FUNCTION: STBC 0x00746fe0 ??1?$NiTList@PAVTGUITheme@@@@QAE@XZ @game/TGUIThemeManager

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x00746b10 _$E421
// FUNCTION: STBC 0x00746b20 _$E418
// FUNCTION: STBC 0x00746b30 _$E420
// FUNCTION: STBC 0x00746b40 _$E419
// DATA: STBC 0x0099ea70
TGUIThemeManager g_kUIThemeManager;

/*
================
TGUIThemeManager::TGUIThemeManager
================
*/
// FUNCTION: STBC 0x00746b50
TGUIThemeManager::TGUIThemeManager( void ) : themes( 2 ) {
}

/*
================
TGUIThemeManager::~TGUIThemeManager
================
*/
// FUNCTION: STBC 0x00746ba0
TGUIThemeManager::~TGUIThemeManager( void ) {
	NiTListIterator pos = themes.GetHeadPos();
	while ( pos ) {
		delete themes.GetNext( pos );
	}
}

/*
================
TGUIThemeManager::AddTheme

Appends a copy of theme; the caller keeps theme.
================
*/
// FUNCTION: STBC 0x00746c30
void TGUIThemeManager::AddTheme( TGUITheme *theme ) {
	TGUITheme *copy = new TGUITheme( theme->GetThemeName() );
	copy->Copy( theme );
	themes.AddTail( copy );
}

/*
================
TGUIThemeManager::SetCurrentTheme

Makes the theme of that name current; false when there is none.
================
*/
// FUNCTION: STBC 0x00746d50
bool TGUIThemeManager::SetCurrentTheme( char *name ) {
	TGUITheme *theme = FindTheme( name );
	if ( theme ) {
		currentTheme = theme;
		return true;
	}
	return false;
}

/*
================
TGUIThemeManager::FindTheme

The theme of that name, or NULL.
================
*/
// FUNCTION: STBC 0x00746d70
TGUITheme *TGUIThemeManager::FindTheme( char *name ) {
	NiTListIterator pos = themes.GetHeadPos();
	while ( pos ) {
		TGUITheme *theme = themes.GetNext( pos );
		if ( strcmp( theme->GetThemeName(), name ) == 0 ) {
			return theme;
		}
	}
	return NULL;
}

/*
================
TGUIThemeManager::Serialize

The current theme, the count, then each theme: its address as its ID,
then its own fields.
================
*/
// FUNCTION: STBC 0x00746de0
bool TGUIThemeManager::Serialize( TGStream *stream ) {
	stream->WriteID( (long)currentTheme );
	stream->WriteLong( themes.GetSize() );
	NiTListIterator pos = themes.GetHeadPos();
	while ( pos ) {
		TGUITheme *theme = themes.GetNext( pos );
		if ( theme ) {
			stream->WriteID( (long)theme );
			if ( !theme->Serialize( stream ) ) {
				return false;
			}
		} else {
			stream->WriteID( 0 );
		}
	}
	return true;
}

/*
================
TGUIThemeManager::UnSerialize

Reads the themes Serialize wrote, and makes current the one whose ID
was the current theme's.
================
*/
// FUNCTION: STBC 0x00746e50
bool TGUIThemeManager::UnSerialize( TGStream *stream ) {
	long currentID = stream->ReadID();
	int count = stream->ReadLong();
	for ( int i = 0; i < count; i++ ) {
		long id = stream->ReadID();
		if ( id ) {
			TGUITheme *theme = new TGUITheme;
			if ( !theme->UnSerialize( stream ) ) {
				return false;
			}
			if ( currentID == id ) {
				currentTheme = theme;
			}
			themes.AddTail( theme );
		}
	}
	return true;
}
