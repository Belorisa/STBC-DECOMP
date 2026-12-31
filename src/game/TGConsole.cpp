/*
===============================================================================

	TGConsole.cpp

===============================================================================
*/

#include <iostream>
// first: retail registers NiAccumulator (0x735C90) ahead of NiExtraData (0x735CB0)
#include "NiMain.h"
#include "TGConsole.h"
#include "TGPrompt.h"
#include "TGEventManager.h"
#include "TGEventHandlerTable.h"
#include "TGKeyboardEvent.h"
#include "TGStream.h"
#include "TGString.h"
#include "PyEmbed.h"
#include "TGRect.h"
#include "TGParagraph.h"
#include "TGPrompt.h"
#include "TGFontManager.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00735bf0 _$E36
// FUNCTION: STBC 0x00735c00 _$E33
// FUNCTION: STBC 0x00735c10 _$E35
// FUNCTION: STBC 0x00735c20 _$E34
// FUNCTION: STBC 0x00735c30 _$E42
// FUNCTION: STBC 0x00735c40 _$E39
// FUNCTION: STBC 0x00735c50 _$E41
// FUNCTION: STBC 0x00735c60 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00735c70 _$E75
// FUNCTION: STBC 0x00735c80 _$E74
// FUNCTION: STBC 0x00735c90 _$E79
// FUNCTION: STBC 0x00735ca0 _$E78
// FUNCTION: STBC 0x00735cb0 _$E99
// FUNCTION: STBC 0x00735cc0 _$E98
// FUNCTION: STBC 0x00735cd0 _$E103
// FUNCTION: STBC 0x00735ce0 _$E102
// FUNCTION: STBC 0x00735cf0 _$E107
// FUNCTION: STBC 0x00735d00 _$E106
// FUNCTION: STBC 0x00735d10 _$E111
// FUNCTION: STBC 0x00735d20 _$E110
// FUNCTION: STBC 0x00735d30 _$E117
// FUNCTION: STBC 0x00735d40 _$E116
// FUNCTION: STBC 0x00735d50 _$E128
// FUNCTION: STBC 0x00735d60 _$E127
// FUNCTION: STBC 0x00735d70 _$E142
// FUNCTION: STBC 0x00735d80 _$E141
// FUNCTION: STBC 0x00735d90 _$E147
// FUNCTION: STBC 0x00735da0 _$E146
// FUNCTION: STBC 0x00735db0 _$E156
// FUNCTION: STBC 0x00735dc0 _$E155
// FUNCTION: STBC 0x00735dd0 _$E160
// FUNCTION: STBC 0x00735de0 _$E159
// FUNCTION: STBC 0x00735df0 _$E167
// FUNCTION: STBC 0x00735e00 _$E166
// FUNCTION: STBC 0x00735e10 _$E174
// FUNCTION: STBC 0x00735e20 _$E173
// FUNCTION: STBC 0x00735e30 _$E184
// FUNCTION: STBC 0x00735e40 _$E183
// FUNCTION: STBC 0x00735e50 _$E188
// FUNCTION: STBC 0x00735e60 _$E187
// FUNCTION: STBC 0x00735e70 _$E193
// FUNCTION: STBC 0x00735e80 _$E192
// FUNCTION: STBC 0x00735e90 _$E198
// FUNCTION: STBC 0x00735ea0 _$E197
// FUNCTION: STBC 0x00735eb0 _$E207
// FUNCTION: STBC 0x00735ec0 _$E206
// FUNCTION: STBC 0x00735ed0 _$E211
// FUNCTION: STBC 0x00735ee0 _$E210
// FUNCTION: STBC 0x00735ef0 _$E218
// FUNCTION: STBC 0x00735f00 _$E217
// FUNCTION: STBC 0x00735f10 _$E222
// FUNCTION: STBC 0x00735f20 _$E221
// FUNCTION: STBC 0x00735f30 _$E228
// FUNCTION: STBC 0x00735f40 _$E227
// FUNCTION: STBC 0x00735f50 _$E232
// FUNCTION: STBC 0x00735f60 _$E231
// FUNCTION: STBC 0x00735f70 _$E236
// FUNCTION: STBC 0x00735f80 _$E235
// FUNCTION: STBC 0x00735f90 _$E240
// FUNCTION: STBC 0x00735fa0 _$E239
// FUNCTION: STBC 0x00735fb0 _$E244
// FUNCTION: STBC 0x00735fc0 _$E243
// FUNCTION: STBC 0x00735fd0 _$E248
// FUNCTION: STBC 0x00735fe0 _$E247
// FUNCTION: STBC 0x00735ff0 _$E252
// FUNCTION: STBC 0x00736000 _$E251
// FUNCTION: STBC 0x00736010 _$E256
// FUNCTION: STBC 0x00736020 _$E255
// FUNCTION: STBC 0x00736030 _$E260
// FUNCTION: STBC 0x00736040 _$E259
// FUNCTION: STBC 0x00736050 _$E264
// FUNCTION: STBC 0x00736060 _$E263
// FUNCTION: STBC 0x00736070 _$E269
// FUNCTION: STBC 0x00736080 _$E268
// FUNCTION: STBC 0x00736090 _$E274
// FUNCTION: STBC 0x007360a0 _$E273
// FUNCTION: STBC 0x007360b0 _$E278
// FUNCTION: STBC 0x007360c0 _$E277
// FUNCTION: STBC 0x007360d0 _$E283
// FUNCTION: STBC 0x007360e0 _$E282
// FUNCTION: STBC 0x007360f0 _$E287
// FUNCTION: STBC 0x00736100 _$E286
// FUNCTION: STBC 0x00736110 _$E291
// FUNCTION: STBC 0x00736120 _$E290
// FUNCTION: STBC 0x00736130 _$E295
// FUNCTION: STBC 0x00736140 _$E294
// FUNCTION: STBC 0x00736150 _$E299
// FUNCTION: STBC 0x00736160 _$E298
// FUNCTION: STBC 0x00736170 _$E304
// FUNCTION: STBC 0x00736180 _$E303
// FUNCTION: STBC 0x00736190 _$E308
// FUNCTION: STBC 0x007361a0 _$E307
// FUNCTION: STBC 0x007361b0 _$E312
// FUNCTION: STBC 0x007361c0 _$E311
// FUNCTION: STBC 0x007361d0 _$E316
// FUNCTION: STBC 0x007361e0 _$E315
// FUNCTION: STBC 0x007361f0 _$E322
// FUNCTION: STBC 0x00736200 _$E321
// FUNCTION: STBC 0x00736210 _$E327
// FUNCTION: STBC 0x00736220 _$E326
// FUNCTION: STBC 0x00736230 _$E332
// FUNCTION: STBC 0x00736240 _$E331
// FUNCTION: STBC 0x00736250 _$E336
// FUNCTION: STBC 0x00736260 _$E335
// FUNCTION: STBC 0x00736270 _$E341
// FUNCTION: STBC 0x00736280 _$E340
// FUNCTION: STBC 0x00736290 _$E345
// FUNCTION: STBC 0x007362a0 _$E344
// FUNCTION: STBC 0x007362b0 _$E349
// FUNCTION: STBC 0x007362c0 _$E348
// FUNCTION: STBC 0x007362d0 _$E354
// FUNCTION: STBC 0x007362e0 _$E353
// FUNCTION: STBC 0x007362f0 _$E358
// FUNCTION: STBC 0x00736300 _$E357
// FUNCTION: STBC 0x00736310 _$E363
// FUNCTION: STBC 0x00736320 _$E362
// FUNCTION: STBC 0x00736330 _$E367
// FUNCTION: STBC 0x00736340 _$E366
// FUNCTION: STBC 0x00736350 _$E371
// FUNCTION: STBC 0x00736360 _$E370
// FUNCTION: STBC 0x00736370 _$E376
// FUNCTION: STBC 0x00736380 _$E375
// FUNCTION: STBC 0x00736390 _$E381
// FUNCTION: STBC 0x007363a0 _$E380
// FUNCTION: STBC 0x007363b0 _$E385
// FUNCTION: STBC 0x007363c0 _$E384
// FUNCTION: STBC 0x007363d0 _$E389
// FUNCTION: STBC 0x007363e0 _$E388
// FUNCTION: STBC 0x007363f0 _$E394
// FUNCTION: STBC 0x00736400 _$E393
// FUNCTION: STBC 0x00736410 _$E398
// FUNCTION: STBC 0x00736420 _$E397
// FUNCTION: STBC 0x00736430 _$E402
// FUNCTION: STBC 0x00736440 _$E401
// FUNCTION: STBC 0x00736450 _$E406
// FUNCTION: STBC 0x00736460 _$E405
// FUNCTION: STBC 0x00736470 _$E410
// FUNCTION: STBC 0x00736480 _$E409
// FUNCTION: STBC 0x00736490 _$E419
// FUNCTION: STBC 0x007364a0 _$E418
// FUNCTION: STBC 0x007364b0 _$E424
// FUNCTION: STBC 0x007364c0 _$E423
// FUNCTION: STBC 0x007364d0 _$E428
// FUNCTION: STBC 0x007364e0 _$E427
// FUNCTION: STBC 0x007364f0 _$E433
// FUNCTION: STBC 0x00736500 _$E432
// FUNCTION: STBC 0x00736510 _$E438
// FUNCTION: STBC 0x00736520 _$E437

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00737260 _$E502
// FUNCTION: STBC 0x00737280 _$E501

