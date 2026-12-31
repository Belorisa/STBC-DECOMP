/*
===============================================================================

	STFileMenu.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "STFileMenu.h"
#include "STSubPane.h"
#include "STButton.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00521690 _$E87
// FUNCTION: STBC 0x005216a0 _$E86
// FUNCTION: STBC 0x005216b0 _$E91
// FUNCTION: STBC 0x005216c0 _$E90
// FUNCTION: STBC 0x005216d0 _$E111
// FUNCTION: STBC 0x005216e0 _$E110
// FUNCTION: STBC 0x005216f0 _$E115
// FUNCTION: STBC 0x00521700 _$E114
// FUNCTION: STBC 0x00521710 _$E119
// FUNCTION: STBC 0x00521720 _$E118
// FUNCTION: STBC 0x00521730 _$E123
// FUNCTION: STBC 0x00521740 _$E122
// FUNCTION: STBC 0x00521750 _$E129
// FUNCTION: STBC 0x00521760 _$E128
// FUNCTION: STBC 0x00521770 _$E140
// FUNCTION: STBC 0x00521780 _$E139
// FUNCTION: STBC 0x00521790 _$E154
// FUNCTION: STBC 0x005217a0 _$E153
// FUNCTION: STBC 0x005217b0 _$E159
// FUNCTION: STBC 0x005217c0 _$E158
// FUNCTION: STBC 0x005217d0 _$E168
// FUNCTION: STBC 0x005217e0 _$E167
// FUNCTION: STBC 0x005217f0 _$E172
// FUNCTION: STBC 0x00521800 _$E171
// FUNCTION: STBC 0x00521810 _$E179
// FUNCTION: STBC 0x00521820 _$E178
// FUNCTION: STBC 0x00521830 _$E186
// FUNCTION: STBC 0x00521840 _$E185
// FUNCTION: STBC 0x00521850 _$E196
// FUNCTION: STBC 0x00521860 _$E195
// FUNCTION: STBC 0x00521870 _$E200
// FUNCTION: STBC 0x00521880 _$E199
// FUNCTION: STBC 0x00521890 _$E205
// FUNCTION: STBC 0x005218a0 _$E204
// FUNCTION: STBC 0x005218b0 _$E210
// FUNCTION: STBC 0x005218c0 _$E209
// FUNCTION: STBC 0x005218d0 _$E219
// FUNCTION: STBC 0x005218e0 _$E218
// FUNCTION: STBC 0x005218f0 _$E223
// FUNCTION: STBC 0x00521900 _$E222
// FUNCTION: STBC 0x00521910 _$E230
// FUNCTION: STBC 0x00521920 _$E229
// FUNCTION: STBC 0x00521930 _$E234
// FUNCTION: STBC 0x00521940 _$E233
// FUNCTION: STBC 0x00521950 _$E240
// FUNCTION: STBC 0x00521960 _$E239
// FUNCTION: STBC 0x00521970 _$E244
// FUNCTION: STBC 0x00521980 _$E243
// FUNCTION: STBC 0x00521990 _$E248
// FUNCTION: STBC 0x005219a0 _$E247
// FUNCTION: STBC 0x005219b0 _$E252
// FUNCTION: STBC 0x005219c0 _$E251
// FUNCTION: STBC 0x005219d0 _$E256
// FUNCTION: STBC 0x005219e0 _$E255
// FUNCTION: STBC 0x005219f0 _$E260
// FUNCTION: STBC 0x00521a00 _$E259
// FUNCTION: STBC 0x00521a10 _$E264
// FUNCTION: STBC 0x00521a20 _$E263
// FUNCTION: STBC 0x00521a30 _$E268
// FUNCTION: STBC 0x00521a40 _$E267
// FUNCTION: STBC 0x00521a50 _$E272
// FUNCTION: STBC 0x00521a60 _$E271
// FUNCTION: STBC 0x00521a70 _$E276
// FUNCTION: STBC 0x00521a80 _$E275
// FUNCTION: STBC 0x00521a90 _$E281
// FUNCTION: STBC 0x00521aa0 _$E280
// FUNCTION: STBC 0x00521ab0 _$E286
// FUNCTION: STBC 0x00521ac0 _$E285
// FUNCTION: STBC 0x00521ad0 _$E290
// FUNCTION: STBC 0x00521ae0 _$E289
// FUNCTION: STBC 0x00521af0 _$E295
// FUNCTION: STBC 0x00521b00 _$E294
// FUNCTION: STBC 0x00521b10 _$E299
// FUNCTION: STBC 0x00521b20 _$E298
// FUNCTION: STBC 0x00521b30 _$E303
// FUNCTION: STBC 0x00521b40 _$E302
// FUNCTION: STBC 0x00521b50 _$E307
// FUNCTION: STBC 0x00521b60 _$E306
// FUNCTION: STBC 0x00521b70 _$E311
// FUNCTION: STBC 0x00521b80 _$E310
// FUNCTION: STBC 0x00521b90 _$E316
// FUNCTION: STBC 0x00521ba0 _$E315
// FUNCTION: STBC 0x00521bb0 _$E320
// FUNCTION: STBC 0x00521bc0 _$E319
// FUNCTION: STBC 0x00521bd0 _$E324
// FUNCTION: STBC 0x00521be0 _$E323
// FUNCTION: STBC 0x00521bf0 _$E328
// FUNCTION: STBC 0x00521c00 _$E327
// FUNCTION: STBC 0x00521c10 _$E334
// FUNCTION: STBC 0x00521c20 _$E333
// FUNCTION: STBC 0x00521c60 _$E339
// FUNCTION: STBC 0x00521c70 _$E338
// FUNCTION: STBC 0x00521c80 _$E344
// FUNCTION: STBC 0x00521c90 _$E343
// FUNCTION: STBC 0x00521ca0 _$E348
// FUNCTION: STBC 0x00521cb0 _$E347
// FUNCTION: STBC 0x00521cc0 _$E353
// FUNCTION: STBC 0x00521cd0 _$E352
// FUNCTION: STBC 0x00521ce0 _$E357
// FUNCTION: STBC 0x00521cf0 _$E356
// FUNCTION: STBC 0x00521d00 _$E361
// FUNCTION: STBC 0x00521d10 _$E360
// FUNCTION: STBC 0x00521d20 _$E366
// FUNCTION: STBC 0x00521d30 _$E365
// FUNCTION: STBC 0x00521d40 _$E370
// FUNCTION: STBC 0x00521d50 _$E369
// FUNCTION: STBC 0x00521d60 _$E375
// FUNCTION: STBC 0x00521d70 _$E374
// FUNCTION: STBC 0x00521d80 _$E379
// FUNCTION: STBC 0x00521d90 _$E378
// FUNCTION: STBC 0x00521da0 _$E383
// FUNCTION: STBC 0x00521db0 _$E382
// FUNCTION: STBC 0x00521dc0 _$E388
// FUNCTION: STBC 0x00521dd0 _$E387
// FUNCTION: STBC 0x00521de0 _$E393
// FUNCTION: STBC 0x00521df0 _$E392
// FUNCTION: STBC 0x00521e00 _$E397
// FUNCTION: STBC 0x00521e10 _$E396
// FUNCTION: STBC 0x00521e20 _$E401
// FUNCTION: STBC 0x00521e30 _$E400
// FUNCTION: STBC 0x00521e40 _$E406
// FUNCTION: STBC 0x00521e50 _$E405
// FUNCTION: STBC 0x00521e60 _$E410
// FUNCTION: STBC 0x00521e70 _$E409
// FUNCTION: STBC 0x00521e80 _$E414
// FUNCTION: STBC 0x00521e90 _$E413
// FUNCTION: STBC 0x00521ea0 _$E418
// FUNCTION: STBC 0x00521eb0 _$E417
// FUNCTION: STBC 0x00521ec0 _$E422
// FUNCTION: STBC 0x00521ed0 _$E421
// FUNCTION: STBC 0x00521ee0 _$E431
// FUNCTION: STBC 0x00521ef0 _$E430
// FUNCTION: STBC 0x00521f00 _$E436
// FUNCTION: STBC 0x00521f10 _$E435
// FUNCTION: STBC 0x00521f20 _$E440
// FUNCTION: STBC 0x00521f30 _$E439
// FUNCTION: STBC 0x00521f40 _$E445
// FUNCTION: STBC 0x00521f50 _$E444
// FUNCTION: STBC 0x00521f60 _$E450
// FUNCTION: STBC 0x00521f70 _$E449
// FUNCTION: STBC 0x00521f80 _$E520
// FUNCTION: STBC 0x00521f90 _$E519
// FUNCTION: STBC 0x00521fa0 _$E525
// FUNCTION: STBC 0x00521fb0 _$E524
// FUNCTION: STBC 0x00521fc0 _$E529
// FUNCTION: STBC 0x00521fd0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00521610 _$E36
// FUNCTION: STBC 0x00521620 _$E33
// FUNCTION: STBC 0x00521630 _$E35
// FUNCTION: STBC 0x00521640 _$E34
// FUNCTION: STBC 0x00521650 _$E42
// FUNCTION: STBC 0x00521660 _$E39
// FUNCTION: STBC 0x00521670 _$E41
// FUNCTION: STBC 0x00521680 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00520e10 _$E555
// FUNCTION: STBC 0x00520e20 _$E551
// FUNCTION: STBC 0x00520e30 _$E554
// FUNCTION: STBC 0x00520e40 _$E552
// FUNCTION: STBC 0x00521c30 _$E566
// FUNCTION: STBC 0x00521c50 _$E565

// DATA: STBC 0x00988ea8
TGEventHandlerTable STFileMenu::classHandlers;

/*
================
STFileMenu::Cast

The object as a file menu; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00520e60
STFileMenu *STFileMenu::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ST_FILE_MENU ) ) {
		return (STFileMenu *)object;
	}
	return NULL;
}

/*
================
STFileMenu::STFileMenu

The same, named by a string.
================
*/
// FUNCTION: STBC 0x00520e90 ??0STFileMenu@@QAE@PAD00@Z
STFileMenu::STFileMenu( char *name, char *dir_, char *filter_ ) : STTopLevelMenu( name, STMF_DEFAULTS, NULL, NULL ) {
	dir = NULL;
	filter = NULL;
	SetDir( dir_ );
	SetFilter( filter_ );
	SetNotCloseable();
	Refresh();
}

