/*
===============================================================================

	TGTrace.cpp

	Trace messages and their options (the names are invented; see
	TGTrace.h).

===============================================================================
*/

// <iostream>'s statics: the ios_base::Init and _Winit quads.
// FUNCTION: STBC 0x007213e0 _$E36
// FUNCTION: STBC 0x007213f0 _$E33
// FUNCTION: STBC 0x00721400 _$E35
// FUNCTION: STBC 0x00721410 _$E34
// FUNCTION: STBC 0x00721420 _$E42
// FUNCTION: STBC 0x00721430 _$E39
// FUNCTION: STBC 0x00721440 _$E41
// FUNCTION: STBC 0x00721450 _$E40
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <windows.h>

#include "TGTrace.h"
#include "TGSystemWrapperClass.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00721540 _$E449
// FUNCTION: STBC 0x00721560 _$E448

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00721460 _$E76
// FUNCTION: STBC 0x00721470 _$E75
// FUNCTION: STBC 0x00721480 _$E80
// FUNCTION: STBC 0x00721490 _$E79
// FUNCTION: STBC 0x007214a0 _$E100
// FUNCTION: STBC 0x007214b0 _$E99
// FUNCTION: STBC 0x007214c0 _$E104
// FUNCTION: STBC 0x007214d0 _$E103
// FUNCTION: STBC 0x007214e0 _$E108
// FUNCTION: STBC 0x007214f0 _$E107
// FUNCTION: STBC 0x00721500 _$E112
// FUNCTION: STBC 0x00721510 _$E111
// FUNCTION: STBC 0x00721520 _$E118
// FUNCTION: STBC 0x00721530 _$E117
// FUNCTION: STBC 0x00721570 _$E129
// FUNCTION: STBC 0x00721580 _$E128
// FUNCTION: STBC 0x00721590 _$E143
// FUNCTION: STBC 0x007215a0 _$E142
// FUNCTION: STBC 0x007215b0 _$E148
// FUNCTION: STBC 0x007215c0 _$E147
// FUNCTION: STBC 0x007215d0 _$E157
// FUNCTION: STBC 0x007215e0 _$E156
// FUNCTION: STBC 0x007215f0 _$E161
// FUNCTION: STBC 0x00721600 _$E160
// FUNCTION: STBC 0x00721610 _$E168
// FUNCTION: STBC 0x00721620 _$E167
// FUNCTION: STBC 0x00721630 _$E175
// FUNCTION: STBC 0x00721640 _$E174
// FUNCTION: STBC 0x00721650 _$E185
// FUNCTION: STBC 0x00721660 _$E184
// FUNCTION: STBC 0x00721670 _$E189
// FUNCTION: STBC 0x00721680 _$E188
// FUNCTION: STBC 0x00721690 _$E194
// FUNCTION: STBC 0x007216a0 _$E193
// FUNCTION: STBC 0x007216b0 _$E199
// FUNCTION: STBC 0x007216c0 _$E198
// FUNCTION: STBC 0x007216d0 _$E208
// FUNCTION: STBC 0x007216e0 _$E207
// FUNCTION: STBC 0x007216f0 _$E212
// FUNCTION: STBC 0x00721700 _$E211
// FUNCTION: STBC 0x00721710 _$E219
// FUNCTION: STBC 0x00721720 _$E218
// FUNCTION: STBC 0x00721730 _$E223
// FUNCTION: STBC 0x00721740 _$E222
// FUNCTION: STBC 0x00721750 _$E229
// FUNCTION: STBC 0x00721760 _$E228
// FUNCTION: STBC 0x00721770 _$E233
// FUNCTION: STBC 0x00721780 _$E232
// FUNCTION: STBC 0x00721790 _$E237
// FUNCTION: STBC 0x007217a0 _$E236
// FUNCTION: STBC 0x007217b0 _$E241
// FUNCTION: STBC 0x007217c0 _$E240
// FUNCTION: STBC 0x007217d0 _$E245
// FUNCTION: STBC 0x007217e0 _$E244
// FUNCTION: STBC 0x007217f0 _$E249
// FUNCTION: STBC 0x00721800 _$E248
// FUNCTION: STBC 0x00721810 _$E253
// FUNCTION: STBC 0x00721820 _$E252
// FUNCTION: STBC 0x00721830 _$E257
// FUNCTION: STBC 0x00721840 _$E256
// FUNCTION: STBC 0x00721850 _$E261
// FUNCTION: STBC 0x00721860 _$E260
// FUNCTION: STBC 0x00721870 _$E265
// FUNCTION: STBC 0x00721880 _$E264
// FUNCTION: STBC 0x00721890 _$E270
// FUNCTION: STBC 0x007218a0 _$E269
// FUNCTION: STBC 0x007218b0 _$E275
// FUNCTION: STBC 0x007218c0 _$E274
// FUNCTION: STBC 0x007218d0 _$E279
// FUNCTION: STBC 0x007218e0 _$E278
// FUNCTION: STBC 0x007218f0 _$E284
// FUNCTION: STBC 0x00721900 _$E283
// FUNCTION: STBC 0x00721910 _$E288
// FUNCTION: STBC 0x00721920 _$E287
// FUNCTION: STBC 0x00721930 _$E292
// FUNCTION: STBC 0x00721940 _$E291
// FUNCTION: STBC 0x00721950 _$E296
// FUNCTION: STBC 0x00721960 _$E295
// FUNCTION: STBC 0x00721970 _$E300
// FUNCTION: STBC 0x00721980 _$E299
// FUNCTION: STBC 0x00721990 _$E305
// FUNCTION: STBC 0x007219a0 _$E304
// FUNCTION: STBC 0x007219b0 _$E309
// FUNCTION: STBC 0x007219c0 _$E308
// FUNCTION: STBC 0x007219d0 _$E313
// FUNCTION: STBC 0x007219e0 _$E312
// FUNCTION: STBC 0x007219f0 _$E317
// FUNCTION: STBC 0x00721a00 _$E316
// FUNCTION: STBC 0x00721a10 _$E323
// FUNCTION: STBC 0x00721a20 _$E322
// FUNCTION: STBC 0x00721a30 _$E328
// FUNCTION: STBC 0x00721a40 _$E327
// FUNCTION: STBC 0x00721a50 _$E333
// FUNCTION: STBC 0x00721a60 _$E332
// FUNCTION: STBC 0x00721a70 _$E337
// FUNCTION: STBC 0x00721a80 _$E336
// FUNCTION: STBC 0x00721a90 _$E342
// FUNCTION: STBC 0x00721aa0 _$E341
// FUNCTION: STBC 0x00721ab0 _$E346
// FUNCTION: STBC 0x00721ac0 _$E345
// FUNCTION: STBC 0x00721ad0 _$E350
// FUNCTION: STBC 0x00721ae0 _$E349
// FUNCTION: STBC 0x00721af0 _$E355
// FUNCTION: STBC 0x00721b00 _$E354
// FUNCTION: STBC 0x00721b10 _$E359
// FUNCTION: STBC 0x00721b20 _$E358
// FUNCTION: STBC 0x00721b30 _$E364
// FUNCTION: STBC 0x00721b40 _$E363
// FUNCTION: STBC 0x00721b50 _$E368
// FUNCTION: STBC 0x00721b60 _$E367
// FUNCTION: STBC 0x00721b70 _$E372
// FUNCTION: STBC 0x00721b80 _$E371
// FUNCTION: STBC 0x00721b90 _$E377
// FUNCTION: STBC 0x00721ba0 _$E376
// FUNCTION: STBC 0x00721bb0 _$E382
// FUNCTION: STBC 0x00721bc0 _$E381
// FUNCTION: STBC 0x00721bd0 _$E386
// FUNCTION: STBC 0x00721be0 _$E385
// FUNCTION: STBC 0x00721bf0 _$E390
// FUNCTION: STBC 0x00721c00 _$E389
// FUNCTION: STBC 0x00721c10 _$E395
// FUNCTION: STBC 0x00721c20 _$E394
// FUNCTION: STBC 0x00721c30 _$E399
// FUNCTION: STBC 0x00721c40 _$E398
// FUNCTION: STBC 0x00721c50 _$E403
// FUNCTION: STBC 0x00721c60 _$E402
// FUNCTION: STBC 0x00721c70 _$E407
// FUNCTION: STBC 0x00721c80 _$E406
// FUNCTION: STBC 0x00721c90 _$E411
// FUNCTION: STBC 0x00721ca0 _$E410
// FUNCTION: STBC 0x00721cb0 _$E420
// FUNCTION: STBC 0x00721cc0 _$E419
// FUNCTION: STBC 0x00721cd0 _$E425
// FUNCTION: STBC 0x00721ce0 _$E424
// FUNCTION: STBC 0x00721cf0 _$E429
// FUNCTION: STBC 0x00721d00 _$E428
// FUNCTION: STBC 0x00721d10 _$E434
// FUNCTION: STBC 0x00721d20 _$E433
// FUNCTION: STBC 0x00721d30 _$E439
// FUNCTION: STBC 0x00721d40 _$E438

