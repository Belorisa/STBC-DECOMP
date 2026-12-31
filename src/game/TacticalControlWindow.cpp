/*
===============================================================================

	TacticalControlWindow.cpp

	The tactical interface's window: its menus, and the cursor the weapons
	use while the mouse picks a target.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "TacticalControlWindow.h"
#include "BridgeSet.h"
#include "CameraObjectClass.h"
#include "SetManager.h"
#include "ViewScreenNode.h"
#include "ViewScreenObject.h"
#include "NiCamera.h"
#include "NiMath.h"
#include "NiPick.h"
#include "InterfaceModule.h"
#include "MainWindow.h"
#include "PyEmbed.h"
#include "RadarDisplay.h"
#include "ShipDisplay.h"
#include "TacWeaponsCtrl.h"
#include "Game.h"
#include "ShipClass.h"
#include "WeaponsDisplay.h"
#include "STButton.h"
#include "STMenu.h"
#include "STStylizedWindow.h"
#include "STTargetMenu.h"
#include "STTopLevelMenu.h"
#include "TopWindow.h"
#include <string.h>
#include "TGModelUtils.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005095f0 _$E87
// FUNCTION: STBC 0x00509600 _$E86
// FUNCTION: STBC 0x00509610 _$E91
// FUNCTION: STBC 0x00509620 _$E90
// FUNCTION: STBC 0x00509630 _$E111
// FUNCTION: STBC 0x00509640 _$E110
// FUNCTION: STBC 0x00509650 _$E115
// FUNCTION: STBC 0x00509660 _$E114
// FUNCTION: STBC 0x00509670 _$E119
// FUNCTION: STBC 0x00509680 _$E118
// FUNCTION: STBC 0x00509690 _$E123
// FUNCTION: STBC 0x005096a0 _$E122
// FUNCTION: STBC 0x005096b0 _$E129
// FUNCTION: STBC 0x005096c0 _$E128
// FUNCTION: STBC 0x0050a9a0 _$E140
// FUNCTION: STBC 0x0050a9b0 _$E139
// FUNCTION: STBC 0x0050a9c0 _$E154
// FUNCTION: STBC 0x0050a9d0 _$E153
// FUNCTION: STBC 0x0050a9e0 _$E159
// FUNCTION: STBC 0x0050a9f0 _$E158
// FUNCTION: STBC 0x0050aa00 _$E168
// FUNCTION: STBC 0x0050aa10 _$E167
// FUNCTION: STBC 0x0050aa20 _$E172
// FUNCTION: STBC 0x0050aa30 _$E171
// FUNCTION: STBC 0x0050aa40 _$E179
// FUNCTION: STBC 0x0050aa50 _$E178
// FUNCTION: STBC 0x0050aa60 _$E186
// FUNCTION: STBC 0x0050aa70 _$E185
// FUNCTION: STBC 0x0050aa80 _$E196
// FUNCTION: STBC 0x0050aa90 _$E195
// FUNCTION: STBC 0x0050aaa0 _$E200
// FUNCTION: STBC 0x0050aab0 _$E199
// FUNCTION: STBC 0x0050aac0 _$E205
// FUNCTION: STBC 0x0050aad0 _$E204
// FUNCTION: STBC 0x0050aae0 _$E210
// FUNCTION: STBC 0x0050aaf0 _$E209
// FUNCTION: STBC 0x0050ab00 _$E219
// FUNCTION: STBC 0x0050ab10 _$E218
// FUNCTION: STBC 0x0050ab20 _$E223
// FUNCTION: STBC 0x0050ab30 _$E222
// FUNCTION: STBC 0x0050ab40 _$E230
// FUNCTION: STBC 0x0050ab50 _$E229
// FUNCTION: STBC 0x0050ab60 _$E234
// FUNCTION: STBC 0x0050ab70 _$E233
// FUNCTION: STBC 0x0050ab80 _$E240
// FUNCTION: STBC 0x0050ab90 _$E239
// FUNCTION: STBC 0x0050aba0 _$E244
// FUNCTION: STBC 0x0050abb0 _$E243
// FUNCTION: STBC 0x0050abc0 _$E248
// FUNCTION: STBC 0x0050abd0 _$E247
// FUNCTION: STBC 0x0050abe0 _$E252
// FUNCTION: STBC 0x0050abf0 _$E251
// FUNCTION: STBC 0x0050ac00 _$E256
// FUNCTION: STBC 0x0050ac10 _$E255
// FUNCTION: STBC 0x0050ac20 _$E260
// FUNCTION: STBC 0x0050ac30 _$E259
// FUNCTION: STBC 0x0050ac40 _$E264
// FUNCTION: STBC 0x0050ac50 _$E263
// FUNCTION: STBC 0x0050ac60 _$E268
// FUNCTION: STBC 0x0050ac70 _$E267
// FUNCTION: STBC 0x0050ac80 _$E272
// FUNCTION: STBC 0x0050ac90 _$E271
// FUNCTION: STBC 0x0050aca0 _$E276
// FUNCTION: STBC 0x0050acb0 _$E275
// FUNCTION: STBC 0x0050acc0 _$E281
// FUNCTION: STBC 0x0050acd0 _$E280
// FUNCTION: STBC 0x0050ace0 _$E286
// FUNCTION: STBC 0x0050acf0 _$E285
// FUNCTION: STBC 0x0050ad00 _$E290
// FUNCTION: STBC 0x0050ad10 _$E289
// FUNCTION: STBC 0x0050ad20 _$E295
// FUNCTION: STBC 0x0050ad30 _$E294
// FUNCTION: STBC 0x0050ad40 _$E299
// FUNCTION: STBC 0x0050ad50 _$E298
// FUNCTION: STBC 0x0050ad60 _$E303
// FUNCTION: STBC 0x0050ad70 _$E302
// FUNCTION: STBC 0x0050ad80 _$E307
// FUNCTION: STBC 0x0050ad90 _$E306
// FUNCTION: STBC 0x0050ada0 _$E311
// FUNCTION: STBC 0x0050adb0 _$E310
// FUNCTION: STBC 0x0050adc0 _$E316
// FUNCTION: STBC 0x0050add0 _$E315
// FUNCTION: STBC 0x0050ade0 _$E320
// FUNCTION: STBC 0x0050adf0 _$E319
// FUNCTION: STBC 0x0050ae00 _$E324
// FUNCTION: STBC 0x0050ae10 _$E323
// FUNCTION: STBC 0x0050ae20 _$E328
// FUNCTION: STBC 0x0050ae30 _$E327
// FUNCTION: STBC 0x0050ae40 _$E334
// FUNCTION: STBC 0x0050ae50 _$E333
// FUNCTION: STBC 0x0050ae60 _$E339
// FUNCTION: STBC 0x0050ae70 _$E338
// FUNCTION: STBC 0x0050ae80 _$E344
// FUNCTION: STBC 0x0050ae90 _$E343
// FUNCTION: STBC 0x0050aea0 _$E348
// FUNCTION: STBC 0x0050aeb0 _$E347
// FUNCTION: STBC 0x0050aec0 _$E353
// FUNCTION: STBC 0x0050aed0 _$E352
// FUNCTION: STBC 0x0050aee0 _$E357
// FUNCTION: STBC 0x0050aef0 _$E356
// FUNCTION: STBC 0x0050af00 _$E361
// FUNCTION: STBC 0x0050af10 _$E360
// FUNCTION: STBC 0x0050af20 _$E366
// FUNCTION: STBC 0x0050af30 _$E365
// FUNCTION: STBC 0x0050af40 _$E370
// FUNCTION: STBC 0x0050af50 _$E369
// FUNCTION: STBC 0x0050af60 _$E375
// FUNCTION: STBC 0x0050af70 _$E374
// FUNCTION: STBC 0x0050af80 _$E379
// FUNCTION: STBC 0x0050af90 _$E378
// FUNCTION: STBC 0x0050afa0 _$E383
// FUNCTION: STBC 0x0050afb0 _$E382
// FUNCTION: STBC 0x0050afc0 _$E388
// FUNCTION: STBC 0x0050afd0 _$E387
// FUNCTION: STBC 0x0050afe0 _$E393
// FUNCTION: STBC 0x0050aff0 _$E392
// FUNCTION: STBC 0x0050b000 _$E397
// FUNCTION: STBC 0x0050b010 _$E396
// FUNCTION: STBC 0x0050b020 _$E401
// FUNCTION: STBC 0x0050b030 _$E400
// FUNCTION: STBC 0x0050b040 _$E406
// FUNCTION: STBC 0x0050b050 _$E405
// FUNCTION: STBC 0x0050b060 _$E410
// FUNCTION: STBC 0x0050b070 _$E409
// FUNCTION: STBC 0x0050b080 _$E414
// FUNCTION: STBC 0x0050b090 _$E413
// FUNCTION: STBC 0x0050b0a0 _$E418
// FUNCTION: STBC 0x0050b0b0 _$E417
// FUNCTION: STBC 0x0050b0c0 _$E422
// FUNCTION: STBC 0x0050b0d0 _$E421
// FUNCTION: STBC 0x0050b0e0 _$E431
// FUNCTION: STBC 0x0050b0f0 _$E430
// FUNCTION: STBC 0x0050b100 _$E436
// FUNCTION: STBC 0x0050b110 _$E435
// FUNCTION: STBC 0x0050b120 _$E440
// FUNCTION: STBC 0x0050b130 _$E439
// FUNCTION: STBC 0x0050b140 _$E445
// FUNCTION: STBC 0x0050b150 _$E444
// FUNCTION: STBC 0x0050b160 _$E450
// FUNCTION: STBC 0x0050b170 _$E449
// FUNCTION: STBC 0x0050b1b0 _$E520
// FUNCTION: STBC 0x0050b1c0 _$E519
// FUNCTION: STBC 0x0050b1d0 _$E525
// FUNCTION: STBC 0x0050b1e0 _$E524
// FUNCTION: STBC 0x0050b1f0 _$E529
// FUNCTION: STBC 0x0050b200 _$E528

// The locale's ctype id initialiser and its exit-time destructor (<string>).
// FUNCTION: STBC 0x0050b1a0 _$E632
// FUNCTION: STBC 0x0050b180 _$E633

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00509580 _$E33
// FUNCTION: STBC 0x005095a0 _$E34
// FUNCTION: STBC 0x00509590 _$E35
// FUNCTION: STBC 0x00509570 _$E36
// FUNCTION: STBC 0x005095c0 _$E39
// FUNCTION: STBC 0x005095e0 _$E40
// FUNCTION: STBC 0x005095d0 _$E41
// FUNCTION: STBC 0x005095b0 _$E42

// DATA: STBC 0x0088e9f4
const unsigned int TCW_MOUSE_PICK_FIRE = 0x80000000;

// DATA: STBC 0x009875f8
TacticalControlWindow *TacticalControlWindow::tacticalControlWindow;

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x005096e0 _$E616
// FUNCTION: STBC 0x00509700 _$E617
// FUNCTION: STBC 0x005096f0 _$E619
// FUNCTION: STBC 0x005096d0 _$E620
// DATA: STBC 0x00987578
TGEventHandlerTable TacticalControlWindow::classHandlers;

/*
================
TacticalControlWindow::Cast

The object as a TacticalControlWindow; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00509720
TacticalControlWindow *TacticalControlWindow::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_TACTICAL_CONTROL_WINDOW ) ) {
		return (TacticalControlWindow *)object;
	}
	return NULL;
}

/*
================
TacticalControlWindow::TacticalControlWindow

The one tactical control window: it takes the scripts' interface events, sets
up the interface through its scripts and holds the menus they add.
================
*/
// FUNCTION: STBC 0x00509750 ??0TacticalControlWindow@@QAE@XZ
TacticalControlWindow::TacticalControlWindow( void ) : TGPane( 1.0f, 1.0f ), menuIDs( 2 ) {
	tacticalControlWindow = this;
	shipDisplay = NULL;
	enemyShipDisplay = NULL;
	weaponsDisplay = NULL;
	weaponsControl = NULL;
	targetMenu = NULL;
	radarDisplay = NULL;
	radarToggle = NULL;
	tacticalMenu = NULL;
	SetWeaponCanHit( -1, 0, false );
	SetWeaponCanFire( -1, 0, false );
	targetCursorShown = false;
	ignoreNextMouseKeyEvent = false;
	Initialize();
	g_kEventManager.AddBroadcastPythonFuncHandler( ET_UI_SWITCH_ICON_GROUPS, this, "Tactical.Interface.TacticalControlWindow.HandleSwitchIconGroups" );
	g_kEventManager.AddBroadcastPythonFuncHandler( ET_UI_RESIZE, this, "Tactical.Interface.TacticalControlWindow.HandleResizeUI" );
	g_kEventManager.AddBroadcastPythonFuncHandler( ET_UI_REPOSITION, this, "Tactical.Interface.TacticalControlWindow.HandleRepositionUI" );
	g_kEventManager.AddBroadcastPythonFuncHandler( ET_ST_MINIMIZE, this, "Tactical.Interface.TacticalControlWindow.HandleMinimized" );
}

