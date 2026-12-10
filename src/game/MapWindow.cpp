/*
===============================================================================

	MapWindow.cpp

===============================================================================
*/

#include <iostream>
#include "MapWindow.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGMouseEvent.h"
#include "TGKeyboardEvent.h"
#include "TGStream.h"
#include "TGIcon.h"
#include "TacticalWindow.h"
#include "PyEmbed.h"
#include "NiNode.h"
#include "NiLines.h"
#include "NiTriShape.h"
#include "NiMath.h"
#include "NiMatrix3.h"
#include "TGPoint3.h"
#include <math.h>
#include "ImageManagerClass.h"
#include "NiZBufferProperty.h"
#include "NiAlphaProperty.h"
#include "NiVertexColorProperty.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "Nebula.h"
#include "NiTList.h"
#include "Game.h"
#include "Mission.h"
#include "Episode.h"
#include "ShipClass.h"
#include "SensorSubsystem.h"
#include "PlacementObject.h"
#include "ReticleManagerWindow.h"
#include "ReticleWindow.h"
#include "TGObjPtrEvent.h"
#include "TGTimerManager.h"
#include "TopWindow.h"
#include "SetClass.h"
#include "CameraObjectClass.h"
#include "NiCamera.h"
#include "SubtitleWindow.h"
#include "SetManager.h"
#include "TGTimer.h"
#include "TGEvent.h"
#include "UtopiaModule.h"
#include "GraphicsModeInfo.h"
#include "MultiplayerGame.h"
#include "ObjectGroup.h"
#include "STColors.h"
#include "TGLocalizationDatabase.h"
#include "TGLocalizationManager.h"
#include "TGParagraph.h"
#include "TGRect.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00502220 _$E572
// FUNCTION: STBC 0x00502240 _$E571

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004fe300 _$E32
// FUNCTION: STBC 0x004fe310 _$E29
// FUNCTION: STBC 0x004fe320 _$E31
// FUNCTION: STBC 0x004fe330 _$E30
// FUNCTION: STBC 0x004fe340 _$E38
// FUNCTION: STBC 0x004fe350 _$E35
// FUNCTION: STBC 0x004fe360 _$E37
// FUNCTION: STBC 0x004fe370 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004fe380 _$E64
// FUNCTION: STBC 0x004fe390 _$E63
// FUNCTION: STBC 0x004fe3a0 _$E68
// FUNCTION: STBC 0x004fe3b0 _$E67
// FUNCTION: STBC 0x004fe3c0 _$E72
// FUNCTION: STBC 0x004fe3d0 _$E71
// FUNCTION: STBC 0x004fe3e0 _$E76
// FUNCTION: STBC 0x004fe3f0 _$E75
// FUNCTION: STBC 0x004fe400 _$E80
// FUNCTION: STBC 0x004fe410 _$E79
// FUNCTION: STBC 0x004fe420 _$E84
// FUNCTION: STBC 0x004fe430 _$E83
// FUNCTION: STBC 0x004fe440 _$E106
// FUNCTION: STBC 0x004fe450 _$E105
// FUNCTION: STBC 0x004fe460 _$E113
// FUNCTION: STBC 0x004fe470 _$E112
// FUNCTION: STBC 0x004fe480 _$E126
// FUNCTION: STBC 0x004fe490 _$E125
// FUNCTION: STBC 0x004fe4a0 _$E131
// FUNCTION: STBC 0x004fe4b0 _$E130
// FUNCTION: STBC 0x004fe4c0 _$E218
// FUNCTION: STBC 0x004fe4d0 _$E217
// FUNCTION: STBC 0x004fe8b0 _$E222
// FUNCTION: STBC 0x004fe8c0 _$E221
// FUNCTION: STBC 0x004fede0 _$E226
// FUNCTION: STBC 0x004fedf0 _$E225
// FUNCTION: STBC 0x005008f0 _$E233
// FUNCTION: STBC 0x00500900 _$E232
// FUNCTION: STBC 0x00500910 _$E412
// FUNCTION: STBC 0x00500920 _$E411
// FUNCTION: STBC 0x00500930 _$E416
// FUNCTION: STBC 0x00500940 _$E415
// FUNCTION: STBC 0x00500950 _$E136
// FUNCTION: STBC 0x00500960 _$E135
// FUNCTION: STBC 0x00500b80 _$E274
// FUNCTION: STBC 0x00500b90 _$E273
// FUNCTION: STBC 0x00501360 _$E278
// FUNCTION: STBC 0x00501370 _$E277
// FUNCTION: STBC 0x005018b0 _$E290
// FUNCTION: STBC 0x005018c0 _$E289
// FUNCTION: STBC 0x005018d0 _$E297
// FUNCTION: STBC 0x005018e0 _$E296
// FUNCTION: STBC 0x00501980 _$E301
// FUNCTION: STBC 0x00501990 _$E300
// FUNCTION: STBC 0x00501aa0 _$E307
// FUNCTION: STBC 0x00501ab0 _$E306
// FUNCTION: STBC 0x00501ac0 _$E420
// FUNCTION: STBC 0x00501ad0 _$E419
// FUNCTION: STBC 0x00501ae0 _$E424
// FUNCTION: STBC 0x00501af0 _$E423
// FUNCTION: STBC 0x00501b00 _$E428
// FUNCTION: STBC 0x00501b10 _$E427
// FUNCTION: STBC 0x00501b20 _$E432
// FUNCTION: STBC 0x00501b30 _$E431
// FUNCTION: STBC 0x00501b40 _$E436
// FUNCTION: STBC 0x00501b50 _$E435
// FUNCTION: STBC 0x00501b60 _$E440
// FUNCTION: STBC 0x00501b70 _$E439
// FUNCTION: STBC 0x00501b80 _$E444
// FUNCTION: STBC 0x00501b90 _$E443
// FUNCTION: STBC 0x00501ba0 _$E448
// FUNCTION: STBC 0x00501bb0 _$E447
// FUNCTION: STBC 0x00501bc0 _$E452
// FUNCTION: STBC 0x00501bd0 _$E451
// FUNCTION: STBC 0x00501be0 _$E456
// FUNCTION: STBC 0x00501bf0 _$E455
// FUNCTION: STBC 0x00501c00 _$E141
// FUNCTION: STBC 0x00501c10 _$E140
// FUNCTION: STBC 0x00501c20 _$E460
// FUNCTION: STBC 0x00501c30 _$E459
// FUNCTION: STBC 0x00501c40 _$E146
// FUNCTION: STBC 0x00501c50 _$E145
// FUNCTION: STBC 0x00501c60 _$E464
// FUNCTION: STBC 0x00501c70 _$E463
// FUNCTION: STBC 0x00501c80 _$E468
// FUNCTION: STBC 0x00501c90 _$E467
// FUNCTION: STBC 0x00501ca0 _$E472
// FUNCTION: STBC 0x00501cb0 _$E471
// FUNCTION: STBC 0x00501cc0 _$E476
// FUNCTION: STBC 0x00501cd0 _$E475
// FUNCTION: STBC 0x00501ce0 _$E155
// FUNCTION: STBC 0x00501cf0 _$E154
// FUNCTION: STBC 0x00501d00 _$E282
// FUNCTION: STBC 0x00501d10 _$E281
// FUNCTION: STBC 0x00501d20 _$E286
// FUNCTION: STBC 0x00501d30 _$E285
// FUNCTION: STBC 0x00501d40 _$E480
// FUNCTION: STBC 0x00501d50 _$E479
// FUNCTION: STBC 0x00501d60 _$E161
// FUNCTION: STBC 0x00501d70 _$E160
// FUNCTION: STBC 0x00501d80 _$E166
// FUNCTION: STBC 0x00501d90 _$E165
// FUNCTION: STBC 0x00501da0 _$E176
// FUNCTION: STBC 0x00501db0 _$E175
// FUNCTION: STBC 0x00501dc0 _$E484
// FUNCTION: STBC 0x00501dd0 _$E483
// FUNCTION: STBC 0x00501de0 _$E181
// FUNCTION: STBC 0x00501df0 _$E180
// FUNCTION: STBC 0x00501e00 _$E488
// FUNCTION: STBC 0x00501e10 _$E487
// FUNCTION: STBC 0x00501e20 _$E492
// FUNCTION: STBC 0x00501e30 _$E491
// FUNCTION: STBC 0x00501e40 _$E186
// FUNCTION: STBC 0x00501e50 _$E185
// FUNCTION: STBC 0x00501e60 _$E496
// FUNCTION: STBC 0x00501e70 _$E495
// FUNCTION: STBC 0x00501e80 _$E171
// FUNCTION: STBC 0x00501e90 _$E170
// FUNCTION: STBC 0x00501ea0 _$E500
// FUNCTION: STBC 0x00501eb0 _$E499
// FUNCTION: STBC 0x00501ec0 _$E504
// FUNCTION: STBC 0x00501ed0 _$E503
// FUNCTION: STBC 0x00501ee0 _$E191
// FUNCTION: STBC 0x00501ef0 _$E190
// FUNCTION: STBC 0x00501f00 _$E196
// FUNCTION: STBC 0x00501f10 _$E195
// FUNCTION: STBC 0x00501f20 _$E508
// FUNCTION: STBC 0x00501f30 _$E507
// FUNCTION: STBC 0x00501f40 _$E512
// FUNCTION: STBC 0x00501f50 _$E511
// FUNCTION: STBC 0x00501f60 _$E516
// FUNCTION: STBC 0x00501f70 _$E515
// FUNCTION: STBC 0x00501f80 _$E520
// FUNCTION: STBC 0x00501f90 _$E519
// FUNCTION: STBC 0x00501fa0 _$E524
// FUNCTION: STBC 0x00501fb0 _$E523
// FUNCTION: STBC 0x00501fc0 _$E528
// FUNCTION: STBC 0x00501fd0 _$E527
// FUNCTION: STBC 0x00501fe0 _$E532
// FUNCTION: STBC 0x00501ff0 _$E531
// FUNCTION: STBC 0x00502000 _$E536
// FUNCTION: STBC 0x00502010 _$E535
// FUNCTION: STBC 0x00502020 _$E201
// FUNCTION: STBC 0x00502030 _$E200
// FUNCTION: STBC 0x00502040 _$E540
// FUNCTION: STBC 0x00502050 _$E539
// FUNCTION: STBC 0x00502060 _$E206
// FUNCTION: STBC 0x00502070 _$E205
// FUNCTION: STBC 0x00502080 _$E211
// FUNCTION: STBC 0x00502090 _$E210
// FUNCTION: STBC 0x00502280 _$E544
// FUNCTION: STBC 0x00502290 _$E543
// FUNCTION: STBC 0x005022a0 _$E549
// FUNCTION: STBC 0x005022b0 _$E548
// FUNCTION: STBC 0x005022c0 _$E553
// FUNCTION: STBC 0x005022d0 _$E552