// The prompt in front of the input line's text, and its length (names
// invented).
#define PROMPT_STRING		"> "
#define PROMPT_LENGTH		2

// DATA: STBC 0x0095d078
float TGConsole::textIndent = 0.003125f;

/*
================
TGConsole::RedirectOutput

Python's standard output and error go to one cStringIO.StringIO object.
================
*/
// FUNCTION: STBC 0x007365d0
void TGConsole::RedirectOutput( void ) {
	PyObject *buffer = NULL;
	if ( PyEmbed::CallFunction( "cStringIO", "StringIO", "O", &buffer, "()" ) != -1 ) {
		PyEmbed::SetValue( "sys", "stdout", "O", buffer );
		PyEmbed::SetValue( "sys", "stderr", "O", buffer );
		Py_DECREF( buffer );
	}
}

/*
================
TGConsole::Unknown736660

Empty in this release; the UI module's Unload calls it first.
================
*/
// FUNCTION: STBC 0x00736660
void TGConsole::Unknown736660( void ) {
}

/*
================
TGConsole::Cast

The object as a console; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00736670
TGConsole *TGConsole::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( TGCONSOLE_TYPE ) == true ) {
		return (TGConsole *)object;
	}
	return NULL;
}

/*
================
TGConsole::TGConsole

An empty console with no history and no font.
================
*/
// FUNCTION: STBC 0x007366a0
TGConsole::TGConsole( void ) : TGPane( 0 ), lines( 2 ) {
	lines.RemoveAll();
	// The emptied list's head, which is NULL: no command shown.
	historyPos = lines.GetHeadPos();
	fontName = NULL;
	fontSize = 0.0f;
}