/*
================
TacticalControlWindow::~TacticalControlWindow

The window stops being the one, and the interface events go back.
================
*/
// FUNCTION: STBC 0x00509980 ??1TacticalControlWindow@@UAE@XZ
TacticalControlWindow::~TacticalControlWindow( void ) {
	if ( tacticalControlWindow == this ) {
		tacticalControlWindow = NULL;
	}
	if ( TGEventManager::isAlive == true ) {
		g_kEventManager.RemoveBroadcastHandler( ET_UI_SWITCH_ICON_GROUPS, this, "Tactical.Interface.TacticalControlWindow.HandleSwitchIconGroups" );
		if ( TGEventManager::isAlive == true ) {
			g_kEventManager.RemoveBroadcastHandler( ET_UI_RESIZE, this, "Tactical.Interface.TacticalControlWindow.HandleResizeUI" );
			if ( TGEventManager::isAlive == true ) {
				g_kEventManager.RemoveBroadcastHandler( ET_UI_REPOSITION, this, "Tactical.Interface.TacticalControlWindow.HandleRepositionUI" );
				if ( TGEventManager::isAlive == true ) {
					g_kEventManager.RemoveBroadcastHandler( ET_ST_MINIMIZE, this, "Tactical.Interface.TacticalControlWindow.HandleMinimized" );
				}
			}
		}
	}
}

