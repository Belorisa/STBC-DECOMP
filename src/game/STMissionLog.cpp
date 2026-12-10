/*
===============================================================================

	STMissionLog.cpp

	The mission log: lines of text in a scrolling window.

===============================================================================
*/

#include "STMissionLog.h"
#include "STStylizedWindow.h"
#include "STSubPane.h"
#include "TGConfigMapping.h"
#include "TGParagraph.h"
#include "STButton.h"
#include "STColors.h"
#include "ModalDialogWindow.h"
#include "TGEvent.h"
#include "TGEventManager.h"
#include "TGIntEvent.h"
#include "TGKeyboardEvent.h"
#include "TGMouseEvent.h"
#include "TGStream.h"
#include <iostream>
#include "TopWindow.h"
#include "InterfaceModule.h"
#include "TGEventHandlerTable.h"
#include "UtopiaModule.h"
#include "TGLocalizationDatabase.h"
#include "TGLocalizationManager.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00529b10 _$E471
// FUNCTION: STBC 0x00529b30 _$E470
// FUNCTION: STBC 0x00529530 _$E40
// FUNCTION: STBC 0x00529540 _$E39
// FUNCTION: STBC 0x00529550 _$E44
// FUNCTION: STBC 0x00529560 _$E43
// FUNCTION: STBC 0x00529570 _$E48
// FUNCTION: STBC 0x00529580 _$E47
// FUNCTION: STBC 0x00529590 _$E52
// FUNCTION: STBC 0x005295a0 _$E51
// FUNCTION: STBC 0x005295b0 _$E56
// FUNCTION: STBC 0x005295c0 _$E55
// FUNCTION: STBC 0x005295d0 _$E60
// FUNCTION: STBC 0x005295e0 _$E59
// FUNCTION: STBC 0x005295f0 _$E82
// FUNCTION: STBC 0x00529600 _$E81
// FUNCTION: STBC 0x00529610 _$E89
// FUNCTION: STBC 0x00529620 _$E88
// FUNCTION: STBC 0x00529630 _$E102
// FUNCTION: STBC 0x00529640 _$E101
// FUNCTION: STBC 0x00529650 _$E107
// FUNCTION: STBC 0x00529660 _$E106
// FUNCTION: STBC 0x00529670 _$E194
// FUNCTION: STBC 0x00529680 _$E193
// FUNCTION: STBC 0x00529690 _$E198
// FUNCTION: STBC 0x005296a0 _$E197
// FUNCTION: STBC 0x005296b0 _$E202
// FUNCTION: STBC 0x005296c0 _$E201
// FUNCTION: STBC 0x005296d0 _$E209
// FUNCTION: STBC 0x005296e0 _$E208
// FUNCTION: STBC 0x005296f0 _$E287
// FUNCTION: STBC 0x00529700 _$E286
// FUNCTION: STBC 0x00529710 _$E291
// FUNCTION: STBC 0x00529720 _$E290
// FUNCTION: STBC 0x00529730 _$E112
// FUNCTION: STBC 0x00529740 _$E111
// FUNCTION: STBC 0x00529750 _$E276
// FUNCTION: STBC 0x00529760 _$E275
// FUNCTION: STBC 0x00529770 _$E280
// FUNCTION: STBC 0x00529780 _$E279
// FUNCTION: STBC 0x00529790 _$E303
// FUNCTION: STBC 0x005297a0 _$E302
// FUNCTION: STBC 0x005297b0 _$E310
// FUNCTION: STBC 0x005297c0 _$E309
// FUNCTION: STBC 0x005297d0 _$E350
// FUNCTION: STBC 0x005297e0 _$E349
// FUNCTION: STBC 0x005297f0 _$E356
// FUNCTION: STBC 0x00529800 _$E355
// FUNCTION: STBC 0x00529810 _$E295
// FUNCTION: STBC 0x00529820 _$E294
// FUNCTION: STBC 0x00529830 _$E299
// FUNCTION: STBC 0x00529840 _$E298
// FUNCTION: STBC 0x00529850 _$E314
// FUNCTION: STBC 0x00529860 _$E313
// FUNCTION: STBC 0x00529870 _$E318
// FUNCTION: STBC 0x00529880 _$E317
// FUNCTION: STBC 0x00529890 _$E322
// FUNCTION: STBC 0x005298a0 _$E321
// FUNCTION: STBC 0x005298b0 _$E326
// FUNCTION: STBC 0x005298c0 _$E325
// FUNCTION: STBC 0x005298d0 _$E330
// FUNCTION: STBC 0x005298e0 _$E329
// FUNCTION: STBC 0x005298f0 _$E334
// FUNCTION: STBC 0x00529900 _$E333
// FUNCTION: STBC 0x00529910 _$E338
// FUNCTION: STBC 0x00529920 _$E337
// FUNCTION: STBC 0x00529930 _$E342
// FUNCTION: STBC 0x00529940 _$E341
// FUNCTION: STBC 0x00529950 _$E117
// FUNCTION: STBC 0x00529960 _$E116
// FUNCTION: STBC 0x00529970 _$E346
// FUNCTION: STBC 0x00529980 _$E345
// FUNCTION: STBC 0x00529990 _$E122
// FUNCTION: STBC 0x005299a0 _$E121
// FUNCTION: STBC 0x005299b0 _$E360
// FUNCTION: STBC 0x005299c0 _$E359
// FUNCTION: STBC 0x005299d0 _$E364
// FUNCTION: STBC 0x005299e0 _$E363
// FUNCTION: STBC 0x005299f0 _$E368
// FUNCTION: STBC 0x00529a00 _$E367
// FUNCTION: STBC 0x00529a10 _$E372
// FUNCTION: STBC 0x00529a20 _$E371
// FUNCTION: STBC 0x00529a30 _$E131
// FUNCTION: STBC 0x00529a40 _$E130
// FUNCTION: STBC 0x00529a50 _$E376
// FUNCTION: STBC 0x00529a60 _$E375
// FUNCTION: STBC 0x00529a70 _$E380
// FUNCTION: STBC 0x00529a80 _$E379
// FUNCTION: STBC 0x00529a90 _$E384
// FUNCTION: STBC 0x00529aa0 _$E383
// FUNCTION: STBC 0x00529ab0 _$E137
// FUNCTION: STBC 0x00529ac0 _$E136
// FUNCTION: STBC 0x00529ad0 _$E142
// FUNCTION: STBC 0x00529ae0 _$E141
// FUNCTION: STBC 0x00529af0 _$E152
// FUNCTION: STBC 0x00529b00 _$E151
// FUNCTION: STBC 0x00529b40 _$E388
// FUNCTION: STBC 0x00529b50 _$E387
// FUNCTION: STBC 0x00529b60 _$E157
// FUNCTION: STBC 0x00529b70 _$E156
// FUNCTION: STBC 0x00529b80 _$E392
// FUNCTION: STBC 0x00529b90 _$E391
// FUNCTION: STBC 0x00529ba0 _$E396
// FUNCTION: STBC 0x00529bb0 _$E395
// FUNCTION: STBC 0x00529bc0 _$E162
// FUNCTION: STBC 0x00529bd0 _$E161
// FUNCTION: STBC 0x00529be0 _$E400
// FUNCTION: STBC 0x00529bf0 _$E399
// FUNCTION: STBC 0x00529c00 _$E147
// FUNCTION: STBC 0x00529c10 _$E146
// FUNCTION: STBC 0x00529c20 _$E404
// FUNCTION: STBC 0x00529c30 _$E403
// FUNCTION: STBC 0x00529c40 _$E408
// FUNCTION: STBC 0x00529c50 _$E407
// FUNCTION: STBC 0x00529c60 _$E167
// FUNCTION: STBC 0x00529c70 _$E166
// FUNCTION: STBC 0x00529c80 _$E172
// FUNCTION: STBC 0x00529c90 _$E171
// FUNCTION: STBC 0x00529ca0 _$E412
// FUNCTION: STBC 0x00529cb0 _$E411
// FUNCTION: STBC 0x00529cc0 _$E416
// FUNCTION: STBC 0x00529cd0 _$E415
// FUNCTION: STBC 0x00529ce0 _$E420
// FUNCTION: STBC 0x00529cf0 _$E419
// FUNCTION: STBC 0x00529d00 _$E424
// FUNCTION: STBC 0x00529d10 _$E423
// FUNCTION: STBC 0x00529d20 _$E428
// FUNCTION: STBC 0x00529d30 _$E427
// FUNCTION: STBC 0x00529d40 _$E432
// FUNCTION: STBC 0x00529d50 _$E431
// FUNCTION: STBC 0x00529d60 _$E436
// FUNCTION: STBC 0x00529d70 _$E435
// FUNCTION: STBC 0x00529d80 _$E440
// FUNCTION: STBC 0x00529d90 _$E439
// FUNCTION: STBC 0x00529da0 _$E177
// FUNCTION: STBC 0x00529db0 _$E176
// FUNCTION: STBC 0x00529dc0 _$E444
// FUNCTION: STBC 0x00529dd0 _$E443
// FUNCTION: STBC 0x00529de0 _$E182
// FUNCTION: STBC 0x00529df0 _$E181
// FUNCTION: STBC 0x00529e00 _$E187
// FUNCTION: STBC 0x00529e10 _$E186
// FUNCTION: STBC 0x00529e20 _$E448
// FUNCTION: STBC 0x00529e30 _$E447
// FUNCTION: STBC 0x00529e40 _$E453
// FUNCTION: STBC 0x00529e50 _$E452
// FUNCTION: STBC 0x00529e60 _$E457
// FUNCTION: STBC 0x00529e70 _$E456

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005294b0 _$E251
// FUNCTION: STBC 0x005294c0 _$E248
// FUNCTION: STBC 0x005294d0 _$E250
// FUNCTION: STBC 0x005294e0 _$E249
// FUNCTION: STBC 0x005294f0 _$E257
// FUNCTION: STBC 0x00529500 _$E254
// FUNCTION: STBC 0x00529510 _$E256
// FUNCTION: STBC 0x00529520 _$E255