/*
================
TGConsole::~TGConsole
================
*/
// FUNCTION: STBC 0x00736710
TGConsole::~TGConsole( void ) {
	while ( !lines.IsEmpty() ) {
		delete [] lines.GetHead();
		lines.RemoveHead();
	}
}

/*
================
TGConsole::AddLine

Puts the line under the last one and brings it into view.
================
*/
// FUNCTION: STBC 0x007367a0
void TGConsole::AddLine( TGParagraph *line ) {
	TGUIObject *last = GetLastChild();
	if ( last != NULL ) {
		AddChild( line, textIndent, last->GetHeight() + last->GetTop(), true );
	} else {
		AddChild( line, textIndent, GetHeight(), true );
	}
	KeepInView();
	SetFocus( line, true );
}

/*
================
TGConsole::SetConsoleFont

Takes a copy of the font group's name and applies the font to every line.
================
*/
// FUNCTION: STBC 0x00736820
void TGConsole::SetConsoleFont( char *name, float size ) {
	if ( fontName != NULL ) {
		delete [] fontName;
	}
	if ( name != NULL ) {
		fontName = new char[strlen( name ) + 1];
		strcpy( fontName, name );
	} else {
		fontName = NULL;
	}
	fontSize = size;

	int numChildren = GetNumChildren();
	TGFontGroup *fontGroup = g_kFontManager.GetFontGroup( fontName, fontSize );
	if ( fontGroup == NULL ) {
		fontGroup = g_kFontManager.GetDefaultFont();
	}
	for ( int i = 0; i < numChildren; i++ ) {
		TGParagraph *line = (TGParagraph *)GetNthChild( i );
		line->SetFontGroup( fontGroup, false );
	}
	KeepInView();
}

