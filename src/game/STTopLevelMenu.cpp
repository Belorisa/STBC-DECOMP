/*
===============================================================================

	STTopLevelMenu.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "STTopLevelMenu.h"
#include "STSubPane.h"
#include "STStylizedWindow.h"
#include "GraphicsModeInfo.h"
#include "InterfaceModule.h"
#include "KeyboardBinding.h"
#include "ObjectClass.h"
#include "PyEmbed.h"
#include "TacticalControlWindow.h"
#include "TopWindow.h"
#include "UtopiaModule.h"
#include "NiPoint2.h"

#include <stdio.h>

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0053e1f0 _$E602
// FUNCTION: STBC 0x0053e210 _$E601

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0053db30 _$E87
// FUNCTION: STBC 0x0053db40 _$E86
// FUNCTION: STBC 0x0053db50 _$E91
// FUNCTION: STBC 0x0053db60 _$E90
// FUNCTION: STBC 0x0053db70 _$E111
// FUNCTION: STBC 0x0053db80 _$E110
// FUNCTION: STBC 0x0053db90 _$E115
// FUNCTION: STBC 0x0053dba0 _$E114
// FUNCTION: STBC 0x0053dbb0 _$E119
// FUNCTION: STBC 0x0053dbc0 _$E118
// FUNCTION: STBC 0x0053dbd0 _$E123
// FUNCTION: STBC 0x0053dbe0 _$E122
// FUNCTION: STBC 0x0053dbf0 _$E129
// FUNCTION: STBC 0x0053dc00 _$E128
// FUNCTION: STBC 0x0053dc10 _$E140
// FUNCTION: STBC 0x0053dc20 _$E139
// FUNCTION: STBC 0x0053dc30 _$E154
// FUNCTION: STBC 0x0053dc40 _$E153
// FUNCTION: STBC 0x0053dc50 _$E159
// FUNCTION: STBC 0x0053dc60 _$E158
// FUNCTION: STBC 0x0053dc70 _$E168
// FUNCTION: STBC 0x0053dc80 _$E167
// FUNCTION: STBC 0x0053dc90 _$E172
// FUNCTION: STBC 0x0053dca0 _$E171
// FUNCTION: STBC 0x0053dcb0 _$E179
// FUNCTION: STBC 0x0053dcc0 _$E178
// FUNCTION: STBC 0x0053dcd0 _$E186
// FUNCTION: STBC 0x0053dce0 _$E185
// FUNCTION: STBC 0x0053dcf0 _$E196
// FUNCTION: STBC 0x0053dd00 _$E195
// FUNCTION: STBC 0x0053dd10 _$E200
// FUNCTION: STBC 0x0053dd20 _$E199
// FUNCTION: STBC 0x0053dd30 _$E205
// FUNCTION: STBC 0x0053dd40 _$E204
// FUNCTION: STBC 0x0053dd50 _$E210
// FUNCTION: STBC 0x0053dd60 _$E209
// FUNCTION: STBC 0x0053dd70 _$E219
// FUNCTION: STBC 0x0053dd80 _$E218
// FUNCTION: STBC 0x0053dd90 _$E223
// FUNCTION: STBC 0x0053dda0 _$E222
// FUNCTION: STBC 0x0053ddb0 _$E230
// FUNCTION: STBC 0x0053ddc0 _$E229
// FUNCTION: STBC 0x0053ddd0 _$E234
// FUNCTION: STBC 0x0053dde0 _$E233
// FUNCTION: STBC 0x0053ddf0 _$E240
// FUNCTION: STBC 0x0053de00 _$E239
// FUNCTION: STBC 0x0053de10 _$E244
// FUNCTION: STBC 0x0053de20 _$E243
// FUNCTION: STBC 0x0053de30 _$E248
// FUNCTION: STBC 0x0053de40 _$E247
// FUNCTION: STBC 0x0053de50 _$E252
// FUNCTION: STBC 0x0053de60 _$E251
// FUNCTION: STBC 0x0053de70 _$E256
// FUNCTION: STBC 0x0053de80 _$E255
// FUNCTION: STBC 0x0053de90 _$E260
// FUNCTION: STBC 0x0053dea0 _$E259
// FUNCTION: STBC 0x0053deb0 _$E264
// FUNCTION: STBC 0x0053dec0 _$E263
// FUNCTION: STBC 0x0053ded0 _$E268
// FUNCTION: STBC 0x0053dee0 _$E267
// FUNCTION: STBC 0x0053def0 _$E272
// FUNCTION: STBC 0x0053df00 _$E271
// FUNCTION: STBC 0x0053df10 _$E276
// FUNCTION: STBC 0x0053df20 _$E275
// FUNCTION: STBC 0x0053df30 _$E281
// FUNCTION: STBC 0x0053df40 _$E280
// FUNCTION: STBC 0x0053df50 _$E286
// FUNCTION: STBC 0x0053df60 _$E285
// FUNCTION: STBC 0x0053df70 _$E290
// FUNCTION: STBC 0x0053df80 _$E289
// FUNCTION: STBC 0x0053df90 _$E295
// FUNCTION: STBC 0x0053dfa0 _$E294
// FUNCTION: STBC 0x0053dfb0 _$E299
// FUNCTION: STBC 0x0053dfc0 _$E298
// FUNCTION: STBC 0x0053dfd0 _$E303
// FUNCTION: STBC 0x0053dfe0 _$E302
// FUNCTION: STBC 0x0053dff0 _$E307
// FUNCTION: STBC 0x0053e000 _$E306
// FUNCTION: STBC 0x0053e010 _$E311
// FUNCTION: STBC 0x0053e020 _$E310
// FUNCTION: STBC 0x0053e030 _$E316
// FUNCTION: STBC 0x0053e040 _$E315
// FUNCTION: STBC 0x0053e050 _$E320
// FUNCTION: STBC 0x0053e060 _$E319
// FUNCTION: STBC 0x0053e070 _$E324
// FUNCTION: STBC 0x0053e080 _$E323
// FUNCTION: STBC 0x0053e090 _$E328
// FUNCTION: STBC 0x0053e0a0 _$E327
// FUNCTION: STBC 0x0053e0b0 _$E334
// FUNCTION: STBC 0x0053e0c0 _$E333
// FUNCTION: STBC 0x0053e0d0 _$E339
// FUNCTION: STBC 0x0053e0e0 _$E338
// FUNCTION: STBC 0x0053e0f0 _$E344
// FUNCTION: STBC 0x0053e100 _$E343
// FUNCTION: STBC 0x0053e110 _$E348
// FUNCTION: STBC 0x0053e120 _$E347
// FUNCTION: STBC 0x0053e130 _$E353
// FUNCTION: STBC 0x0053e140 _$E352
// FUNCTION: STBC 0x0053e150 _$E357
// FUNCTION: STBC 0x0053e160 _$E356
// FUNCTION: STBC 0x0053e170 _$E361
// FUNCTION: STBC 0x0053e180 _$E360
// FUNCTION: STBC 0x0053e190 _$E366
// FUNCTION: STBC 0x0053e1a0 _$E365
// FUNCTION: STBC 0x0053e1b0 _$E370
// FUNCTION: STBC 0x0053e1c0 _$E369
// FUNCTION: STBC 0x0053e1d0 _$E375
// FUNCTION: STBC 0x0053e1e0 _$E374
// FUNCTION: STBC 0x0053e220 _$E379
// FUNCTION: STBC 0x0053e230 _$E378
// FUNCTION: STBC 0x0053e240 _$E383
// FUNCTION: STBC 0x0053e250 _$E382
// FUNCTION: STBC 0x0053e260 _$E388
// FUNCTION: STBC 0x0053e270 _$E387
// FUNCTION: STBC 0x0053e280 _$E393
// FUNCTION: STBC 0x0053e290 _$E392
// FUNCTION: STBC 0x0053e2a0 _$E397
// FUNCTION: STBC 0x0053e2b0 _$E396
// FUNCTION: STBC 0x0053e2c0 _$E401
// FUNCTION: STBC 0x0053e2d0 _$E400
// FUNCTION: STBC 0x0053e2e0 _$E406
// FUNCTION: STBC 0x0053e2f0 _$E405
// FUNCTION: STBC 0x0053e300 _$E410
// FUNCTION: STBC 0x0053e310 _$E409
// FUNCTION: STBC 0x0053e320 _$E414
// FUNCTION: STBC 0x0053e330 _$E413
// FUNCTION: STBC 0x0053e340 _$E418
// FUNCTION: STBC 0x0053e350 _$E417
// FUNCTION: STBC 0x0053e360 _$E422
// FUNCTION: STBC 0x0053e370 _$E421
// FUNCTION: STBC 0x0053e380 _$E431
// FUNCTION: STBC 0x0053e390 _$E430
// FUNCTION: STBC 0x0053e3a0 _$E436
// FUNCTION: STBC 0x0053e3b0 _$E435
// FUNCTION: STBC 0x0053e3c0 _$E440
// FUNCTION: STBC 0x0053e3d0 _$E439
// FUNCTION: STBC 0x0053e3e0 _$E445
// FUNCTION: STBC 0x0053e3f0 _$E444
// FUNCTION: STBC 0x0053e400 _$E450
// FUNCTION: STBC 0x0053e410 _$E449
// FUNCTION: STBC 0x0053e420 _$E520
// FUNCTION: STBC 0x0053e430 _$E519
// FUNCTION: STBC 0x0053e440 _$E525
// FUNCTION: STBC 0x0053e450 _$E524
// FUNCTION: STBC 0x0053e460 _$E529
// FUNCTION: STBC 0x0053e470 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0053cdc0 _$E36
// FUNCTION: STBC 0x0053cdd0 _$E33
// FUNCTION: STBC 0x0053cde0 _$E35
// FUNCTION: STBC 0x0053cdf0 _$E34
// FUNCTION: STBC 0x0053ce00 _$E42
// FUNCTION: STBC 0x0053ce10 _$E39
// FUNCTION: STBC 0x0053ce20 _$E41
// FUNCTION: STBC 0x0053ce30 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0053cc40 _$E591
// FUNCTION: STBC 0x0053cc50 _$E587
// FUNCTION: STBC 0x0053cc60 _$E590
// FUNCTION: STBC 0x0053cc70 _$E588

// DATA: STBC 0x0098a318
TGEventHandlerTable STTopLevelMenu::classHandlers;

// DATA: STBC 0x0098a34c
STTopLevelMenu *STTopLevelMenu::openMenu;

/*
================
STTopLevelMenu::Cast

The object as a top level menu; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0053cc90
STTopLevelMenu *STTopLevelMenu::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ST_TOP_LEVEL_MENU ) ) {
		return (STTopLevelMenu *)object;
	}
	return NULL;
}

/*
================
STTopLevelMenu::STTopLevelMenu
================
*/
// FUNCTION: STBC 0x0053ccc0 ??0STTopLevelMenu@@QAE@PAVTGString@@IPAVTGEvent@@PAVSTSubPane@@@Z
STTopLevelMenu::STTopLevelMenu( TGString *name, unsigned int menuFlags, TGEvent *event, STSubPane *subPane )
	: STMenu( name, menuFlags, event, subPane ) {
	InitTopLevel( true );
}