// The size of a formatted message's buffer.
// DATA: STBC 0x0095cc88
static int traceBufferSize = 0x800;

// DATA: STBC 0x0099cb00
TGTraceOptions *TGTrace::options;

/*
================
TGTrace::TGTrace

Formats the text when the options let the type through.
================
*/
// FUNCTION: STBC 0x00720370
TGTrace::TGTrace( unsigned int type_, const char *format, ... ) {
	type = type_;
	if ( Init( type_, format ) ) {
		va_list args;
		va_start( args, format );
		Format( text, format, args );
		Start( text );
	}
}

/*
================
TGTrace::Init

Reads the options on first use; true when the type goes out.
================
*/
// FUNCTION: STBC 0x007203f0
bool TGTrace::Init( unsigned int type_, const char *format ) {
	enabled = false;
	if ( options == NULL ) {
		options = new TGTraceOptions;
	}

	if ( options->state != -1 && format != NULL ) {
		if ( options->state == 0 ) {
			options->Load();
		}
		if ( options->state == 1 && ( type_ == 0 || ( type_ & options->types ) != 0 ) ) {
			enabled = true;
		}
	}
	return enabled;
}

/*
================
TGTrace::Format
================
*/
// FUNCTION: STBC 0x007204a0
void TGTrace::Format( std::string &out, const char *format, va_list args ) {
	if ( options->outputs & TGTRACE_RAW ) {
		out += format;
		return;
	}

	char buffer[0x800];
	buffer[0] = '\0';
	_vsnprintf( buffer, traceBufferSize - 1, format, args );
	out = buffer;
}

