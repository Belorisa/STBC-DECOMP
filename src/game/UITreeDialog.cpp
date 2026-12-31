/*
===============================================================================

	UITreeDialog.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include "UITreeDialog.h"
#include "PyEmbed.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0055d810 _$E87
// FUNCTION: STBC 0x0055d820 _$E86
// FUNCTION: STBC 0x0055d830 _$E91
// FUNCTION: STBC 0x0055d840 _$E90
// FUNCTION: STBC 0x0055d850 _$E111
// FUNCTION: STBC 0x0055d860 _$E110
// FUNCTION: STBC 0x0055d870 _$E115
// FUNCTION: STBC 0x0055d880 _$E114
// FUNCTION: STBC 0x0055d890 _$E119
// FUNCTION: STBC 0x0055d8a0 _$E118
// FUNCTION: STBC 0x0055d8b0 _$E123
// FUNCTION: STBC 0x0055d8c0 _$E122
// FUNCTION: STBC 0x0055d8d0 _$E129
// FUNCTION: STBC 0x0055d8e0 _$E128
// FUNCTION: STBC 0x0055d8f0 _$E140
// FUNCTION: STBC 0x0055d900 _$E139
// FUNCTION: STBC 0x0055d910 _$E154
// FUNCTION: STBC 0x0055d920 _$E153
// FUNCTION: STBC 0x0055d930 _$E159
// FUNCTION: STBC 0x0055d940 _$E158
// FUNCTION: STBC 0x0055d950 _$E168
// FUNCTION: STBC 0x0055d960 _$E167
// FUNCTION: STBC 0x0055d970 _$E172
// FUNCTION: STBC 0x0055d980 _$E171
// FUNCTION: STBC 0x0055d990 _$E179
// FUNCTION: STBC 0x0055d9a0 _$E178
// FUNCTION: STBC 0x0055d9b0 _$E186
// FUNCTION: STBC 0x0055d9c0 _$E185
// FUNCTION: STBC 0x0055d9d0 _$E196
// FUNCTION: STBC 0x0055d9e0 _$E195
// FUNCTION: STBC 0x0055d9f0 _$E200
// FUNCTION: STBC 0x0055da00 _$E199
// FUNCTION: STBC 0x0055da10 _$E205
// FUNCTION: STBC 0x0055da20 _$E204
// FUNCTION: STBC 0x0055da30 _$E210
// FUNCTION: STBC 0x0055da40 _$E209
// FUNCTION: STBC 0x0055da50 _$E219
// FUNCTION: STBC 0x0055da60 _$E218
// FUNCTION: STBC 0x0055da70 _$E223
// FUNCTION: STBC 0x0055da80 _$E222
// FUNCTION: STBC 0x0055da90 _$E230
// FUNCTION: STBC 0x0055daa0 _$E229
// FUNCTION: STBC 0x0055dab0 _$E234
// FUNCTION: STBC 0x0055dac0 _$E233
// FUNCTION: STBC 0x0055dad0 _$E240
// FUNCTION: STBC 0x0055dae0 _$E239
// FUNCTION: STBC 0x0055daf0 _$E244
// FUNCTION: STBC 0x0055db00 _$E243
// FUNCTION: STBC 0x0055db10 _$E248
// FUNCTION: STBC 0x0055db20 _$E247
// FUNCTION: STBC 0x0055db30 _$E252
// FUNCTION: STBC 0x0055db40 _$E251
// FUNCTION: STBC 0x0055db50 _$E256
// FUNCTION: STBC 0x0055db60 _$E255
// FUNCTION: STBC 0x0055dba0 _$E260
// FUNCTION: STBC 0x0055dbb0 _$E259
// FUNCTION: STBC 0x0055dbc0 _$E264
// FUNCTION: STBC 0x0055dbd0 _$E263
// FUNCTION: STBC 0x0055dbe0 _$E268
// FUNCTION: STBC 0x0055dbf0 _$E267
// FUNCTION: STBC 0x0055dc00 _$E272
// FUNCTION: STBC 0x0055dc10 _$E271
// FUNCTION: STBC 0x0055dc20 _$E276
// FUNCTION: STBC 0x0055dc30 _$E275
// FUNCTION: STBC 0x0055dc40 _$E281
// FUNCTION: STBC 0x0055dc50 _$E280
// FUNCTION: STBC 0x0055dc60 _$E286
// FUNCTION: STBC 0x0055dc70 _$E285
// FUNCTION: STBC 0x0055dc80 _$E290
// FUNCTION: STBC 0x0055dc90 _$E289
// FUNCTION: STBC 0x0055dca0 _$E295
// FUNCTION: STBC 0x0055dcb0 _$E294
// FUNCTION: STBC 0x0055dcc0 _$E299
// FUNCTION: STBC 0x0055dcd0 _$E298
// FUNCTION: STBC 0x0055dce0 _$E303
// FUNCTION: STBC 0x0055dcf0 _$E302
// FUNCTION: STBC 0x0055dd00 _$E307
// FUNCTION: STBC 0x0055dd10 _$E306
// FUNCTION: STBC 0x0055dd20 _$E311
// FUNCTION: STBC 0x0055dd30 _$E310
// FUNCTION: STBC 0x0055dd40 _$E316
// FUNCTION: STBC 0x0055dd50 _$E315
// FUNCTION: STBC 0x0055dd60 _$E320
// FUNCTION: STBC 0x0055dd70 _$E319
// FUNCTION: STBC 0x0055dd80 _$E324
// FUNCTION: STBC 0x0055dd90 _$E323
// FUNCTION: STBC 0x0055dda0 _$E328
// FUNCTION: STBC 0x0055ddb0 _$E327
// FUNCTION: STBC 0x0055ddc0 _$E334
// FUNCTION: STBC 0x0055ddd0 _$E333
// FUNCTION: STBC 0x0055dde0 _$E339
// FUNCTION: STBC 0x0055ddf0 _$E338
// FUNCTION: STBC 0x0055de00 _$E344
// FUNCTION: STBC 0x0055de10 _$E343
// FUNCTION: STBC 0x0055de20 _$E348
// FUNCTION: STBC 0x0055de30 _$E347
// FUNCTION: STBC 0x0055de40 _$E353
// FUNCTION: STBC 0x0055de50 _$E352
// FUNCTION: STBC 0x0055de60 _$E357
// FUNCTION: STBC 0x0055de70 _$E356
// FUNCTION: STBC 0x0055de80 _$E361
// FUNCTION: STBC 0x0055de90 _$E360
// FUNCTION: STBC 0x0055dea0 _$E366
// FUNCTION: STBC 0x0055deb0 _$E365
// FUNCTION: STBC 0x0055dec0 _$E370
// FUNCTION: STBC 0x0055ded0 _$E369
// FUNCTION: STBC 0x0055dee0 _$E375
// FUNCTION: STBC 0x0055def0 _$E374
// FUNCTION: STBC 0x0055df00 _$E379
// FUNCTION: STBC 0x0055df10 _$E378
// FUNCTION: STBC 0x0055df20 _$E383
// FUNCTION: STBC 0x0055df30 _$E382
// FUNCTION: STBC 0x0055df40 _$E388
// FUNCTION: STBC 0x0055df50 _$E387
// FUNCTION: STBC 0x0055df60 _$E393
// FUNCTION: STBC 0x0055df70 _$E392
// FUNCTION: STBC 0x0055df80 _$E397
// FUNCTION: STBC 0x0055df90 _$E396
// FUNCTION: STBC 0x0055dfa0 _$E401
// FUNCTION: STBC 0x0055dfb0 _$E400
// FUNCTION: STBC 0x0055dfc0 _$E406
// FUNCTION: STBC 0x0055dfd0 _$E405
// FUNCTION: STBC 0x0055dfe0 _$E410
// FUNCTION: STBC 0x0055dff0 _$E409
// FUNCTION: STBC 0x0055e000 _$E414
// FUNCTION: STBC 0x0055e010 _$E413
// FUNCTION: STBC 0x0055e020 _$E418
// FUNCTION: STBC 0x0055e030 _$E417
// FUNCTION: STBC 0x0055e040 _$E422
// FUNCTION: STBC 0x0055e050 _$E421
// FUNCTION: STBC 0x0055e060 _$E431
// FUNCTION: STBC 0x0055e070 _$E430
// FUNCTION: STBC 0x0055e080 _$E436
// FUNCTION: STBC 0x0055e090 _$E435
// FUNCTION: STBC 0x0055e0a0 _$E440
// FUNCTION: STBC 0x0055e0b0 _$E439
// FUNCTION: STBC 0x0055e0c0 _$E445
// FUNCTION: STBC 0x0055e0d0 _$E444
// FUNCTION: STBC 0x0055e0e0 _$E450
// FUNCTION: STBC 0x0055e0f0 _$E449
// FUNCTION: STBC 0x0055e100 _$E520
// FUNCTION: STBC 0x0055e110 _$E519
// FUNCTION: STBC 0x0055e120 _$E525
// FUNCTION: STBC 0x0055e130 _$E524
// FUNCTION: STBC 0x0055e140 _$E529
// FUNCTION: STBC 0x0055e150 _$E528

// <iostream>'s statics: the ios_base::Init and _Winit quads and the locale id pair.
// FUNCTION: STBC 0x0055d790 _$E36
// FUNCTION: STBC 0x0055d7a0 _$E33
// FUNCTION: STBC 0x0055d7b0 _$E35
// FUNCTION: STBC 0x0055d7c0 _$E34
// FUNCTION: STBC 0x0055d7d0 _$E42
// FUNCTION: STBC 0x0055d7e0 _$E39
// FUNCTION: STBC 0x0055d7f0 _$E41
// FUNCTION: STBC 0x0055d800 _$E40
// FUNCTION: STBC 0x0055db70 _$E573
// FUNCTION: STBC 0x0055db90 _$E572

// DATA: STBC 0x0098b7c4
UITreeDialog *UITreeDialog::activeDialog;

// The dialog template's resource ID and the tree view's dialog item ID
// (names invented).
#define IDD_TREE_DIALOG		101
#define IDC_TREE			1000

/*
================
UITreeDialog::UITreeDialog

Copies the two names, and makes this the dialog DialogProc forwards to.
================
*/
// FUNCTION: STBC 0x0055d440
UITreeDialog::UITreeDialog( HINSTANCE instance_, HWND parentWindow_, char *module_, char *function_, TGUIObject *owner_ ) :
	parentWindow( parentWindow_ ), instance( instance_ ) {
	window = parentWindow;
	templateID = IDD_TREE_DIALOG;
	dialogProc = DialogProc;
	treeWindow = NULL;
	rootItem = NULL;
	if ( owner_ != NULL ) {
		owner = owner_;
	} else {
		owner = &g_kRootWindow;
	}
	unknown28 = 0;
	unknown2C = 0;
	if ( module_ != NULL ) {
		module = new char[strlen( module_ ) + 1];
		strcpy( module, module_ );
	} else {
		module = NULL;
	}
	if ( function_ != NULL ) {
		function = new char[strlen( function_ ) + 1];
		strcpy( function, function_ );
	} else {
		function = NULL;
	}
	activeDialog = this;
}

