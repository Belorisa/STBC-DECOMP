/*
===============================================================================

	TGFontManager.cpp

===============================================================================
*/

#include <iostream>
#include <stdio.h>
#include <string.h>

#include "TGFontManager.h"
#include "NiMain.h"
#include "TGFontGroup.h"
#include "TGIconManager.h"
#include "TGStream.h"
#include "PyEmbed.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00733e90 _$E32
// FUNCTION: STBC 0x00733ea0 _$E29
// FUNCTION: STBC 0x00733eb0 _$E31
// FUNCTION: STBC 0x00733ec0 _$E30
// FUNCTION: STBC 0x00733ed0 _$E38
// FUNCTION: STBC 0x00733ee0 _$E35
// FUNCTION: STBC 0x00733ef0 _$E37
// FUNCTION: STBC 0x00733f00 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00733f10 _$E68
// FUNCTION: STBC 0x00733f20 _$E67
// FUNCTION: STBC 0x00733f30 _$E72
// FUNCTION: STBC 0x00733f40 _$E71
// FUNCTION: STBC 0x00733f50 _$E76
// FUNCTION: STBC 0x00733f60 _$E75
// FUNCTION: STBC 0x00733f70 _$E80
// FUNCTION: STBC 0x00733f80 _$E79
// FUNCTION: STBC 0x00733f90 _$E84
// FUNCTION: STBC 0x00733fa0 _$E83
// FUNCTION: STBC 0x00733fb0 _$E88
// FUNCTION: STBC 0x00733fc0 _$E87
// FUNCTION: STBC 0x00733fd0 _$E110
// FUNCTION: STBC 0x00733fe0 _$E109
// FUNCTION: STBC 0x00733ff0 _$E117
// FUNCTION: STBC 0x00734000 _$E116
// FUNCTION: STBC 0x00734010 _$E130
// FUNCTION: STBC 0x00734020 _$E129
// FUNCTION: STBC 0x00734030 _$E135
// FUNCTION: STBC 0x00734040 _$E134
// FUNCTION: STBC 0x00734050 _$E142
// FUNCTION: STBC 0x00734060 _$E141
// FUNCTION: STBC 0x00734070 _$E146
// FUNCTION: STBC 0x00734080 _$E145
// FUNCTION: STBC 0x00734090 _$E150
// FUNCTION: STBC 0x007340a0 _$E149
// FUNCTION: STBC 0x007340b0 _$E157
// FUNCTION: STBC 0x007340c0 _$E156
// FUNCTION: STBC 0x007340d0 _$E167
// FUNCTION: STBC 0x007340e0 _$E166
// FUNCTION: STBC 0x007340f0 _$E171
// FUNCTION: STBC 0x00734100 _$E170
// FUNCTION: STBC 0x00734110 _$E176
// FUNCTION: STBC 0x00734120 _$E175
// FUNCTION: STBC 0x00734130 _$E188
// FUNCTION: STBC 0x00734140 _$E187
// FUNCTION: STBC 0x00734150 _$E192
// FUNCTION: STBC 0x00734160 _$E191
// FUNCTION: STBC 0x00734170 _$E196
// FUNCTION: STBC 0x00734180 _$E195
// FUNCTION: STBC 0x00734190 _$E203
// FUNCTION: STBC 0x007341a0 _$E202
// FUNCTION: STBC 0x007341b0 _$E207
// FUNCTION: STBC 0x007341c0 _$E206
// FUNCTION: STBC 0x007341d0 _$E213
// FUNCTION: STBC 0x007341e0 _$E212
// FUNCTION: STBC 0x007341f0 _$E217
// FUNCTION: STBC 0x00734200 _$E216
// FUNCTION: STBC 0x00734210 _$E221
// FUNCTION: STBC 0x00734220 _$E220
// FUNCTION: STBC 0x00734230 _$E225
// FUNCTION: STBC 0x00734240 _$E224
// FUNCTION: STBC 0x00734250 _$E229
// FUNCTION: STBC 0x00734260 _$E228
// FUNCTION: STBC 0x00734270 _$E233
// FUNCTION: STBC 0x00734280 _$E232
// FUNCTION: STBC 0x00734290 _$E237
// FUNCTION: STBC 0x007342a0 _$E236
// FUNCTION: STBC 0x007342b0 _$E241
// FUNCTION: STBC 0x007342c0 _$E240
// FUNCTION: STBC 0x007342d0 _$E245
// FUNCTION: STBC 0x007342e0 _$E244
// FUNCTION: STBC 0x007342f0 _$E249
// FUNCTION: STBC 0x00734300 _$E248
// FUNCTION: STBC 0x00734310 _$E253
// FUNCTION: STBC 0x00734320 _$E252
// FUNCTION: STBC 0x00734330 _$E258
// FUNCTION: STBC 0x00734340 _$E257
// FUNCTION: STBC 0x00734350 _$E262
// FUNCTION: STBC 0x00734360 _$E261
// FUNCTION: STBC 0x00734370 _$E267
// FUNCTION: STBC 0x00734380 _$E266
// FUNCTION: STBC 0x00734390 _$E271
// FUNCTION: STBC 0x007343a0 _$E270
// FUNCTION: STBC 0x007343b0 _$E275
// FUNCTION: STBC 0x007343c0 _$E274
// FUNCTION: STBC 0x007343d0 _$E279
// FUNCTION: STBC 0x007343e0 _$E278
// FUNCTION: STBC 0x007343f0 _$E283
// FUNCTION: STBC 0x00734400 _$E282
// FUNCTION: STBC 0x00734410 _$E288
// FUNCTION: STBC 0x00734420 _$E287
// FUNCTION: STBC 0x00734430 _$E292
// FUNCTION: STBC 0x00734440 _$E291
// FUNCTION: STBC 0x00734450 _$E296
// FUNCTION: STBC 0x00734460 _$E295
// FUNCTION: STBC 0x00734470 _$E300
// FUNCTION: STBC 0x00734480 _$E299
// FUNCTION: STBC 0x00734490 _$E306
// FUNCTION: STBC 0x007344a0 _$E305
// FUNCTION: STBC 0x007344b0 _$E311
// FUNCTION: STBC 0x007344c0 _$E310
// FUNCTION: STBC 0x007344d0 _$E316
// FUNCTION: STBC 0x007344e0 _$E315
// FUNCTION: STBC 0x007344f0 _$E320
// FUNCTION: STBC 0x00734500 _$E319
// FUNCTION: STBC 0x00734510 _$E325
// FUNCTION: STBC 0x00734520 _$E324
// FUNCTION: STBC 0x00734530 _$E329
// FUNCTION: STBC 0x00734540 _$E328
// FUNCTION: STBC 0x00734550 _$E333
// FUNCTION: STBC 0x00734560 _$E332
// FUNCTION: STBC 0x00734570 _$E338
// FUNCTION: STBC 0x00734580 _$E337
// FUNCTION: STBC 0x00734590 _$E342
// FUNCTION: STBC 0x007345a0 _$E341
// FUNCTION: STBC 0x007345b0 _$E347
// FUNCTION: STBC 0x007345c0 _$E346
// FUNCTION: STBC 0x007345d0 _$E351
// FUNCTION: STBC 0x007345e0 _$E350
// FUNCTION: STBC 0x007345f0 _$E355
// FUNCTION: STBC 0x00734600 _$E354
// FUNCTION: STBC 0x00734610 _$E360
// FUNCTION: STBC 0x00734620 _$E359
// FUNCTION: STBC 0x00734630 _$E365
// FUNCTION: STBC 0x00734640 _$E364
// FUNCTION: STBC 0x00734650 _$E369
// FUNCTION: STBC 0x00734660 _$E368
// FUNCTION: STBC 0x00734670 _$E373
// FUNCTION: STBC 0x00734680 _$E372
// FUNCTION: STBC 0x00734690 _$E377
// FUNCTION: STBC 0x007346a0 _$E376
// FUNCTION: STBC 0x007346b0 _$E381
// FUNCTION: STBC 0x007346c0 _$E380
// FUNCTION: STBC 0x007346d0 _$E385
// FUNCTION: STBC 0x007346e0 _$E384
// FUNCTION: STBC 0x007346f0 _$E389
// FUNCTION: STBC 0x00734700 _$E388
// FUNCTION: STBC 0x00734710 _$E393
// FUNCTION: STBC 0x00734720 _$E392
// FUNCTION: STBC 0x00734730 _$E397
// FUNCTION: STBC 0x00734740 _$E396
// FUNCTION: STBC 0x00734750 _$E402
// FUNCTION: STBC 0x00734760 _$E401
// FUNCTION: STBC 0x00734770 _$E406
// FUNCTION: STBC 0x00734780 _$E405
// FUNCTION: STBC 0x00734790 _$E411
// FUNCTION: STBC 0x007347a0 _$E410
// FUNCTION: STBC 0x007347b0 _$E416
// FUNCTION: STBC 0x007347c0 _$E415

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x007347d0 _$E442
// FUNCTION: STBC 0x007347e0 _$E439
// FUNCTION: STBC 0x007347f0 _$E441
// FUNCTION: STBC 0x00734800 _$E440

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00735b70 _$E451
// FUNCTION: STBC 0x00735b90 _$E450
// DATA: STBC 0x0099d8e0
TGFontManager g_kFontManager;

