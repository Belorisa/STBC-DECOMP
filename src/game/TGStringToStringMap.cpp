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
// FUNCTION: STBC 0x0045fad0 _$E52
// FUNCTION: STBC 0x0045fae0 _$E51
// FUNCTION: STBC 0x0045faf0 _$E56
// FUNCTION: STBC 0x0045fb00 _$E55
// FUNCTION: STBC 0x0045fb10 _$E60
// FUNCTION: STBC 0x0045fb20 _$E59
// FUNCTION: STBC 0x0045fb30 _$E64
// FUNCTION: STBC 0x0045fb40 _$E63
// FUNCTION: STBC 0x0045fb50 _$E68
// FUNCTION: STBC 0x0045fb60 _$E67
// FUNCTION: STBC 0x0045fb70 _$E72
// FUNCTION: STBC 0x0045fb80 _$E71
// FUNCTION: STBC 0x0045fb90 _$E94
// FUNCTION: STBC 0x0045fba0 _$E93
// FUNCTION: STBC 0x0045fbb0 _$E101
// FUNCTION: STBC 0x0045fbc0 _$E100
// FUNCTION: STBC 0x0045fbd0 _$E114
// FUNCTION: STBC 0x0045fbe0 _$E113
// FUNCTION: STBC 0x0045fbf0 _$E119
// FUNCTION: STBC 0x0045fc00 _$E118
// FUNCTION: STBC 0x0045fc10 _$E206
// FUNCTION: STBC 0x0045fc20 _$E205
// FUNCTION: STBC 0x0045fc30 _$E210
// FUNCTION: STBC 0x0045fc40 _$E209
// FUNCTION: STBC 0x0045fc50 _$E214
// FUNCTION: STBC 0x0045fc60 _$E213
// FUNCTION: STBC 0x0045fc70 _$E221
// FUNCTION: STBC 0x0045fc80 _$E220
// FUNCTION: STBC 0x0045fc90 _$E243
// FUNCTION: STBC 0x0045fca0 _$E242
// FUNCTION: STBC 0x0045fcb0 _$E247
// FUNCTION: STBC 0x0045fcc0 _$E246
// FUNCTION: STBC 0x0045fcd0 _$E124
// FUNCTION: STBC 0x0045fce0 _$E123
// FUNCTION: STBC 0x0045fcf0 _$E232
// FUNCTION: STBC 0x0045fd00 _$E231
// FUNCTION: STBC 0x0045fd10 _$E236
// FUNCTION: STBC 0x0045fd20 _$E235
// FUNCTION: STBC 0x0045fd30 _$E259
// FUNCTION: STBC 0x0045fd40 _$E258
// FUNCTION: STBC 0x0045fd50 _$E266
// FUNCTION: STBC 0x0045fd60 _$E265
// FUNCTION: STBC 0x0045fd70 _$E306
// FUNCTION: STBC 0x0045fd80 _$E305
// FUNCTION: STBC 0x0045fd90 _$E312
// FUNCTION: STBC 0x0045fda0 _$E311
// FUNCTION: STBC 0x0045fdb0 _$E251
// FUNCTION: STBC 0x0045fdc0 _$E250
// FUNCTION: STBC 0x0045fdd0 _$E255
// FUNCTION: STBC 0x0045fde0 _$E254
// FUNCTION: STBC 0x0045fdf0 _$E270
// FUNCTION: STBC 0x0045fe00 _$E269
// FUNCTION: STBC 0x0045fe10 _$E274
// FUNCTION: STBC 0x0045fe20 _$E273
// FUNCTION: STBC 0x0045fe60 _$E278
// FUNCTION: STBC 0x0045fe70 _$E277
// FUNCTION: STBC 0x0045fe80 _$E282
// FUNCTION: STBC 0x0045fe90 _$E281
// FUNCTION: STBC 0x0045fea0 _$E286
// FUNCTION: STBC 0x0045feb0 _$E285
// FUNCTION: STBC 0x0045fec0 _$E290
// FUNCTION: STBC 0x0045fed0 _$E289
// FUNCTION: STBC 0x0045fee0 _$E294
// FUNCTION: STBC 0x0045fef0 _$E293
// FUNCTION: STBC 0x0045ff00 _$E298
// FUNCTION: STBC 0x0045ff10 _$E297
// FUNCTION: STBC 0x0045ff20 _$E129
// FUNCTION: STBC 0x0045ff30 _$E128
// FUNCTION: STBC 0x0045ff40 _$E302
// FUNCTION: STBC 0x0045ff50 _$E301
// FUNCTION: STBC 0x0045ff60 _$E134
// FUNCTION: STBC 0x0045ff70 _$E133
// FUNCTION: STBC 0x0045ff80 _$E316
// FUNCTION: STBC 0x0045ff90 _$E315
// FUNCTION: STBC 0x0045ffa0 _$E320
// FUNCTION: STBC 0x0045ffb0 _$E319
// FUNCTION: STBC 0x0045ffc0 _$E324
// FUNCTION: STBC 0x0045ffd0 _$E323
// FUNCTION: STBC 0x0045ffe0 _$E328
// FUNCTION: STBC 0x0045fff0 _$E327
// FUNCTION: STBC 0x00460000 _$E143
// FUNCTION: STBC 0x00460010 _$E142
// FUNCTION: STBC 0x00460020 _$E332
// FUNCTION: STBC 0x00460030 _$E331
// FUNCTION: STBC 0x00460040 _$E336
// FUNCTION: STBC 0x00460050 _$E335
// FUNCTION: STBC 0x00460060 _$E340
// FUNCTION: STBC 0x00460070 _$E339
// FUNCTION: STBC 0x00460080 _$E149
// FUNCTION: STBC 0x00460090 _$E148
// FUNCTION: STBC 0x004600a0 _$E154
// FUNCTION: STBC 0x004600b0 _$E153
// FUNCTION: STBC 0x004600c0 _$E164
// FUNCTION: STBC 0x004600d0 _$E163
// FUNCTION: STBC 0x004600e0 _$E344
// FUNCTION: STBC 0x004600f0 _$E343
// FUNCTION: STBC 0x00460100 _$E169
// FUNCTION: STBC 0x00460110 _$E168
// FUNCTION: STBC 0x00460120 _$E348
// FUNCTION: STBC 0x00460130 _$E347
// FUNCTION: STBC 0x00460140 _$E352
// FUNCTION: STBC 0x00460150 _$E351
// FUNCTION: STBC 0x00460160 _$E174
// FUNCTION: STBC 0x00460170 _$E173
// FUNCTION: STBC 0x00460180 _$E356
// FUNCTION: STBC 0x00460190 _$E355
// FUNCTION: STBC 0x004601a0 _$E159
// FUNCTION: STBC 0x004601b0 _$E158
// FUNCTION: STBC 0x004601c0 _$E360
// FUNCTION: STBC 0x004601d0 _$E359
// FUNCTION: STBC 0x004601e0 _$E364
// FUNCTION: STBC 0x004601f0 _$E363
// FUNCTION: STBC 0x00460200 _$E179
// FUNCTION: STBC 0x00460210 _$E178
// FUNCTION: STBC 0x00460220 _$E184
// FUNCTION: STBC 0x00460230 _$E183
// FUNCTION: STBC 0x00460240 _$E368
// FUNCTION: STBC 0x00460250 _$E367
// FUNCTION: STBC 0x00460260 _$E372
// FUNCTION: STBC 0x00460270 _$E371
// FUNCTION: STBC 0x00460280 _$E376
// FUNCTION: STBC 0x00460290 _$E375
// FUNCTION: STBC 0x004602a0 _$E380
// FUNCTION: STBC 0x004602b0 _$E379
// FUNCTION: STBC 0x004602c0 _$E384
// FUNCTION: STBC 0x004602d0 _$E383
// FUNCTION: STBC 0x004602e0 _$E388
// FUNCTION: STBC 0x004602f0 _$E387
// FUNCTION: STBC 0x00460300 _$E392
// FUNCTION: STBC 0x00460310 _$E391
// FUNCTION: STBC 0x00460320 _$E396
// FUNCTION: STBC 0x00460330 _$E395
// FUNCTION: STBC 0x00460340 _$E189
// FUNCTION: STBC 0x00460350 _$E188
// FUNCTION: STBC 0x00460360 _$E400
// FUNCTION: STBC 0x00460370 _$E399
// FUNCTION: STBC 0x00460380 _$E194
// FUNCTION: STBC 0x00460390 _$E193
// FUNCTION: STBC 0x004603a0 _$E199
// FUNCTION: STBC 0x004603b0 _$E198
// FUNCTION: STBC 0x004603c0 _$E404
// FUNCTION: STBC 0x004603d0 _$E403
// FUNCTION: STBC 0x004603e0 _$E409
// FUNCTION: STBC 0x004603f0 _$E408
// FUNCTION: STBC 0x00460400 _$E413
// FUNCTION: STBC 0x00460410 _$E412

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0045fe30 _$E421
// FUNCTION: STBC 0x0045fe50 _$E420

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
