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
// FUNCTION: STBC 0x007461d0 _$E36
// FUNCTION: STBC 0x007461e0 _$E33
// FUNCTION: STBC 0x007461f0 _$E35
// FUNCTION: STBC 0x00746200 _$E34
// FUNCTION: STBC 0x00746210 _$E42
// FUNCTION: STBC 0x00746220 _$E39
// FUNCTION: STBC 0x00746230 _$E41
// FUNCTION: STBC 0x00746240 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00746250 _$E75
// FUNCTION: STBC 0x00746260 _$E74
// FUNCTION: STBC 0x00746270 _$E79
// FUNCTION: STBC 0x00746280 _$E78
// FUNCTION: STBC 0x00746290 _$E99
// FUNCTION: STBC 0x007462a0 _$E98
// FUNCTION: STBC 0x007462b0 _$E103
// FUNCTION: STBC 0x007462c0 _$E102
// FUNCTION: STBC 0x007462d0 _$E107
// FUNCTION: STBC 0x007462e0 _$E106
// FUNCTION: STBC 0x007462f0 _$E111
// FUNCTION: STBC 0x00746300 _$E110
// FUNCTION: STBC 0x00746310 _$E117
// FUNCTION: STBC 0x00746320 _$E116
// FUNCTION: STBC 0x00746330 _$E128
// FUNCTION: STBC 0x00746340 _$E127
// FUNCTION: STBC 0x00746350 _$E142
// FUNCTION: STBC 0x00746360 _$E141
// FUNCTION: STBC 0x00746370 _$E147
// FUNCTION: STBC 0x00746380 _$E146
// FUNCTION: STBC 0x00746390 _$E156
// FUNCTION: STBC 0x007463a0 _$E155
// FUNCTION: STBC 0x007463b0 _$E160
// FUNCTION: STBC 0x007463c0 _$E159
// FUNCTION: STBC 0x007463d0 _$E167
// FUNCTION: STBC 0x007463e0 _$E166
// FUNCTION: STBC 0x007463f0 _$E174
// FUNCTION: STBC 0x00746400 _$E173
// FUNCTION: STBC 0x00746410 _$E184
// FUNCTION: STBC 0x00746420 _$E183
// FUNCTION: STBC 0x00746430 _$E188
// FUNCTION: STBC 0x00746440 _$E187
// FUNCTION: STBC 0x00746450 _$E193
// FUNCTION: STBC 0x00746460 _$E192
// FUNCTION: STBC 0x00746470 _$E198
// FUNCTION: STBC 0x00746480 _$E197
// FUNCTION: STBC 0x00746490 _$E207
// FUNCTION: STBC 0x007464a0 _$E206
// FUNCTION: STBC 0x007464b0 _$E211
// FUNCTION: STBC 0x007464c0 _$E210
// FUNCTION: STBC 0x007464d0 _$E218
// FUNCTION: STBC 0x007464e0 _$E217
// FUNCTION: STBC 0x007464f0 _$E222
// FUNCTION: STBC 0x00746500 _$E221
// FUNCTION: STBC 0x00746510 _$E228
// FUNCTION: STBC 0x00746520 _$E227
// FUNCTION: STBC 0x00746530 _$E232
// FUNCTION: STBC 0x00746540 _$E231
// FUNCTION: STBC 0x00746550 _$E236
// FUNCTION: STBC 0x00746560 _$E235
// FUNCTION: STBC 0x00746570 _$E240
// FUNCTION: STBC 0x00746580 _$E239
// FUNCTION: STBC 0x00746590 _$E244
// FUNCTION: STBC 0x007465a0 _$E243
// FUNCTION: STBC 0x007465b0 _$E248
// FUNCTION: STBC 0x007465c0 _$E247
// FUNCTION: STBC 0x007465d0 _$E252
// FUNCTION: STBC 0x007465e0 _$E251
// FUNCTION: STBC 0x007465f0 _$E256
// FUNCTION: STBC 0x00746600 _$E255
// FUNCTION: STBC 0x00746610 _$E260
// FUNCTION: STBC 0x00746620 _$E259
// FUNCTION: STBC 0x00746630 _$E264
// FUNCTION: STBC 0x00746640 _$E263
// FUNCTION: STBC 0x00746650 _$E269
// FUNCTION: STBC 0x00746660 _$E268
// FUNCTION: STBC 0x00746670 _$E274
// FUNCTION: STBC 0x00746680 _$E273
// FUNCTION: STBC 0x00746690 _$E278
// FUNCTION: STBC 0x007466a0 _$E277
// FUNCTION: STBC 0x007466b0 _$E283
// FUNCTION: STBC 0x007466c0 _$E282
// FUNCTION: STBC 0x007466d0 _$E287
// FUNCTION: STBC 0x007466e0 _$E286
// FUNCTION: STBC 0x007466f0 _$E291
// FUNCTION: STBC 0x00746700 _$E290
// FUNCTION: STBC 0x00746710 _$E295
// FUNCTION: STBC 0x00746720 _$E294
// FUNCTION: STBC 0x00746730 _$E299
// FUNCTION: STBC 0x00746740 _$E298
// FUNCTION: STBC 0x00746750 _$E304
// FUNCTION: STBC 0x00746760 _$E303
// FUNCTION: STBC 0x00746770 _$E308
// FUNCTION: STBC 0x00746780 _$E307
// FUNCTION: STBC 0x00746790 _$E312
// FUNCTION: STBC 0x007467a0 _$E311
// FUNCTION: STBC 0x007467b0 _$E316
// FUNCTION: STBC 0x007467c0 _$E315
// FUNCTION: STBC 0x007467d0 _$E322
// FUNCTION: STBC 0x007467e0 _$E321
// FUNCTION: STBC 0x007467f0 _$E327
// FUNCTION: STBC 0x00746800 _$E326
// FUNCTION: STBC 0x00746810 _$E332
// FUNCTION: STBC 0x00746820 _$E331
// FUNCTION: STBC 0x00746830 _$E336
// FUNCTION: STBC 0x00746840 _$E335
// FUNCTION: STBC 0x00746850 _$E341
// FUNCTION: STBC 0x00746860 _$E340
// FUNCTION: STBC 0x00746870 _$E345
// FUNCTION: STBC 0x00746880 _$E344
// FUNCTION: STBC 0x00746890 _$E349
// FUNCTION: STBC 0x007468a0 _$E348
// FUNCTION: STBC 0x007468b0 _$E354
// FUNCTION: STBC 0x007468c0 _$E353
// FUNCTION: STBC 0x007468d0 _$E358
// FUNCTION: STBC 0x007468e0 _$E357
// FUNCTION: STBC 0x007468f0 _$E363
// FUNCTION: STBC 0x00746900 _$E362
// FUNCTION: STBC 0x00746910 _$E367
// FUNCTION: STBC 0x00746920 _$E366
// FUNCTION: STBC 0x00746930 _$E371
// FUNCTION: STBC 0x00746940 _$E370
// FUNCTION: STBC 0x00746950 _$E376
// FUNCTION: STBC 0x00746960 _$E375
// FUNCTION: STBC 0x00746970 _$E381
// FUNCTION: STBC 0x00746980 _$E380
// FUNCTION: STBC 0x00746990 _$E385
// FUNCTION: STBC 0x007469a0 _$E384
// FUNCTION: STBC 0x007469b0 _$E389
// FUNCTION: STBC 0x007469c0 _$E388
// FUNCTION: STBC 0x007469d0 _$E394
// FUNCTION: STBC 0x007469e0 _$E393
// FUNCTION: STBC 0x007469f0 _$E398
// FUNCTION: STBC 0x00746a00 _$E397
// FUNCTION: STBC 0x00746a10 _$E402
// FUNCTION: STBC 0x00746a20 _$E401
// FUNCTION: STBC 0x00746a30 _$E406
// FUNCTION: STBC 0x00746a40 _$E405
// FUNCTION: STBC 0x00746a50 _$E410
// FUNCTION: STBC 0x00746a60 _$E409
// FUNCTION: STBC 0x00746a70 _$E419
// FUNCTION: STBC 0x00746a80 _$E418
// FUNCTION: STBC 0x00746a90 _$E424
// FUNCTION: STBC 0x00746aa0 _$E423
// FUNCTION: STBC 0x00746ab0 _$E428
// FUNCTION: STBC 0x00746ac0 _$E427
// FUNCTION: STBC 0x00746ad0 _$E433
// FUNCTION: STBC 0x00746ae0 _$E432
// FUNCTION: STBC 0x00746af0 _$E438
// FUNCTION: STBC 0x00746b00 _$E437

// The list's destructor, emitted for the EH unwind of the manager's

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00747020 _$E453
// FUNCTION: STBC 0x00747040 _$E452
// destructor (0x880F90 calls it); the body is NiTList.h's.
// FUNCTION: STBC 0x00746fe0 ??1?$NiTList@PAVTGUITheme@@@@QAE@XZ @game/TGUIThemeManager

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x00746b10 _$E443
// FUNCTION: STBC 0x00746b20 _$E440
// FUNCTION: STBC 0x00746b30 _$E442
// FUNCTION: STBC 0x00746b40 _$E441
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
