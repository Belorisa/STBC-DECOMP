/*
===============================================================================

	BridgeWindow.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "BridgeWindow.h"
#include "PyEmbed.h"
#include "SetManager.h"
#include "SubtitleWindow.h"
#include "TGEventHandlerTable.h"
#include "TGKeyboardEvent.h"
#include "TGMouseEvent.h"
#include "TopWindow.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004fc120 _$E512
// FUNCTION: STBC 0x004fc140 _$E511

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004fba60 _$E32
// FUNCTION: STBC 0x004fba70 _$E29
// FUNCTION: STBC 0x004fba80 _$E31
// FUNCTION: STBC 0x004fba90 _$E30
// FUNCTION: STBC 0x004fbaa0 _$E38
// FUNCTION: STBC 0x004fbab0 _$E35
// FUNCTION: STBC 0x004fbac0 _$E37
// FUNCTION: STBC 0x004fbad0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004fbae0 _$E68
// FUNCTION: STBC 0x004fbaf0 _$E67
// FUNCTION: STBC 0x004fbb00 _$E72
// FUNCTION: STBC 0x004fbb10 _$E71
// FUNCTION: STBC 0x004fbb20 _$E76
// FUNCTION: STBC 0x004fbb30 _$E75
// FUNCTION: STBC 0x004fbb40 _$E80
// FUNCTION: STBC 0x004fbb50 _$E79
// FUNCTION: STBC 0x004fbb60 _$E84
// FUNCTION: STBC 0x004fbb70 _$E83
// FUNCTION: STBC 0x004fbb80 _$E88
// FUNCTION: STBC 0x004fbb90 _$E87
// FUNCTION: STBC 0x004fbba0 _$E110
// FUNCTION: STBC 0x004fbbb0 _$E109
// FUNCTION: STBC 0x004fbbc0 _$E117
// FUNCTION: STBC 0x004fbbd0 _$E116
// FUNCTION: STBC 0x004fbbe0 _$E130
// FUNCTION: STBC 0x004fbbf0 _$E129
// FUNCTION: STBC 0x004fbc00 _$E135
// FUNCTION: STBC 0x004fbc10 _$E134
// FUNCTION: STBC 0x004fbc20 _$E142
// FUNCTION: STBC 0x004fbc30 _$E141
// FUNCTION: STBC 0x004fbc40 _$E146
// FUNCTION: STBC 0x004fbc50 _$E145
// FUNCTION: STBC 0x004fbc60 _$E150
// FUNCTION: STBC 0x004fbc70 _$E149
// FUNCTION: STBC 0x004fbc80 _$E157
// FUNCTION: STBC 0x004fbc90 _$E156
// FUNCTION: STBC 0x004fbca0 _$E167
// FUNCTION: STBC 0x004fbcb0 _$E166
// FUNCTION: STBC 0x004fbcc0 _$E171
// FUNCTION: STBC 0x004fbcd0 _$E170
// FUNCTION: STBC 0x004fbce0 _$E176
// FUNCTION: STBC 0x004fbcf0 _$E175
// FUNCTION: STBC 0x004fbd00 _$E188
// FUNCTION: STBC 0x004fbd10 _$E187
// FUNCTION: STBC 0x004fbd20 _$E192
// FUNCTION: STBC 0x004fbd30 _$E191
// FUNCTION: STBC 0x004fbd40 _$E196
// FUNCTION: STBC 0x004fbd50 _$E195
// FUNCTION: STBC 0x004fbd60 _$E203
// FUNCTION: STBC 0x004fbd70 _$E202
// FUNCTION: STBC 0x004fbd80 _$E207
// FUNCTION: STBC 0x004fbd90 _$E206
// FUNCTION: STBC 0x004fbda0 _$E213
// FUNCTION: STBC 0x004fbdb0 _$E212
// FUNCTION: STBC 0x004fbdc0 _$E217
// FUNCTION: STBC 0x004fbdd0 _$E216
// FUNCTION: STBC 0x004fbde0 _$E221
// FUNCTION: STBC 0x004fbdf0 _$E220
// FUNCTION: STBC 0x004fbe00 _$E225
// FUNCTION: STBC 0x004fbe10 _$E224
// FUNCTION: STBC 0x004fbe20 _$E229
// FUNCTION: STBC 0x004fbe30 _$E228
// FUNCTION: STBC 0x004fbe40 _$E233
// FUNCTION: STBC 0x004fbe50 _$E232
// FUNCTION: STBC 0x004fbe60 _$E237
// FUNCTION: STBC 0x004fbe70 _$E236
// FUNCTION: STBC 0x004fbe80 _$E241
// FUNCTION: STBC 0x004fbe90 _$E240
// FUNCTION: STBC 0x004fbea0 _$E245
// FUNCTION: STBC 0x004fbeb0 _$E244
// FUNCTION: STBC 0x004fbec0 _$E249
// FUNCTION: STBC 0x004fbed0 _$E248
// FUNCTION: STBC 0x004fbee0 _$E253
// FUNCTION: STBC 0x004fbef0 _$E252
// FUNCTION: STBC 0x004fbf00 _$E258
// FUNCTION: STBC 0x004fbf10 _$E257
// FUNCTION: STBC 0x004fbf20 _$E262
// FUNCTION: STBC 0x004fbf30 _$E261
// FUNCTION: STBC 0x004fbf40 _$E267
// FUNCTION: STBC 0x004fbf50 _$E266
// FUNCTION: STBC 0x004fbf60 _$E271
// FUNCTION: STBC 0x004fbf70 _$E270
// FUNCTION: STBC 0x004fbf80 _$E275
// FUNCTION: STBC 0x004fbf90 _$E274
// FUNCTION: STBC 0x004fbfa0 _$E279
// FUNCTION: STBC 0x004fbfb0 _$E278
// FUNCTION: STBC 0x004fbfc0 _$E283
// FUNCTION: STBC 0x004fbfd0 _$E282
// FUNCTION: STBC 0x004fbfe0 _$E288
// FUNCTION: STBC 0x004fbff0 _$E287
// FUNCTION: STBC 0x004fc000 _$E292
// FUNCTION: STBC 0x004fc010 _$E291
// FUNCTION: STBC 0x004fc020 _$E296
// FUNCTION: STBC 0x004fc030 _$E295
// FUNCTION: STBC 0x004fc040 _$E300
// FUNCTION: STBC 0x004fc050 _$E299
// FUNCTION: STBC 0x004fc060 _$E306
// FUNCTION: STBC 0x004fc070 _$E305
// FUNCTION: STBC 0x004fc080 _$E311
// FUNCTION: STBC 0x004fc090 _$E310
// FUNCTION: STBC 0x004fc0a0 _$E316
// FUNCTION: STBC 0x004fc0b0 _$E315
// FUNCTION: STBC 0x004fc0c0 _$E320
// FUNCTION: STBC 0x004fc0d0 _$E319
// FUNCTION: STBC 0x004fc0e0 _$E325
// FUNCTION: STBC 0x004fc0f0 _$E324
// FUNCTION: STBC 0x004fc100 _$E329
// FUNCTION: STBC 0x004fc110 _$E328
// FUNCTION: STBC 0x004fc150 _$E333
// FUNCTION: STBC 0x004fc160 _$E332
// FUNCTION: STBC 0x004fc170 _$E338
// FUNCTION: STBC 0x004fc180 _$E337
// FUNCTION: STBC 0x004fc190 _$E342
// FUNCTION: STBC 0x004fc1a0 _$E341
// FUNCTION: STBC 0x004fc1b0 _$E347
// FUNCTION: STBC 0x004fc1c0 _$E346
// FUNCTION: STBC 0x004fc1d0 _$E351
// FUNCTION: STBC 0x004fc1e0 _$E350
// FUNCTION: STBC 0x004fc1f0 _$E355
// FUNCTION: STBC 0x004fc200 _$E354
// FUNCTION: STBC 0x004fc210 _$E360
// FUNCTION: STBC 0x004fc220 _$E359
// FUNCTION: STBC 0x004fc230 _$E365
// FUNCTION: STBC 0x004fc240 _$E364
// FUNCTION: STBC 0x004fc250 _$E369
// FUNCTION: STBC 0x004fc260 _$E368
// FUNCTION: STBC 0x004fc270 _$E373
// FUNCTION: STBC 0x004fc280 _$E372
// FUNCTION: STBC 0x004fc290 _$E377
// FUNCTION: STBC 0x004fc2a0 _$E376
// FUNCTION: STBC 0x004fc2b0 _$E381
// FUNCTION: STBC 0x004fc2c0 _$E380
// FUNCTION: STBC 0x004fc2d0 _$E385
// FUNCTION: STBC 0x004fc2e0 _$E384
// FUNCTION: STBC 0x004fc2f0 _$E389
// FUNCTION: STBC 0x004fc300 _$E388
// FUNCTION: STBC 0x004fc310 _$E393
// FUNCTION: STBC 0x004fc320 _$E392
// FUNCTION: STBC 0x004fc330 _$E397
// FUNCTION: STBC 0x004fc340 _$E396
// FUNCTION: STBC 0x004fc350 _$E402
// FUNCTION: STBC 0x004fc360 _$E401
// FUNCTION: STBC 0x004fc370 _$E406
// FUNCTION: STBC 0x004fc380 _$E405
// FUNCTION: STBC 0x004fc390 _$E411
// FUNCTION: STBC 0x004fc3a0 _$E410
// FUNCTION: STBC 0x004fc3b0 _$E416
// FUNCTION: STBC 0x004fc3c0 _$E415
// FUNCTION: STBC 0x004fc3d0 _$E489
// FUNCTION: STBC 0x004fc3e0 _$E488
// FUNCTION: STBC 0x004fc3f0 _$E494
// FUNCTION: STBC 0x004fc400 _$E493
// FUNCTION: STBC 0x004fc410 _$E498
// FUNCTION: STBC 0x004fc420 _$E497

// The handler table's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004fb6d0 _$E504
// FUNCTION: STBC 0x004fb6e0 _$E500
// FUNCTION: STBC 0x004fb6f0 _$E503
// FUNCTION: STBC 0x004fb700 _$E501
// DATA: STBC 0x00986c38
TGEventHandlerTable BridgeWindow::classHandlers;

/*
================
BridgeWindow::Cast

The object as a BridgeWindow; NULL when it is none.
================
*/
// FUNCTION: STBC 0x004fb720
BridgeWindow *BridgeWindow::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_BRIDGE_WINDOW ) ) {
		return (BridgeWindow *)object;
	}
	return NULL;
}