/*
================
TacticalControlWindow::SetMousePickFire

While the mouse picks the target, a visible window shows the circle cursor;
the trek cursor comes back afterwards.
================
*/
// FUNCTION: STBC 0x00509AC0
void TacticalControlWindow::SetMousePickFire( bool pick ) {
	if ( pick ) {
		flags |= TCW_MOUSE_PICK_FIRE;
		if ( flags & TGUIO_VISIBLE ) {
			PyEmbed::CallFunction( "SystemIcons", "SetCircleCursor", NULL, NULL, NULL );
		}
	} else {
		flags &= ~TCW_MOUSE_PICK_FIRE;
		if ( flags & TGUIO_VISIBLE ) {
			PyEmbed::CallFunction( "SystemIcons", "SetTrekCursor", NULL, NULL, NULL );
		}
	}
}

/*
================
TacticalControlWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00509b20
void TacticalControlWindow::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TacticalControlWindow::HandleRadarToggle, "TacticalControlWindow::HandleRadarToggle" );
}

/*
================
TacticalControlWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00509b40
void TacticalControlWindow::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_RADAR_TOGGLE_CLICKED, "TacticalControlWindow::HandleRadarToggle" );
	AddPythonFuncHandlerForClass( &classHandlers, ET_MOUSE, "TacticalControlHandlers.HandleMouse" );
	AddPythonFuncHandlerForClass( &classHandlers, ET_KEYBOARD, "TacticalControlHandlers.HandleKeyboard" );
}

/*
================
TacticalControlWindow::Initialize

Lets the scripts set up the tactical control interface.
================
*/
// FUNCTION: STBC 0x00509B80
void TacticalControlWindow::Initialize( void ) {
	PyObject *self = GetPythonInstance();
	int status = PyEmbed::CallFunction( "TacticalControlHandlers", "Initialize", "", NULL, "(O)", self );
	Py_DECREF( self );
	if ( status == -1 ) {
		PyErr_Print();
	}
}