/*
================
TGConsole::RegisterHandlerNames

Files the names of the console's and the prompt's keyboard handlers.
================
*/
// FUNCTION: STBC 0x00736900
void TGConsole::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TGConsole::KeyboardHandler, "TGConsole::KeyboardHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TGPrompt::KeyboardHandler, "TGPrompt::KeyboardHandler" );
}

/*
================
TGConsole::RegisterHandlers

Adds the keyboard handlers to the console's and the prompt's class
tables.
================
*/
// FUNCTION: STBC 0x00736930
void TGConsole::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_KEYBOARD, "TGConsole::KeyboardHandler" );
	AddMethodHandlerForClass( TGPrompt::GetClassTable(), ET_KEYBOARD, "TGPrompt::KeyboardHandler" );
}

/*
================
TGConsole::KeyboardHandler

Enter runs the prompt's line; up and down bring back the commands run
before. Other keys go on to the pane.
================
*/
// FUNCTION: STBC 0x00736960
void TGConsole::KeyboardHandler( TGKeyboardEvent *event ) {
	unsigned short unicode = event->GetUnicode();
	if ( event->GetKeyState() == KS_NORMAL && unicode == '\r' ) {
		TGUIObject *prompt = GetLastChild();
		if ( prompt != NULL ) {
			Execute( (TGParagraph *)prompt );
			event->SetHandled();
		}
	} else if ( event->GetKeyState() == KS_KEYDOWN && ( unicode == WC_UP || unicode == WC_DOWN ) ) {
		if ( !lines.IsEmpty() ) {
			if ( unicode == WC_UP ) {
				if ( historyPos == NULL ) {
					historyPos = lines.GetTailPos();
				} else if ( historyPos != lines.GetHeadPos() ) {
					lines.GetPrev( historyPos );
				} else {
					historyPos = NULL;
				}
			} else if ( unicode == WC_DOWN ) {
				if ( historyPos == NULL ) {
					historyPos = lines.GetHeadPos();
				} else if ( historyPos != lines.GetTailPos() ) {
					lines.GetNext( historyPos );
				} else {
					historyPos = NULL;
				}
			}
			TGParagraph *prompt = (TGParagraph *)GetLastChild();
			if ( prompt != NULL ) {
				TGString text( PROMPT_STRING );
				if ( historyPos != NULL ) {
					text.AppendC( lines.Get( historyPos ) );
				}
				prompt->SetString( &text, true );
			}
			KeepInView();
		}
	} else {
		CallNextHandler( event );
		KeepInView();
	}
}

/*
================
TGConsole::Execute

Runs the prompt's text in Python, files it with the commands run, shows
what Python wrote and starts a new prompt. False when Python raised.
================
*/
// FUNCTION: STBC 0x00736ac0
bool TGConsole::Execute( TGParagraph *prompt ) {
	char *command = prompt->GetCString();
	int status = PyRun_SimpleString( command );
	lines.AddTail( command );
	historyPos = NULL;
	ShowOutput();
	AddLine( new TGPrompt( GetWidth() - textIndent, fontName, fontSize ) );
	return status == 0 ? true : false;
}