// The handler table's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004fe4e0 _$E559
// FUNCTION: STBC 0x004fe4f0 _$E555
// FUNCTION: STBC 0x004fe500 _$E558
// FUNCTION: STBC 0x004fe510 _$E556
// DATA: STBC 0x00986fd8
TGEventHandlerTable MapWindow::classHandlers;

// The plain panel of the LCARS and System icon groups (invented name).
#define INTERFERENCE_PANEL_ICON		200

// DATA: STBC 0x0088e5f4
const float MapWindow::PERIODIC_UPDATE_INTERVAL = 1.0f;

/*
================
MapWindow::Cast

The object as a MapWindow; NULL when it is none.
================
*/
// FUNCTION: STBC 0x004fe530
MapWindow *MapWindow::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_MAP_MODE_WINDOW ) ) {
		return (MapWindow *)object;
	}
	return NULL;
}

/*
================
MapWindow::MapWindow

Hidden at first; follows group, set, navigation point and target changes.
Its first child is the "Sensor Interference" pane, a black panel with the
system art and a grey panel over it, hidden until the map is jammed.
================
*/
// FUNCTION: STBC 0x004fe560
MapWindow::MapWindow( void ) : MainWindow( MWT_TACTICAL_MAP, 1.0f, 1.0f ) {
	SetNotVisible();
	g_kEventManager.AddBroadcastMethodHandler( ET_OBJECT_GROUP_CHANGED, this, "MapWindow::GroupChangeHandler" );
	g_kEventManager.AddBroadcastMethodHandler( ET_ENTERED_SET, this, "MapWindow::AddShipHandler" );
	g_kEventManager.AddBroadcastMethodHandler( ET_NAV_POINT_CHANGED, this, "MapWindow::NavPointChanged" );
	g_kEventManager.AddBroadcastMethodHandler( ET_TARGET_WAS_CHANGED, this, "MapWindow::TargetChangedHandler" );
	periodicUpdateTimerID = 0;

	char *lcarsGroup = GraphicsModeInfo::GetCurrentMode()->GetLcarsString();
	TGPane *interference = new TGPane( 1.0f, 1.0f );
	AddChild( interference );

	TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Options.tgl", true );
	interference->AddChild( new TGParagraph( database->GetString( "Sensor Interference" ), 1.0f, &g_kInterfaceBorderColor, "Crillee", 15.0f, TGPF_READ_ONLY ) );
	g_kLocalizationManager.Unload( database );

	NiColorA black( 0.0f, 0.0f, 0.0f, 1.0f );
	interference->AddChild( new TGIcon( lcarsGroup, INTERFERENCE_PANEL_ICON, &black ) );

	TGIcon *icon = new TGIcon( "System", INTERFERENCE_PANEL_ICON );
	TGRect bounds( 0.0f, 0.0f, 1.0f, 1.0f );
	icon->SetBounds( &bounds );
	interference->AddChild( icon );

	NiColorA gray( 0.2f, 0.2f, 0.2f, 1.0f );
	icon = new TGIcon( lcarsGroup, INTERFERENCE_PANEL_ICON, &gray );
	icon->SetBounds( &bounds );
	interference->AddChild( icon );
	interference->SetNotVisible();

	lastUpdateTime = 0.0f;
	interferenceIconTime = 0.0f;
}

