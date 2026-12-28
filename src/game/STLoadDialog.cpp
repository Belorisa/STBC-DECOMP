/*
===============================================================================

	STLoadDialog.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>
#include <io.h>

#include "STLoadDialog.h"
#include "STButton.h"
#include "STColors.h"
#include "STFileMenu.h"
#include "STRoundedButton.h"
#include "FocusManager.h"
#include "GraphicsModeInfo.h"
#include "KeyboardBinding.h"
#include "ModalDialogWindow.h"
#include "PyEmbed.h"
#include "TGEvent.h"
#include "TGEventHandlerTable.h"
#include "TGIntEvent.h"
#include "TGEventManager.h"
#include "TGKeyboardEvent.h"
#include "TGLocalizationDatabase.h"
#include "TGLocalizationManager.h"
#include "TGString.h"
#include "TopWindow.h"
#include "UtopiaModule.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00524bc0 _$E80
// FUNCTION: STBC 0x00524bd0 _$E79
// FUNCTION: STBC 0x00524be0 _$E84
// FUNCTION: STBC 0x00524bf0 _$E83
// FUNCTION: STBC 0x00524c00 _$E88
// FUNCTION: STBC 0x00524c10 _$E87
// FUNCTION: STBC 0x00524c20 _$E92
// FUNCTION: STBC 0x00524c30 _$E91
// FUNCTION: STBC 0x00524c40 _$E96
// FUNCTION: STBC 0x00524c50 _$E95
// FUNCTION: STBC 0x00524c60 _$E100
// FUNCTION: STBC 0x00524c70 _$E99
// FUNCTION: STBC 0x00524c80 _$E122
// FUNCTION: STBC 0x00524c90 _$E121
// FUNCTION: STBC 0x00524ca0 _$E129
// FUNCTION: STBC 0x00524cb0 _$E128
// FUNCTION: STBC 0x00524cc0 _$E142
// FUNCTION: STBC 0x00524cd0 _$E141
// FUNCTION: STBC 0x00524ce0 _$E147
// FUNCTION: STBC 0x00524cf0 _$E146
// FUNCTION: STBC 0x00524d00 _$E154
// FUNCTION: STBC 0x00524d10 _$E153
// FUNCTION: STBC 0x00524d20 _$E158
// FUNCTION: STBC 0x00524d30 _$E157
// FUNCTION: STBC 0x00524d40 _$E162
// FUNCTION: STBC 0x00524d50 _$E161
// FUNCTION: STBC 0x00524d60 _$E169
// FUNCTION: STBC 0x00524d70 _$E168
// FUNCTION: STBC 0x00524d80 _$E244
// FUNCTION: STBC 0x00524d90 _$E243
// FUNCTION: STBC 0x00524da0 _$E248
// FUNCTION: STBC 0x00524db0 _$E247
// FUNCTION: STBC 0x00524dc0 _$E253
// FUNCTION: STBC 0x00524dd0 _$E252
// FUNCTION: STBC 0x00524de0 _$E258
// FUNCTION: STBC 0x00524df0 _$E257
// FUNCTION: STBC 0x00524e00 _$E262
// FUNCTION: STBC 0x00524e10 _$E261
// FUNCTION: STBC 0x00524e20 _$E266
// FUNCTION: STBC 0x00524e30 _$E265
// FUNCTION: STBC 0x00524e40 _$E273
// FUNCTION: STBC 0x00524e50 _$E272
// FUNCTION: STBC 0x00524e60 _$E277
// FUNCTION: STBC 0x00524e70 _$E276
// FUNCTION: STBC 0x00524e80 _$E283
// FUNCTION: STBC 0x00524e90 _$E282
// FUNCTION: STBC 0x00524ea0 _$E287
// FUNCTION: STBC 0x00524eb0 _$E286
// FUNCTION: STBC 0x00524ec0 _$E291
// FUNCTION: STBC 0x00524ed0 _$E290
// FUNCTION: STBC 0x00524ee0 _$E295
// FUNCTION: STBC 0x00524ef0 _$E294
// FUNCTION: STBC 0x00524f00 _$E299
// FUNCTION: STBC 0x00524f10 _$E298
// FUNCTION: STBC 0x00524f20 _$E303
// FUNCTION: STBC 0x00524f30 _$E302
// FUNCTION: STBC 0x00524f40 _$E307
// FUNCTION: STBC 0x00524f50 _$E306
// FUNCTION: STBC 0x00524f60 _$E311
// FUNCTION: STBC 0x00524f70 _$E310
// FUNCTION: STBC 0x00524f80 _$E315
// FUNCTION: STBC 0x00524f90 _$E314
// FUNCTION: STBC 0x00524fa0 _$E319
// FUNCTION: STBC 0x00524fb0 _$E318
// FUNCTION: STBC 0x00524fc0 _$E323
// FUNCTION: STBC 0x00524fd0 _$E322
// FUNCTION: STBC 0x00524fe0 _$E328
// FUNCTION: STBC 0x00524ff0 _$E327
// FUNCTION: STBC 0x00525000 _$E332
// FUNCTION: STBC 0x00525010 _$E331
// FUNCTION: STBC 0x00525020 _$E337
// FUNCTION: STBC 0x00525030 _$E336
// FUNCTION: STBC 0x00525040 _$E341
// FUNCTION: STBC 0x00525050 _$E340
// FUNCTION: STBC 0x00525060 _$E345
// FUNCTION: STBC 0x00525070 _$E344
// FUNCTION: STBC 0x00525080 _$E349
// FUNCTION: STBC 0x00525090 _$E348
// FUNCTION: STBC 0x005250a0 _$E353
// FUNCTION: STBC 0x005250b0 _$E352
// FUNCTION: STBC 0x005250c0 _$E358
// FUNCTION: STBC 0x005250d0 _$E357
// FUNCTION: STBC 0x005250e0 _$E362
// FUNCTION: STBC 0x005250f0 _$E361
// FUNCTION: STBC 0x00525100 _$E366
// FUNCTION: STBC 0x00525110 _$E365
// FUNCTION: STBC 0x00525120 _$E370
// FUNCTION: STBC 0x00525130 _$E369
// FUNCTION: STBC 0x00525140 _$E376
// FUNCTION: STBC 0x00525150 _$E375
// FUNCTION: STBC 0x00525160 _$E381
// FUNCTION: STBC 0x00525170 _$E380
// FUNCTION: STBC 0x00525180 _$E386
// FUNCTION: STBC 0x00525190 _$E385
// FUNCTION: STBC 0x005251a0 _$E390
// FUNCTION: STBC 0x005251b0 _$E389
// FUNCTION: STBC 0x005251c0 _$E395
// FUNCTION: STBC 0x005251d0 _$E394
// FUNCTION: STBC 0x00525210 _$E399
// FUNCTION: STBC 0x00525220 _$E398
// FUNCTION: STBC 0x00525230 _$E403
// FUNCTION: STBC 0x00525240 _$E402
// FUNCTION: STBC 0x00525250 _$E408
// FUNCTION: STBC 0x00525260 _$E407
// FUNCTION: STBC 0x00525270 _$E412
// FUNCTION: STBC 0x00525280 _$E411
// FUNCTION: STBC 0x00525290 _$E417
// FUNCTION: STBC 0x005252a0 _$E416
// FUNCTION: STBC 0x005252b0 _$E421
// FUNCTION: STBC 0x005252c0 _$E420
// FUNCTION: STBC 0x005252d0 _$E425
// FUNCTION: STBC 0x005252e0 _$E424
// FUNCTION: STBC 0x005252f0 _$E430
// FUNCTION: STBC 0x00525300 _$E429
// FUNCTION: STBC 0x00525310 _$E435
// FUNCTION: STBC 0x00525320 _$E434
// FUNCTION: STBC 0x00525330 _$E439
// FUNCTION: STBC 0x00525340 _$E438
// FUNCTION: STBC 0x00525350 _$E443
// FUNCTION: STBC 0x00525360 _$E442
// FUNCTION: STBC 0x00525370 _$E447
// FUNCTION: STBC 0x00525380 _$E446
// FUNCTION: STBC 0x00525390 _$E451
// FUNCTION: STBC 0x005253a0 _$E450
// FUNCTION: STBC 0x005253b0 _$E455
// FUNCTION: STBC 0x005253c0 _$E454
// FUNCTION: STBC 0x005253d0 _$E459
// FUNCTION: STBC 0x005253e0 _$E458
// FUNCTION: STBC 0x005253f0 _$E463
// FUNCTION: STBC 0x00525400 _$E462
// FUNCTION: STBC 0x00525410 _$E467
// FUNCTION: STBC 0x00525420 _$E466
// FUNCTION: STBC 0x00525430 _$E472
// FUNCTION: STBC 0x00525440 _$E471
// FUNCTION: STBC 0x00525450 _$E476
// FUNCTION: STBC 0x00525460 _$E475
// FUNCTION: STBC 0x00525470 _$E481
// FUNCTION: STBC 0x00525480 _$E480
// FUNCTION: STBC 0x00525490 _$E486
// FUNCTION: STBC 0x005254a0 _$E485
// FUNCTION: STBC 0x005254b0 _$E490
// FUNCTION: STBC 0x005254c0 _$E489
// FUNCTION: STBC 0x005254d0 _$E495
// FUNCTION: STBC 0x005254e0 _$E494
// FUNCTION: STBC 0x005254f0 _$E499
// FUNCTION: STBC 0x00525500 _$E498

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00523dd0 _$E505
// FUNCTION: STBC 0x00523de0 _$E501
// FUNCTION: STBC 0x00523df0 _$E504
// FUNCTION: STBC 0x00523e00 _$E502

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00524a80 _$E32
// FUNCTION: STBC 0x00524a90 _$E29
// FUNCTION: STBC 0x00524aa0 _$E31
// FUNCTION: STBC 0x00524ab0 _$E30
// FUNCTION: STBC 0x00524ac0 _$E38
// FUNCTION: STBC 0x00524ad0 _$E35
// FUNCTION: STBC 0x00524ae0 _$E37
// FUNCTION: STBC 0x00524af0 _$E36
// FUNCTION: STBC 0x005251e0 _$E513
// FUNCTION: STBC 0x00525200 _$E512

// DATA: STBC 0x009890a0
TGEventHandlerTable STLoadDialog::classHandlers;

/*
================
STLoadDialog::STLoadDialog
================
*/
// FUNCTION: STBC 0x00523e20 ??0STLoadDialog@@QAE@MM@Z
STLoadDialog::STLoadDialog( float width, float height ) : STFileDialog( width, height ) {
	CreateButtons();
}

