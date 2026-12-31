/*
===============================================================================

	TGTraceStream.cpp

	The trace stream's configuration file and its outputs.

===============================================================================
*/

// <iostream>'s statics: the ios_base::Init and _Winit quads and the locale
// id pair.
// FUNCTION: STBC 0x00723670 _$E36
// FUNCTION: STBC 0x00723680 _$E33
// FUNCTION: STBC 0x00723690 _$E35
// FUNCTION: STBC 0x007236a0 _$E34
// FUNCTION: STBC 0x007236b0 _$E42
// FUNCTION: STBC 0x007236c0 _$E39
// FUNCTION: STBC 0x007236d0 _$E41
// FUNCTION: STBC 0x007236e0 _$E40
// FUNCTION: STBC 0x007238a0 _$E483
// FUNCTION: STBC 0x007238c0 _$E482
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "TGTraceStream.h"
#include "TGSystemWrapperClass.h"
#include "PyEmbed.h"
#include "NiMain.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00723720 _$E99
// FUNCTION: STBC 0x00723730 _$E98
// FUNCTION: STBC 0x00723740 _$E103
// FUNCTION: STBC 0x00723750 _$E102
// FUNCTION: STBC 0x00723800 _$E123
// FUNCTION: STBC 0x00723810 _$E122
// FUNCTION: STBC 0x00723820 _$E127
// FUNCTION: STBC 0x00723830 _$E126
// FUNCTION: STBC 0x00723840 _$E131
// FUNCTION: STBC 0x00723850 _$E130
// FUNCTION: STBC 0x00723860 _$E135
// FUNCTION: STBC 0x00723870 _$E134
// FUNCTION: STBC 0x00723880 _$E141
// FUNCTION: STBC 0x00723890 _$E140
// FUNCTION: STBC 0x007238d0 _$E152
// FUNCTION: STBC 0x007238e0 _$E151
// FUNCTION: STBC 0x007238f0 _$E166
// FUNCTION: STBC 0x00723900 _$E165
// FUNCTION: STBC 0x00723910 _$E171
// FUNCTION: STBC 0x00723920 _$E170
// FUNCTION: STBC 0x00723930 _$E180
// FUNCTION: STBC 0x00723940 _$E179
// FUNCTION: STBC 0x00723950 _$E184
// FUNCTION: STBC 0x00723960 _$E183
// FUNCTION: STBC 0x00723970 _$E191
// FUNCTION: STBC 0x00723980 _$E190
// FUNCTION: STBC 0x00723990 _$E198
// FUNCTION: STBC 0x007239a0 _$E197
// FUNCTION: STBC 0x007239b0 _$E208
// FUNCTION: STBC 0x007239c0 _$E207
// FUNCTION: STBC 0x007239d0 _$E212
// FUNCTION: STBC 0x007239e0 _$E211
// FUNCTION: STBC 0x007239f0 _$E217
// FUNCTION: STBC 0x00723a00 _$E216
// FUNCTION: STBC 0x00723a10 _$E222
// FUNCTION: STBC 0x00723a20 _$E221
// FUNCTION: STBC 0x00723a30 _$E231
// FUNCTION: STBC 0x00723a40 _$E230
// FUNCTION: STBC 0x00723a50 _$E235
// FUNCTION: STBC 0x00723a60 _$E234
// FUNCTION: STBC 0x00723a70 _$E242
// FUNCTION: STBC 0x00723a80 _$E241
// FUNCTION: STBC 0x00723a90 _$E246
// FUNCTION: STBC 0x00723aa0 _$E245
// FUNCTION: STBC 0x00723ab0 _$E252
// FUNCTION: STBC 0x00723ac0 _$E251
// FUNCTION: STBC 0x00723ad0 _$E256
// FUNCTION: STBC 0x00723ae0 _$E255
// FUNCTION: STBC 0x00723af0 _$E260
// FUNCTION: STBC 0x00723b00 _$E259
// FUNCTION: STBC 0x00723b10 _$E264
// FUNCTION: STBC 0x00723b20 _$E263
// FUNCTION: STBC 0x00723b30 _$E268
// FUNCTION: STBC 0x00723b40 _$E267
// FUNCTION: STBC 0x00723b50 _$E272
// FUNCTION: STBC 0x00723b60 _$E271
// FUNCTION: STBC 0x00723b70 _$E276
// FUNCTION: STBC 0x00723b80 _$E275
// FUNCTION: STBC 0x00723b90 _$E280
// FUNCTION: STBC 0x00723ba0 _$E279
// FUNCTION: STBC 0x00723bb0 _$E284
// FUNCTION: STBC 0x00723bc0 _$E283
// FUNCTION: STBC 0x00723bd0 _$E288
// FUNCTION: STBC 0x00723be0 _$E287
// FUNCTION: STBC 0x00723bf0 _$E293
// FUNCTION: STBC 0x00723c00 _$E292
// FUNCTION: STBC 0x00723c10 _$E298
// FUNCTION: STBC 0x00723c20 _$E297
// FUNCTION: STBC 0x00723c30 _$E302
// FUNCTION: STBC 0x00723c40 _$E301
// FUNCTION: STBC 0x00723c50 _$E307
// FUNCTION: STBC 0x00723c60 _$E306
// FUNCTION: STBC 0x00723c70 _$E311
// FUNCTION: STBC 0x00723c80 _$E310
// FUNCTION: STBC 0x00723c90 _$E315
// FUNCTION: STBC 0x00723ca0 _$E314
// FUNCTION: STBC 0x00723cb0 _$E319
// FUNCTION: STBC 0x00723cc0 _$E318
// FUNCTION: STBC 0x00723cd0 _$E323
// FUNCTION: STBC 0x00723ce0 _$E322
// FUNCTION: STBC 0x00723cf0 _$E328
// FUNCTION: STBC 0x00723d00 _$E327
// FUNCTION: STBC 0x00723d10 _$E332
// FUNCTION: STBC 0x00723d20 _$E331
// FUNCTION: STBC 0x00723d30 _$E336
// FUNCTION: STBC 0x00723d40 _$E335
// FUNCTION: STBC 0x00723d50 _$E340
// FUNCTION: STBC 0x00723d60 _$E339
// FUNCTION: STBC 0x00723d70 _$E346
// FUNCTION: STBC 0x00723d80 _$E345
// FUNCTION: STBC 0x00723d90 _$E351
// FUNCTION: STBC 0x00723da0 _$E350
// FUNCTION: STBC 0x00723db0 _$E356
// FUNCTION: STBC 0x00723dc0 _$E355
// FUNCTION: STBC 0x00723dd0 _$E360
// FUNCTION: STBC 0x00723de0 _$E359
// FUNCTION: STBC 0x00723df0 _$E365
// FUNCTION: STBC 0x00723e00 _$E364
// FUNCTION: STBC 0x00723e10 _$E369
// FUNCTION: STBC 0x00723e20 _$E368
// FUNCTION: STBC 0x00723e30 _$E373
// FUNCTION: STBC 0x00723e40 _$E372
// FUNCTION: STBC 0x00723e50 _$E378
// FUNCTION: STBC 0x00723e60 _$E377
// FUNCTION: STBC 0x00723e70 _$E382
// FUNCTION: STBC 0x00723e80 _$E381
// FUNCTION: STBC 0x00723e90 _$E387
// FUNCTION: STBC 0x00723ea0 _$E386
// FUNCTION: STBC 0x00723eb0 _$E391
// FUNCTION: STBC 0x00723ec0 _$E390
// FUNCTION: STBC 0x00723ed0 _$E395
// FUNCTION: STBC 0x00723ee0 _$E394
// FUNCTION: STBC 0x00723ef0 _$E400
// FUNCTION: STBC 0x00723f00 _$E399
// FUNCTION: STBC 0x00723f10 _$E405
// FUNCTION: STBC 0x00723f20 _$E404
// FUNCTION: STBC 0x00723f30 _$E409
// FUNCTION: STBC 0x00723f40 _$E408
// FUNCTION: STBC 0x00723f50 _$E413
// FUNCTION: STBC 0x00723f60 _$E412
// FUNCTION: STBC 0x00723f70 _$E418
// FUNCTION: STBC 0x00723f80 _$E417
// FUNCTION: STBC 0x00723f90 _$E422
// FUNCTION: STBC 0x00723fa0 _$E421
// FUNCTION: STBC 0x00723fb0 _$E426
// FUNCTION: STBC 0x00723fc0 _$E425
// FUNCTION: STBC 0x00723fd0 _$E430
// FUNCTION: STBC 0x00723fe0 _$E429
// FUNCTION: STBC 0x00723ff0 _$E434
// FUNCTION: STBC 0x00724000 _$E433
// FUNCTION: STBC 0x00724010 _$E443
// FUNCTION: STBC 0x00724020 _$E442
// FUNCTION: STBC 0x00724030 _$E448
// FUNCTION: STBC 0x00724040 _$E447
// FUNCTION: STBC 0x00724050 _$E452
// FUNCTION: STBC 0x00724060 _$E451
// FUNCTION: STBC 0x00724070 _$E457
// FUNCTION: STBC 0x00724080 _$E456
// FUNCTION: STBC 0x00724090 _$E462
// FUNCTION: STBC 0x007240a0 _$E461