/*
================
TGFontManager::TGFontManager
================
*/
// FUNCTION: STBC 0x00734810
TGFontManager::TGFontManager( void ) : families( 2 ) {
	defaultFontName = NULL;
	defaultFontSize = 0.0f;
}

/*
================
TGFontManager::~TGFontManager

Deletes the families and the default font's name.
================
*/
// FUNCTION: STBC 0x00734840
TGFontManager::~TGFontManager( void ) {
	NiTListIterator pos = families.GetHeadPos();
	while ( pos ) {
		delete families.GetNext( pos );
	}
	if ( defaultFontName ) {
		delete [] defaultFontName;
	}
}

/*
================
TGFontFamily::TGFontFamily
================
*/
// FUNCTION: STBC 0x007348f0
TGFontFamily::TGFontFamily( char *name_ ) : registrations( 2 ), fontGroups( 2 ) {
	if ( name_ == NULL ) {
		name = NULL;
	} else {
		name = new char[strlen( name_ ) + 1];
		strcpy( name, name_ );
	}
}

/*
================
TGFontFamily::~TGFontFamily

The registrations and the groups belong to the managers; only the lists'
items are freed here.
================
*/
// FUNCTION: STBC 0x007349b0
TGFontFamily::~TGFontFamily( void ) {
	delete [] name;
}

