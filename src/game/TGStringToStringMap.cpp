/*
===============================================================================

	TGStringToStringMap.cpp

===============================================================================
*/

#include <iostream>

#include "TGStringToStringMap.h"
#include "TGStream.h"

#include <string.h>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0045fa50 _$E32
// FUNCTION: STBC 0x0045fa60 _$E29
// FUNCTION: STBC 0x0045fa70 _$E31
// FUNCTION: STBC 0x0045fa80 _$E30
// FUNCTION: STBC 0x0045fa90 _$E38
// FUNCTION: STBC 0x0045faa0 _$E35
// FUNCTION: STBC 0x0045fab0 _$E37
// FUNCTION: STBC 0x0045fac0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0045fad0 _$E68
// FUNCTION: STBC 0x0045fae0 _$E67
// FUNCTION: STBC 0x0045faf0 _$E72
// FUNCTION: STBC 0x0045fb00 _$E71
// FUNCTION: STBC 0x0045fb10 _$E76
// FUNCTION: STBC 0x0045fb20 _$E75
// FUNCTION: STBC 0x0045fb30 _$E80
// FUNCTION: STBC 0x0045fb40 _$E79
// FUNCTION: STBC 0x0045fb50 _$E84
// FUNCTION: STBC 0x0045fb60 _$E83
// FUNCTION: STBC 0x0045fb70 _$E88
// FUNCTION: STBC 0x0045fb80 _$E87
// FUNCTION: STBC 0x0045fb90 _$E110
// FUNCTION: STBC 0x0045fba0 _$E109
// FUNCTION: STBC 0x0045fbb0 _$E117
// FUNCTION: STBC 0x0045fbc0 _$E116
// FUNCTION: STBC 0x0045fbd0 _$E130
// FUNCTION: STBC 0x0045fbe0 _$E129
// FUNCTION: STBC 0x0045fbf0 _$E135
// FUNCTION: STBC 0x0045fc00 _$E134
// FUNCTION: STBC 0x0045fc10 _$E142
// FUNCTION: STBC 0x0045fc20 _$E141
// FUNCTION: STBC 0x0045fc30 _$E146
// FUNCTION: STBC 0x0045fc40 _$E145
// FUNCTION: STBC 0x0045fc50 _$E150
// FUNCTION: STBC 0x0045fc60 _$E149
// FUNCTION: STBC 0x0045fc70 _$E157
// FUNCTION: STBC 0x0045fc80 _$E156
// FUNCTION: STBC 0x0045fc90 _$E167
// FUNCTION: STBC 0x0045fca0 _$E166
// FUNCTION: STBC 0x0045fcb0 _$E171
// FUNCTION: STBC 0x0045fcc0 _$E170
// FUNCTION: STBC 0x0045fcd0 _$E176
// FUNCTION: STBC 0x0045fce0 _$E175
// FUNCTION: STBC 0x0045fcf0 _$E188
// FUNCTION: STBC 0x0045fd00 _$E187
// FUNCTION: STBC 0x0045fd10 _$E192
// FUNCTION: STBC 0x0045fd20 _$E191
// FUNCTION: STBC 0x0045fd30 _$E196
// FUNCTION: STBC 0x0045fd40 _$E195
// FUNCTION: STBC 0x0045fd50 _$E203
// FUNCTION: STBC 0x0045fd60 _$E202
// FUNCTION: STBC 0x0045fd70 _$E207
// FUNCTION: STBC 0x0045fd80 _$E206
// FUNCTION: STBC 0x0045fd90 _$E213
// FUNCTION: STBC 0x0045fda0 _$E212
// FUNCTION: STBC 0x0045fdb0 _$E217
// FUNCTION: STBC 0x0045fdc0 _$E216
// FUNCTION: STBC 0x0045fdd0 _$E221
// FUNCTION: STBC 0x0045fde0 _$E220
// FUNCTION: STBC 0x0045fdf0 _$E225
// FUNCTION: STBC 0x0045fe00 _$E224
// FUNCTION: STBC 0x0045fe10 _$E229
// FUNCTION: STBC 0x0045fe20 _$E228
// FUNCTION: STBC 0x0045fe60 _$E233
// FUNCTION: STBC 0x0045fe70 _$E232
// FUNCTION: STBC 0x0045fe80 _$E237
// FUNCTION: STBC 0x0045fe90 _$E236
// FUNCTION: STBC 0x0045fea0 _$E241
// FUNCTION: STBC 0x0045feb0 _$E240
// FUNCTION: STBC 0x0045fec0 _$E245
// FUNCTION: STBC 0x0045fed0 _$E244
// FUNCTION: STBC 0x0045fee0 _$E249
// FUNCTION: STBC 0x0045fef0 _$E248
// FUNCTION: STBC 0x0045ff00 _$E253
// FUNCTION: STBC 0x0045ff10 _$E252
// FUNCTION: STBC 0x0045ff20 _$E258
// FUNCTION: STBC 0x0045ff30 _$E257
// FUNCTION: STBC 0x0045ff40 _$E262
// FUNCTION: STBC 0x0045ff50 _$E261
// FUNCTION: STBC 0x0045ff60 _$E267
// FUNCTION: STBC 0x0045ff70 _$E266
// FUNCTION: STBC 0x0045ff80 _$E271
// FUNCTION: STBC 0x0045ff90 _$E270
// FUNCTION: STBC 0x0045ffa0 _$E275
// FUNCTION: STBC 0x0045ffb0 _$E274
// FUNCTION: STBC 0x0045ffc0 _$E279
// FUNCTION: STBC 0x0045ffd0 _$E278
// FUNCTION: STBC 0x0045ffe0 _$E283
// FUNCTION: STBC 0x0045fff0 _$E282
// FUNCTION: STBC 0x00460000 _$E288
// FUNCTION: STBC 0x00460010 _$E287
// FUNCTION: STBC 0x00460020 _$E292
// FUNCTION: STBC 0x00460030 _$E291
// FUNCTION: STBC 0x00460040 _$E296
// FUNCTION: STBC 0x00460050 _$E295
// FUNCTION: STBC 0x00460060 _$E300
// FUNCTION: STBC 0x00460070 _$E299
// FUNCTION: STBC 0x00460080 _$E306
// FUNCTION: STBC 0x00460090 _$E305
// FUNCTION: STBC 0x004600a0 _$E311
// FUNCTION: STBC 0x004600b0 _$E310
// FUNCTION: STBC 0x004600c0 _$E316
// FUNCTION: STBC 0x004600d0 _$E315
// FUNCTION: STBC 0x004600e0 _$E320
// FUNCTION: STBC 0x004600f0 _$E319
// FUNCTION: STBC 0x00460100 _$E325
// FUNCTION: STBC 0x00460110 _$E324
// FUNCTION: STBC 0x00460120 _$E329
// FUNCTION: STBC 0x00460130 _$E328
// FUNCTION: STBC 0x00460140 _$E333
// FUNCTION: STBC 0x00460150 _$E332
// FUNCTION: STBC 0x00460160 _$E338
// FUNCTION: STBC 0x00460170 _$E337
// FUNCTION: STBC 0x00460180 _$E342
// FUNCTION: STBC 0x00460190 _$E341
// FUNCTION: STBC 0x004601a0 _$E347
// FUNCTION: STBC 0x004601b0 _$E346
// FUNCTION: STBC 0x004601c0 _$E351
// FUNCTION: STBC 0x004601d0 _$E350
// FUNCTION: STBC 0x004601e0 _$E355
// FUNCTION: STBC 0x004601f0 _$E354
// FUNCTION: STBC 0x00460200 _$E360
// FUNCTION: STBC 0x00460210 _$E359
// FUNCTION: STBC 0x00460220 _$E365
// FUNCTION: STBC 0x00460230 _$E364
// FUNCTION: STBC 0x00460240 _$E369
// FUNCTION: STBC 0x00460250 _$E368
// FUNCTION: STBC 0x00460260 _$E373
// FUNCTION: STBC 0x00460270 _$E372
// FUNCTION: STBC 0x00460280 _$E377
// FUNCTION: STBC 0x00460290 _$E376
// FUNCTION: STBC 0x004602a0 _$E381
// FUNCTION: STBC 0x004602b0 _$E380
// FUNCTION: STBC 0x004602c0 _$E385
// FUNCTION: STBC 0x004602d0 _$E384
// FUNCTION: STBC 0x004602e0 _$E389
// FUNCTION: STBC 0x004602f0 _$E388
// FUNCTION: STBC 0x00460300 _$E393
// FUNCTION: STBC 0x00460310 _$E392
// FUNCTION: STBC 0x00460320 _$E397
// FUNCTION: STBC 0x00460330 _$E396
// FUNCTION: STBC 0x00460340 _$E402
// FUNCTION: STBC 0x00460350 _$E401
// FUNCTION: STBC 0x00460360 _$E406
// FUNCTION: STBC 0x00460370 _$E405
// FUNCTION: STBC 0x00460380 _$E411
// FUNCTION: STBC 0x00460390 _$E410
// FUNCTION: STBC 0x004603a0 _$E416
// FUNCTION: STBC 0x004603b0 _$E415
// FUNCTION: STBC 0x004603c0 _$E420
// FUNCTION: STBC 0x004603d0 _$E419
// FUNCTION: STBC 0x004603e0 _$E425
// FUNCTION: STBC 0x004603f0 _$E424
// FUNCTION: STBC 0x00460400 _$E429
// FUNCTION: STBC 0x00460410 _$E428

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0045fe30 _$E437
// FUNCTION: STBC 0x0045fe50 _$E436