/*
================
BridgeWindow::BridgeWindow
================
*/
// FUNCTION: STBC 0x004fb750
BridgeWindow::BridgeWindow( void ) : MainWindow( MWT_BRIDGE, 1.0f, 1.0f ) {
}

/*
================
BridgeWindow::GetObjType
================
*/
// FUNCTION: STBC 0x004fb780
int BridgeWindow::GetObjType( void ) {
	return CT_BRIDGE_WINDOW;
}

/*
================
BridgeWindow::IsTypeOf
================
*/
// FUNCTION: STBC 0x004fb790
bool BridgeWindow::IsTypeOf( int type ) {
	if ( type == CT_BRIDGE_WINDOW ) {
		return true;
	}
	return MainWindow::IsTypeOf( type );
}

/*
================
BridgeWindow::GetClassName
================
*/
// FUNCTION: STBC 0x004fb7f0
char *BridgeWindow::GetClassName( void ) {
	return "BridgeWindow";
}

/*
================
BridgeWindow::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x004fb800
char *BridgeWindow::GetSwigTypeName( void ) {
	return "_p_BridgeWindow";
}

/*
================
BridgeWindow::GetPythonClassName
================
*/
// FUNCTION: STBC 0x004fb810
char *BridgeWindow::GetPythonClassName( void ) {
	return "BridgeWindowPtr";
}