// The options file's section and key of the number of stored lines.
#define OPTIONS_SECTION		"General Options"
#define LINES_KEY			"Lines in Mission Log"

// DATA: STBC 0x00989414
STMissionLog *STMissionLog::missionLog;

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00528680 _$E463
// FUNCTION: STBC 0x00528690 _$E459
// FUNCTION: STBC 0x005286a0 _$E462
// FUNCTION: STBC 0x005286b0 _$E460
// DATA: STBC 0x00989338
TGEventHandlerTable STMissionLog::classHandlers;

/*
================
STMissionLog::STMissionLog

Without an ID the log builds its window: the lines pane inside a stylized
window centred over the screen, and the close button below it. The log
starts hidden.
================
*/
// FUNCTION: STBC 0x005286d0 ??0STMissionLog@@QAE@J@Z
// PARKED: register/schedule: the close button's SetPosition loads its vtable and the button's height after pushing the arguments in retail, before them here (tried parentheses, a local for the window's bottom)
STMissionLog::STMissionLog( long id ) : TGPane( id ) {
	numStoredLines = 100;
	numLines = 0;
	if ( g_kConfigMapping.HasValue( OPTIONS_SECTION, LINES_KEY ) ) {
		numStoredLines = g_kConfigMapping.GetIntValue( OPTIONS_SECTION, LINES_KEY );
	} else {
		g_kConfigMapping.SetIntValue( OPTIONS_SECTION, LINES_KEY, 100 );
	}
	focus = NULL;
	if ( id == 0 ) {
		Resize( 1.0f, 1.0f, true );
		STSubPane *linesPane = new STSubPane( 0L, true );
		TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Bridge Menus.tgl", true );
		STStylizedWindow *window = new STStylizedWindow( "StylizedWindow", "MissionLog", database->GetString( "Mission Log" ), 0.0f, 0.0f, NULL, false, 0.0f, 0.0f, &g_kInterfaceBorderColor );
		window->SetFixedSize( 0.7f, 0.7f, false );
		linesPane->Resize( window->GetMaximumInteriorWidth(), window->GetMaximumInteriorHeight(), false );
		window->AddChild( linesPane, 0.0f, 0.0f, false );
		AddChild( window, 0.0f, 0.0f, false );
		TGPane::SetFocus( window, false );
		window->SetPosition( 0.5f - window->GetMaximumWidth() * 0.5f, 0.5f - window->GetMaximumHeight() * 0.5f, false );
		window->SetVisible( true );
		TGEvent *event = new TGEvent;
		event->SetDestination( this );
		event->SetEventType( ET_OKAY );
		STButton *closeButton = new STButton( database->GetString( "Close" ), event, STBSF_SIZE_TO_TEXT, 0.0f, 0.0f, NULL, 200 );
		AddChild( closeButton, 0.0f, 0.0f, false );
		closeButton->SetPosition( 0.5f - closeButton->GetWidth() * 0.5f, ( window->GetHeight() + window->GetTop() ) + closeButton->GetHeight() * 0.25f, false );
		g_kLocalizationManager.Unload( database );
		SetNotBatchChildPolys( false );
	}
	TGPane::SetNotVisible( false );
	flags |= TGUIO_ALWAYS_HANDLE_EVENTS;
	pausedGame = false;
	missionLog = this;
}