/*
================
TacticalControlWindow::AddMenuToList

Lists a menu by its ID, unless it is listed already.
================
*/
// FUNCTION: STBC 0x00509BD0
void TacticalControlWindow::AddMenuToList( STMenu *menu ) {
	if ( menu != NULL ) {
		long id = menu->GetObjID();
		if ( menuIDs.FindPos( id ) == NULL ) {
			menuIDs.AddTail( id );
		}
	}
}

/*
================
TacticalControlWindow::SetWeaponCanHit
================
*/
// FUNCTION: STBC 0x00509c70
void TacticalControlWindow::SetWeaponCanHit( int row, int column, bool value ) {
	if ( row == -1 ) {
		for ( int i = 0; i < 8; i++ ) {
			for ( int j = 0; j < 8; j++ ) {
				weaponCanHit[i][j] = false;
			}
		}
		return;
	}
	weaponCanHit[row][column] = value;
}

/*
================
TacticalControlWindow::SetWeaponCanFire
================
*/
// FUNCTION: STBC 0x00509ca0
void TacticalControlWindow::SetWeaponCanFire( int row, int column, bool value ) {
	if ( row == -1 ) {
		for ( int i = 0; i < 8; i++ ) {
			for ( int j = 0; j < 8; j++ ) {
				weaponCanFire[i][j] = false;
			}
		}
		return;
	}
	weaponCanFire[row][column] = value;
}