// The type maps' construction and exit destruction.
// FUNCTION: STBC 0x00722c20 _$E468
// FUNCTION: STBC 0x00722c30 _$E464
// FUNCTION: STBC 0x00722c40 _$E467
// FUNCTION: STBC 0x00722c50 _$E465
// FUNCTION: STBC 0x00722c70 _$E473
// FUNCTION: STBC 0x00722c80 _$E470
// FUNCTION: STBC 0x00722c90 _$E472
// FUNCTION: STBC 0x00722ca0 _$E471
// DATA: STBC 0x0099cc58 ?shownTypes@TGTraceStream@@1V?$NiTStringMap@_N@@A
NiTStringMap<bool> TGTraceStream::shownTypes;
// DATA: STBC 0x0099ccd8 ?excludedTypes@TGTraceStream@@1V?$NiTStringMap@_N@@A
NiTStringMap<bool> TGTraceStream::excludedTypes;

// DATA: STBC 0x0099cd88 ?numOutputs@TGTraceStream@@1HA
int TGTraceStream::numOutputs;
// DATA: STBC 0x0099cd8c ?outputs@TGTraceStream@@1PAPAVTGTraceOutput@@A
TGTraceOutput **TGTraceStream::outputs;

// The file LoadConfiguration reads (name invented).
// DATA: STBC 0x0095cce8
static char *configFile = "TGTraceStream.cfg";

