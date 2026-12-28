/*
===============================================================================

	MapWindow.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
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

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00502220 _$E592
// FUNCTION: STBC 0x00502240 _$E591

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
// FUNCTION: STBC 0x004fe380 _$E68
// FUNCTION: STBC 0x004fe390 _$E67
// FUNCTION: STBC 0x004fe3a0 _$E72
// FUNCTION: STBC 0x004fe3b0 _$E71
// FUNCTION: STBC 0x004fe3c0 _$E76
// FUNCTION: STBC 0x004fe3d0 _$E75
// FUNCTION: STBC 0x004fe3e0 _$E80
// FUNCTION: STBC 0x004fe3f0 _$E79
// FUNCTION: STBC 0x004fe400 _$E84
// FUNCTION: STBC 0x004fe410 _$E83
// FUNCTION: STBC 0x004fe420 _$E88
// FUNCTION: STBC 0x004fe430 _$E87
// FUNCTION: STBC 0x004fe440 _$E110
// FUNCTION: STBC 0x004fe450 _$E109
// FUNCTION: STBC 0x004fe460 _$E117
// FUNCTION: STBC 0x004fe470 _$E116
// FUNCTION: STBC 0x004fe480 _$E130
// FUNCTION: STBC 0x004fe490 _$E129
// FUNCTION: STBC 0x004fe4a0 _$E135
// FUNCTION: STBC 0x004fe4b0 _$E134
// FUNCTION: STBC 0x004fe4c0 _$E142
// FUNCTION: STBC 0x004fe4d0 _$E141
// FUNCTION: STBC 0x004fe8b0 _$E146
// FUNCTION: STBC 0x004fe8c0 _$E145
// FUNCTION: STBC 0x004fede0 _$E150
// FUNCTION: STBC 0x004fedf0 _$E149
// FUNCTION: STBC 0x005008f0 _$E157
// FUNCTION: STBC 0x00500900 _$E156
// FUNCTION: STBC 0x00500910 _$E167
// FUNCTION: STBC 0x00500920 _$E166
// FUNCTION: STBC 0x00500930 _$E171
// FUNCTION: STBC 0x00500940 _$E170
// FUNCTION: STBC 0x00500950 _$E176
// FUNCTION: STBC 0x00500960 _$E175
// FUNCTION: STBC 0x00500b80 _$E188
// FUNCTION: STBC 0x00500b90 _$E187
// FUNCTION: STBC 0x00501360 _$E192
// FUNCTION: STBC 0x00501370 _$E191
// FUNCTION: STBC 0x005018b0 _$E196
// FUNCTION: STBC 0x005018c0 _$E195
// FUNCTION: STBC 0x005018d0 _$E203
// FUNCTION: STBC 0x005018e0 _$E202
// FUNCTION: STBC 0x00501980 _$E207
// FUNCTION: STBC 0x00501990 _$E206
// FUNCTION: STBC 0x00501aa0 _$E213
// FUNCTION: STBC 0x00501ab0 _$E212
// FUNCTION: STBC 0x00501ac0 _$E217
// FUNCTION: STBC 0x00501ad0 _$E216
// FUNCTION: STBC 0x00501ae0 _$E221
// FUNCTION: STBC 0x00501af0 _$E220
// FUNCTION: STBC 0x00501b00 _$E225
// FUNCTION: STBC 0x00501b10 _$E224
// FUNCTION: STBC 0x00501b20 _$E229
// FUNCTION: STBC 0x00501b30 _$E228
// FUNCTION: STBC 0x00501b40 _$E233
// FUNCTION: STBC 0x00501b50 _$E232
// FUNCTION: STBC 0x00501b60 _$E237
// FUNCTION: STBC 0x00501b70 _$E236
// FUNCTION: STBC 0x00501b80 _$E241
// FUNCTION: STBC 0x00501b90 _$E240
// FUNCTION: STBC 0x00501ba0 _$E245
// FUNCTION: STBC 0x00501bb0 _$E244
// FUNCTION: STBC 0x00501bc0 _$E249
// FUNCTION: STBC 0x00501bd0 _$E248
// FUNCTION: STBC 0x00501be0 _$E253
// FUNCTION: STBC 0x00501bf0 _$E252
// FUNCTION: STBC 0x00501c00 _$E258
// FUNCTION: STBC 0x00501c10 _$E257
// FUNCTION: STBC 0x00501c20 _$E262
// FUNCTION: STBC 0x00501c30 _$E261
// FUNCTION: STBC 0x00501c40 _$E267
// FUNCTION: STBC 0x00501c50 _$E266
// FUNCTION: STBC 0x00501c60 _$E271
// FUNCTION: STBC 0x00501c70 _$E270
// FUNCTION: STBC 0x00501c80 _$E275
// FUNCTION: STBC 0x00501c90 _$E274
// FUNCTION: STBC 0x00501ca0 _$E279
// FUNCTION: STBC 0x00501cb0 _$E278
// FUNCTION: STBC 0x00501cc0 _$E283
// FUNCTION: STBC 0x00501cd0 _$E282
// FUNCTION: STBC 0x00501ce0 _$E288
// FUNCTION: STBC 0x00501cf0 _$E287
// FUNCTION: STBC 0x00501d00 _$E292
// FUNCTION: STBC 0x00501d10 _$E291
// FUNCTION: STBC 0x00501d20 _$E296
// FUNCTION: STBC 0x00501d30 _$E295
// FUNCTION: STBC 0x00501d40 _$E300
// FUNCTION: STBC 0x00501d50 _$E299
// FUNCTION: STBC 0x00501d60 _$E306
// FUNCTION: STBC 0x00501d70 _$E305
// FUNCTION: STBC 0x00501d80 _$E311
// FUNCTION: STBC 0x00501d90 _$E310
// FUNCTION: STBC 0x00501da0 _$E316
// FUNCTION: STBC 0x00501db0 _$E315
// FUNCTION: STBC 0x00501dc0 _$E320
// FUNCTION: STBC 0x00501dd0 _$E319
// FUNCTION: STBC 0x00501de0 _$E325
// FUNCTION: STBC 0x00501df0 _$E324
// FUNCTION: STBC 0x00501e00 _$E329
// FUNCTION: STBC 0x00501e10 _$E328
// FUNCTION: STBC 0x00501e20 _$E333
// FUNCTION: STBC 0x00501e30 _$E332
// FUNCTION: STBC 0x00501e40 _$E338
// FUNCTION: STBC 0x00501e50 _$E337
// FUNCTION: STBC 0x00501e60 _$E342
// FUNCTION: STBC 0x00501e70 _$E341
// FUNCTION: STBC 0x00501e80 _$E347
// FUNCTION: STBC 0x00501e90 _$E346
// FUNCTION: STBC 0x00501ea0 _$E351
// FUNCTION: STBC 0x00501eb0 _$E350
// FUNCTION: STBC 0x00501ec0 _$E355
// FUNCTION: STBC 0x00501ed0 _$E354
// FUNCTION: STBC 0x00501ee0 _$E360
// FUNCTION: STBC 0x00501ef0 _$E359
// FUNCTION: STBC 0x00501f00 _$E365
// FUNCTION: STBC 0x00501f10 _$E364
// FUNCTION: STBC 0x00501f20 _$E369
// FUNCTION: STBC 0x00501f30 _$E368
// FUNCTION: STBC 0x00501f40 _$E373
// FUNCTION: STBC 0x00501f50 _$E372
// FUNCTION: STBC 0x00501f60 _$E377
// FUNCTION: STBC 0x00501f70 _$E376
// FUNCTION: STBC 0x00501f80 _$E381
// FUNCTION: STBC 0x00501f90 _$E380
// FUNCTION: STBC 0x00501fa0 _$E385
// FUNCTION: STBC 0x00501fb0 _$E384
// FUNCTION: STBC 0x00501fc0 _$E389
// FUNCTION: STBC 0x00501fd0 _$E388
// FUNCTION: STBC 0x00501fe0 _$E393
// FUNCTION: STBC 0x00501ff0 _$E392
// FUNCTION: STBC 0x00502000 _$E397
// FUNCTION: STBC 0x00502010 _$E396
// FUNCTION: STBC 0x00502020 _$E402
// FUNCTION: STBC 0x00502030 _$E401
// FUNCTION: STBC 0x00502040 _$E406
// FUNCTION: STBC 0x00502050 _$E405
// FUNCTION: STBC 0x00502060 _$E411
// FUNCTION: STBC 0x00502070 _$E410
// FUNCTION: STBC 0x00502080 _$E416
// FUNCTION: STBC 0x00502090 _$E415
// FUNCTION: STBC 0x00502280 _$E420
// FUNCTION: STBC 0x00502290 _$E419
// FUNCTION: STBC 0x005022a0 _$E425
// FUNCTION: STBC 0x005022b0 _$E424
// FUNCTION: STBC 0x005022c0 _$E429
// FUNCTION: STBC 0x005022d0 _$E428

// The handler table's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004fe4e0 _$E573
// FUNCTION: STBC 0x004fe4f0 _$E569
// FUNCTION: STBC 0x004fe500 _$E572
// FUNCTION: STBC 0x004fe510 _$E570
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
void MapWindow::CreateOrientationRings( ShipClass *player ) {
	// MATCH-PENDING: R17, the rings' two counts are shown only by the inline budget
	int numRingVertices = 96;	// (name invented)
	NiPoint3 *ringVertices = new NiPoint3[numRingVertices];
	NiPoint3 *ring2Vertices = new NiPoint3[numRingVertices];
	NiColorA *ringColors = new NiColorA[numRingVertices * 2];
	NiColorA *ring2Colors = new NiColorA[numRingVertices * 2];
	NiPoint2 *ringTextures = new NiPoint2[numRingVertices];
	NiPoint2 *ring2Textures = new NiPoint2[numRingVertices];
	int numRingTriangles = 192;	// (name invented)
	unsigned short *ringTriangles = new unsigned short[numRingTriangles * 3];
	unsigned short *ring2Triangles = new unsigned short[numRingTriangles * 3];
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
		float angle = i * NI_TWO_PI;
		angle /= 32.0f;

		// The point of each ring: the horizontal one between forward and right, the vertical one between forward and up.
		NiPoint3 flat = ( NiCos( angle ) * TGPoint3::GetModelForward() + TGPoint3::GetModelRight() * NiSin( angle ) ) * STALK_RANGE;
		NiPoint3 upright = ( NiCos( angle ) * TGPoint3::GetModelForward() + TGPoint3::GetModelUp() * NiSin( angle ) ) * STALK_RANGE;

		NiPoint3 flatDirection = flat;
		flatDirection.Unitize();
		NiPoint3 up = TGPoint3::GetModelUp();
		NiPoint3 uprightDirection = upright;
		uprightDirection.Unitize();
		NiPoint3 right = TGPoint3::GetModelRight();

		// The tube's section is a triangle: one corner above the point, two below it to either side.
		NiPoint3 flatUp = up * STALK_WIDTH;
		NiPoint3 flatDrop = -up * sin( NI_PI / 6.0f ) * STALK_WIDTH;
		NiPoint3 flatSide = flatDirection * cos( NI_PI / 6.0f ) * STALK_WIDTH;
		NiPoint3 uprightUp = uprightDirection * STALK_WIDTH;
		NiPoint3 uprightDrop = -uprightDirection * sin( NI_PI / 6.0f ) * STALK_WIDTH;
		NiPoint3 uprightSide = cos( NI_PI / 6.0f ) * right * STALK_WIDTH;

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
		tick = 1.0f - tick;
		tickVertices[i * 4] = flat * tick - flatDirection;
		tickVertices[i * 4 + 1] = flat + flatUp;
		tickVertices[i * 4 + 2] = flat + flatDrop - flatSide + across * STALK_WIDTH;
		tickVertices[i * 4 + 3] = flat + flatDrop - flatSide - across * STALK_WIDTH;
		discVertices[i + 1] = flat;

		// The colours brighten with the cosine of the segment.
		float shade = ( NiCos( i * TWO_PI / 32.0f ) + 1.0f ) * 0.5f;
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
		ringTextures[i * 3] = NiPoint2( 0.0f, 0.0f );
		ringTextures[i * 3 + 1] = NiPoint2( 0.0f, 0.0f );
		ringTextures[i * 3 + 2] = NiPoint2( 0.0f, 0.0f );
		ring2Textures[i * 3] = NiPoint2( 0.0f, 0.0f );
		ring2Textures[i * 3 + 1] = NiPoint2( 0.0f, 0.0f );
		ring2Textures[i * 3 + 2] = NiPoint2( 0.0f, 0.0f );
		tickTextures[i * 4] = NiPoint2::ZERO;
		tickTextures[i * 4 + 1] = NiPoint2::ZERO;
		tickTextures[i * 4 + 2] = NiPoint2::ZERO;
		tickTextures[i * 4 + 3] = NiPoint2::ZERO;
		discTextures[i + 1] = NiPoint2::ZERO;

		// Each segment of a ring is joined to the next one's corners: this
		// segment's are i * 3 to i * 3 + 2, the next one's from ( i + 1 ) * 3 (mod 96).
		ringTriangles[i * 18] = ( ( i + 1 ) * 3 ) % 96;
		ringTriangles[i * 18 + 1] = ( ( i + 1 ) * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 2] = ( i * 3 ) % 96;
		ringTriangles[i * 18 + 3] = ( ( i + 1 ) * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 4] = ( i * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 5] = ( i * 3 ) % 96;
		ringTriangles[i * 18 + 6] = ( ( i + 1 ) * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 7] = ( i * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 8] = ( i * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 9] = ( ( i + 1 ) * 3 + 1 ) % 96;
		ringTriangles[i * 18 + 10] = ( ( i + 1 ) * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 11] = ( i * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 12] = ( ( i + 1 ) * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 13] = ( ( i + 1 ) * 3 ) % 96;
		ringTriangles[i * 18 + 14] = ( i * 3 + 2 ) % 96;
		ringTriangles[i * 18 + 15] = ( ( i + 1 ) * 3 ) % 96;
		ringTriangles[i * 18 + 16] = ( i * 3 ) % 96;
		ringTriangles[i * 18 + 17] = ( i * 3 + 2 ) % 96;
		for ( int k = 0; k < 18; k++ ) {
			ring2Triangles[i * 18 + k] = ringTriangles[i * 18 + k];
		}

		tickTriangles[i * 9] = i * 4;
		tickTriangles[i * 9 + 1] = i * 4 + 2;
		tickTriangles[i * 9 + 2] = i * 4 + 1;
		tickTriangles[i * 9 + 3] = i * 4;
		tickTriangles[i * 9 + 4] = i * 4 + 3;
		tickTriangles[i * 9 + 5] = i * 4 + 2;
		tickTriangles[i * 9 + 6] = i * 4;
		tickTriangles[i * 9 + 7] = i * 4 + 1;
		tickTriangles[i * 9 + 8] = i * 4 + 3;

		// The disc is a fan, drawn from both sides.
		discTriangles[i * 6] = 0;
		discTriangles[i * 6 + 1] = ( i + 1 ) % 32 + 1;
		discTriangles[i * 6 + 2] = i + 1;
		discTriangles[i * 6 + 3] = 0;
		discTriangles[i * 6 + 4] = i + 1;
		discTriangles[i * 6 + 5] = ( i + 1 ) % 32 + 1;
	}

	NiTriShape *ring = new NiTriShape( numRingVertices, ringVertices, NULL, ringColors, ringTextures, numRingTriangles, ringTriangles );
	NiTriShape *ring2 = new NiTriShape( numRingVertices, ring2Vertices, NULL, ring2Colors, ring2Textures, numRingTriangles, ring2Triangles );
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
	if ( !player || count < 1 || !set ) {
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
// PARKED: declaration count: it flips with the declarations the unit sees (NiFrustum's constructors, which the debug engine doesn't have, moved it); source unchanged since it was exact
NiLines *MapWindow::CreateStalkLines( NiTList<MapStalk *> *stalks ) {
	int count = stalks->GetSize();
	if ( count == 0 ) {
		return NULL;
	}
	int vertexCount = count * 2;
	NiPoint3 *vertices = new NiPoint3[vertexCount];
	NiColorA *colors = new NiColorA[vertexCount];
	NiPoint2 *textures = new NiPoint2[vertexCount];
	unsigned char *flags = new unsigned char[vertexCount];
	int i = 0;
	while ( stalks->GetSize() != 0 ) {
		// BUG: the stalk is never freed.
		MapStalk *stalk = stalks->RemoveHead();
		vertices[i * 2] = stalk->base;
		vertices[i * 2 + 1] = stalk->tip;
		colors[i * 2] = stalk->baseColor;
		colors[i * 2 + 1] = stalk->tipColor;
		flags[i * 2] = true;
		flags[i * 2 + 1] = false;
		i++;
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
IsMissionGroup

True when the event is for one of the mission's three object groups: the
friendly, the enemy or the neutral one (invented).
================
*/
static inline bool IsMissionGroup( Mission *mission, TGEvent *event ) {
	void *friendlyGroup = NULL;
	PyEmbed::GetTypedObjectPointer( mission->GetFriendlyGroup(), &friendlyGroup, "ObjectGroup" );
	void *enemyGroup = NULL;
	PyEmbed::GetTypedObjectPointer( mission->GetEnemyGroup(), &enemyGroup, "ObjectGroup" );
	void *neutralGroup = NULL;
	PyEmbed::GetTypedObjectPointer( mission->GetNeutralGroup(), &neutralGroup, "ObjectGroup" );
	return event->GetDestination() == friendlyGroup || event->GetDestination() == enemyGroup || event->GetDestination() == neutralGroup;
}