/*
================
TacticalControlWindow::UpdateMousePick

While the mouse picks the target: over the window, the cursor turns to the
target cursor when a flag is set in both tables at once, and back to the
circle when none is; then the ray through the cursor, from the active camera
or the view screen's remote camera, picks the target's model, and the
nearest hit becomes the point the player aims at, in the target's model
space.
================
*/
// FUNCTION: STBC 0x00509ce0
void TacticalControlWindow::UpdateMousePick( ShipClass *player, ObjectClass *target ) {
	if ( !GetMousePickFire() ) {
		targetCursorShown = false;
		return;
	}
	if ( GetFlags() & TGUIO_VISIBLE ) {
		bool targetCursor = false;
		if ( target != NULL ) {
			for ( int row = 0; row < 8 && !targetCursor; row++ ) {
				for ( int column = 0; column < 8 && !targetCursor; column++ ) {
					if ( weaponCanHit[row][column] && weaponCanFire[row][column] ) {
						targetCursor = true;
					}
				}
			}
		}
		if ( targetCursor ) {
			if ( !targetCursorShown ) {
				PyEmbed::CallFunction( "SystemIcons", "SetTargetCursor", NULL, NULL, NULL );
			}
		} else if ( targetCursorShown ) {
			PyEmbed::CallFunction( "SystemIcons", "SetCircleCursor", NULL, NULL, NULL );
		}
		targetCursorShown = targetCursor;
	}
	if ( target == NULL ) {
		return;
	}

	SetClass *set = g_kSetManager.GetRenderedSet();
	NiPoint2 cursor = g_kInputManager.GetMousePos();
	BridgeSet *bridge = BridgeSet::Cast( set );
	ViewScreenObject *viewScreen = NULL;
	CameraObjectClass *camera;
	if ( bridge != NULL ) {
		viewScreen = bridge->GetViewScreen();
		if ( viewScreen == NULL || !viewScreen->IsOn() ) {
			return;
		}
		camera = viewScreen->GetRemoteCam();
		if ( camera->GetContainingSet() != target->GetContainingSet() ) {
			return;
		}
	} else {
		camera = set->GetActiveCamera();
	}
	if ( camera == NULL ) {
		return;
	}

	NiPointer<NiCamera> niCamera = camera->GetNiCamera();
	if ( viewScreen != NULL ) {
		CameraObjectClass *activeCamera = set->GetActiveCamera();
		niCamera = viewScreen->CreateScreenCamera( activeCamera );
		if ( niCamera != NULL ) {
			ViewScreenNode *screenNode = viewScreen->GetViewScreenNode();
			screenNode->FitScreenCamera( activeCamera->GetNiCamera(), niCamera );
		}
	}
	float viewX, viewY;
	NiPoint3 origin, direction;
	if ( niCamera != NULL && niCamera->MapBufferPointToViewPoint( cursor.x, 1.0f - cursor.y, viewX, viewY )
		&& niCamera->ViewPointToRay( viewX, viewY, origin, direction ) ) {
		NiPick pick;
		target->PickRay( &origin, direction, &pick );
		float nearest = NI_INFINITY;
		NiPoint3 point;
		for ( unsigned int i = 0; i < pick.GetResults().GetSize(); i++ ) {
			NiPick::Record *record = pick.GetRecord( i );
			if ( record != NULL && record->GetDistance() < nearest ) {
				nearest = record->GetDistance();
				point = record->GetIntersection();
			}
		}
		if ( nearest != NI_INFINITY ) {
			point = TGModelUtils::WorldToLocalPoint( target->GetNode(), point );
			player->UseTargetOffsetTG( true, (TGPoint3 *)&point );
			return;
		}
	}
}