/*
================
MapWindow::GotFocus

Entering the map: the subtitles move to the map's place, the player's
camera takes its map mode, the visible objects get reticles and the
periodic update starts.
================
*/
// FUNCTION: STBC 0x004fe8d0
void MapWindow::GotFocus( bool layout ) {
	TGUIObject::GotFocus( false );

	SubtitleWindow *subtitles = (SubtitleWindow *)TopWindow::GetTopWindow()->FindMainWindow( MWT_SUBTITLE );
	MoveToFront( subtitles, false );
	subtitles->SetPositionForMode( 4, false );

	if ( Game::GetCurrentGame() != NULL ) {
		SetClass *set = Game::GetCurrentGame()->GetPlayerSet();
		if ( set != NULL ) {
			g_kSetManager.MakeRenderedSet( set );
			PyEmbed::CallFunction( "Camera", "PlayerCameraAsMap", "", NULL, "()" );
			PyErr_Print();
			AddReticles();
			NiCamera *camera = set->GetActiveNiCamera();
			if ( camera != NULL ) {
				camera->SetLODAdjust( 0.01f );
			}
		}
	}
	ReticleManagerWindow::GetReticleManagerWindow()->FitArrowPanes();

	TGEvent *event = new TGEvent;
	event->SetSource( this );
	event->SetDestination( this );
	event->SetEventType( ET_MAP_WINDOW_PERIODIC_UPDATE );
	TGTimer *timer = new TGTimer;
	timer->SetTimerStart( g_kUtopiaModule.GetGameTime() );
	timer->SetDelay( PERIODIC_UPDATE_INTERVAL );
	timer->SetDuration( TIMER_FOREVER );
	timer->SetEvent( event );
	g_kTimerManager.AddTimer( timer );
	periodicUpdateTimerID = timer->GetObjID();

	Update( g_kUtopiaModule.GetGameTime() );
	SetVisible( layout );
}

/*
================
MapWindow::LostFocus

Leaving the map: the player's camera leaves the map mode, the target
reticles and orientation graphics go, the periodic update stops and the
window goes behind the others.
================
*/
// FUNCTION: STBC 0x004fea50
void MapWindow::LostFocus( bool layout ) {
	TGUIObject::LostFocus( false );

	SetClass *set = Game::GetCurrentGame()->GetPlayerSet();
	if ( set != NULL ) {
		CameraObjectClass *camera = set->GetActiveCamera();
		if ( camera != NULL ) {
			camera->PopCameraMode( NULL );
			camera->GetNiCamera()->SetLODAdjust( 1.0f );
		}
		ReticleManagerWindow::GetReticleManagerWindow()->RemoveAllReticles();
	}
	RemovePlayerOrientationGraphics();
	if ( periodicUpdateTimerID != 0 ) {
		g_kTimerManager.DeleteTimer( periodicUpdateTimerID );
	}
	SetNotVisible( layout );
	TopWindow::GetTopWindow()->MoveToBack( this );
}

/*
================
MapWindow::Initialize

The map mode's Python handlers set the window up.
================
*/
// FUNCTION: STBC 0x004feae0
void MapWindow::Initialize( void ) {
	PyObject *window = GetPythonInstance();
	PyEmbed::CallFunction( "MapModeInterfaceHandlers", "Initialize", "", NULL, "(O)", window );
	Py_DECREF( window );
}

/*
================
MapWindow::Update

Turns the space camera, places the player's orientation graphics and,
while the first child pane is shown, steps its first icon every tenth of a
second.
================
*/
// FUNCTION: STBC 0x004feb20
void MapWindow::Update( float time ) {
	TacticalWindow::SpaceCameraRotation();
	UpdatePlayerOrientationGraphics();

	TGPane *pane = (TGPane *)GetFirstChild();
	if ( pane != NULL && pane->IsCompletelyVisible() ) {
		if ( lastUpdateTime > 0.0f ) {
			interferenceIconTime += time - lastUpdateTime;
		}
		lastUpdateTime = time;
		if ( interferenceIconTime > 0.1f ) {
			TGIcon *icon = (TGIcon *)pane->GetNthChild( 2 );
			if ( icon != NULL ) {
				int iconNum = icon->GetIconNum() + 1;
				if ( iconNum > 202 ) {
					iconNum = 200;
				}
				icon->SetIconNum( iconNum );
			}
			interferenceIconTime = 0.0f;
		}
	}
}