/*
================
TGStringToStringMap::TGStringToStringMap

An empty map.
================
*/
// FUNCTION: STBC 0x0045f640
TGStringToStringMap::TGStringToStringMap( void ) {
	mappings = NULL;
	names = NULL;
	dests = NULL;
	namesSize = 0;
	destsSize = 0;
	numMappings = 0;
}

/*
================
TGStringToStringMap::~TGStringToStringMap
================
*/
// FUNCTION: STBC 0x0045f660
TGStringToStringMap::~TGStringToStringMap( void ) {
	DeleteMappings();
}

/*
================
TGStringToStringMap::AddMapping

Adds a mapping, keeping the mappings sorted by name; the strings are
copied.
================
*/
// FUNCTION: STBC 0x0045f670
void TGStringToStringMap::AddMapping( char *name, char *dest ) {
	mappings = (Mapping *)realloc( mappings, ( numMappings + 1 ) * sizeof( Mapping ) );

	unsigned int i;
	for ( i = 0; i < numMappings; i++ ) {
		if ( strcmp( names + mappings[i].nameOffset, name ) > 0 ) {
			memmove( &mappings[i + 1], &mappings[i], ( numMappings - i ) * sizeof( Mapping ) );
			break;
		}
	}

	size_t nameLength = strlen( name ) + 1;
	size_t destLength = strlen( dest ) + 1;
	names = (char *)realloc( names, namesSize + nameLength );
	dests = (char *)realloc( dests, destsSize + destLength );
	strcpy( names + namesSize, name );
	strcpy( dests + destsSize, dest );
	mappings[i].nameOffset = namesSize;
	mappings[i].destOffset = destsSize;
	namesSize += nameLength;
	destsSize += destLength;
	numMappings++;
}