/*
================
TGFontManager::RegisterFont

Registers size of the font name, which the script module's function
creates on demand; the first font registered becomes the default.
================
*/
// FUNCTION: STBC 0x00734a30
void TGFontManager::RegisterFont( char *name, float size, char *module, char *function ) {
	TGFontFamily *family = NULL;
	NiTListIterator pos = families.GetHeadPos();
	while ( pos ) {
		family = families.GetNext( pos );
		if ( strcmp( name, family->name ) == 0 ) {
			break;
		}
		family = NULL;
	}
	if ( family == NULL ) {
		family = new TGFontFamily( name );
		families.AddTail( family );
	}
	family->RegisterSize( size, module, function );

	if ( defaultFontName == NULL ) {
		defaultFontName = new char[strlen( name ) + 1];
		strcpy( defaultFontName, name );
		defaultFontSize = size;
	}
}

/*
================
TGFontFamily::RegisterSize

Records that the script module's function creates the family's font of
this size, and registers the icon group of that name ("<name><size>").
================
*/
// FUNCTION: STBC 0x00734c20
void TGFontFamily::RegisterSize( float size, char *module, char *function ) {
	TGFontRegistration *registration = new TGFontRegistration( name, module, function, size );
	registrations.AddTail( registration );

	char groupName[128];
	sprintf( groupName, "%s%.2f", name, size );
	g_kIconManager.RegisterIconGroup( groupName, module, function );
}

/*
================
TGFontManager::CreateFontGroup

A new, empty group of the font name in size; the caller adds it.
================
*/
// FUNCTION: STBC 0x00734db0
TGFontGroup *TGFontManager::CreateFontGroup( char *name, float size ) {
	return new TGFontGroup( name, size );
}

/*
================
TGFontManager::AddFontGroup

Gives group to the family of its font; nothing when the font is not
registered.
================
*/
// FUNCTION: STBC 0x00734e20
void TGFontManager::AddFontGroup( TGFontGroup *group ) {
	NiTListIterator pos = families.GetHeadPos();
	while ( pos ) {
		TGFontFamily *family = families.GetNext( pos );
		if ( strcmp( group->GetFontName(), family->name ) == 0 ) {
			family->AddFontGroup( group );
			return;
		}
	}
}

/*
================
TGFontFamily::AddFontGroup

Adds a loaded group to the family and to the icon manager's groups.
================
*/
// FUNCTION: STBC 0x00734e90 ?AddFontGroup@TGFontFamily@@QAEXPAVTGFontGroup@@@Z
void TGFontFamily::AddFontGroup( TGFontGroup *group ) {
	// BUG: walks the whole list and does nothing with the groups it passes.
	NiTListIterator pos = fontGroups.GetHeadPos();
	while ( pos ) {
		fontGroups.GetNext( pos );
	}
	fontGroups.AddTail( group );
	g_kIconManager.AddIconGroup( group );
}