/*
================
STLoadDialog::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00523f70
void STLoadDialog::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STLoadDialog::KeyboardHandler, "STLoadDialog::KeyboardHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STLoadDialog::HandleFileSelection, "STLoadDialog::HandleFileSelection" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STLoadDialog::HandleLoadButton, "STLoadDialog::HandleLoadButton" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STLoadDialog::HandleDeleteButton, "STLoadDialog::HandleDeleteButton" );
}

/*
================
STLoadDialog::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00523fd0
void STLoadDialog::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_KEYBOARD, "STLoadDialog::KeyboardHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_ST_FILE_DIALOG_FILE_CHOSEN, "STLoadDialog::HandleFileSelection" );
	AddMethodHandlerForClass( &classHandlers, ET_ST_LOAD_DIALOG_LOAD, "STLoadDialog::HandleLoadButton" );
	AddMethodHandlerForClass( &classHandlers, ET_ST_FILE_DIALOG_DELETE, "STLoadDialog::HandleDeleteButton" );
	AddMethodHandlerForClass( &classHandlers, ET_ST_FILE_DIALOG_DELETE2, "STLoadDialog::HandleDeleteButton" );
}

/*
================
STLoadDialog::CreateButtons

Adds the Load Game and Delete buttons, below one another and disabled until
a file is chosen, to the dialog's second pane (invented name).
================
*/
// FUNCTION: STBC 0x00524040
void STLoadDialog::CreateButtons( void ) {
	TGPane *buttonPane = TGPane::Cast( ( (TGPane *)GetNthChild( 0 ) )->GetNthChild( 1 ) );
	TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Options.tgl", true );
	char *lcars = GraphicsModeInfo::lcarsStrings[GraphicsModeInfo::currentMode->GetCurrentResolution()];
	float buttonWidth;
	float buttonHeight;
	float verticalSpacing;
	PyEmbed::GetValue( lcars, "MAIN_MENU_TOP_BUTTON_WIDTH", "f", &buttonWidth );
	PyEmbed::GetValue( lcars, "MAIN_MENU_TOP_BUTTON_HEIGHT", "f", &buttonHeight );
	PyEmbed::GetValue( "MainMenu.mainmenu", "g_fVerticalSpacing", "f", &verticalSpacing );

	TGEvent *loadEvent = new TGEvent;
	loadEvent->SetDestination( this );
	loadEvent->SetEventType( ET_ST_LOAD_DIALOG_LOAD );
	STRoundedButton *loadButton = STRoundedButton::CreateW( database->GetString( "Load Game" ), loadEvent, buttonWidth, buttonHeight, false );
	loadButton->SetNormalColor( &g_kMainMenuButtonColor );
	loadButton->SetHighlightedColor( &g_kMainMenuButtonHighlightedColor );
	loadButton->SetSelectedColor( &g_kMainMenuButtonSelectedColor );
	loadButton->SetDisabledColor( &g_kSTMenu1Disabled );
	loadButton->SetColorBasedOnFlags();
	loadEvent->SetSource( loadButton );
	buttonPane->AddChild( loadButton, 0.0f, 0.0f, false );
	buttonPane->SetFocus( loadButton, true );
	g_kFocusManager.AddObjectToTabOrder( loadButton );

	TGEvent *deleteEvent = new TGEvent;
	deleteEvent->SetDestination( this );
	deleteEvent->SetEventType( ET_ST_FILE_DIALOG_DELETE );
	STRoundedButton *deleteButton = STRoundedButton::CreateW( database->GetString( "Delete" ), deleteEvent, buttonWidth, buttonHeight, false );
	deleteButton->SetNormalColor( &g_kMainMenuButtonColor );
	deleteButton->SetHighlightedColor( &g_kMainMenuButtonHighlightedColor );
	deleteButton->SetSelectedColor( &g_kMainMenuButtonSelectedColor );
	deleteButton->SetDisabledColor( &g_kSTMenu1Disabled );
	deleteButton->SetColorBasedOnFlags();
	deleteEvent->SetSource( deleteButton );
	g_kFocusManager.AddObjectToTabOrder( deleteButton );
	buttonPane->AddChild( deleteButton, 0.0f, verticalSpacing + buttonHeight, false );

	loadButton->SetDisabled( true );
	deleteButton->SetDisabled( true );
	g_kLocalizationManager.Unload( database );
}