/*
================
BridgeWindow::GetClassHandlers
================
*/
// FUNCTION: STBC 0x004fb820
TGEventHandlerTable *BridgeWindow::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
BridgeWindow::Initialize

Lets the scripts build the bridge menus, then set up their handlers. The
error print runs whether or not a call failed.
================
*/
// FUNCTION: STBC 0x004fb870
void BridgeWindow::Initialize( void ) {
	PyObject *self = GetPythonInstance();
	// BUG: self is never released when building the menus fails
	if ( PyEmbed::CallFunction( "Bridge.BridgeMenus", "Initialize", "", NULL, "(O)", self ) != -1 ) {
		PyEmbed::CallFunction( "BridgeHandlers", "Initialize", "", NULL, "(O)", self );
		Py_DECREF( self );
	}
	PyErr_Print();
}

/*
================
BridgeWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x004fb8e0
void BridgeWindow::RegisterHandlerNames( void ) {
}

/*
================
BridgeWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x004fb8f0
void BridgeWindow::RegisterHandlers( void ) {
	AddPythonFuncHandlerForClass( &classHandlers, ET_MOUSE, "BridgeHandlers.HandleMouse" );
	AddPythonFuncHandlerForClass( &classHandlers, ET_KEYBOARD, "BridgeHandlers.HandleKeyboard" );
}

/*
================
BridgeWindow::GotFocus

Renders the set the top window remembered (the bridge when there is
none), brings the subtitles to the front placed for the bridge, shows
the window and tells the scripts.
================
*/
// FUNCTION: STBC 0x004fb920
void BridgeWindow::GotFocus( bool layout ) {
	TopWindow *top = TopWindow::GetTopWindow();
	SetClass *set = top->GetLastRenderedSet();
	if ( set != NULL ) {
		g_kSetManager.MakeRenderedSet( set );
	} else {
		g_kSetManager.MakeRenderedSet( "bridge" );
	}
	top->SetLastRenderedSet( NULL );

	SubtitleWindow *subtitles = (SubtitleWindow *)top->FindMainWindow( MWT_SUBTITLE );
	if ( subtitles != NULL ) {
		MoveToFront( subtitles, true );
		subtitles->SetPositionForMode( SM_BRIDGE, false );
		SetVisible( layout );

		PyObject *self = GetPythonInstance();
		int status = PyEmbed::CallFunction( "BridgeHandlers", "GotFocus", "", NULL, "(Oi)", self, layout );
		Py_DECREF( self );
		if ( status == -1 ) {
			PyErr_Print();
		}
	}
}

/*
================
BridgeWindow::LostFocus

Hides the window and tells the scripts.
================
*/
// FUNCTION: STBC 0x004fb9f0
void BridgeWindow::LostFocus( bool layout ) {
	SetNotVisible( false );

	PyObject *self = GetPythonInstance();
	int status = PyEmbed::CallFunction( "BridgeHandlers", "LostFocus", "", NULL, "(Oi)", self, layout );
	Py_DECREF( self );
	if ( status == -1 ) {
		PyErr_Print();
	}
}