/*
================
MapWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x004febc0
void MapWindow::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&MapWindow::GroupChangeHandler, "MapWindow::GroupChangeHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&MapWindow::AddShipHandler, "MapWindow::AddShipHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&MapWindow::NavPointChanged, "MapWindow::NavPointChanged" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&MapWindow::PeriodicUpdateHandler, "MapWindow::PeriodicUpdateHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&MapWindow::TargetChangedHandler, "MapWindow::TargetChangedHandler" );
}

/*
================
MapWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x004fec30
void MapWindow::RegisterHandlers( void ) {
	AddPythonFuncHandlerForClass( &classHandlers, ET_MOUSE, "MapModeInterfaceHandlers.HandleMouse" );
	AddPythonFuncHandlerForClass( &classHandlers, ET_KEYBOARD, "MapModeInterfaceHandlers.HandleKeyboard" );
	AddMethodHandlerForClass( &classHandlers, ET_MAP_WINDOW_PERIODIC_UPDATE, "MapWindow::PeriodicUpdateHandler" );
}

/*
================
MapWindow::AddReticle
================
*/
// FUNCTION: STBC 0x004fec70
void MapWindow::AddReticle( ObjectClass *object ) {
	ReticleManagerWindow *manager = ReticleManagerWindow::GetReticleManagerWindow();
	if ( manager->FindReticle( object ) != NULL ) {
		return;
	}
	NamedReticleWindow *reticle = new NamedReticleWindow;
	reticle->SetTargetID( object->GetObjID() );
	manager->AddChild( reticle );
	reticle->SetColor( object->GetAffiliationColor() );
}

/*
================
MapWindow::AddReticles
================
*/
// FUNCTION: STBC 0x004fecf0
void MapWindow::AddReticles( void ) {
	ShipClass *player = Game::GetCurrentPlayer();
	if ( player == NULL ) {
		return;
	}
	SetClass *set = player->GetContainingSet();
	if ( set == NULL ) {
		return;
	}
	SensorSubsystem *sensors = player->GetSensorSubsystem();
	if ( sensors == NULL ) {
		return;
	}

	int count;
	int i;
	ShipClass **ships = ShipClass::GetClassObjects( set, &count );
	for ( i = 0; i < count; i++ ) {
		ShipClass *ship = ships[i];
		if ( ship != player->GetTarget() && ( ship == player || ( ship != NULL && sensors->IsObjectVisible( ship ) == true && ship->IsTargetable() == true ) ) ) {
			AddReticle( ship );
		}
	}

	PlacementObject **placements = PlacementObject::GetClassObjects( set, &count );
	for ( i = 0; i < count; i++ ) {
		if ( placements[i]->IsNavPoint() ) {
			AddReticle( placements[i] );
		}
	}
}

/*
================
MapWindow::ShowSensorInterference

Shows the "Sensor Interference" pane: the text centred, the grey panel
behind it with a margin of an eighth of its height.
================
*/
// FUNCTION: STBC 0x004fee00
// PARKED: floats copied through the FPU: retail copies the text's height and width into their locals with fld/fstp, this build with integer moves (TGUIObject::GetHeight/GetWidth, a NiPoint2 and operand orders tried); the rest matches
void MapWindow::ShowSensorInterference( void ) {
	TGPane *interference = (TGPane *)GetFirstChild();
	if ( interference == NULL || interference->IsVisible() ) {
		return;
	}
	interference->SetVisible();
	TGParagraph *text = (TGParagraph *)interference->GetFirstChild();
	TGUIObject *panel = interference->GetNthChild( 1 );
	text->Layout();
	float height = text->GetHeight();
	float width = text->GetWidth();
	float x = ( 1.0f - width ) * 0.5f;
	float y = ( 1.0f - height ) * 0.5f;
	float margin = height * 0.125f;
	text->SetPosition( x, y );
	TGRect bounds( x - margin, y, margin + margin + width, margin + height );
	panel->SetBounds( &bounds );
}

/*
================
MapWindow::HideSensorInterference
================
*/
// FUNCTION: STBC 0x004fef30
void MapWindow::HideSensorInterference( void ) {
	TGUIObject *pane = GetFirstChild();
	if ( pane != NULL && pane->IsVisible() ) {
		pane->SetNotVisible( true );
	}
}

/*
================
MapWindow::UpdatePlayerOrientationGraphics

With no player the graphics go. Otherwise they are built when missing; in a
nebula that is too dense at the graphics the sensor interference pane shows,
and elsewhere the reticles follow the ships of the set.
================
*/
// FUNCTION: STBC 0x004fef50 ?UpdatePlayerOrientationGraphics@MapWindow@@QAEXXZ
void MapWindow::UpdatePlayerOrientationGraphics( void ) {
	Game *game = Game::GetCurrentGame();
	ShipClass *player;
	if ( game == NULL || ( player = game->GetPlayer() ) == NULL ) {
		RemovePlayerOrientationGraphics();
		return;
	}
	if ( orientationRings == NULL ) {
		CreateOrientationRings( player );
	}
	SetClass *set = player->GetContainingSet();
	if ( set == NULL ) {
		return;
	}
	// Inside a nebula the graphics show only while the nebula's GetDistanceToBound
	// for their bound is above zero.
	bool visible = true;
	if ( set->GetNebula() != NULL ) {
		orientationRings->Update( 0.0f );
		visible = set->GetNebula()->GetDistanceToBound( &orientationRings->GetWorldBound() ) > 0.0f;
	}
	if ( visible ) {
		HideSensorInterference();
		int count;
		ObjectClass **ships = ObjectClass::GetClassObjects( set, &count );
		UpdateStalks( player, player->GetTarget(), count, ships );
	} else {
		ShowSensorInterference();
	}
}

/*
================
MapWindow::RemovePlayerOrientationGraphics

Detaches the player's orientation graphics from the scene and drops them.
================
*/
// FUNCTION: STBC 0x004ff020
void MapWindow::RemovePlayerOrientationGraphics( void ) {
	if ( orientationRings != NULL ) {
		NiNode *parent = orientationRings->GetParent();
		if ( parent != NULL ) {
			parent->DetachChild( orientationRings );
		}
		orientationRings = NULL;
	}
	if ( unknown60 != NULL ) {
		NiNode *parent = unknown60->GetParent();
		if ( parent != NULL ) {
			parent->DetachChild( unknown60 );
		}
		unknown60 = NULL;
	}
	RemoveStalks();
}