/*
================
STLoadDialog::HandleFileSelection

The buttons work once a file is chosen.
================
*/
// FUNCTION: STBC 0x005243f0
void STLoadDialog::HandleFileSelection( TGEvent *event ) {
	STButton *chosen = STButton::Cast( GetFileMenu()->GetFocus() );
	TGPane *buttonPane = TGPane::Cast( ( (TGPane *)GetNthChild( 0 ) )->GetNthChild( 1 ) );
	STRoundedButton *loadButton = STRoundedButton::Cast( buttonPane->GetNthChild( 0 ) );
	STRoundedButton *deleteButton = STRoundedButton::Cast( buttonPane->GetNthChild( 1 ) );
	if ( chosen != NULL ) {
		loadButton->SetEnabled( true );
		deleteButton->SetEnabled( true );
		chosen->SetChosen( true, false );
	} else {
		loadButton->SetDisabled( true );
		deleteButton->SetDisabled( true );
	}
	CallNextHandler( event );
}

/*
================
STLoadDialog::HandleLoadButton

Loads the game of the chosen file: the menu's directory, a backslash, the
button's name and the filter's extension.
================
*/
// FUNCTION: STBC 0x005244c0
void STLoadDialog::HandleLoadButton( TGEvent *event ) {
	STFileMenu *menu = GetFileMenu();
	if ( menu == NULL ) {
		CallNextHandler( event );
		return;
	}
	STButton *chosen = STButton::Cast( menu->GetFocus() );
	TGPane *buttonPane = TGPane::Cast( ( (TGPane *)GetNthChild( 0 ) )->GetNthChild( 1 ) );
	STRoundedButton *loadButton = STRoundedButton::Cast( buttonPane->GetNthChild( 0 ) );
	STRoundedButton *deleteButton = STRoundedButton::Cast( buttonPane->GetNthChild( 1 ) );
	if ( chosen != NULL ) {
		TGString name( "" );
		chosen->GetName( &name );
		TGString path = menu->GetDir() + TGString( "\\" ) + name;
		char *fileName = path.GetCString();
		char fullName[1024];
		strcpy( fullName, fileName );
		char *filter = menu->GetFilter();
		if ( filter != NULL ) {
			char extension[256];
			strcpy( extension, filter );
			strcat( fullName, extension + 1 );
		}
		g_kUtopiaModule.LoadFromFile( fullName );
		delete fileName;
		loadButton->SetDisabled( true );
		deleteButton->SetDisabled( true );
	}
	CallNextHandler( event );
}