/*
================
STTopLevelMenu::STTopLevelMenu
================
*/
// FUNCTION: STBC 0x0053cd30 ??0STTopLevelMenu@@QAE@PADIPAVTGEvent@@PAVSTSubPane@@@Z
STTopLevelMenu::STTopLevelMenu( char *name, unsigned int menuFlags, TGEvent *event, STSubPane *subPane )
	: STMenu( name, menuFlags, event, subPane ) {
	// BUG: never used; retail constructs and destroys it all the same
	TGString wideName( name );
	InitTopLevel( true );
}

/*
================
STTopLevelMenu::InitTopLevel

Takes the parts a top level menu does not show (the marker, the end
caps, the title bar and the arrows) out of sight, enabled and open.
================
*/
// FUNCTION: STBC 0x0053ce40
void STTopLevelMenu::InitTopLevel( bool layout ) {
	SetNotCloseable();
	// BUG: the resolution is not used
	GraphicsModeInfo::GetCurrentMode()->GetCurrentResolution();
	owner = NULL;
	TGIcon *marker = TGIcon::Cast( TGPane::GetNthChild( STMENU_MARKER ) );
	TGIcon *leftEndCap = TGIcon::Cast( TGPane::GetNthChild( STMENU_LEFT_END_CAP ) );
	TGIcon *rightEndCap = TGIcon::Cast( TGPane::GetNthChild( STMENU_RIGHT_END_CAP ) );
	TGIcon *titleBar = TGIcon::Cast( TGPane::GetNthChild( STMENU_TITLE_BAR ) );
	TGPane *titlePane = TGPane::Cast( TGPane::GetNthChild( STMENU_TITLE_PANE ) );
	TGIcon *openedArrow = TGIcon::Cast( TGPane::GetNthChild( STMENU_OPENED_ARROW ) );
	TGIcon *closedArrow = TGIcon::Cast( TGPane::GetNthChild( STMENU_CLOSED_ARROW ) );
	resizeSubpane = true;
	marker->SetNotVisible( false );
	leftEndCap->SetNotVisible( false );
	rightEndCap->SetNotVisible( false );
	titleBar->SetNotVisible( false );
	titlePane->SetNotVisible( false );
	openedArrow->SetNotVisible( false );
	closedArrow->SetNotVisible( false );
	SetEnabled( false );
	Open( false );
}