/*
================
UITreeDialog::~UITreeDialog
================
*/
// FUNCTION: STBC 0x0055d530
UITreeDialog::~UITreeDialog( void ) {
	treeWindow = NULL;
	rootItem = NULL;
	if ( module != NULL ) {
		delete[] module;
		module = NULL;
	}
	if ( function != NULL ) {
		delete[] function;
		function = NULL;
	}
	activeDialog = NULL;
}

/*
================
UITreeDialog::DoModal
================
*/
// FUNCTION: STBC 0x0055d570
int UITreeDialog::DoModal( void ) {
	while ( ShowCursor( TRUE ) < 0 ) {
	}
	int result = DialogBoxParam( instance, MAKEINTRESOURCE( templateID ), window, dialogProc, 0 );
	while ( ShowCursor( FALSE ) >= 0 ) {
	}
	return result;
}

/*
================
UITreeDialog::DialogProc
================
*/
// FUNCTION: STBC 0x0055d5c0
BOOL CALLBACK UITreeDialog::DialogProc( HWND window, UINT message, WPARAM wParam, LPARAM lParam ) {
	return activeDialog->HandleMessage( window, message, wParam ) == true;
}

/*
================
UITreeDialog::HandleMessage

OK and closing the dialog end it.
================
*/
// FUNCTION: STBC 0x0055d5f0
bool UITreeDialog::HandleMessage( HWND window_, UINT message, WPARAM wParam ) {
	switch ( message ) {
	case WM_INITDIALOG:
		window = window_;
		return OnInitDialog( wParam );
	case WM_COMMAND:
		if ( LOWORD( wParam ) == IDOK ) {
			EndDialog( window, IDOK );
			return true;
		}
		// fall through
	case WM_CLOSE:
		EndDialog( window, IDOK );
		return true;
	}
	return false;
}