/*
================
TGFontManager::SetDefaultFont

The font a paragraph falls back on when its own is not found.
================
*/
// FUNCTION: STBC 0x00734f10
void TGFontManager::SetDefaultFont( char *name, float size ) {
	if ( defaultFontName ) {
		delete [] defaultFontName;
	}
	defaultFontName = new char[strlen( name ) + 1];
	strcpy( defaultFontName, name );
	defaultFontSize = size;
}

/*
================
TGFontManager::GetFontGroup

The group of the font name in size, loaded on demand; NULL when no font of
that name is registered.
================
*/
// FUNCTION: STBC 0x00734f70
TGFontGroup *TGFontManager::GetFontGroup( char *name, float size ) {
	if ( name ) {
		NiTListIterator pos = families.GetHeadPos();
		while ( pos ) {
			TGFontFamily *family = families.GetNext( pos );
			if ( family && strcmp( name, family->name ) == 0 ) {
				return family->GetFontGroup( size );
			}
		}
	}
	return NULL;
}

/*
================
TGFontFamily::GetFontGroup

The family's group of this size. One not loaded yet is made from the
registration of that size, else of twice the size, else of the largest
size: its script function creates that group, which is then copied at the
size asked for and handed to the font manager.
================
*/
// FUNCTION: STBC 0x00734fe0
TGFontGroup *TGFontFamily::GetFontGroup( float size ) {
	TGFontGroup *group = FindFontGroup( size );
	if ( group != NULL ) {
		return group;
	}

	TGFontRegistration *best = NULL;
	NiTListIterator pos = registrations.GetHeadPos();
	while ( pos ) {
		TGFontRegistration *registration = registrations.GetNext( pos );
		if ( registration->size == size ) {
			best = registration;
			break;
		}
		float twice = size * 2.0f;
		if ( registration->size == twice ) {
			best = registration;
		} else if ( best == NULL || ( best->size != twice && registration->size > best->size ) ) {
			best = registration;
		}
	}

	// BUG: a family with no registrations dereferences NULL here
	group = FindFontGroup( best->size );
	if ( group == NULL ) {
		PyEmbed::CallFunction( best->module, best->function, NULL, NULL, "(O)", Py_None );
		group = FindFontGroup( best->size );
	}
	if ( group->GetFontSize() != size ) {
		TGFontGroup *scaled = new TGFontGroup( NULL, 0.0f );
		group->CopyScaled( scaled, size );
		g_kFontManager.AddFontGroup( scaled );
		group = scaled;
	}
	return group;
}

/*
================
TGFontFamily::FindFontGroup
================
*/
// FUNCTION: STBC 0x00735120
TGFontGroup *TGFontFamily::FindFontGroup( float size ) {
	NiTListIterator pos = fontGroups.GetHeadPos();
	while ( pos ) {
		TGFontGroup *group = fontGroups.GetNext( pos );
		if ( group != NULL && group->GetFontSize() == size ) {
			return group;
		}
	}
	return NULL;
}

/*
================
TGFontManager::Purge

Deletes the font groups nothing holds.
================
*/
// FUNCTION: STBC 0x00735150
void TGFontManager::Purge( void ) {
	NiTListIterator pos = families.GetHeadPos();
	while ( pos ) {
		families.GetNext( pos )->Purge();
	}
}

/*
================
TGFontFamily::Purge

Deletes the groups nothing holds.
================
*/
// FUNCTION: STBC 0x00735170 ?Purge@TGFontFamily@@QAEXXZ
void TGFontFamily::Purge( void ) {
	NiTListIterator pos = fontGroups.GetHeadPos();
	while ( pos ) {
		TGFontGroup *group = fontGroups.Get( pos );
		// BUG: a missing group never moves the position on, so the loop would not end.
		if ( group != NULL ) {
			if ( group->GetRefCount() == 0 ) {
				fontGroups.RemovePos( pos );
				delete group;
			} else {
				pos = fontGroups.GetNextPos( pos );
			}
		}
	}
}