/*
================
STTopLevelMenu::~STTopLevelMenu

The open menu closes first.
================
*/
// FUNCTION: STBC 0x0053cf80
STTopLevelMenu::~STTopLevelMenu( void ) {
	if ( openMenu == this ) {
		SetNotVisible( true );
		openMenu = NULL;
	}
}

/*
================
STTopLevelMenu::GotFocus
================
*/
// FUNCTION: STBC 0x0053cff0
void STTopLevelMenu::GotFocus( bool layout ) {
	STMenu::GotFocus( layout );
}

/*
================
STTopLevelMenu::LostFocus
================
*/
// FUNCTION: STBC 0x0053d000
void STTopLevelMenu::LostFocus( bool layout ) {
	STMenu::LostFocus( layout );
}

/*
================
STTopLevelMenu::SetVisible

Closes the menu open before, then shows this one, its menu pane and the
tactical control window, with the focus on the menu. A disabled menu
stays hidden. Either way the bridge drops its tool tips and the tactical
control window refreshes.
================
*/
// FUNCTION: STBC 0x0053d010
void STTopLevelMenu::SetVisible( bool layout ) {
	if ( openMenu != NULL && openMenu != this ) {
		openMenu->SetNotVisible( true );
	}
	if ( !IsEnabled() ) {
		PyEmbed::CallFunction( "BridgeHandlers", "DropCharacterToolTips", NULL, NULL, NULL, NULL );
		PyEmbed::CallFunction( "Tactical.Interface.TacticalControlWindow", "Refresh", NULL, NULL, NULL );
		return;
	}
	if ( !g_kUtopiaModule.IsLoading() ) {
		openMenu = this;
	}
	TGPane::SetVisible( layout );
	TGPane *conceptualParent = GetConceptualParent();
	if ( conceptualParent != NULL ) {
		conceptualParent->SetVisible( layout );
	}
	if ( GetParent() != NULL ) {
		GetParent()->SetVisible( layout );
	}
	InterfaceModule::ForceFocusOnObject( this );

	TacticalControlWindow *window = TacticalControlWindow::GetTacticalControlWindow();
	TGString name( "" );
	GetName( &name );
	TGPane *menuPane = window->GetMenuParentPane( &name );
	menuPane->SetVisible( true );
	STSubPane *subPane = (STSubPane *)GetSubPane();
	subPane->ResizeToContents( true );
	window->SetFocus( menuPane, false );
	window->SetVisible( true );
	PyEmbed::CallFunction( "BridgeHandlers", "DropCharacterToolTips", NULL, NULL, NULL, NULL );
	PyEmbed::CallFunction( "Tactical.Interface.TacticalControlWindow", "Refresh", NULL, NULL, NULL );
}