/*
================
STMissionLog::~STMissionLog

The game was paused to show the log: it resumes.
================
*/
// FUNCTION: STBC 0x00528b00 ??1STMissionLog@@UAE@XZ
STMissionLog::~STMissionLog( void ) {
	if ( pausedGame ) {
		g_kUtopiaModule.Pause( false );
	}
	missionLog = NULL;
}

/*
================
STMissionLog::GetLinesPane

The sub pane that holds the lines: the first child of the log's window.
================
*/
inline STSubPane *STMissionLog::GetLinesPane( void ) {
	STStylizedWindow *window = STStylizedWindow::Cast( GetNthChild( 0 ) );

	// BUG: the interior pane is fetched and dropped; the lines are the window's own first child.
	window->GetInteriorPane();
	return STSubPane::Cast( window->GetNthChild( 0 ) );
}

/*
================
STMissionLog::SetNumStoredLines

Keeps at most that many lines, dropping the oldest, and saves the number in
the options.
================
*/
// FUNCTION: STBC 0x00528B70
void STMissionLog::SetNumStoredLines( int count ) {
	STSubPane *subPane = GetLinesPane();

	numStoredLines = count;
	while ( numLines > numStoredLines ) {
		TGUIObject *oldest = subPane->GetFirstChild();
		subPane->DeleteChild( oldest, false );
		numLines--;
	}
	subPane->ResizeToContents( true );
	Layout();
	g_kConfigMapping.SetIntValue( OPTIONS_SECTION, LINES_KEY, numStoredLines );
}

