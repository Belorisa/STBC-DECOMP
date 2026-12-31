/*
===============================================================================

	TGTrace.h

	Trace messages: a TGTrace is built with a type mask and a printf
	format, and sends the text to the debugger's log or a log file when the
	options let the type through. With timing on, the text goes out when the
	message is destroyed, with the milliseconds it lived.

	The options come from "trace.opt": 32 lines whose first character is
	'1' or not, the bits of the outputs (TGTRACE_*), 32 more for the types
	let through, then the log file's name. Without the file every type goes
	to the debugger's log ("No TGTRACE options file (%s) found, I'd suggest
	you get one.").

	The names are invented (the class's after the message's TGTRACE). Only
	TGUIObject::Print (0x730F90) and TGModelContainer::ExtractModel
	(0x6C9520) build one. Evidence: the constructor (0x720370) stores the
	vtable 0x896B90 (one slot, Output 0x7208E0) and the type at 0x24, builds
	the text at 0x14 and asks Init (0x7203F0), which makes the options
	(0x24 bytes, vtable 0x896B9C, one slot: the scalar deleting destructor
	0x7209C0) on first use and reads them (0x7209E0, 0x720B90).

===============================================================================
*/

#ifndef __TGTRACE_H__
#define __TGTRACE_H__

#include <stdarg.h>
#include <stdio.h>
#include <sys/timeb.h>
#include <string>

// The outputs' bits (invented names).
#define TGTRACE_ENABLED			0x01
#define TGTRACE_TIMING			0x02		// the text goes out when the message is destroyed
#define TGTRACE_DEBUG_WINDOW	0x04
#define TGTRACE_LOG_FILE		0x08
#define TGTRACE_ALL_OUTPUTS		0x10		// both the debugger's log and the log file
#define TGTRACE_RAW				0x20		// the format is taken as it is

// The message types the callers pass. TGANIMATION and TGUI are SWON's names
// for the bits: Tesla_pt.exe 0xCEDA82 (TGTrace.cpp) labels each message with the
// names of its type's bits from a table, "TGANIMATION" for bit 3 and "TGUI" for
// bit 5.
#define TGANIMATION				0x08		// TGModelContainer
#define TGUI					0x20		// TGUIObject::Print
#define TGTRACE_TYPE_DEBUG		0x40		// the debug dumps TGTRACE sends (invented)

// A trace message in a debug build; nothing at all in the release build
// (invented: retail keeps loops whose bodies compiled to nothing, which a
// macro empty in release explains). VC6 has no variadic macros, so the
// arguments, TGTrace's own, take a second pair of parentheses:
// TGTRACE( ( TGTRACE_TYPE_DEBUG, "%d\n", i ) ).
#ifdef _DEBUG
#define TGTRACE( args )			TGTrace args
#else
#define TGTRACE( args )
#endif

// The log file's name: a std::string of a type of its own (name invented).
// Evidence: ~TGTraceOptions's unwind funclet destroys logFileName through
// 0x720B50, a destructor of its own placed right after ~TGTraceOptions, with
// the bytes of ~basic_string<char> (whose copy in this unit is 0x720E20): the
// implicit destructor of a class derived from std::string. ReadOptions
// assigns it from text through the same basic_string::assign and _Grow as
// std::string. Holding the string as a member instead costs ReadOptions four
// units of its own (the member accesses), which spends its inline budget
// otherwise (_Grow inlined at the last assign); assigning with assign() at
// the call sites does too, one inline level short. The assignment from text
// is the derived class's own operator= (VC6 rejects a qualified call of
// basic_string's operator= here: C2352).
// FUNCTION: STBC 0x00720b50 ??1TGTraceFileName@@QAE@XZ @game/TGTrace
class TGTraceFileName : public std::string {
public:
	TGTraceFileName &	operator=( const char *text ) { assign( text ); return *this; }
};

// The trace options, read once.
// FUNCTION: STBC 0x007209c0 ??_GTGTraceOptions@@UAEPAXI@Z @game/TGTrace
class TGTraceOptions {
public:
					TGTraceOptions( void );
	virtual			~TGTraceOptions( void );

	// Reads trace.opt and opens the log file (state 1), or gives up
	// (state -1).
	void			Load( void );
	bool			ReadOptions( std::string fileName );

	int				state;				// 0x04 0 not read yet, 1 on, -1 off
	FILE *			logFile;			// 0x08
	TGTraceFileName	logFileName;		// 0x0C
	unsigned int	outputs;			// 0x1C TGTRACE_*
	unsigned int	types;				// 0x20 the types let through
};

class TGTrace {
public:
					TGTrace( unsigned int type, const char *format, ... );
					~TGTrace( void );

	virtual void	Output( const std::string &line );

protected:
	friend class TGTraceOptions;		// its destructor closes the shared options' file

	bool			Init( unsigned int type, const char *format );
	void			Format( std::string &out, const char *format, va_list args );
	void			Start( const std::string &line );
	int				Elapsed( struct _timeb from, struct _timeb to );

	struct _timeb	startTime;			// 0x04 with timing on
	bool			enabled;			// 0x10
	std::string		text;				// 0x14
	unsigned int	type;				// 0x24

	static TGTraceOptions *	options;
};

#endif /* !__TGTRACE_H__ */