/*
================
MapWindow::CreateOrientationRings

Builds the player's orientation graphics from four meshes: the horizontal
and the vertical ring around the player (a triangular tube of 32 segments
each, shaded by the segment's angle), the ticks across the horizontal ring
(longer every second, fourth and eighth segment) and a grey disc inside it
that is blended. The node holding them hangs under the player's node.
================
*/
// FUNCTION: STBC 0x004ff0f0 ?CreateOrientationRings@MapWindow@@QAEXPAVShipClass@@@Z
// DRAFT: the ring geometry in NiPoint3 operators (retail calls four more NiPoint3 constructors out of line among the eight-way products, c2trace [51]-[54] at shares 47-49, and expands the last NiPoint2::ZERO copy, the NiZBufferProperty constructor and both AttachProperty calls at the end, where this build has 11 units left); the ring triangles are retail's
void MapWindow::CreateOrientationRings( ShipClass *player ) {
	NiPoint3 *ringVertices = new NiPoint3[96];
	NiPoint3 *ring2Vertices = new NiPoint3[96];
	NiColorA *ringColors = new NiColorA[192];
	NiColorA *ring2Colors = new NiColorA[192];
	NiPoint2 *ringTextures = new NiPoint2[96];
	NiPoint2 *ring2Textures = new NiPoint2[96];
	unsigned short *ringTriangles = new unsigned short[576];
	unsigned short *ring2Triangles = new unsigned short[576];
	NiPoint3 *tickVertices = new NiPoint3[128];
	NiColorA *tickColors = new NiColorA[256];
	NiPoint2 *tickTextures = new NiPoint2[128];
	unsigned short *tickTriangles = new unsigned short[288];
	NiPoint3 *discVertices = new NiPoint3[33];
	NiColorA *discColors = new NiColorA[33];
	NiPoint2 *discTextures = new NiPoint2[33];
	unsigned short *discTriangles = new unsigned short[192];

	// The disc's centre.
	discVertices[0] = NiPoint3::ZERO;
	discColors[0] = NiColorA( 0.375f, 0.375f, 0.375f, 0.5f );
	discTextures[0] = NiPoint2::ZERO;

	for ( int i = 0; i < 32; i++ ) {
		float angle = i * RING_STEP * NI_TWO_PI;
		float sine = sin( angle );

		// The point of each ring: the horizontal one between forward and right, the vertical one between forward and up.
		NiPoint3 flat = ( cos( angle ) * TGPoint3::GetModelForward() + sine * TGPoint3::GetModelRight() ) * STALK_RANGE;
		NiPoint3 upright = ( cos( angle ) * TGPoint3::GetModelForward() + sine * TGPoint3::GetModelUp() ) * STALK_RANGE;

		NiPoint3 flatDirection = flat;
		flatDirection.Unitize();
		NiPoint3 up = TGPoint3::GetModelUp();
		NiPoint3 uprightDirection = upright;
		uprightDirection.Unitize();
		NiPoint3 right = TGPoint3::GetModelRight();

		// The tube's section is a triangle: one corner above the point, two below it to either side.
		NiPoint3 flatUp = up * STALK_WIDTH;
		NiPoint3 flatDrop = -up * sin( NI_PI * ( 1.0f / 6.0f ) ) * STALK_WIDTH;
		NiPoint3 flatSide = flatDirection * cos( NI_PI * ( 1.0f / 6.0f ) ) * STALK_WIDTH;
		NiPoint3 uprightUp = uprightDirection * STALK_WIDTH;
		NiPoint3 uprightDrop = -uprightDirection * sin( NI_PI * ( 1.0f / 6.0f ) ) * STALK_WIDTH;
		NiPoint3 uprightSide = cos( NI_PI * ( 1.0f / 6.0f ) ) * right * STALK_WIDTH;

		ringVertices[i * 3] = flat + flatUp;
		ringVertices[i * 3 + 1] = flat + flatDrop + flatSide;
		ringVertices[i * 3 + 2] = flat + flatDrop - flatSide;

		ring2Vertices[i * 3] = upright + uprightUp;
		ring2Vertices[i * 3 + 1] = upright + uprightDrop + uprightSide;
		ring2Vertices[i * 3 + 2] = upright + uprightDrop - uprightSide;

		// The ticks reach further in at every second, fourth and eighth segment.
		float tick = 0.1f;
		if ( i % 8 == 0 ) {
			tick = 0.5f;
		} else if ( i % 4 == 0 ) {
			tick = 0.3f;
		} else if ( i % 2 == 0 ) {
			tick = 0.175f;
		}
		NiMatrix3 turn;
		turn.MakeRotation( angle, TGPoint3::GetModelUp() );
		NiPoint3 across = turn * TGPoint3::GetModelRight();
		tickVertices[i * 4] = flat * ( 1.0f - tick ) - flatDirection;
		tickVertices[i * 4 + 1] = flat + flatUp;
		tickVertices[i * 4 + 2] = flat + flatDrop - flatSide + across * STALK_WIDTH;
		tickVertices[i * 4 + 3] = flat + flatDrop - flatSide - across * STALK_WIDTH;
		discVertices[i + 1] = flat;

		// The colours brighten with the cosine of the segment.
		float shade = ( (float)cos( i * TWO_PI * RING_STEP ) + 1.0f ) * 0.5f;
		NiColorA color( shade, shade, 1.0f, 1.0f );
		ringColors[i * 3] = color;
		ringColors[i * 3 + 1] = color;
		ringColors[i * 3 + 2] = color;
		ring2Colors[i * 3] = color;
		ring2Colors[i * 3 + 1] = color;
		ring2Colors[i * 3 + 2] = color;
		tickColors[i * 4] = NiColorA( 0.5f, 0.5f, 0.5f, 1.0f );
		tickColors[i * 4 + 1] = color;
		tickColors[i * 4 + 2] = color;
		tickColors[i * 4 + 3] = color;
		ringColors[96 + i * 3] = color;
		ringColors[96 + i * 3 + 1] = color;
		ringColors[96 + i * 3 + 2] = color;
		ring2Colors[96 + i * 3] = color;
		ring2Colors[96 + i * 3 + 1] = color;
		ring2Colors[96 + i * 3 + 2] = color;
		tickColors[128 + i * 4] = NiColorA( 0.5f, 0.5f, 0.5f, 1.0f );
		tickColors[128 + i * 4 + 1] = color;
		tickColors[128 + i * 4 + 2] = color;
		tickColors[128 + i * 4 + 3] = color;
		discColors[i + 1] = NiColorA( 0.375f, 0.375f, 0.375f, 0.5f );
		ringTextures[i * 3].x = 0.0f;
		ringTextures[i * 3].y = 0.0f;
		ringTextures[i * 3 + 1].x = 0.0f;
		ringTextures[i * 3 + 1].y = 0.0f;
		ringTextures[i * 3 + 2].x = 0.0f;
		ringTextures[i * 3 + 2].y = 0.0f;
		ring2Textures[i * 3].x = 0.0f;
		ring2Textures[i * 3].y = 0.0f;
		ring2Textures[i * 3 + 1].x = 0.0f;
		ring2Textures[i * 3 + 1].y = 0.0f;
		ring2Textures[i * 3 + 2].x = 0.0f;
		ring2Textures[i * 3 + 2].y = 0.0f;
		tickTextures[i * 4] = NiPoint2::ZERO;
		tickTextures[i * 4 + 1] = NiPoint2::ZERO;
		tickTextures[i * 4 + 2] = NiPoint2::ZERO;
		tickTextures[i * 4 + 3] = NiPoint2::ZERO;
		discTextures[i + 1] = NiPoint2::ZERO;

		// Each segment of a ring is joined to the next one's corners: this
		// segment's are i * 3 to i * 3 + 2, the next one's the three after (mod 96).
		ringTriangles[i * 18] = ( i * 3 + 3 ) % 96;
		ringTriangles[i * 18 + 1] = ( i * 3 + 4 ) % 96;
		ringTriangles[i * 18 + 2] = ( i * 3 ) % 96;
		ringTriangles[i * 18 + 3] = ( i * 3 + 4 ) % 96;
		ringTriangles[i * 18 + 4] = ( i * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 5] = ( i * 3 ) % 96;
		ringTriangles[i * 18 + 6] = ( i * 3 + 4 ) % 96;
		ringTriangles[i * 18 + 7] = ( i * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 8] = ( i * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 9] = ( i * 3 + 4 ) % 96;
		ringTriangles[i * 18 + 10] = ( i * 3 + 5 ) % 96;
		ringTriangles[i * 18 + 11] = ( i * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 12] = ( i * 3 + 5 ) % 96;
		ringTriangles[i * 18 + 13] = ( i * 3 + 3 ) % 96;
		ringTriangles[i * 18 + 14] = ( i * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 15] = ( i * 3 + 3 ) % 96;
		ringTriangles[i * 18 + 16] = ( i * 3 ) % 96;
		ringTriangles[i * 18 + 17] = ( i * 3 + 2 ) % 96;
		for ( int k = 0; k < 18; k++ ) {
			ring2Triangles[i * 18 + k] = ringTriangles[i * 18 + k];
		}

		unsigned short corner = i * 4;
		unsigned short *tickTriangle = tickTriangles + i * 9;
		tickTriangle[0] = corner;
		tickTriangle[1] = corner + 2;
		tickTriangle[2] = corner + 1;
		tickTriangle[3] = corner;
		tickTriangle[4] = corner + 3;
		tickTriangle[5] = corner + 2;
		tickTriangle[6] = corner;
		tickTriangle[7] = corner + 1;
		tickTriangle[8] = corner + 3;

		// The disc is a fan, drawn from both sides.
		unsigned short nextEdge = ( i + 1 ) % 32 + 1;
		unsigned short *fan = discTriangles + i * 6;
		fan[0] = 0;
		fan[1] = nextEdge;
		fan[2] = i + 1;
		fan[3] = 0;
		fan[4] = i + 1;
		fan[5] = nextEdge;
	}

	NiTriShape *ring = new NiTriShape( 96, ringVertices, NULL, ringColors, ringTextures, 192, ringTriangles );
	NiTriShape *ring2 = new NiTriShape( 96, ring2Vertices, NULL, ring2Colors, ring2Textures, 192, ring2Triangles );
	NiTriShape *ticks = new NiTriShape( 128, tickVertices, NULL, tickColors, tickTextures, 96, tickTriangles );
	NiTriShape *disc = new NiTriShape( 33, discVertices, NULL, discColors, discTextures, 64, discTriangles );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	disc->AttachProperty( zBuffer );
	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	disc->AttachProperty( alpha );

	orientationRings = new NiNode;
	orientationRings->AttachChild( ring, false );
	orientationRings->AttachChild( ring2, false );
	orientationRings->AttachChild( ticks, false );
	orientationRings->AttachChild( disc, false );
	ApplyMapProperties( orientationRings );
	orientationRings->UpdateProperties();
	orientationRings->Update( 0.0f );
	player->GetNode()->AttachChild( orientationRings, false );
}