/*
================
TGFontManager::RemoveGroup

Takes group out of the family of its font (the group's destructor calls
this).
================
*/
// FUNCTION: STBC 0x00735280
void TGFontManager::RemoveGroup( TGFontGroup *group ) {
	NiTListIterator pos = families.GetHeadPos();
	while ( pos ) {
		TGFontFamily *family = families.GetNext( pos );
		if ( strcmp( family->name, group->GetFontName() ) == 0 ) {
			family->RemoveGroup( group );
			return;
		}
	}
}

/*
================
TGFontFamily::RemoveGroup

Takes the group out of the family without deleting it.
================
*/
// FUNCTION: STBC 0x007352f0 ?RemoveGroup@TGFontFamily@@QAEXPAVTGFontGroup@@@Z
void TGFontFamily::RemoveGroup( TGFontGroup *group ) {
	NiTListIterator pos = fontGroups.GetHeadPos();
	while ( pos ) {
		TGFontGroup *candidate = fontGroups.GetNext( pos );
		if ( candidate == group ) {
			fontGroups.Remove( candidate );
			return;
		}
	}
}

/*
================
TGFontManager::Serialize

The families, then the default font's name and size.
================
*/
// FUNCTION: STBC 0x00735410
bool TGFontManager::Serialize( TGStream *stream ) {
	stream->WriteLong( families.GetSize() );
	NiTListIterator pos = families.GetHeadPos();
	while ( pos != NULL ) {
		families.GetNext( pos )->Serialize( stream );
	}
	stream->WriteAllocatedString( defaultFontName );
	stream->WriteFloat( defaultFontSize );
	return true;
}

/*
================
TGFontFamily::Serialize

The name, the registrations and the groups.
================
*/
// FUNCTION: STBC 0x00735460
bool TGFontFamily::Serialize( TGStream *stream ) {
	stream->WriteAllocatedString( name );
	stream->WriteLong( registrations.GetSize() );
	NiTListIterator pos = registrations.GetHeadPos();
	while ( pos != NULL ) {
		registrations.GetNext( pos )->Serialize( stream );
	}
	stream->WriteLong( fontGroups.GetSize() );
	pos = fontGroups.GetHeadPos();
	while ( pos != NULL ) {
		fontGroups.GetNext( pos )->Serialize( stream );
	}
	return true;
}

/*
================
TGFontRegistration::Serialize

The registration, then the size.
================
*/
// FUNCTION: STBC 0x007354d0
bool TGFontRegistration::Serialize( TGStream *stream ) {
	// BUG: reads the registration's strings from the stream it should
	// write them to (TGIconGroupRegistration::UnSerialize).
	if ( !TGIconGroupRegistration::UnSerialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( size );
	return true;
}

/*
================
TGFontManager::UnSerialize

Reads what Serialize wrote.
================
*/
// FUNCTION: STBC 0x00735500
bool TGFontManager::UnSerialize( TGStream *stream ) {
	int count = stream->ReadLong();
	for ( int i = count; i > 0; i-- ) {
		TGFontFamily *family = new TGFontFamily( NULL );
		family->UnSerialize( stream );
		families.AddTail( family );
	}
	defaultFontName = stream->ReadAllocatedString( -1 );
	defaultFontSize = stream->ReadFloat();
	return true;
}

/*
================
TGFontFamily::UnSerialize

Reads what Serialize wrote.
================
*/
// FUNCTION: STBC 0x00735660
bool TGFontFamily::UnSerialize( TGStream *stream ) {
	name = stream->ReadAllocatedString( -1 );
	int count = stream->ReadLong();
	int i;
	for ( i = count; i > 0; i-- ) {
		TGFontRegistration *registration = new TGFontRegistration;
		registration->UnSerialize( stream );
		registrations.AddTail( registration );
	}
	count = stream->ReadLong();
	for ( i = count; i > 0; i-- ) {
		TGFontGroup *group = new TGFontGroup;
		group->UnSerialize( stream );
		fontGroups.AddTail( group );
	}
	return true;
}

/*
================
TGFontRegistration::UnSerialize

Reads what Serialize should have written.
================
*/
// FUNCTION: STBC 0x007358e0
bool TGFontRegistration::UnSerialize( TGStream *stream ) {
	if ( !TGIconGroupRegistration::UnSerialize( stream ) ) {
		return false;
	}
	size = stream->ReadFloat();
	return true;
}

/*
================
TGFontManager::ForgetAll

Forgets the font families and the default font without deleting them.
================
*/
// FUNCTION: STBC 0x00735910
void TGFontManager::ForgetAll( void ) {
	families.RemoveAll();
	defaultFontName = NULL;
	defaultFontSize = 0.0f;
}