/*
================
TGStringToStringMap::GetDest

What the name maps to; NULL for a name that isn't mapped.
================
*/
// FUNCTION: STBC 0x0045f810
char *TGStringToStringMap::GetDest( char *name ) {
	int high = numMappings - 1;
	int low = 0;
	while ( high >= low ) {
		int middle = ( low + high ) >> 1;
		int order = strcmp( names + mappings[middle].nameOffset, name );
		if ( order == 0 ) {
			return dests + mappings[middle].destOffset;
		}
		if ( order < 0 ) {
			low = middle + 1;
		} else {
			high = middle - 1;
		}
	}
	return NULL;
}

/*
================
TGStringToStringMap::DeleteMappings
================
*/
// FUNCTION: STBC 0x0045f8b0
void TGStringToStringMap::DeleteMappings( void ) {
	if ( mappings != NULL ) {
		free( mappings );
		mappings = NULL;
	}
	if ( names != NULL ) {
		free( names );
		names = NULL;
	}
	if ( dests != NULL ) {
		free( dests );
		dests = NULL;
	}
	namesSize = 0;
	destsSize = 0;
	numMappings = 0;
}

/*
================
TGStringToStringMap::Serialize

The two string pools, then the mappings' offsets.
================
*/
// FUNCTION: STBC 0x0045f900
bool TGStringToStringMap::Serialize( TGStream *stream ) {
	stream->WriteLong( namesSize );
	if ( namesSize > 0 ) {
		stream->Write( names, namesSize );
	}
	stream->WriteLong( destsSize );
	if ( destsSize > 0 ) {
		stream->Write( dests, destsSize );
	}
	stream->WriteLong( numMappings );
	for ( unsigned int i = 0; i < numMappings; i++ ) {
		stream->WriteLong( mappings[i].nameOffset );
		stream->WriteLong( mappings[i].destOffset );
	}
	return true;
}

/*
================
TGStringToStringMap::UnSerialize

Reads what Serialize wrote.
================
*/
// FUNCTION: STBC 0x0045f990
bool TGStringToStringMap::UnSerialize( TGStream *stream ) {
	unsigned int i;

	names = NULL;
	namesSize = stream->ReadLong();
	if ( namesSize > 0 ) {
		names = (char *)malloc( namesSize );
		stream->Read( names, namesSize );
	}
	dests = NULL;
	destsSize = stream->ReadLong();
	if ( destsSize > 0 ) {
		dests = (char *)malloc( destsSize );
		stream->Read( dests, destsSize );
	}
	numMappings = stream->ReadLong();
	mappings = (Mapping *)malloc( numMappings * sizeof( Mapping ) );
	for ( i = 0; i < numMappings; i++ ) {
		mappings[i].nameOffset = stream->ReadLong();
		mappings[i].destOffset = stream->ReadLong();
	}
	return true;
}