/*
================
MapWindow::ApplyMapProperties

White-textured, depth-tested meshes whose vertex colours are shown as they
are.
================
*/
// FUNCTION: STBC 0x00500990
void MapWindow::ApplyMapProperties( NiAVObject *object ) {
	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	object->AttachProperty( vertexColor );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( true );
	object->AttachProperty( zBuffer );

	NiTextureProperty *texture = new NiTextureProperty;
	texture->SetImage( g_kImageManager.GetImage( "data/Textures/White.tga", true, true ) );
	object->AttachProperty( texture );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	object->AttachProperty( textureMode );
}

/*
================
MapWindow::UpdateStalks

Builds a stalk for each of the ships that the player can target and that
stands within STALK_RANGE of the player's plane projection, and hangs the
line graphic they make under the set's scene. Nothing to show drops the
old graphic. The player is taken as an object: it is cast to a ship to ask
which objects it can target.
================
*/
// FUNCTION: STBC 0x00500ba0 ?UpdateStalks@MapWindow@@QAEXPAVObjectClass@@0HPAPAV2@@Z
void MapWindow::UpdateStalks( ObjectClass *player, ObjectClass *target, int count, ObjectClass **ships ) {
	// BUG: the player's set is read before the player is tested for NULL
	SetClass *set = player->GetContainingSet();
	if ( player == NULL || count < 1 || set == NULL ) {
		RemoveStalks();
		return;
	}
	if ( stalkLines ) {
		RemoveStalks();
	}

	NiTList<MapStalk *> stalks( 2 );
	ShipClass *playerShip = ShipClass::Cast( player );
	for ( int i = 0; i < count; i++ ) {
		ObjectClass *object = ships[i];
		if ( object != player && ( !playerShip || playerShip->CanTargetObject( object ) ) ) {
			NiPoint3 position = object->GetWorldLocation();
			float height = ( position - player->GetWorldLocation() ).Dot( player->GetWorldUp() );
			NiPoint3 base = position - height * player->GetWorldUp();
			NiPoint3 flat = base - player->GetWorldLocation();
			float distanceSquared = flat.x * flat.x + flat.y * flat.y + flat.z * flat.z;
			if ( distanceSquared <= STALK_RANGE * STALK_RANGE ) {
				NiColorA color = *object->GetAffiliationColor();
				NiColorA tipColor = color;
				float baseWidth = STALK_WIDTH * 0.75f;
				float tipWidth = STALK_WIDTH * 0.75f;
				stalks.AddTail( new MapStalk( base, position, tipColor, color, baseWidth, tipWidth ) );
			}
		}
	}

	stalkLines = CreateStalkLines( &stalks );
	if ( stalkLines ) {
		stalkLines->UpdateProperties();
		stalkLines->Update( 0.0f );
		set->GetSceneRoot()->AttachChild( stalkLines, false );
	}
}