/*
================
TGTrace::Start

With timing on the clock starts, otherwise the text goes out now.
================
*/
// FUNCTION: STBC 0x00720680
void TGTrace::Start( const std::string &line ) {
	if ( options->outputs & TGTRACE_TIMING ) {
		_ftime( &startTime );
		return;
	}
	Output( text );
}

/*
================
TGTrace::~TGTrace

With timing on the text goes out now, with the milliseconds since it was
made.
================
*/
// FUNCTION: STBC 0x007206b0
TGTrace::~TGTrace( void ) {
	if ( enabled && ( options->outputs & TGTRACE_TIMING ) ) {
		struct _timeb now;
		_ftime( &now );

		char elapsed[0x400];
		sprintf( elapsed, "...%d", Elapsed( startTime, now ) );

		std::string line( text );
		line += elapsed;
		line += "\n";
		Output( line );
	}
}

/*
================
TGTrace::Output
================
*/
// FUNCTION: STBC 0x007208e0
void TGTrace::Output( const std::string &line ) {
	if ( ( options->outputs & TGTRACE_DEBUG_WINDOW ) || ( options->outputs & TGTRACE_ALL_OUTPUTS ) ) {
		OutputDebugString( line.c_str() );
	}
	if ( ( ( options->outputs & TGTRACE_LOG_FILE ) || ( options->outputs & TGTRACE_ALL_OUTPUTS ) ) && options->logFile != NULL ) {
		fwrite( line.c_str(), line.length(), 1, options->logFile );
		fflush( options->logFile );
	}
}