/*
================
STMissionLog::AddLine

Adds the line as a paragraph as wide as the window's interior.
================
*/
// FUNCTION: STBC 0x00528C20
void STMissionLog::AddLine( TGString *line ) {
	STStylizedWindow *window = (STStylizedWindow *)GetNthChild( 0 );
	AddParagraph( new TGParagraph( line, window->GetMaximumInteriorWidth() * 0.9f, NULL, "", 0.0f, TGPF_WORD_WRAP | TGPF_READ_ONLY ) );
}

/*
================
STMissionLog::AddParagraph

Adds the paragraph as the newest line and drops the oldest past the
stored count (name invented).
================
*/
// FUNCTION: STBC 0x00528CB0
void STMissionLog::AddParagraph( TGParagraph *paragraph ) {
	STSubPane *subPane = GetLinesPane();

	subPane->AddChild( paragraph, 0.0f, 0.0f, false );
	numLines++;
	while ( numLines > numStoredLines ) {
		TGUIObject *oldest = subPane->GetFirstChild();
		subPane->DeleteChild( oldest, false );
		numLines--;
	}
	if ( GetFlags() & TGUIO_VISIBLE ) {
		subPane->ResizeToContents( true );
		Layout();
	}
}

/*
================
STMissionLog::ClearLines
================
*/
// FUNCTION: STBC 0x00528D70
void STMissionLog::ClearLines( void ) {
	STSubPane *subPane = GetLinesPane();

	while ( subPane->GetNumChildren() > 0 ) {
		TGUIObject *oldest = subPane->GetFirstChild();
		subPane->DeleteChild( oldest, false );
	}
	numLines = 0;
	if ( GetFlags() & TGUIO_VISIBLE ) {
		subPane->ResizeToContents( true );
		Layout();
	}
}