/*
================
STTopLevelMenu::SetNotVisible
================
*/
// FUNCTION: STBC 0x0053d1b0
void STTopLevelMenu::SetNotVisible( bool layout ) {
	CloseMenu( layout );
}

/*
================
STTopLevelMenu::CloseMenu
================
*/
// FUNCTION: STBC 0x0053d1c0
void STTopLevelMenu::CloseMenu( bool layout ) {
	STMenu *focus = STMenu::Cast( GetFocus() );
	if ( focus != NULL ) {
		focus->Close( true );
	}
	TGPane *conceptualParent = GetConceptualParent();
	TGPane::SetNotVisible( layout );
	if ( conceptualParent != NULL ) {
		conceptualParent->SetNotVisible( layout );
	}

	TacticalControlWindow *window = TacticalControlWindow::GetTacticalControlWindow();
	if ( window == NULL ) {
		return;
	}
	TGString name( "" );
	GetName( &name );
	TGPane *menuPane = window->GetMenuParentPane( &name );
	if ( menuPane != NULL ) {
		menuPane->SetNotVisible( true );
	}
	TGPane *windowParent = window->GetParent();
	if ( windowParent != NULL ) {
		windowParent->SetFocus( window, false );
	}
	if ( owner != NULL ) {
		owner = NULL;
	}
	if ( windowParent != NULL ) {
		PyEmbed::CallFunction( "Tactical.Interface.TacticalControlWindow", "Refresh", NULL, NULL, NULL );
	}
	if ( TopWindow::GetTopWindow()->IsTacticalVisible() ) {
		TGUIObject *first = window->GetFirstChild();
		if ( first != NULL ) {
			first->SetVisible( false );
			window->SetFocus( first, layout );
		}
	}
	if ( openMenu == this ) {
		openMenu = NULL;
	}
}