/*
================
STFileMenu::STFileMenu

A closeable, openable menu that lists the files of the directory matching
the filter.
================
*/
// FUNCTION: STBC 0x00521030 ??0STFileMenu@@QAE@PAVTGString@@PAD1@Z
STFileMenu::STFileMenu( TGString *name, char *dir_, char *filter_ ) : STTopLevelMenu( name, STMF_DEFAULTS, NULL, NULL ) {
	dir = NULL;
	filter = NULL;
	SetDir( dir_ );
	SetFilter( filter_ );
	SetNotCloseable();
	Refresh();
}

/*
================
STFileMenu::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x005210c0
void STFileMenu::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STFileMenu::HandleKeyboard, "STFileMenu::HandleKeyboard" );
}

/*
================
STFileMenu::RegisterHandlers

The menu's selection keys come to HandleKeyboard.
================
*/
// FUNCTION: STBC 0x005210e0
void STFileMenu::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_INPUT_SELECT_X, "STFileMenu::HandleKeyboard" );
	AddMethodHandlerForClass( &classHandlers, ET_INPUT_SELECT_OPTION, "STFileMenu::HandleKeyboard" );
}

/*
================
STFileMenu::SetDir

Keeps a copy of the directory to list.
================
*/
// FUNCTION: STBC 0x00521110 ?SetDir@STFileMenu@@QAEXPAD@Z
void STFileMenu::SetDir( char *newDir ) {
	if ( dir != NULL ) {
		delete [] dir;
		dir = NULL;
	}
	if ( newDir != NULL ) {
		dir = new char[strlen( newDir ) + 1];
		strcpy( dir, newDir );
	}
}