/*
================
STMissionLog::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00528e10
void STMissionLog::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STMissionLog::MouseHandler, "STMissionLog::MouseHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STMissionLog::KeyboardHandler, "STMissionLog::KeyboardHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STMissionLog::Close, "STMissionLog::Close" );
}

/*
================
STMissionLog::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00528e50
void STMissionLog::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_MOUSE, "STMissionLog::MouseHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_KEYBOARD, "STMissionLog::KeyboardHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_OKAY, "STMissionLog::Close" );
}

/*
================
STMissionLog::MouseHandler

A click of the right button, or of the left one outside the window, closes
the log.
================
*/
// FUNCTION: STBC 0x00528e90
void STMissionLog::MouseHandler( TGMouseEvent *event ) {
	if ( !IsCompletelyVisible() ) {
		CallNextHandler( event );
		return;
	}
	if ( event->IsButtonEvent() && ( event->GetFlags() & MEF_BUTTON_UP ) ) {
		NiPoint2 point;
		event->GetPosition( &point );
		STStylizedWindow *window = STStylizedWindow::Cast( GetNthChild( 0 ) );
		NiPoint2 windowPosition;
		window->GetPosition( &windowPosition );
		point -= windowPosition;
		if ( ( event->GetFlags() & MEF_BUTTON_RIGHT ) || ( ( event->GetFlags() & MEF_BUTTON_LEFT ) && !window->IsWithin( &point ) ) ) {
			SetNotVisible( false );
			TGPane *pane = GetParent();
			pane->SetFocus( pane->GetNextChild( this ), false );
			pane->MoveToBack( this, true );
			g_kUtopiaModule.Pause( false );
			event->SetHandled();
		}
	}
	if ( !event->EventHandled() ) {
		CallNextHandler( event );
	}
}

/*
================
STMissionLog::KeyboardHandler

Up and down scroll the window while the key is held; left, space and
backspace close the log.
================
*/
// FUNCTION: STBC 0x00528fd0
void STMissionLog::KeyboardHandler( TGKeyboardEvent *event ) {
	if ( !IsVisible() ) {
		CallNextHandler( event );
		return;
	}
	unsigned short key = event->GetUnicode();
	int state = event->GetKeyState();
	STStylizedWindow *window = STStylizedWindow::Cast( GetFirstChild() );
	if ( state == KS_KEYDOWN ) {
		if ( key == WC_UP || key == WC_DOWN ) {
			TGIntEvent *scroll = new TGIntEvent;
			scroll->SetEventType( ET_ST_SCROLL );
			scroll->SetDestination( window );
			if ( key == WC_UP ) {
				scroll->SetInt( -1 );
			} else {
				scroll->SetInt( 1 );
			}
			g_kEventManager.AddEvent( scroll );
			event->SetHandled();
		}
	} else if ( state == KS_KEYUP ) {
		if ( key == WC_LEFT || key == ' ' || key == WC_BACKSPACE ) {
			SetNotVisible( false );
			TGPane *pane = GetParent();
			pane->SetFocus( pane->GetNextChild( this ), false );
			pane->MoveToBack( this, true );
			g_kUtopiaModule.Pause( false );
			event->SetHandled();
		}
		if ( key == WC_UP || key == WC_DOWN ) {
			TGIntEvent *scroll = new TGIntEvent;
			scroll->SetEventType( ET_ST_SCROLL );
			scroll->SetDestination( window );
			scroll->SetInt( 0 );
			g_kEventManager.AddEvent( scroll );
			event->SetHandled();
		}
	}
	if ( !event->EventHandled() ) {
		CallNextHandler( event );
	}
}