/*
================
TGConsole::KeepInView

The console grows to hold its lines and its bottom stays at the bottom of
its parent.
================
*/
// FUNCTION: STBC 0x00736ba0
void TGConsole::KeepInView( void ) {
	TGUIObject *last = GetLastChild();
	if ( last == NULL ) {
		return;
	}
	TGRect lastBounds;
	last->GetBounds( &lastBounds );
	float bottom = lastBounds.GetBottom();
	if ( bottom > GetHeight() ) {
		Resize( GetWidth(), bottom, false );
	}
	if ( GetParent() != NULL ) {
		float parentHeight = GetParent()->GetHeight();
		if ( GetBottom() != parentHeight ) {
			SetPosition( 0.0f, parentHeight - GetHeight(), false );
			Layout();
		}
	}
}

/*
================
TGConsole::GetPyString

The text Python wrote to its standard output; reading it closes the buffer.
================
*/
// FUNCTION: STBC 0x00736c90
char *TGConsole::GetPyString( void ) {
	char *string = "";
	PyObject *output = PySys_GetObject( "stdout" );
	if ( output != NULL ) {
		PyObject *text = PyObject_CallMethod( output, "getvalue", NULL );
		PyObject_CallMethod( output, "close", NULL );
		if ( text != NULL ) {
			string = PyString_AsString( text );
		}
	}
	return string;
}

/*
================
TGConsole::ShowOutput

What Python wrote since the last time, one line each.
================
*/
// FUNCTION: STBC 0x00736cf0
void TGConsole::ShowOutput( void ) {
	char *scan = GetPyString();
	char *line;
	for ( ;; ) {
		line = scan;
		while ( *scan != '\0' && *scan != '\r' && *scan != '\n' ) {
			scan++;
		}
		if ( *scan == '\0' ) {
			break;
		}
		*scan++ = '\0';
		float lineWidth = GetWidth() - textIndent;
		AddLine( new TGParagraph( line, lineWidth, NULL, fontName, fontSize, TGPF_READ_ONLY ) );
	}
	float lastWidth = GetWidth() - textIndent;
	AddLine( new TGParagraph( line, lastWidth, NULL, fontName, fontSize, TGPF_READ_ONLY ) );
}

/*
================
TGConsole::Layout

An empty console takes the size of its parent and starts with a prompt.
================
*/
// FUNCTION: STBC 0x00736df0
void TGConsole::Layout( void ) {
	if ( bounds.IsClear() && GetNumChildren() == 0 && parent != NULL ) {
		TGRect size;
		float width = parent->GetWidth();
		size.width = width;
		SetBounds( &size, true );
		AddLine( new TGPrompt( GetWidth() - textIndent, fontName, fontSize ) );
	}
	TGPane::Layout();
}

/*
================
TGConsole::UpdateCompletelyVisible

The pane's flags, then the parent always handles events, so the
console's keys reach it.
================
*/
// FUNCTION: STBC 0x00736f10
void TGConsole::UpdateCompletelyVisible( void ) {
	TGPane::UpdateCompletelyVisible();
	if ( GetParent() != NULL ) {
		GetParent()->SetAlwaysHandleEvents();
	}
}

/*
================
TGConsole::EvalString

SWIG: runs the string in Python as if it was typed at the prompt.
================
*/
// FUNCTION: STBC 0x00736f30
bool TGConsole::EvalString( char *string ) {
	TGPrompt *prompt = new TGPrompt( GetWidth() - textIndent, fontName, fontSize );
	prompt->AppendString( string, true );
	AddLine( prompt );
	return Execute( prompt );
}

/*
================
TGConsole::AddConsoleString

SWIG: shows the string as a line of its own above the prompt.
================
*/
// FUNCTION: STBC 0x00736fa0
void TGConsole::AddConsoleString( char *string ) {
	float width = GetWidth() - textIndent;
	TGParagraph *line = new TGParagraph( "", width, NULL, fontName, fontSize, TGPF_READ_ONLY );
	line->AppendString( string, true );
	TGUIObject *prompt = GetLastChild();
	RemoveChild( prompt, false );
	AddLine( line );
	AddLine( (TGParagraph *)prompt );
}