/*
================
TGTraceStream::LoadConfiguration

Without the file there are no outputs.
================
*/
// FUNCTION: STBC 0x00722cc0
void TGTraceStream::LoadConfiguration( void ) {
	FILE *file = g_kSystemWrapper.FileOpen( configFile, "r" );
	if ( file == NULL ) {
		numOutputs = 0;
		outputs = NULL;
		return;
	}

	char line[1024];
	while ( fgets( line, sizeof( line ), file ) ) {
		char *comment = strchr( line, '#' );
		if ( comment ) {
			*comment = '\0';
		}

		if ( strncmp( line, "Outputs", strlen( "Outputs" ) ) == 0 ) {
			char *colon = strchr( line, ':' );
			if ( colon ) {
				SetOutputs( colon + 1 );
			}
		} else if ( strncmp( line, "ShowType", strlen( "ShowType" ) ) == 0 ) {
			char *colon = strchr( line, ':' );
			if ( colon ) {
				AddShownType( colon + 1 );
			}
		} else if ( strncmp( line, "ExcludeType", strlen( "ExcludeType" ) ) == 0 ) {
			char *colon = strchr( line, ':' );
			if ( colon ) {
				AddExcludedType( colon + 1 );
			}
		}
	}

	g_kSystemWrapper.FileClose( file );
}