/*
================
MapWindow::CreateStalkLines

One line segment for each stalk, from its base to its tip, the vertex
colours of its two ends in white-textured, unlit, depth-tested lines.
The list is emptied.
================
*/
// FUNCTION: STBC 0x00500f50 ?CreateStalkLines@MapWindow@@SAPAVNiLines@@PAV?$NiTList@PAUMapStalk@@@@@Z
// PARKED: frame slots: the demo's copy of this code (stbcdemo 0x500BF0, same 1036 bytes) differs from retail only in two locals' frame slots and one register pick, so retail's slot order flips between builds; still open besides: with the loop as a for (own +5) the call counts are retail's, but retail expands the alpha AttachProperty's NiPointer and calls the texture one's (c2trace [22.1]/[24.1]: own +2..+4 more), and the vertex-flag stores walk a pointer one ahead
NiLines *MapWindow::CreateStalkLines( NiTList<MapStalk *> *stalks ) {
	int count = stalks->GetSize();
	if ( count == 0 ) {
		return NULL;
	}
	int vertexCount = count * 2;
	NiPoint3 *vertices = new NiPoint3[vertexCount];
	NiColorA *colors = new NiColorA[vertexCount];
	NiPoint2 *textures = new NiPoint2[vertexCount];
	bool *flags = new bool[vertexCount];
	for ( int vertex = 0; stalks->GetSize() != 0; vertex += 2 ) {
		// BUG: the stalk is never freed.
		MapStalk *stalk = stalks->RemoveHead();
		vertices[vertex] = stalk->base;
		vertices[vertex + 1] = stalk->tip;
		colors[vertex] = stalk->baseColor;
		colors[vertex + 1] = stalk->tipColor;
		flags[vertex] = true;
		flags[vertex + 1] = false;
	}

	NiLines *lines = new NiLines( vertexCount, vertices, colors, textures, flags );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	lines->AttachProperty( vertexColor );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( true );
	lines->AttachProperty( zBuffer );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( false );
	alpha->SetNoSorter( true );
	lines->AttachProperty( alpha );

	NiTextureProperty *texture = new NiTextureProperty;
	texture->SetImage( g_kImageManager.GetImage( "data/Textures/White.tga", true, true ) );
	lines->AttachProperty( texture );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	lines->AttachProperty( textureMode );
	return lines;
}

/*
================
MapWindow::RemoveStalks
================
*/
// FUNCTION: STBC 0x00501380
void MapWindow::RemoveStalks( void ) {
	if ( stalkLines != NULL ) {
		NiNode *parent = stalkLines->GetParent();
		if ( parent != NULL ) {
			parent->DetachChild( stalkLines );
		}
		stalkLines = NULL;
	}
}

/*
================
MapWindow::GroupChangeHandler

When one of the mission's affiliation groups changes, the reticles take the
colours of their ships again.
================
*/
// FUNCTION: STBC 0x005013f0 ?GroupChangeHandler@MapWindow@@QAEXPAVTGEvent@@@Z
// PARKED: 93.9, complete; scheduling: retail stores the NULL of the second and third group pointer after pushing their arguments and saves this after the player set test; declaration forms of the three pointers change nothing
void MapWindow::GroupChangeHandler( TGEvent *event ) {
	Game *game = Game::GetCurrentGame();
	if ( game != NULL ) {
		SetClass *playerSet = game->GetPlayerSet();
		if ( playerSet != NULL ) {
			Mission *mission = game->GetCurrentEpisode()->GetCurrentMission();
			void *friendlyGroup = NULL;
			PyEmbed::GetTypedObjectPointer( mission->GetFriendlyGroup(), &friendlyGroup, "ObjectGroup" );
			void *enemyGroup = NULL;
			PyEmbed::GetTypedObjectPointer( mission->GetEnemyGroup(), &enemyGroup, "ObjectGroup" );
			void *neutralGroup = NULL;
			PyEmbed::GetTypedObjectPointer( mission->GetNeutralGroup(), &neutralGroup, "ObjectGroup" );
			if ( event->GetDestination() == friendlyGroup || event->GetDestination() == enemyGroup || event->GetDestination() == neutralGroup ) {
				ReticleManagerWindow *manager = ReticleManagerWindow::GetReticleManagerWindow();
				// BUG: the walk asks each reticle for its next sibling instead of the manager
				for ( ReticleWindow *reticle = static_cast<ReticleWindow *>( manager->GetFirstChild() ); reticle != NULL; reticle = static_cast<ReticleWindow *>( reticle->GetNextChild( reticle ) ) ) {
					ShipClass *ship = ShipClass::GetObjectByID( playerSet, reticle->GetTargetID() );
					if ( ship != NULL ) {
						NiColorA color = *ship->GetAffiliationColor();
						reticle->SetColor( &color );
					}
				}
			}
		}
	}
	CallNextHandler( event );
}