/*
================
TGTrace::Elapsed

The milliseconds from one time to the other.
================
*/
// FUNCTION: STBC 0x00720950
int TGTrace::Elapsed( struct _timeb from, struct _timeb to ) {
	return ( to.time - from.time ) * 1000 - from.millitm + to.millitm;
}

/*
================
TGTraceOptions::TGTraceOptions
================
*/
// FUNCTION: STBC 0x00720990
TGTraceOptions::TGTraceOptions( void ) {
	state = 0;
	outputs = 0;
	types = 0;
	logFile = NULL;
}

/*
================
TGTraceOptions::Load
================
*/
// FUNCTION: STBC 0x007209e0
void TGTraceOptions::Load( void ) {
	state = -1;
	if ( !ReadOptions( std::string( "trace.opt" ) ) ) {
		return;
	}
	if ( !( outputs & TGTRACE_ENABLED ) ) {
		return;
	}

	if ( !( outputs & TGTRACE_DEBUG_WINDOW ) ) {
		if ( !( outputs & ( TGTRACE_LOG_FILE | TGTRACE_ALL_OUTPUTS ) ) ) {
			return;
		}
		if ( logFileName.length() == 0 ) {
			return;
		}
		logFile = g_kSystemWrapper.FileOpen( (char *)logFileName.c_str(), "w" );
		if ( logFile == NULL ) {
			return;
		}
	}
	state = 1;
}

/*
================
TGTraceOptions::~TGTraceOptions

Closes the log file.
================
*/
// FUNCTION: STBC 0x00720ab0
TGTraceOptions::~TGTraceOptions( void ) {
	if ( TGTrace::options->state == 1 ) {
		if ( TGTrace::options->logFile != NULL ) {
			g_kSystemWrapper.FileClose( TGTrace::options->logFile );
			TGTrace::options->logFile = NULL;
		}
		TGTrace::options->state = -1;
	}
}

/*
================
TGTraceOptions::ReadOptions

Without the file everything goes to the debugger's log, and app.log is
the log file's name.
================
*/
// FUNCTION: STBC 0x00720b90
bool TGTraceOptions::ReadOptions( std::string fileName ) {
	char line[0x400];
	char typeLine[0x400];
	bool bits[32];
	int i;

	FILE *file = g_kSystemWrapper.FileOpen( (char *)fileName.c_str(), "r" );
	if ( file == NULL ) {
		outputs = TGTRACE_ENABLED | TGTRACE_DEBUG_WINDOW;
		types = 0xFFFFFFFF;
		logFileName = "app.log";

		sprintf( line, "No TGTRACE options file (%s) found, I'd suggest you get one.\n", fileName.c_str() );
		OutputDebugString( line );
		return true;
	}

	unsigned int mask = 0;
	// the bit tests are written without braces: the braces' scopes would cost the
	// inline budget that leaves basic_string::_Grow out of line at the last assign
	for ( i = 0; i < 32; i++ ) {
		fgets( line, sizeof( line ), file );
		if ( line[0] == '1' )
			bits[i] = true;
		else
			bits[i] = false;
	}
	for ( i = 0; i < 32; i++ ) {
		if ( bits[i] ) {
			mask |= 1 << i;
		}
	}
	outputs = mask;

	mask = 0;
	for ( i = 0; i < 32; i++ ) {
		fgets( typeLine, sizeof( typeLine ), file );
		if ( typeLine[0] == '1' )
			bits[i] = true;
		else
			bits[i] = false;
	}
	for ( i = 0; i < 32; i++ ) {
		if ( bits[i] ) {
			mask |= 1 << i;
		}
	}
	types = mask;

	fgets( line, sizeof( line ), file );
	while ( line[strlen( line ) - 1] == '\r' || line[strlen( line ) - 1] == '\n' ) {
		line[strlen( line ) - 1] = '\0';
	}
	logFileName = line;

	g_kSystemWrapper.FileClose( file );
	return true;
}