/*
================
TacticalControlWindow::GotFocus

A window that gets the focus shows itself, unless a cutscene runs or the
cinematic window has the focus.
================
*/
// FUNCTION: STBC 0x0050a090
void TacticalControlWindow::GotFocus( bool layout ) {
	TGPane::GotFocus( false );
	TopWindow *topWindow = TopWindow::GetTopWindow();
	MainWindow *cinematic = topWindow->FindMainWindow( MWT_CINEMATIC );
	if ( topWindow != NULL && !topWindow->IsCutsceneMode() && cinematic != NULL && !cinematic->IsWindowActive() ) {
		SetVisible( layout );
	}
}

/*
================
TacticalControlWindow::HandleRadarToggle

The radar button swaps the enemy ship display for the radar and back, renames
itself to the other view, and moves the target menu and the button by the
difference of their heights.
================
*/
// FUNCTION: STBC 0x0050a0e0
void TacticalControlWindow::HandleRadarToggle( TGEvent *event ) {
	STButton *toggle = radarToggle;
	if ( toggle == NULL ) {
		return;
	}
	ShipDisplay *enemy = enemyShipDisplay;
	RadarDisplay *radar = radarDisplay;
	TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Bridge Menus.tgl", true );
	bool enemyWasShown = false;
	TGString *name;
	if ( enemy->IsVisible() ) {
		enemy->SetNotVisible( true );
		radar->SetVisible( true );
		enemyWasShown = true;
		name = database->GetString( "Target" );
	} else {
		enemy->SetVisible( true );
		radar->SetNotVisible( true );
		name = database->GetString( "Sensors" );
	}
	if ( name != NULL ) {
		toggle->SetName( name, true );
	}
	g_kLocalizationManager.Unload( database );
	if ( targetMenu != NULL ) {
		float delta = radar->GetHeight() - enemy->GetHeight();
		if ( enemyWasShown == true ) {	// RULE-EXCEPTION: R35, retail compares the flag byte with 1
			targetMenu->Resize( targetMenu->GetWidth(), targetMenu->GetHeight() - delta, true );
			toggle->SetPosition( toggle->GetLeft(), radar->GetTop(), true );
		} else {
			targetMenu->Resize( targetMenu->GetWidth(), targetMenu->GetHeight() + delta, true );
			toggle->SetPosition( toggle->GetLeft(), enemy->GetTop(), true );
		}
	}
}

/*
================
TacticalControlWindow::Update

Refreshes the radar, the weapons display with the player's ship and the
mouse's pick of the player's target.
================
*/
// FUNCTION: STBC 0x0050a200
void TacticalControlWindow::Update( void ) {
	if ( radarDisplay != NULL ) {
		radarDisplay->Update();
	}
	WeaponsDisplay *display = weaponsDisplay;
	ShipClass *player = Game::GetCurrentPlayer();
	if ( display != NULL && player != NULL ) {
		display->UpdateSpeed( player );
	}
	if ( player != NULL ) {
		// MATCH-PENDING: R17, the local `target` is shown by the register priorities alone: one more candidate referenced in this block gives this the 2 priority it needs over display (c2trace --why-retail), so retail's edi/ebx roles follow; no instruction of its own and no evidence shows it
		ObjectClass *target = player->GetTarget();
		UpdateMousePick( player, target );
	}
}