/*
================
MapWindow::AddShipHandler

A ship the player sees gets a reticle while the map is up.
================
*/
// FUNCTION: STBC 0x00501510
void MapWindow::AddShipHandler( TGEvent *event ) {
	if ( !IsWindowActive() ) {
		CallNextHandler( event );
		return;
	}
	ObjectClass *ship = (ObjectClass *)event->GetDestination();
	if ( !ship->IsTypeOf( CT_SHIP ) ) {
		return;
	}
	ShipClass *player = Game::GetCurrentPlayer();
	if ( player == NULL || player->GetSensorSubsystem() == NULL ) {
		return;
	}
	if ( ship == player || ( player->GetContainingSet() != NULL && player->GetSensorSubsystem()->IsObjectVisible( ship ) == true && ship->IsTargetable() == true ) ) {
		AddReticle( ship );
	}
}

/*
================
MapWindow::NavPointChanged

A nav point of the player's set gets a reticle while it is shown and loses
it otherwise.
================
*/
// FUNCTION: STBC 0x00501590
void MapWindow::NavPointChanged( TGEvent *event ) {
	if ( !IsWindowActive() ) {
		CallNextHandler( event );
		return;
	}
	PlacementObject *placement = (PlacementObject *)event->GetDestination();
	Game *game = Game::GetCurrentGame();
	if ( game == NULL ) {
		return;
	}
	SetClass *set = game->GetPlayerSet();
	if ( set == NULL || PlacementObject::GetObjectByID( set, placement->GetObjID() ) != placement ) {
		return;
	}
	if ( placement->IsNavPoint() ) {
		AddReticle( placement );
	} else {
		ReticleManagerWindow::GetReticleManagerWindow()->RemoveReticles( placement->GetObjID() );
	}
}

/*
================
MapWindow::PeriodicUpdateHandler

Once a second while the map is up: a reticle whose ship the player's sensors
lost goes away, a ship they gained gets one, and the map is laid out again.
================
*/
// FUNCTION: STBC 0x00501610 ?PeriodicUpdateHandler@MapWindow@@QAEXPAVTGEvent@@@Z
// DRAFT: register: retail keeps a zero in esi for the NULL tests (re-zeroed at the reticle loop top, pushed as GetObjectByID's NULL), the loop count in ebp and player in ebx; this, sensors and the count list slots swapped
void MapWindow::PeriodicUpdateHandler( TGEvent *event ) {
	if ( !IsWindowActive() ) {
		CallNextHandler( event );
		return;
	}
	ReticleManagerWindow *manager = ReticleManagerWindow::GetReticleManagerWindow();
	TGUIObject *reticle = manager->GetFirstChild();
	NiTList<ShipClass *> reticleShips( 2 );
	ShipClass *player = Game::GetCurrentPlayer();
	if ( player == NULL ) {
		return;
	}
	SetClass *set = player->GetContainingSet();
	SensorSubsystem *sensors = player->GetSensorSubsystem();
	if ( sensors == NULL ) {
		return;
	}
	for ( ; reticle != NULL; reticle = manager->GetNextChild( reticle ) ) {
		ShipClass *ship = ShipClass::Cast( ObjectClass::GetObjectByID( NULL, ( (ReticleWindow *)reticle )->GetTargetID() ) );
		if ( ship != NULL ) {
			reticleShips.AddTail( ship );
			if ( ship != player && ( !sensors->IsObjectVisible( ship ) || !ship->IsTargetable() ) ) {
				manager->RemoveReticles( ship->GetObjID() );
			}
		}
	}

	int count;
	ShipClass **ships = ShipClass::GetClassObjects( set, &count );
	for ( int i = 0; i < count; i++ ) {
		ShipClass *ship = ships[i];
		if ( reticleShips.FindPos( ship ) == NULL ) {
			if ( ship == player ) {
				AddReticle( ship );
			} else if ( sensors->IsObjectVisible( ship ) == true && ships[i]->IsTargetable() == true && ships[i] != player->GetTarget() ) {
				AddReticle( ships[i] );
			}
		}
	}
	Layout();
	CallNextHandler( event );
}

/*
================
MapWindow::TargetChangedHandler

The player's new target gets a reticle, and the old one's goes.
================
*/
// FUNCTION: STBC 0x005018f0
void MapWindow::TargetChangedHandler( TGEvent *event ) {
	if ( !IsWindowActive() ) {
		CallNextHandler( event );
		return;
	}
	ShipClass *player = Game::GetCurrentPlayer();
	if ( player == NULL || event->GetDestination() != player || !event->IsTypeOf( CT_TG_OBJ_PTR_EVENT ) ) {
		return;
	}
	ObjectClass *target = player->GetTarget();
	ObjectClass *oldTarget = (ObjectClass *)( (TGObjPtrEvent *)event )->GetObjPtr();
	if ( oldTarget == target ) {
		return;
	}
	if ( oldTarget != NULL ) {
		AddReticle( oldTarget );
	}
	if ( target != NULL && ReticleManagerWindow::GetReticleManagerWindow() != NULL ) {
		ReticleManagerWindow::GetReticleManagerWindow()->RemoveReticles( target->GetObjID() );
	}
}

/*
================
MapWindow::Serialize
================
*/
// FUNCTION: STBC 0x005019a0
bool MapWindow::Serialize( TGStream *stream ) {
	if ( !MainWindow::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( periodicUpdateTimerID );
	stream->WriteFloat( lastUpdateTime );
	stream->WriteFloat( interferenceIconTime );
	return true;
}

/*
================
MapWindow::UnSerialize

The graphics are rebuilt rather than loaded.
================
*/
// FUNCTION: STBC 0x005019f0
bool MapWindow::UnSerialize( TGStream *stream ) {
	if ( !MainWindow::UnSerialize( stream ) ) {
		return false;
	}
	orientationRings = NULL;
	stalkLines = NULL;
	unknown60 = NULL;
	periodicUpdateTimerID = stream->ReadID();
	lastUpdateTime = stream->ReadFloat();
	interferenceIconTime = stream->ReadFloat();
	return true;
}

// DATA: STBC 0x0088e5e4
const float MapWindow::TWO_PI = 6.2831855f;

// DATA: STBC 0x0088e5ec
const float MapWindow::STALK_RANGE = 250.0f;

// DATA: STBC 0x0088e5f0
const float MapWindow::STALK_WIDTH = 1.25f;

// DATA: STBC 0x0088e5f8
const float MapWindow::RING_STEP = 0.03125f;