/*
================
STTopLevelMenu::SizeTitleRow

Sizes the sub pane to its contents while the menu is open; to nothing
while it is closed.
================
*/
// FUNCTION: STBC 0x0053d330
void STTopLevelMenu::SizeTitleRow( void ) {
	TGPane *subPane = GetSubPane();
	// BUG: not used
	TGUIObject *text = TGPane::Cast( TGPane::GetNthChild( STMENU_TITLE_PANE ) )->GetFirstChild();
	if ( !IsOpened() ) {
		subPane->Resize( 0.0f, 0.0f, false );
		return;
	}
	// BUG: not used
	TGRect clientArea = GetClientArea();
	NiPoint2 size;
	GetSubPaneDesiredSize( &size );
	subPane->Resize( size.x, size.y, false );
}

/*
================
STTopLevelMenu::PlaceTitleRow

The title bar at the corner, the title pane beside it and the sub pane
in the client area.
================
*/
// FUNCTION: STBC 0x0053d400
void STTopLevelMenu::PlaceTitleRow( void ) {
	TGPane *subPane = GetSubPane();
	// BUG: not used
	TGUIObject *text = TGPane::Cast( TGPane::GetNthChild( STMENU_TITLE_PANE ) )->GetFirstChild();
	TGUIObject *titleBar = TGPane::GetNthChild( STMENU_TITLE_BAR );
	TGPane *titlePane = TGPane::Cast( TGPane::GetNthChild( STMENU_TITLE_PANE ) );
	titleBar->SetPosition( 0.0f, 0.0f, false );
	titlePane->SetPosition( titleBar->GetLeft() + DEFAULT_ST_INDENT_HORIZ, 0.0f, false );
	TGRect clientArea = GetClientArea();
	subPane->SetPosition( clientArea.GetLeft(), clientArea.GetTop(), false );
}

/*
================
STTopLevelMenu::ResizeToContents
================
*/
// FUNCTION: STBC 0x0053d4e0
void STTopLevelMenu::ResizeToContents( bool layout ) {
	STMenu::ResizeToContents( false );
	Layout();
}

/*
================
STTopLevelMenu::GetClientArea

The whole width at the top: the stylized window's widest interior, the
parent's width, or the menu's own without a parent; the sub pane's
desired height.
================
*/
// FUNCTION: STBC 0x0053d500
TGRect STTopLevelMenu::GetClientArea( void ) {
	// BUG: not used
	TGUIObject *titleBar = TGPane::GetNthChild( STMENU_TITLE_BAR );
	TGRect area;
	TGPane *parentPane = GetParent();
	STStylizedWindow *window = STStylizedWindow::Cast( parentPane );
	NiPoint2 size;
	GetSubPaneDesiredSize( &size );
	float width;
	if ( parentPane != NULL ) {
		if ( window != NULL ) {
			width = window->GetMaximumInteriorWidth();
		} else {
			width = parentPane->GetWidth();
		}
	} else {
		width = GetWidth();
	}
	area.Set( 0.0f, 0.0f, width, size.y );
	return area;
}