/*
================
TGPrompt::TGPrompt

A prompt line: the prompt string, wrapped at the width, in the font.
================
*/
// FUNCTION: STBC 0x00737040
TGPrompt::TGPrompt( float width, char *fontName, float fontSize ) : TGParagraph( PROMPT_STRING, width, NULL, fontName, fontSize, 0 ) {
}

/*
================
TGPrompt::SetCursorPosition

The cursor stays behind the prompt.
================
*/
// FUNCTION: STBC 0x00737070
void TGPrompt::SetCursorPosition( int position ) {
	TGParagraph::SetCursorPosition( position );
	if ( cursorPosition < PROMPT_LENGTH ) {
		cursorPosition = PROMPT_LENGTH;
	}
}

/*
================
TGPrompt::GetString

The text without the prompt.
================
*/
// FUNCTION: STBC 0x00737090
void TGPrompt::GetString( TGString *string ) {
	*string = this->string;
	string->Remove( 0, PROMPT_LENGTH );
}

/*
================
TGPrompt::GetCString

The text without the prompt, as a new C string.
================
*/
// FUNCTION: STBC 0x007370b0
char *TGPrompt::GetCString( void ) {
	string.Remove( 0, PROMPT_LENGTH );
	char *text = string.GetCString();
	string.InsertC( 0, PROMPT_STRING );
	return text;
}

/*
================
TGPrompt::KeyboardHandler

Home puts the cursor behind the prompt. Backspace and left stop there.
================
*/
// FUNCTION: STBC 0x007370e0
void TGPrompt::KeyboardHandler( TGKeyboardEvent *event ) {
	unsigned short unicode = event->GetUnicode();
	int keyState = event->GetKeyState();
	if ( keyState == KS_KEYUP && unicode == WC_HOME ) {
		cursorPosition = PROMPT_LENGTH;
		event->SetHandled();
	}
	if ( cursorPosition == PROMPT_LENGTH ) {
		if ( ( keyState == KS_NORMAL && unicode == '' ) || ( keyState == KS_KEYUP && unicode == WC_LEFT ) ) {
			event->SetHandled();
		}
	}
	if ( !event->EventHandled() ) {
		CallNextHandler( event );
	}
}

/*
================
TGConsole::Serialize

Saves the lines, the font name and the font size.
================
*/
// FUNCTION: STBC 0x00737140
bool TGConsole::Serialize( TGStream *stream ) {
	if ( !TGPane::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( lines.GetSize() );
	NiTListIterator pos = lines.GetHeadPos();
	while ( pos != NULL ) {
		stream->WriteAllocatedString( lines.GetNext( pos ) );
	}
	stream->WriteAllocatedString( fontName );
	stream->WriteFloat( fontSize );
	return true;
}

/*
================
TGConsole::UnSerialize

Loads what Serialize saved; no history line is shown.
================
*/
// FUNCTION: STBC 0x007371a0
bool TGConsole::UnSerialize( TGStream *stream ) {
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	int numLines = stream->ReadLong();
	for ( int i = numLines; i > 0; i-- ) {
		lines.AddTail( stream->ReadAllocatedString( -1 ) );
	}
	historyPos = NULL;
	fontName = stream->ReadAllocatedString( -1 );
	fontSize = stream->ReadFloat();
	return true;
}

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x00736530 _$E487
// FUNCTION: STBC 0x00736540 _$E483
// FUNCTION: STBC 0x00736550 _$E486
// FUNCTION: STBC 0x00736560 _$E484
// DATA: STBC 0x0099da08
TGEventHandlerTable TGConsole::classHandlers;

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x00736580 _$E492
// FUNCTION: STBC 0x00736590 _$E489
// FUNCTION: STBC 0x007365a0 _$E491
// FUNCTION: STBC 0x007365b0 _$E490
// DATA: STBC 0x0099da58
TGEventHandlerTable TGPrompt::classHandlers;