/*
================
TGTraceStream::DeleteOutputs
================
*/
// FUNCTION: STBC 0x00722e30
void TGTraceStream::DeleteOutputs( void ) {
	while ( --numOutputs >= 0 ) {
		delete outputs[numOutputs];
	}
	delete [] outputs;
}

/*
================
TGTraceStream::IsTypeShown
================
*/
// FUNCTION: STBC 0x00722e70
bool TGTraceStream::IsTypeShown( const char *type ) {
	bool value;
	if ( shownTypes.GetCount() != 0 && !shownTypes.GetAt( type, value ) ) {
		return false;
	}
	if ( excludedTypes.GetCount() != 0 && excludedTypes.GetAt( type, value ) ) {
		return false;
	}
	return true;
}

/*
================
TGTraceStream::SetOutputs

Makes an output for each comma-separated name the list holds; the list is
cut in place while it is read and put back after.
================
*/
// FUNCTION: STBC 0x00722f10
void TGTraceStream::SetOutputs( char *list ) {
	int count = 0;
	numOutputs = 0;
	char *comma = list;
	while ( comma ) {
		comma = strchr( comma + 1, ',' );
		numOutputs++;
	}
	outputs = new TGTraceOutput *[numOutputs];

	char *name = list;
	while ( name ) {
		if ( *name == '\0' ) {
			return;
		}

		comma = strchr( name, ',' );
		char *next = NULL;
		if ( comma ) {
			next = comma + 1;
			*comma = '\0';
		}

		while ( *name && strchr( " \t", *name ) ) {
			name++;
		}

		if ( strncmp( name, "DebugWindow", strlen( "DebugWindow" ) ) == 0 ) {
			outputs[count++] = new TGDebugWindowOutput;
		} else if ( strncmp( name, "LogFile", strlen( "LogFile" ) ) == 0 ) {
			char *open = strchr( name, '(' );
			char *close = strchr( name, ')' );
			if ( open && close ) {
				open++;
				*close = '\0';
				outputs[count++] = new TGLogFileOutput( open );
				*close = ')';
			}
		} else if ( strncmp( name, "Console", strlen( "Console" ) ) == 0 ) {
			outputs[count++] = new TGConsoleOutput;
		} else if ( strncmp( name, "PythonFunc", strlen( "PythonFunc" ) ) == 0 ) {
			char *open = strchr( name, '(' );
			char *colon = strchr( name, ':' );
			char *close = strchr( name, ')' );
			if ( open && colon && close ) {
				char *module = open + 1;
				char *function = colon + 1;
				*colon = '\0';
				*close = '\0';
				outputs[count++] = new TGPythonFuncOutput( module, function );
				*colon = ':';
				*close = ')';
			}
		}

		if ( comma ) {
			*comma = ',';
		}
		name = next;
	}
}

/*
================
TGTraceStream::AddShownType

Trims the blanks around the type first.
================
*/
// FUNCTION: STBC 0x00723230
void TGTraceStream::AddShownType( char *type ) {
	while ( *type && strchr( " \t", *type ) ) {
		type++;
	}
	char *end = type + strlen( type ) - 1;
	while ( end >= type && strchr( " \n\t", *end ) ) {
		*end = '\0';
		end--;
	}
	if ( *type ) {
		shownTypes.SetAt( type, true );
	}
}

/*
================
TGTraceStream::AddExcludedType
================
*/
// FUNCTION: STBC 0x00723330
void TGTraceStream::AddExcludedType( char *type ) {
	while ( *type && strchr( " \t", *type ) ) {
		type++;
	}
	char *end = type + strlen( type ) - 1;
	while ( end >= type && strchr( " \n\t", *end ) ) {
		*end = '\0';
		end--;
	}
	if ( *type ) {
		excludedTypes.SetAt( type, true );
	}
}