/*
================
STFileMenu::SetFilter

Keeps a copy of the file name filter.
================
*/
// FUNCTION: STBC 0x00521180 ?SetFilter@STFileMenu@@QAEXPAD@Z
void STFileMenu::SetFilter( char *newFilter ) {
	if ( filter != NULL ) {
		delete [] filter;
		filter = NULL;
	}
	if ( newFilter != NULL ) {
		filter = new char[strlen( newFilter ) + 1];
		strcpy( filter, newFilter );
	}
}

/*
================
STFileMenu::Refresh

Rebuilds the menu as a button per file of the directory matching the
filter, in name order, the filter's extension cut from the names. The
buttons are built in the font size of the first button's text.
================
*/
// FUNCTION: STBC 0x005211f0
void STFileMenu::Refresh( void ) {
	float defaultFontSize = g_kFontManager.GetDefaultFont()->GetFontSize();
	if ( GetNumChildren() > 0 ) {
		STButton *button = STButton::Cast( GetNthChild( 0 ) );
		if ( button ) {
			TGPane *textPane = TGPane::Cast( button->TGPane::GetNthChild( STBUTTON_TEXT_PANE ) );
			TGParagraph *text = TGParagraph::Cast( textPane->GetFirstChild() );
			if ( text ) {
				float fontSize = text->GetFontGroup()->GetFontSize();
				if ( fontSize != 0.0f ) {
					g_kFontManager.SetDefaultFont( g_kFontManager.GetDefaultFont()->GetFontName(), fontSize );
				}
			}
		}
	}
	KillChildren();

	TGDirectory directory;
	directory.Read( GetDir(), GetFilter(), false );
	TGDirectoryFile *file = directory.GetFiles();
	bool noFocus = ( flags & TGUIO_NO_FOCUS ) != 0;
	SetNoFocus();
	TGString buttonName( "" );
	while ( file ) {
		int numButtons = GetNumChildren();
		int i;
		for ( i = 0; i < numButtons; i++ ) {
			STButton *button = STButton::Cast( GetNthChild( i ) );
			if ( button ) {
				button->GetName( &buttonName );
				char *name = buttonName.GetCString();
				if ( strcmp( name, file->name ) > 0 ) {
					delete name;
					break;
				}
				delete name;
			}
		}
		char *extension = NULL;
		if ( GetFilter() ) {
			extension = strrchr( file->name, '.' );
			if ( extension ) {
				*extension = '\0';
			}
		}
		if ( i >= numButtons ) {
			AddChild( STButton::Create( file->name, NULL, STBF_FILL_PARENT_WIDTH, 0.0f, 0.0f, NULL, 200 ) );
		} else {
			InsertChild( i, STButton::Create( file->name, NULL, STBF_FILL_PARENT_WIDTH, 0.0f, 0.0f, NULL, 200 ) );
		}
		if ( extension ) {
			*extension = '.';
		}
		file = file->next;
	}

	STButton *first = STButton::Cast( GetNthChild( 0 ) );
	if ( first ) {
		SetFocus( first, true );
	}
	if ( !noFocus ) {
		SetNotNoFocus();
	}
	g_kFontManager.SetDefaultFont( g_kFontManager.GetDefaultFont()->GetFontName(), defaultFontSize );
}