/*
================
TacticalControlWindow::SetVisible

A window that shows while the mouse picks the target has the target cursor.
================
*/
// FUNCTION: STBC 0x0050a250
void TacticalControlWindow::SetVisible( bool layout ) {
	TGPane::SetVisible( layout );
	if ( GetMousePickFire() ) {
		targetCursorShown = false;
		PyEmbed::CallFunction( "SystemIcons", "SetTargetCursor", NULL, NULL, NULL );
	}
	InterfaceModule::DoTheRightThing();
}

/*
================
TacticalControlWindow::SetNotVisible

A window that hides while the mouse picks the target gives the cursor back.
================
*/
// FUNCTION: STBC 0x0050a2a0
void TacticalControlWindow::SetNotVisible( bool layout ) {
	TGPane::SetNotVisible( layout );
	if ( GetMousePickFire() ) {
		targetCursorShown = false;
		PyEmbed::CallFunction( "SystemIcons", "SetTrekCursor", NULL, NULL, NULL );
	}
	InterfaceModule::DoTheRightThing();
}

/*
================
TacticalControlWindow::FindMenu

The listed menu with the name.
================
*/
// FUNCTION: STBC 0x0050A2F0
STTopLevelMenu *TacticalControlWindow::FindMenu( TGString *name ) {
	NiTListIterator pos = menuIDs.GetHeadPos();
	while ( pos != NULL ) {
		STTopLevelMenu *menu = STTopLevelMenu::Cast( TGObject::GetTGObjectPtr( menuIDs.GetNext( pos ) ) );
		if ( menu != NULL ) {
			TGString menuName( "" );
			menu->GetName( &menuName );
			if ( menuName.Compare( name, true ) == 0 ) {
				return menu;
			}
		}
	}
	return NULL;
}

/*
================
TacticalControlWindow::GetOpenMenu

The listed menu that is open and visible, other than the target menu.
================
*/
// FUNCTION: STBC 0x0050A3C0
STTopLevelMenu *TacticalControlWindow::GetOpenMenu( void ) {
	NiTListIterator pos = menuIDs.GetHeadPos();
	while ( pos != NULL ) {
		STTopLevelMenu *menu = STTopLevelMenu::Cast( TGObject::GetTGObjectPtr( menuIDs.GetNext( pos ) ) );
		if ( menu != NULL && menu->IsOpened() == true && menu->IsVisible() && menu != targetMenu ) {
			return menu;
		}
	}
	return NULL;
}

/*
================
TacticalControlWindow::GetMenuParentPane

The pane of this window that holds the menu with the name.
================
*/
// FUNCTION: STBC 0x0050A420
TGPane *TacticalControlWindow::GetMenuParentPane( TGString *name ) {
	STTopLevelMenu *menu = FindMenu( name );
	if ( menu == NULL ) {
		return NULL;
	}

	TGPane *pane = menu->GetConceptualParent();
	while ( pane->GetConceptualParent() != NULL && pane->GetConceptualParent() != this ) {
		pane = pane->GetConceptualParent();
	}
	return pane;
}