/*
================
STTopLevelMenu::GetDesiredHeight
================
*/
// FUNCTION: STBC 0x0053d5f0
float STTopLevelMenu::GetDesiredHeight( void ) {
	NiPoint2 size;
	GetDesiredSize( &size );
	return size.y;
}

/*
================
STTopLevelMenu::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0053d610
void STTopLevelMenu::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STTopLevelMenu::MouseHandler, "STTopLevelMenu::MouseHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STTopLevelMenu::KeyboardHandler, "STTopLevelMenu::KeyboardHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STTopLevelMenu::HandleSelectOption, "STTopLevelMenu::HandleSelectOption" );
}

/*
================
STTopLevelMenu::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0053d650
void STTopLevelMenu::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_MOUSE, "STTopLevelMenu::MouseHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_KEYBOARD, "STTopLevelMenu::KeyboardHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_INPUT_SELECT_OPTION, "STTopLevelMenu::HandleSelectOption" );
}

/*
================
STTopLevelMenu::MouseHandler

A left button event over the sub pane goes to the items. Elsewhere,
the press takes the mouse, and the release over the title bar
activates the menu.
================
*/
// FUNCTION: STBC 0x0053d690
void STTopLevelMenu::MouseHandler( TGMouseEvent *event ) {
	if ( !IsVisible() || !IsEnabled() ) {
		CallNextHandler( event );
		event->SetHandled();
		return;
	}

	if ( event->IsButtonEvent() && ( event->GetFlags() & MEF_BUTTON_LEFT ) ) {
		g_kRootWindow.SetMouseObject( this );
		// MATCH-PENDING: R17, point's zero initialiser leaves no store; only point += position's operand order shows it
		NiPoint2 position;
		NiPoint2 point( 0.0f, 0.0f );
		event->GetPosition( &point );
		TGPane *subPane = GetSubPane();
		subPane->GetPosition( &position );
		point -= position;
		if ( !subPane->IsWithin( &point ) || g_kRootWindow.GetMouseGrabOwner() == this ) {
			if ( event->GetFlags() & MEF_BUTTON_DOWN ) {
				g_kRootWindow.GrabMouse( this );
			}
			if ( event->GetFlags() & MEF_BUTTON_UP ) {
				g_kRootWindow.ReleaseMouse( this );
				point += position;
				TGUIObject *titleBar = TGPane::GetNthChild( STMENU_TITLE_BAR );
				titleBar->GetPosition( &position );
				point -= position;
				if ( titleBar->IsWithin( &point ) ) {
					ActivateFromMouse( event );
				}
			}
		} else {
			CallNextHandler( event );
		}
	} else if ( g_kRootWindow.GetMouseGrabOwner() != this ) {
		CallNextHandler( event );
	}
	event->SetHandled();
}

/*
================
STTopLevelMenu::ActivateFromMouse
================
*/
// FUNCTION: STBC 0x0053d850
void STTopLevelMenu::ActivateFromMouse( TGMouseEvent *event ) {
	SendActivationEvent();
	if ( GetParent() != NULL ) {
		GetParent()->SetFocus( this, true );
	}
}

/*
================
STTopLevelMenu::KeyboardHandler

Runs the key's binding for the menu; an open, enabled menu passes what
is left to the sub pane.
================
*/
// FUNCTION: STBC 0x0053d880
void STTopLevelMenu::KeyboardHandler( TGKeyboardEvent *event ) {
	if ( g_kKeyboardBinding.LaunchEvent( event->GetUnicode(), event->GetKeyState(), this ) ) {
		event->SetHandled();
	}
	if ( IsOpened() && IsEnabled() && !event->EventHandled() ) {
		event->SetDestination( GetSubPane() );
		GetSubPane()->ProcessEvent( event );
	}
}