/*
================
UITreeDialog::OnInitDialog
================
*/
// FUNCTION: STBC 0x0055d650
bool UITreeDialog::OnInitDialog( WPARAM wParam ) {
	treeWindow = GetDlgItem( window, IDC_TREE );
	GetWindowLong( treeWindow, GWL_STYLE );	// BUG: redundant: the style is read and never used
	FillTree();
	return true;
}

/*
================
UITreeDialog::FillTree

The script function gets the dialog's shadow instance and the owner's.
================
*/
// FUNCTION: STBC 0x0055d680
void UITreeDialog::FillTree( void ) {
	SendMessage( treeWindow, TVM_DELETEITEM, 0, (LPARAM)TVI_ROOT );
	if ( module != NULL && function != NULL ) {
		PyObject *dialogObject = PyEmbed::NewShadowInstance( this, "UITreeDialog" );
		PyObject *ownerObject = owner->GetPythonInstance();
		PyEmbed::CallFunction( module, function, NULL, NULL, "(OO)", dialogObject, ownerObject );
		Py_DECREF( dialogObject );
		Py_DECREF( ownerObject );
	}
}

/*
================
UITreeDialog::AddTreeElement
================
*/
// FUNCTION: STBC 0x0055d710
int UITreeDialog::AddTreeElement( int parent, char *text ) {
	char buffer[1024];
	TV_INSERTSTRUCT insert;
	HTREEITEM item = NULL;
	buffer[sizeof( buffer ) - 1] = 0;
	if ( text != NULL ) {
		insert.hParent = (HTREEITEM)parent;
		insert.hInsertAfter = TVI_LAST;
		insert.item.mask = TVIF_TEXT | TVIF_PARAM;
		sprintf( buffer, "%s", text );
		insert.item.pszText = buffer;
		item = (HTREEITEM)SendMessage( treeWindow, TVM_INSERTITEM, 0, (LPARAM)&insert );
	}
	if ( parent == 0 ) {
		rootItem = item;
	}
	return (int)item;
}