/*
================
MapWindow::GroupChangeHandler

When one of the mission's affiliation groups changes, the reticles take the
colours of their ships again.
================
*/
// FUNCTION: STBC 0x005013f0 ?GroupChangeHandler@MapWindow@@QAEXPAVTGEvent@@@Z
void MapWindow::GroupChangeHandler( TGEvent *event ) {
	Game *game = Game::GetCurrentGame();
	if ( game != NULL ) {
		SetClass *playerSet = game->GetPlayerSet();
		if ( playerSet != NULL ) {
			Mission *mission = game->GetCurrentEpisode()->GetCurrentMission();
			// MATCH-PENDING: R17, the three groups are compared in the invented helper IsMissionGroup, and the walk ends in its own CallNextHandler and return: only the schedule (the groups' late NULL stores, 0x50144C and 0x501467) and the place of edi's push (0x501401) show them
			if ( IsMissionGroup( mission, event ) ) {
				ReticleManagerWindow *manager = ReticleManagerWindow::GetReticleManagerWindow();
				// BUG: the walk asks each reticle for its next sibling instead of the manager
				for ( ReticleWindow *reticle = static_cast<ReticleWindow *>( manager->GetFirstChild() ); reticle != NULL; reticle = static_cast<ReticleWindow *>( reticle->GetNextChild( reticle ) ) ) {
					ShipClass *ship = ShipClass::GetObjectByID( playerSet, reticle->GetTargetID() );
					if ( ship != NULL ) {
						NiColorA color = *ship->GetAffiliationColor();
						reticle->SetColor( &color );
					}
				}
				CallNextHandler( event );
				return;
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
		if ( reticleShips.FindPos( ships[i] ) == NULL ) {
			if ( ships[i] == player || ( sensors->IsObjectVisible( ships[i] ) == true && ships[i]->IsTargetable() == true && ships[i] != player->GetTarget() ) ) {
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