/*
================
STMissionLog::Close

The close button: the log hides, the focus goes back and the game resumes.
================
*/
// FUNCTION: STBC 0x00529170
void STMissionLog::Close( TGEvent *event ) {
	SetNotVisible( false );
	TGPane *pane = GetParent();
	pane->SetFocus( pane->GetNextChild( this ), false );
	pane->MoveToBack( this, true );
	pausedGame = false;
	g_kUtopiaModule.Pause( false );
}

/*
================
STMissionLog::Layout

The lines are as wide as the window's interior.
================
*/
// FUNCTION: STBC 0x005291c0
void STMissionLog::Layout( void ) {
	STStylizedWindow *window = (STStylizedWindow *)GetNthChild( 0 );
	if ( window != NULL ) {
		window->GetInteriorPane();
		STSubPane *linesPane = STSubPane::Cast( window->GetNthChild( 0 ) );
		if ( linesPane != NULL ) {
			int numChildren = linesPane->GetNumChildren();
			for ( int i = 0; i < numChildren; i++ ) {
				TGParagraph *paragraph = TGParagraph::Cast( linesPane->GetNthChild( i ) );
				if ( paragraph != NULL ) {
					paragraph->SetWrapWidth( window->GetMaximumInteriorWidth() * 0.9f, true );
				}
			}
		}
	}
	TGPane::Layout();
}

/*
================
STMissionLog::SetVisible

Showing the log hides the subtitles, pauses the game and scrolls the
lines to the end.
================
*/
// FUNCTION: STBC 0x00529280
void STMissionLog::SetVisible( bool layout ) {
	TGPane::GotFocus( true );
	pausedGame = true;
	MainWindow *subtitles = TopWindow::GetTopWindow()->FindMainWindow( MWT_SUBTITLE );
	if ( subtitles != NULL ) {
		subtitles->SetNotVisible( true );
	}
	TGPane::SetVisible( false );
	STStylizedWindow *window = STStylizedWindow::Cast( GetNthChild( 0 ) );
	STSubPane *linesPane = STSubPane::Cast( window->GetNthChild( 0 ) );
	linesPane->Layout();
	if ( window != NULL ) {
		window->GetInteriorPane();
		STSubPane *lines = STSubPane::Cast( window->GetNthChild( 0 ) );
		if ( lines != NULL ) {
			int numChildren = lines->GetNumChildren();
			for ( int i = 0; i < numChildren; i++ ) {
				TGParagraph *paragraph = TGParagraph::Cast( lines->GetNthChild( i ) );
				if ( paragraph != NULL ) {
					paragraph->SetWrapWidth( window->GetMaximumInteriorWidth() * 0.9f, true );
				}
			}
		}
	}
	linesPane->ResizeToContents( true );
	window->InteriorChangedSize( true );
	if ( window != NULL ) {
		window->ScrollToBottom();
	}
	Layout();
	InterfaceModule::ForceFocusOnObject( GetLastChild() );
	InterfaceModule::DoTheRightThing();
}

/*
================
STMissionLog::SetNotVisible
================
*/
// FUNCTION: STBC 0x005293f0
void STMissionLog::SetNotVisible( bool layout ) {
	TGPane::LostFocus( true );
	MainWindow *subtitles = TopWindow::GetTopWindow()->FindMainWindow( MWT_SUBTITLE );
	if ( subtitles != NULL ) {
		subtitles->SetVisible( true );
	}
	TGPane::SetNotVisible( layout );
	InterfaceModule::DoTheRightThing();
}

/*
================
STMissionLog::Serialize
================
*/
// FUNCTION: STBC 0x00529430
bool STMissionLog::Serialize( TGStream *stream ) {
	if ( !TGPane::Serialize( stream ) ) {
		return false;
	}
	stream->WriteInt( numStoredLines );
	stream->WriteInt( numLines );
	return true;
}

/*
================
STMissionLog::UnSerialize
================
*/
// FUNCTION: STBC 0x00529470
bool STMissionLog::UnSerialize( TGStream *stream ) {
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	numStoredLines = stream->ReadInt();
	numLines = stream->ReadInt();
	return true;
}