/*
================
STFileMenu::SetFocus

The menu announces itself as the active one before the focus moves.
================
*/
// FUNCTION: STBC 0x00521550 ?SetFocus@STFileMenu@@UAEXPAVTGUIObject@@_N@Z
void STFileMenu::SetFocus( TGUIObject *child, bool layout ) {
	SendActivationEvent();
	STMenu::SetFocus( child, layout );
}

/*
================
STFileMenu::HandleKeyboard

Selecting the menu with a keyboard event activates it.
================
*/
// FUNCTION: STBC 0x00521570
void STFileMenu::HandleKeyboard( TGEvent *event ) {
	CallNextHandler( event );
	SendActivationEvent();
}

/*
================
STFileMenu::Serialize

The directory and the filter follow the menu.
================
*/
// FUNCTION: STBC 0x00521590 ?Serialize@STFileMenu@@UAE_NPAVTGStream@@@Z
bool STFileMenu::Serialize( TGStream *stream ) {
	if ( !STTopLevelMenu::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( dir );
	stream->WriteAllocatedString( filter );
	return true;
}

/*
================
STFileMenu::UnSerialize
================
*/
// FUNCTION: STBC 0x005215d0 ?UnSerialize@STFileMenu@@UAE_NPAVTGStream@@@Z
bool STFileMenu::UnSerialize( TGStream *stream ) {
	if ( !STTopLevelMenu::UnSerialize( stream ) ) {
		return false;
	}
	dir = stream->ReadAllocatedString( -1 );
	filter = stream->ReadAllocatedString( -1 );
	return true;
}