/*
================
STLoadDialog::HandleDeleteButton

The first press asks to confirm; the confirmation deletes the chosen file.
================
*/
// FUNCTION: STBC 0x00524740
void STLoadDialog::HandleDeleteButton( TGEvent *event ) {
	if ( event->GetEventType() == ET_ST_FILE_DIALOG_DELETE ) {
		TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Options.TGL", true );
		TGString *message = database->GetString( "Delete Prompt" );
		MainWindow *modalDialog = TopWindow::GetTopWindow()->FindMainWindow( MWT_MODAL_DIALOG );
		TGIntEvent *reply = new TGIntEvent;
		reply->SetEventType( ET_ST_FILE_DIALOG_DELETE2 );
		reply->SetDestination( this );
		( (ModalDialogWindow *)modalDialog )->Run( NULL, message, database->GetString( "OK" ), reply, database->GetString( "Cancel" ), NULL );
		g_kLocalizationManager.Unload( database );
	} else {
		STFileMenu *menu = GetFileMenu();
		if ( menu == NULL ) {
			CallNextHandler( event );
			return;
		}
		STButton *chosen = STButton::Cast( menu->GetFocus() );
		TGPane *buttonPane = TGPane::Cast( ( (TGPane *)GetNthChild( 0 ) )->GetNthChild( 1 ) );
		STRoundedButton *loadButton = STRoundedButton::Cast( buttonPane->GetNthChild( 0 ) );
		STRoundedButton *deleteButton = STRoundedButton::Cast( buttonPane->GetNthChild( 1 ) );
		if ( chosen != NULL ) {
			TGString name( "" );
			chosen->GetName( &name );
			TGString path = menu->GetDir() + TGString( "\\" ) + name;
			char *fileName = path.GetCString();
			char fullName[1024];
			strcpy( fullName, fileName );
			char *filter = menu->GetFilter();
			if ( filter != NULL ) {
				char extension[256];
				strcpy( extension, filter );
				strcat( fullName, extension + 1 );
			}
			_unlink( fullName );
			delete fileName;
			RefreshFileList();
			loadButton->SetDisabled( true );
			deleteButton->SetDisabled( true );
		}
	}
	CallNextHandler( event );
}

/*
================
STLoadDialog::KeyboardHandler

A key bound to an event goes to the file menu; Enter presses the focused
button, or the first.
================
*/
// FUNCTION: STBC 0x00524b00
void STLoadDialog::KeyboardHandler( TGKeyboardEvent *event ) {
	STFileMenu *menu = GetFileMenu();
	if ( menu->HasFocus() ) {
		if ( g_kKeyboardBinding.LaunchEvent( event->GetUnicode(), event->GetKeyState(), menu, NULL, false ) ) {
			event->SetHandled();
			return;
		}
	}
	TGPane *buttonPane = TGPane::Cast( ( (TGPane *)GetNthChild( 0 ) )->GetNthChild( 1 ) );
	if ( event->GetUnicode() == 13 && event->GetKeyState() == KS_NORMAL ) {
		STRoundedButton *button = STRoundedButton::Cast( buttonPane->GetFocus() );
		if ( button == NULL || !button->IsHighlighted() ) {
			button = STRoundedButton::Cast( buttonPane->GetFirstChild() );
		}
		if ( button != NULL ) {
			button->SendActivationEvent();
		}
	}
}