/*
================
STTopLevelMenu::HandleSelectOption

Passes the selection on to the sub pane.
================
*/
// FUNCTION: STBC 0x0053d8f0
void STTopLevelMenu::HandleSelectOption( TGIntEvent *event ) {
	// BUG: the height is not used
	FocusHeight();
	if ( event->GetEventType() == ET_INPUT_SELECT_OPTION ) {
		event->SetDestination( GetSubPane() );
		GetSubPane()->ProcessEvent( event );
	}
}

/*
================
STTopLevelMenu::SetResizeSubpane
================
*/
// FUNCTION: STBC 0x0053d940
void STTopLevelMenu::SetResizeSubpane( bool resize, bool layout ) {
	resizeSubpane = resize;
	if ( layout ) {
		Layout();
	}
}

/*
================
STTopLevelMenu::WriteOpenMenu

The open menu is saved as its ID.
================
*/
// FUNCTION: STBC 0x0053d960
bool STTopLevelMenu::WriteOpenMenu( TGStream *stream ) {
	if ( !STMenu::WriteColorSchemes( stream ) ) {
		return false;
	}
	stream->WriteID( GetSavedID( openMenu ) );
	return true;
}

/*
================
STTopLevelMenu::ReadOpenMenu

Keeps the ID in the pointer until PostFixUpOpenMenu.
================
*/
// FUNCTION: STBC 0x0053d9a0
bool STTopLevelMenu::ReadOpenMenu( TGStream *stream ) {
	if ( !STMenu::ReadColorSchemes( stream ) ) {
		return false;
	}
	openMenu = (STTopLevelMenu *)stream->ReadID();
	return true;
}

/*
================
STTopLevelMenu::FixUpOpenMenu
================
*/
// FUNCTION: STBC 0x0053d9d0
bool STTopLevelMenu::FixUpOpenMenu( void ) {
	if ( openMenu != NULL && GetTGObjectPtr( (long)openMenu ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
STTopLevelMenu::PostFixUpOpenMenu
================
*/
// FUNCTION: STBC 0x0053d9f0
void STTopLevelMenu::PostFixUpOpenMenu( void ) {
	if ( openMenu == NULL ) {
		openMenu = NULL;
	} else {
		openMenu = (STTopLevelMenu *)GetTGObjectPtr( (long)openMenu );
	}
}

/*
================
STTopLevelMenu::Serialize

The owner is saved as its ID.
================
*/
// FUNCTION: STBC 0x0053da10
bool STTopLevelMenu::Serialize( TGStream *stream ) {
	char message[256];
	if ( !STMenu::Serialize( stream ) ) {
		return false;
	}
	stream->WriteBool( resizeSubpane );
	stream->WriteID( GetSavedID( owner ) );
	if ( owner != NULL ) {
		sprintf( message, "Saving menu with owner %s (ID %d)\n", owner->GetName(), owner->GetObjID() );
		TGObject::Log( message );
	}
	return true;
}

/*
================
STTopLevelMenu::UnSerialize

Keeps the owner's ID in the pointer until PostFixUp.
================
*/
// FUNCTION: STBC 0x0053da90
bool STTopLevelMenu::UnSerialize( TGStream *stream ) {
	if ( !STMenu::UnSerialize( stream ) ) {
		return false;
	}
	resizeSubpane = stream->ReadBool();
	owner = (ObjectClass *)stream->ReadID();
	return true;
}

/*
================
STTopLevelMenu::FixUpPointers

Fails until the owner the stream named is loaded.
================
*/
// FUNCTION: STBC 0x0053dad0
bool STTopLevelMenu::FixUpPointers( void ) {
	if ( !STMenu::FixUpPointers() ) {
		return false;
	}
	if ( owner != NULL && GetTGObjectPtr( (long)owner ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
STTopLevelMenu::PostFixUp

Replaces the ID with the owner.
================
*/
// FUNCTION: STBC 0x0053db00
void STTopLevelMenu::PostFixUp( void ) {
	STMenu::PostFixUp();
	if ( owner == NULL ) {
		owner = NULL;
	} else {
		owner = (ObjectClass *)GetTGObjectPtr( (long)owner );
	}
}