/*
================
TacticalControlWindow::Serialize
================
*/
// FUNCTION: STBC 0x0050a470
bool TacticalControlWindow::Serialize( TGStream *stream ) {
	if ( !TGPane::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( GetSavedID( shipDisplay ) );
	stream->WriteID( GetSavedID( enemyShipDisplay ) );
	stream->WriteID( GetSavedID( weaponsDisplay ) );
	stream->WriteID( GetSavedID( weaponsControl ) );
	stream->WriteID( GetSavedID( targetMenu ) );
	stream->WriteID( GetSavedID( radarDisplay ) );
	stream->WriteID( GetSavedID( radarToggle ) );
	stream->WriteID( GetSavedID( tacticalMenu ) );
	stream->WriteInt( menuIDs.GetSize() );
	for ( NiTListIterator pos = menuIDs.GetHeadPos(); pos; ) {
		stream->WriteID( menuIDs.GetNext( pos ) );
	}
	return true;
}

/*
================
TacticalControlWindow::UnSerialize

The displays and menus are IDs until PostFixUp.
================
*/
// FUNCTION: STBC 0x0050a580
bool TacticalControlWindow::UnSerialize( TGStream *stream ) {
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	shipDisplay = (ShipDisplay *)stream->ReadID();
	enemyShipDisplay = (ShipDisplay *)stream->ReadID();
	weaponsDisplay = (WeaponsDisplay *)stream->ReadID();
	weaponsControl = (TacWeaponsCtrl *)stream->ReadID();
	targetMenu = (STTargetMenu *)stream->ReadID();
	radarDisplay = (RadarDisplay *)stream->ReadID();
	radarToggle = (STButton *)stream->ReadID();
	tacticalMenu = (STMenu *)stream->ReadID();
	tacticalControlWindow = this;
	for ( int count = stream->ReadInt(); count > 0; count-- ) {
		menuIDs.AddTail( stream->ReadID() );
	}
	return true;
}

/*
================
TacticalControlWindow::FixUpPointers

Whether every display and menu the stream named has been loaded.
================
*/
// FUNCTION: STBC 0x0050a6a0
bool TacticalControlWindow::FixUpPointers( void ) {
	if ( !TGPane::FixUpPointers() ) {
		return false;
	}
	if ( shipDisplay != NULL && GetTGObjectPtr( (long)shipDisplay ) == NULL ) {
		return false;
	}
	if ( enemyShipDisplay != NULL && GetTGObjectPtr( (long)enemyShipDisplay ) == NULL ) {
		return false;
	}
	if ( weaponsDisplay != NULL && GetTGObjectPtr( (long)weaponsDisplay ) == NULL ) {
		return false;
	}
	if ( weaponsControl != NULL && GetTGObjectPtr( (long)weaponsControl ) == NULL ) {
		return false;
	}
	if ( targetMenu != NULL && GetTGObjectPtr( (long)targetMenu ) == NULL ) {
		return false;
	}
	if ( radarDisplay != NULL && GetTGObjectPtr( (long)radarDisplay ) == NULL ) {
		return false;
	}
	if ( radarToggle != NULL && GetTGObjectPtr( (long)radarToggle ) == NULL ) {
		return false;
	}
	if ( tacticalMenu != NULL && GetTGObjectPtr( (long)tacticalMenu ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TacticalControlWindow::PostFixUp

Turns the IDs into the displays and menus, and drops the listed menus that
are no longer menus.
================
*/
// FUNCTION: STBC 0x0050a790
void TacticalControlWindow::PostFixUp( void ) {
	TGPane::PostFixUp();
	shipDisplay = (ShipDisplay *)GetSavedObject( (long)shipDisplay );
	enemyShipDisplay = (ShipDisplay *)GetSavedObject( (long)enemyShipDisplay );
	weaponsDisplay = (WeaponsDisplay *)GetSavedObject( (long)weaponsDisplay );
	weaponsControl = (TacWeaponsCtrl *)GetSavedObject( (long)weaponsControl );
	targetMenu = (STTargetMenu *)GetSavedObject( (long)targetMenu );
	radarDisplay = (RadarDisplay *)GetSavedObject( (long)radarDisplay );
	radarToggle = (STButton *)GetSavedObject( (long)radarToggle );
	tacticalMenu = (STMenu *)GetSavedObject( (long)tacticalMenu );
	NiTListIterator pos = menuIDs.GetHeadPos();
	while ( pos != NULL ) {
		long id = menuIDs.Get( pos );
		NiTListIterator next = menuIDs.GetNextPos( pos );
		if ( STTopLevelMenu::Cast( GetTGObjectPtr( id ) ) == NULL ) {
			menuIDs.Remove( id );
		}
		pos = next;
	}
}
