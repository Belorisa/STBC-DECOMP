/*
===============================================================================

	PlayerReticleWindow.cpp

	The player's reticle: the named reticle on the player's target, with a
	marker on the targeted subsystem and the lock bars.

===============================================================================
*/

#include "ReticleWindow.h"
#include "BridgeSet.h"
#include "CameraObjectClass.h"
#include "Game.h"
#include "GraphicsModeInfo.h"
#include "NiMath.h"
#include "PhysicsObjectClass.h"
#include "TGSoundManager.h"
#include "TorpedoAmmoType.h"
#include "TorpedoSystem.h"
#include "NiNode.h"
#include "ShipSubsystem.h"
#include "TGIconManager.h"
#include "ReticleManagerWindow.h"
#include "SetManager.h"
#include "ShipClass.h"
#include "TGEventHandlerTable.h"
#include "TGIcon.h"
#include "TGParagraph.h"
#include "TGStream.h"
#include "ViewScreenObject.h"
#include "UtopiaModule.h"
#include "TGLocalizationManager.h"
#include "TGLocalizationDatabase.h"
#include "Planet.h"
#include <stdio.h>
#include "NiDynamicEffect.h"
#include <iostream>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "TGModelUtils.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00511550 _$E40
// FUNCTION: STBC 0x00511560 _$E39
// FUNCTION: STBC 0x00511570 _$E44
// FUNCTION: STBC 0x00511580 _$E43
// FUNCTION: STBC 0x00511590 _$E48
// FUNCTION: STBC 0x005115a0 _$E47
// FUNCTION: STBC 0x005115b0 _$E52
// FUNCTION: STBC 0x005115c0 _$E51
// FUNCTION: STBC 0x005115d0 _$E56
// FUNCTION: STBC 0x005115e0 _$E55
// FUNCTION: STBC 0x005115f0 _$E60
// FUNCTION: STBC 0x00511600 _$E59
// FUNCTION: STBC 0x00511610 _$E82
// FUNCTION: STBC 0x00511620 _$E81
// FUNCTION: STBC 0x00512fc0 _$E89
// FUNCTION: STBC 0x00512fd0 _$E88
// FUNCTION: STBC 0x00512fe0 _$E102
// FUNCTION: STBC 0x00512ff0 _$E101
// FUNCTION: STBC 0x00513000 _$E107
// FUNCTION: STBC 0x00513010 _$E106
// FUNCTION: STBC 0x005134d0 _$E194
// FUNCTION: STBC 0x005134e0 _$E193
// FUNCTION: STBC 0x005134f0 _$E198
// FUNCTION: STBC 0x00513500 _$E197
// FUNCTION: STBC 0x00513510 _$E202
// FUNCTION: STBC 0x00513520 _$E201
// FUNCTION: STBC 0x00513530 _$E209
// FUNCTION: STBC 0x00513540 _$E208
// FUNCTION: STBC 0x00513550 _$E348
// FUNCTION: STBC 0x00513560 _$E347
// FUNCTION: STBC 0x00513570 _$E352
// FUNCTION: STBC 0x00513580 _$E351
// FUNCTION: STBC 0x00513590 _$E112
// FUNCTION: STBC 0x005135a0 _$E111
// FUNCTION: STBC 0x005135b0 _$E279
// FUNCTION: STBC 0x005135c0 _$E278
// FUNCTION: STBC 0x005135d0 _$E283
// FUNCTION: STBC 0x005135e0 _$E282
// FUNCTION: STBC 0x005135f0 _$E287
// FUNCTION: STBC 0x00513600 _$E286
// FUNCTION: STBC 0x00513610 _$E294
// FUNCTION: STBC 0x00513620 _$E293
// FUNCTION: STBC 0x00513630 _$E298
// FUNCTION: STBC 0x00513640 _$E297
// FUNCTION: STBC 0x00513650 _$E304
// FUNCTION: STBC 0x00513660 _$E303
// FUNCTION: STBC 0x00513670 _$E356
// FUNCTION: STBC 0x00513680 _$E355
// FUNCTION: STBC 0x00513690 _$E360
// FUNCTION: STBC 0x005136a0 _$E359
// FUNCTION: STBC 0x005136b0 _$E364
// FUNCTION: STBC 0x005136c0 _$E363
// FUNCTION: STBC 0x005136d0 _$E368
// FUNCTION: STBC 0x005136e0 _$E367
// FUNCTION: STBC 0x005136f0 _$E372
// FUNCTION: STBC 0x00513700 _$E371
// FUNCTION: STBC 0x00513710 _$E376
// FUNCTION: STBC 0x00513720 _$E375
// FUNCTION: STBC 0x00513730 _$E380
// FUNCTION: STBC 0x00513740 _$E379
// FUNCTION: STBC 0x00513750 _$E384
// FUNCTION: STBC 0x00513760 _$E383
// FUNCTION: STBC 0x00513770 _$E388
// FUNCTION: STBC 0x00513780 _$E387
// FUNCTION: STBC 0x00513790 _$E392
// FUNCTION: STBC 0x005137a0 _$E391
// FUNCTION: STBC 0x005137b0 _$E117
// FUNCTION: STBC 0x005137c0 _$E116
// FUNCTION: STBC 0x005137d0 _$E396
// FUNCTION: STBC 0x005137e0 _$E395
// FUNCTION: STBC 0x005137f0 _$E122
// FUNCTION: STBC 0x00513800 _$E121
// FUNCTION: STBC 0x00513810 _$E400
// FUNCTION: STBC 0x00513820 _$E399
// FUNCTION: STBC 0x00513830 _$E404
// FUNCTION: STBC 0x00513840 _$E403
// FUNCTION: STBC 0x00513850 _$E408
// FUNCTION: STBC 0x00513860 _$E407
// FUNCTION: STBC 0x00513870 _$E412
// FUNCTION: STBC 0x00513880 _$E411
// FUNCTION: STBC 0x00513890 _$E131
// FUNCTION: STBC 0x005138a0 _$E130
// FUNCTION: STBC 0x005138b0 _$E416
// FUNCTION: STBC 0x005138c0 _$E415
// FUNCTION: STBC 0x005138d0 _$E420
// FUNCTION: STBC 0x005138e0 _$E419
// FUNCTION: STBC 0x005138f0 _$E424
// FUNCTION: STBC 0x00513900 _$E423
// FUNCTION: STBC 0x00513910 _$E137
// FUNCTION: STBC 0x00513920 _$E136
// FUNCTION: STBC 0x00513930 _$E142
// FUNCTION: STBC 0x00513940 _$E141
// FUNCTION: STBC 0x00513950 _$E152
// FUNCTION: STBC 0x00513960 _$E151
// FUNCTION: STBC 0x00513970 _$E428
// FUNCTION: STBC 0x00513980 _$E427
// FUNCTION: STBC 0x00513990 _$E157
// FUNCTION: STBC 0x005139a0 _$E156
// FUNCTION: STBC 0x005139b0 _$E432
// FUNCTION: STBC 0x005139c0 _$E431
// FUNCTION: STBC 0x005139d0 _$E436
// FUNCTION: STBC 0x005139e0 _$E435
// FUNCTION: STBC 0x005139f0 _$E162
// FUNCTION: STBC 0x00513a00 _$E161
// FUNCTION: STBC 0x00513a10 _$E440
// FUNCTION: STBC 0x00513a20 _$E439
// FUNCTION: STBC 0x00513a30 _$E147
// FUNCTION: STBC 0x00513a40 _$E146
// FUNCTION: STBC 0x00513a50 _$E444
// FUNCTION: STBC 0x00513a60 _$E443
// FUNCTION: STBC 0x00513a70 _$E448
// FUNCTION: STBC 0x00513a80 _$E447
// FUNCTION: STBC 0x00513a90 _$E167
// FUNCTION: STBC 0x00513aa0 _$E166
// FUNCTION: STBC 0x00513ab0 _$E172
// FUNCTION: STBC 0x00513ac0 _$E171
// FUNCTION: STBC 0x00513ad0 _$E452
// FUNCTION: STBC 0x00513ae0 _$E451
// FUNCTION: STBC 0x00513af0 _$E456
// FUNCTION: STBC 0x00513b00 _$E455
// FUNCTION: STBC 0x00513b10 _$E460
// FUNCTION: STBC 0x00513b20 _$E459
// FUNCTION: STBC 0x00513b30 _$E464
// FUNCTION: STBC 0x00513b40 _$E463
// FUNCTION: STBC 0x00513b50 _$E468
// FUNCTION: STBC 0x00513b60 _$E467
// FUNCTION: STBC 0x00513b70 _$E472
// FUNCTION: STBC 0x00513b80 _$E471
// FUNCTION: STBC 0x00513b90 _$E476
// FUNCTION: STBC 0x00513ba0 _$E475
// FUNCTION: STBC 0x00513bb0 _$E480
// FUNCTION: STBC 0x00513bc0 _$E479
// FUNCTION: STBC 0x00513bd0 _$E177
// FUNCTION: STBC 0x00513be0 _$E176
// FUNCTION: STBC 0x00513bf0 _$E484
// FUNCTION: STBC 0x00513c00 _$E483
// FUNCTION: STBC 0x00513c10 _$E182
// FUNCTION: STBC 0x00513c20 _$E181
// FUNCTION: STBC 0x00513c30 _$E187
// FUNCTION: STBC 0x00513c40 _$E186
// FUNCTION: STBC 0x00513cb0 _$E488
// FUNCTION: STBC 0x00513cc0 _$E487
// FUNCTION: STBC 0x00513cd0 _$E493
// FUNCTION: STBC 0x00513ce0 _$E492
// FUNCTION: STBC 0x00513cf0 _$E497
// FUNCTION: STBC 0x00513d00 _$E496

// The unit's own copies of the angles, beside the class's vtable.
// DATA: STBC 0x0088f358
static const float PI = 3.14159265f;
// DATA: STBC 0x0088f35c
static const float QUARTER_PI = 0.785398163f;

// The lock shows within this many seconds of torpedo flight (invented
// name).
#define TORPEDO_LOCK_SECONDS	60.0f
// LayOutLockBars's value for no lock (invented name).
#define NO_LOCK					101.0f

// The LCARS group's icons (invented names, as in NamedReticleWindow).
#define RETICLE_BAR_ICON		200
#define RETICLE_FRAME_ICON		0x78

// The locale's ctype id initialiser and its exit-time destructor (<string>).
// FUNCTION: STBC 0x00513c50 _$E513
// FUNCTION: STBC 0x00513c70 _$E512

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005114d0 _$E332
// FUNCTION: STBC 0x005114e0 _$E329
// FUNCTION: STBC 0x005114f0 _$E331
// FUNCTION: STBC 0x00511500 _$E330
// FUNCTION: STBC 0x00511510 _$E338
// FUNCTION: STBC 0x00511520 _$E335
// FUNCTION: STBC 0x00511530 _$E337
// FUNCTION: STBC 0x00511540 _$E336

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00511630 _$E503
// FUNCTION: STBC 0x00511640 _$E499
// FUNCTION: STBC 0x00511650 _$E502
// FUNCTION: STBC 0x00511660 _$E500
// DATA: STBC 0x00987b18
TGEventHandlerTable PlayerReticleWindow::classHandlers;

/*
================
PlayerReticleWindow::PlayerReticleWindow

A pane in front of the named reticle holds the distance text, the frame
and the bars' pane. The bars' pane holds six green bars, the four lock
brackets (icons 5 to 8 of "ReticleTextures"), fourteen faint white bars
and eight frames; the subsystem marker goes in front of everything.
================
*/
// FUNCTION: STBC 0x00511680
// PARKED: inline budget: retail expands the first eight pool allocations and calls TGPoolManager::AllocateObject (0x40F030) for the rest, assigns the last colour through 0x494C10 and calls PrependChild's copy 0x513C80; that needs the budget left at the 8th allocation in [1050, 1053) (ours 1550), which no pool or pane header change gives without losing matches (docs/levers/inline.md, "The pooled operator new is two-level")
PlayerReticleWindow::PlayerReticleWindow( void ) {
	frontPane = new TGPane( 1.0f, 1.0f );
	frontPane->AddChild( new TGParagraph( "", 1.0f, NULL, "", 0.0f, TGPF_READ_ONLY ) );

	char *lcarsGroup = GraphicsModeInfo::GetCurrentMode()->GetLcarsString();
	frameIcon = new TGIcon( lcarsGroup, RETICLE_FRAME_ICON );
	frontPane->AddChild( frameIcon );
	TGPane *bars = new TGPane( 1.0f, 1.0f );
	barPane = bars;
	frontPane->AddChild( bars, 0.0f, 0.0f, false );

	NiColorA color( 0.0f, 1.0f, 0.3f, 0.75f );
	bars->AddChild( new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->AddChild( new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->AddChild( new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->AddChild( new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->AddChild( new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->AddChild( new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );

	TGIcon *left = new TGIcon( "ReticleTextures", 5, &color );
	TGIcon *right = new TGIcon( "ReticleTextures", 7, &color );
	bars->AddChild( left, 0.0f, 0.0f, false );
	bars->AddChild( right, 0.0f, 0.0f, false );
	left = new TGIcon( "ReticleTextures", 6, &color );
	right = new TGIcon( "ReticleTextures", 8, &color );
	bars->AddChild( left, 0.0f, 0.0f, false );
	bars->AddChild( right, 0.0f, 0.0f, false );

	color = NiColorA( 1.0f, 1.0f, 1.0f, 0.2f );
	int i;
	for ( i = 0; i < 14; i++ ) {
		bars->AddChild( new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	}
	for ( i = 0; i < 8; i++ ) {
		bars->AddChild( new TGIcon( lcarsGroup, RETICLE_FRAME_ICON ), 0.0f, 0.0f, false );
	}
	PrependChild( frontPane );

	color = NiColorA( 1.0f, 1.0f, 0.0f, 0.5f );
	subsystemMarker = new TGIcon( "ReticleTextures", 4, &color );
	PrependChild( subsystemMarker );

	lockBlinking = false;
	lastBlinkTime = 0.0f;
	blinkInterval = 0.5f;
	lockBarsLit = true;
}

/*
================
PlayerReticleWindow::GetObjType
================
*/
// FUNCTION: STBC 0x00511c40
int PlayerReticleWindow::GetObjType( void ) {
	return CT_PLAYER_RETICLE_WINDOW;
}

/*
================
PlayerReticleWindow::IsTypeOf
================
*/
// FUNCTION: STBC 0x00511c50
bool PlayerReticleWindow::IsTypeOf( int type ) {
	if ( type == CT_PLAYER_RETICLE_WINDOW ) {
		return true;
	}
	return NamedReticleWindow::IsTypeOf( type );
}

/*
================
PlayerReticleWindow::GetClassName
================
*/
// FUNCTION: STBC 0x00511cc0
char *PlayerReticleWindow::GetClassName( void ) {
	return "PlayerReticleWindow";
}

/*
================
PlayerReticleWindow::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00511cd0
char *PlayerReticleWindow::GetSwigTypeName( void ) {
	return "_p_PlayerReticleWindow";
}

/*
================
PlayerReticleWindow::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00511ce0
char *PlayerReticleWindow::GetPythonClassName( void ) {
	return "PlayerReticleWindowPtr";
}

/*
================
PlayerReticleWindow::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00511cf0
TGEventHandlerTable *PlayerReticleWindow::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
PlayerReticleWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00511d80
void PlayerReticleWindow::RegisterHandlerNames( void ) {
}

/*
================
PlayerReticleWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00511d90
void PlayerReticleWindow::RegisterHandlers( void ) {
}

/*
================
PlayerReticleWindow::UpdateReticle

Follows the player's target. Hidden without a game, a player or a target,
and when the target is outside the rendered set, or, while the map is
zoomed, outside the set the view screen's remote camera shows.
================
*/
// FUNCTION: STBC 0x00511da0
// PARKED: register: the zoomed arm loads the rendered set into eax and the remote camera's set into ecx in retail (ours ecx, then eax/ecx swapped); the operands swapped, a BridgeSet or view screen local don't move it
void PlayerReticleWindow::UpdateReticle( float time ) {
	if ( Game::GetCurrentGame() == NULL ) {
		SetNotVisible();
		return;
	}
	ShipClass *player = Game::GetCurrentGame()->GetPlayer();
	if ( player == NULL ) {
		SetNotVisible();
		return;
	}
	ObjectClass *target = player->GetTarget();
	if ( target == NULL ) {
		SetNotVisible();
		return;
	}
	if ( target->GetObjID() != targetID ) {
		SetTargetID( target->GetObjID() );
	}
	if ( !ReticleManagerWindow::GetReticleManagerWindow()->IsZoomed() ) {
		if ( target->GetContainingSet() != g_kSetManager.GetRenderedSet() ) {
			SetNotVisible();
			return;
		}
		PlaceOnTarget( target, time );
		return;
	}
	if ( ( (BridgeSet *)g_kSetManager.GetRenderedSet() )->GetViewScreen()->GetRemoteCam()->GetContainingSet() != target->GetContainingSet() ) {
		SetNotVisible();
		return;
	}
	PlaceOnTarget( target, time );
}

/*
================
PlayerReticleWindow::PlaceOnTarget

Places the reticle on the player's target. The point to aim at is the
target subsystem's on the target, led by the target's velocity over the
current torpedo's flight time. Within sixty seconds of torpedo flight, and
while the target arrow is hidden, the subsystem marker shows and the lock
is the angle between the player's heading and the aim, measured from the
nearer end in quarter turns; the lock is 101 (no lock) otherwise. While
blinking is on, the bars flash every interval, with the "UICrosshair"
sound as they light.
================
*/
// FUNCTION: STBC 0x00511e70
// PARKED: register save: retail pushes EDI (the bars' loop counter) at entry, this build only around the blink (the aim point is fetched before the target subsystem, as retail calls them; the reverse order pushed EDI at entry by keeping the subsystem in it, a call order retail doesn't have); a counter declared at the top, a member inline and a file-static helper for the bar loops don't reproduce it (the helper moves every register)
void PlayerReticleWindow::PlaceOnTarget( ObjectClass *target, float time ) {
	PlaceWithName( target );
	ShipClass *player = Game::GetCurrentGame()->GetPlayer();
	// the aim point is fetched before the target subsystem: retail makes the
	// two calls in this order (GetWorldLocation through the vtable at
	// 0x511E8F, then GetTargetSubsystem at 0x511EAB)
	NiPoint3 aim = target->GetWorldLocation();
	ShipSubsystem *subsystem = player->GetTargetSubsystem();
	if ( subsystem != NULL ) {
		NiPoint3 point = subsystem->GetDamagePoint();
		NiMatrix3 rotation = target->GetRotation();
		point = rotation * point;
		aim += point;
	}
	NiPoint3 velocity = NiPoint3::ZERO;
	PhysicsObjectClass *physics = PhysicsObjectClass::Cast( target );
	if ( physics != NULL ) {
		velocity = physics->GetVelocity();
	}
	aim = aim - player->GetWorldLocation();
	float distance = aim.Length();
	float speed;
	TorpedoSystem *torpedoes = player->GetTorpedoSystem();
	if ( torpedoes != NULL ) {
		speed = torpedoes->GetCurrentAmmoType()->GetLaunchSpeed();
		aim = velocity * ( distance / speed ) + aim;
	} else {
		speed = 0.0f;
	}

	NiColorA color( 0.0f, 0.0f, 0.0f, 0.75f );
	float lock;
	if ( distance < speed * TORPEDO_LOCK_SECONDS && !targetArrow->IsVisible() ) {
		aim.Unitize();
		NiPoint3 forward = player->GetWorldForward();
		lock = NiACos( forward.Dot( aim ) );
		if ( lock < QUARTER_PI || lock > PI - QUARTER_PI ) {
			if ( lock > QUARTER_PI ) {
				lock = PI - lock;
			}
			lock /= QUARTER_PI;
		}
		color.r = 0.86f;
		color.g = 0.37f;
		color.b = 0.28f;
		PlaceSubsystemMarker( player, target );
	} else {
		color.r = 0.75f;
		color.g = 0.75f;
		color.b = 0.75f;
		lock = NO_LOCK;
		subsystemMarker->SetNotVisible();
	}
	SetColor( &color );

	if ( lockBlinking && time - lastBlinkTime > blinkInterval ) {
		if ( lockBarsLit ) {
			color.r = 0.0f;
			color.g = 1.0f;
			color.b = 0.3f;
			color.a = 0.0f;
			for ( int i = 4; i < 10; i++ ) {
				TGIcon *bar = (TGIcon *)barPane->GetNthChild( i );
				bar->SetColor( &color );
			}
			lockBarsLit = false;
		} else {
			g_kSoundManager.PlaySound( "UICrosshair" );
			color.r = 0.0f;
			color.g = 1.0f;
			color.b = 0.3f;
			color.a = 0.75f;
			for ( int i = 4; i < 10; i++ ) {
				TGIcon *bar = (TGIcon *)barPane->GetNthChild( i );
				bar->SetColor( &color );
			}
			lockBarsLit = true;
		}
		lastBlinkTime = time;
	}
	LayOutLockBars( player, target, lock );
}

// the lock at which the bars close in fully, and how fast they close in
// from there to a half
#define FULL_LOCK				0.1f
#define LOCK_CLOSE_RATE			2.5f
// as NamedReticleWindow's: the gap between the arrow and the text, and how
// far the text drops for a ship, in pixels
#define RETICLE_TEXT_GAP		3.0f
#define RETICLE_NAME_RAISE		7.0f

/*
================
PlayerReticleWindow::LayOutLockBars

Writes the target's distance (and speed, for a moving target) under the
reticle, in kilometres and kph from "data/TGL/Bridge Menus.TGL". With the
target arrow showing, the text goes beside the arrow and the bars hide.
Otherwise the text goes under the reticle, the side bars (icons 10 to 23)
line its sides, and with a lock under 100 the lock brackets (icons 0 to 3
and 24 to 31) close in on the middle as the lock falls to 0.1; at full
lock the lock bars (icons 4 to 9) show and start blinking.
================
*/
// FUNCTION: STBC 0x00512310
// DRAFT: calls and branches agree; retail copies the text size through fld/fstp, divides 1.0 from memory, loads the offset vectors' components x first, and packs the many float locals into other slots
void PlayerReticleWindow::LayOutLockBars( ShipClass *player, ObjectClass *target, float lock ) {
	TGParagraph *name = (TGParagraph *)frontPane->GetNthChild( 0 );
	NiPoint3 playerPosition = player->GetWorldLocation();
	NiPoint3 targetPosition = target->GetWorldLocation();
	float distance = NiPoint3::VectorLength( targetPosition - playerPosition );
	if ( target->IsTypeOf( CT_PLANET ) ) {
		distance -= target->GetRadius();
	}
	distance = UtopiaModule::ConvertGameUnitsToKilometers( distance );

	TGString text;
	char buffer[256];
	TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Bridge Menus.TGL", true );
	PhysicsObjectClass *physics = PhysicsObjectClass::Cast( target );
	if ( physics != NULL ) {
		int speed = (int)( UtopiaModule::ConvertGameUnitsToKilometers( physics->GetVelocity().Length() ) * 3600.0f );
		sprintf( buffer, "%1.2f ", distance );
		text.AssignC( buffer );
		text.AppendString( database->GetString( "km" ) );
		sprintf( buffer, " / %d ", speed );
		text.AppendC( buffer );
		text.AppendString( database->GetString( "kph" ) );
	} else {
		sprintf( buffer, "%1.2f ", distance );
		text.AssignC( buffer );
		text.AppendString( database->GetString( "km" ) );
	}
	name->SetString( &text, false );
	g_kLocalizationManager.Unload( database );

	float textWidth = name->GetWidth();
	float textHeight = name->GetHeight();
	float pixelHeight = 1.0f / g_kIconManager.GetScreenHeight();
	float pixelWidth = 1.0f / g_kIconManager.GetScreenWidth();
	bool isShip = target->IsTypeOf( CT_SHIP );
	if ( targetArrow->IsVisible() ) {
		// the text goes beside the arrow
		float x = pixelWidth * RETICLE_TEXT_GAP;
		float y;
		switch ( targetArrow->GetIconNum() ) {
			case 0:
			case 3:
				x = reticleRect.width + reticleRect.left + x;
				y = textHeight + reticleRect.top;
				if ( isShip ) {
					y += pixelHeight * RETICLE_NAME_RAISE;
				}
				break;
			case 5:
				x = reticleRect.width + reticleRect.left + x;
				y = textHeight + reticleRect.top;
				break;
			case 1:
			case 2:
			case 4:
				x = reticleRect.left - textWidth - x;
				y = textHeight + reticleRect.top;
				if ( isShip ) {
					y += pixelHeight * RETICLE_NAME_RAISE;
				}
				break;
			case 6:
			case 7:
				x = reticleRect.left - textWidth - x;
				y = textHeight + reticleRect.top;
				break;
		}
		name->SetPosition( x, y, true );
		barPane->SetNotVisible( true );
	} else {
		// the text goes under the reticle, the side bars along it
		barPane->SetVisible( true );
		name->SetPosition( ( reticleRect.width - textWidth ) * 0.5f + reticleRect.left, pixelHeight * 2.0f + reticleRect.top + reticleRect.height, true );

		float cornerWidth = corners[0]->GetWidth();
		float cornerHeight = corners[0]->GetHeight();
		float left = reticleRect.left;
		float top = reticleRect.top;
		float right = left + reticleRect.width;
		float bottom = top + reticleRect.height;
		float barWidth = cornerWidth * 0.25f;
		float barHeight = cornerHeight * 0.25f;
		float spacing = ( reticleRect.height - cornerHeight * 2.0f ) * 0.125f;
		float barY = spacing + top + cornerHeight;
		float sideBarHeight = barHeight * 0.5f;
		float rightX = right - barWidth;
		int i;
		for ( i = 10; i < 17; i++ ) {
			TGUIObject *leftBar = barPane->GetNthChild( i );
			TGUIObject *rightBar = barPane->GetNthChild( i + 7 );
			leftBar->Resize( barWidth, sideBarHeight, false );
			rightBar->Resize( barWidth, sideBarHeight, false );
			leftBar->SetPosition( left, barY, false );
			rightBar->SetPosition( rightX, barY, false );
			barY += spacing;
		}

		if ( lock >= 100.0f ) {
			for ( i = 0; i < 10; i++ ) {
				barPane->GetNthChild( i )->SetNotVisible( true );
			}
			for ( i = 24; i < 32; i++ ) {
				barPane->GetNthChild( i )->SetNotVisible( true );
			}
		} else {
			if ( lock > 0.5f ) {
				lock = 0.5f;
			}
			bool locked = false;
			float closing;
			if ( lock < FULL_LOCK ) {
				locked = true;
				closing = 1.0f;
			} else {
				closing = 1.0f - ( lock - FULL_LOCK ) * LOCK_CLOSE_RATE;
			}

			// the brackets on the left
			TGUIObject *bracket24 = barPane->GetNthChild( 24 );
			TGUIObject *bracket25 = barPane->GetNthChild( 25 );
			TGUIObject *bracket26 = barPane->GetNthChild( 26 );
			TGUIObject *bracket27 = barPane->GetNthChild( 27 );
			TGUIObject *bracket0 = barPane->GetNthChild( 0 );
			TGUIObject *bracket1 = barPane->GetNthChild( 1 );
			bracket0->SetVisible( false );
			bracket1->SetVisible( false );
			bracket24->SetVisible( false );
			bracket25->SetVisible( false );
			bracket26->SetVisible( false );
			bracket27->SetVisible( false );
			float travel = reticleRect.height * 0.5f - cornerHeight - barHeight * 1.5f;
			bracket0->Resize( barWidth, barHeight, false );
			bracket1->Resize( barWidth, barHeight, false );
			bracket24->Resize( barWidth, barHeight, false );
			bracket25->Resize( barWidth, barHeight, false );
			bracket26->Resize( barWidth, barHeight, false );
			bracket27->Resize( barWidth, barHeight, false );
			float shift = travel * closing;
			float y0 = shift + barHeight + top + cornerHeight;
			bracket0->SetPosition( left, y0, false );
			float low = bottom - cornerHeight;
			float y1 = low - barHeight * 2.0f - shift;
			bracket1->SetPosition( left, y1, false );
			float y24 = shift + top + cornerHeight;
			bracket24->SetPosition( left, y24, false );
			float y25 = barHeight * 2.0f + shift + top + cornerHeight;
			bracket25->SetPosition( left, y25, false );
			float y26 = low - barHeight * 3.0f - shift;
			bracket26->SetPosition( left, y26, false );
			float y27 = low - barHeight - shift;
			bracket27->SetPosition( left, y27, false );

			// and their mirrors on the right
			TGUIObject *bracket28 = barPane->GetNthChild( 28 );
			TGUIObject *bracket29 = barPane->GetNthChild( 29 );
			TGUIObject *bracket30 = barPane->GetNthChild( 30 );
			TGUIObject *bracket31 = barPane->GetNthChild( 31 );
			TGUIObject *bracket2 = barPane->GetNthChild( 2 );
			TGUIObject *bracket3 = barPane->GetNthChild( 3 );
			bracket2->SetVisible( false );
			bracket3->SetVisible( false );
			bracket28->SetVisible( false );
			bracket29->SetVisible( false );
			bracket30->SetVisible( false );
			bracket31->SetVisible( false );
			bracket2->Resize( barWidth, barHeight, false );
			bracket3->Resize( barWidth, barHeight, false );
			bracket28->Resize( barWidth, barHeight, false );
			bracket29->Resize( barWidth, barHeight, false );
			bracket30->Resize( barWidth, barHeight, false );
			bracket31->Resize( barWidth, barHeight, false );
			bracket2->SetPosition( rightX, y0, false );
			bracket3->SetPosition( rightX, y1, false );
			bracket28->SetPosition( rightX, y24, false );
			bracket29->SetPosition( rightX, y25, false );
			bracket30->SetPosition( rightX, y26, false );
			bracket31->SetPosition( rightX, y27, false );

			if ( locked ) {
				if ( !lockBlinking ) {
					lockBlinking = true;
					lastBlinkTime = 0.0f;
					lockBarsLit = false;
				}
				// the lock bars: across the top and bottom, then two pairs at
				// the sides
				TGUIObject *topBar = barPane->GetNthChild( 4 );
				TGUIObject *bottomBar = barPane->GetNthChild( 5 );
				topBar->SetVisible( false );
				bottomBar->SetVisible( false );
				float innerWidth = reticleRect.width - cornerWidth * 2.0f;
				float thirdWidth = innerWidth / 3.0f;
				topBar->Resize( thirdWidth, barHeight, false );
				bottomBar->Resize( thirdWidth, barHeight, false );
				topBar->SetPosition( reticleRect.width * 0.5f + left - innerWidth * ( 1.0f / 6.0f ), top, false );
				bottomBar->SetPosition( reticleRect.width * 0.5f + left - innerWidth * ( 1.0f / 6.0f ), bottom - barHeight, false );

				TGUIObject *leftBar = barPane->GetNthChild( 6 );
				TGUIObject *leftBar2 = barPane->GetNthChild( 7 );
				leftBar->SetVisible( false );
				leftBar2->SetVisible( false );
				float lockBarWidth = cornerWidth * 0.75f;
				float lockBarHeight = cornerHeight * 0.5f;
				leftBar->Resize( lockBarWidth, lockBarHeight, false );
				leftBar2->Resize( lockBarWidth, lockBarHeight, false );
				float inset = barWidth * 1.5f;
				float leftX = inset + left;
				leftBar->SetPosition( leftX, reticleRect.height * 0.5f + top - lockBarHeight, false );
				leftBar2->SetPosition( leftX, reticleRect.height * 0.5f + top - 0.000833333f, false );

				TGUIObject *rightBar = barPane->GetNthChild( 8 );
				TGUIObject *rightBar2 = barPane->GetNthChild( 9 );
				rightBar->SetVisible( false );
				rightBar2->SetVisible( false );
				rightBar->Resize( lockBarWidth, lockBarHeight, false );
				rightBar2->Resize( lockBarWidth, lockBarHeight, false );
				float rightBarX = right - inset - lockBarWidth;
				rightBar->SetPosition( rightBarX, reticleRect.height * 0.5f + top - lockBarHeight, false );
				rightBar2->SetPosition( rightBarX, reticleRect.height * 0.5f + top - 0.000833333f, false );
			} else {
				lockBlinking = false;
				for ( i = 4; i < 10; i++ ) {
					barPane->GetNthChild( i )->SetNotVisible( false );
				}
			}
		}
		barPane->Layout();
	}

	// the frame around the text
	name->RecalcBounds( true );
	frameIcon->SetPosition( name->GetLeft(), name->GetTop(), false );
	frameIcon->Resize( name->GetWidth(), name->GetHeight(), true );
}

/*
================
PlayerReticleWindow::RecalcTextBounds

Passes the call on, and lays the name out again.
================
*/
// FUNCTION: STBC 0x00513020
void PlayerReticleWindow::RecalcTextBounds( void ) {
	NamedReticleWindow::RecalcTextBounds();
	TGParagraph *name = (TGParagraph *)frontPane->GetNthChild( 0 );
	name->RecalcBounds( false );
}

/*
================
PlayerReticleWindow::PlaceSubsystemMarker

Shows the marker on the player's target subsystem: the subsystem's point
on the target, projected through the icon manager's camera and corrected
for the view screen's zoom; hidden without a target subsystem.
================
*/
// FUNCTION: STBC 0x00513050
void PlayerReticleWindow::PlaceSubsystemMarker( ShipClass *player, ObjectClass *target ) {
	ShipSubsystem *subsystem = player->GetTargetSubsystem();
	if ( subsystem == NULL ) {
		subsystemMarker->SetNotVisible();
		return;
	}
	if ( !subsystemMarker->IsVisible() ) {
		subsystemMarker->SetVisible();
	}
	NiPoint3 world = TGModelUtils::LocalToWorldPoint( target->GetNode(), subsystem->GetDamagePoint() );
	NiCamera *camera = g_kIconManager.GetCamera();
	float x;
	float y;
	ProjectToViewPort( camera, world, x, y );

	ReticleManagerWindow *manager = ReticleManagerWindow::GetReticleManagerWindow();
	float left = manager->GetFrustumLeft();
	float bottom = manager->GetFrustumBottom();
	NiRect<float> port = manager->GetViewport();
	float portWidth = port.right - port.left;
	float width = manager->GetFrustumRight() + portWidth + left;
	float portHeight = port.top - port.bottom;
	float height = manager->GetFrustumTop() + portHeight + bottom;
	if ( manager->IsZoomed() ) {
		x = ( ( ( x - 0.5f ) * ( height / width ) + 0.5f ) * width - left ) / portWidth;
		y = ( height * y - bottom ) / portHeight;
	}

	subsystemMarker->SizeToArtwork( false );
	float markerWidth = subsystemMarker->GetWidth();
	float markerHeight = subsystemMarker->GetHeight();
	subsystemMarker->Resize( markerWidth + markerWidth, markerHeight + markerHeight );
	subsystemMarker->SetPosition( x - markerWidth, 1.0f - y - markerHeight );
}

/*
================
PlayerReticleWindow::Serialize
================
*/
// FUNCTION: STBC 0x00513250
bool PlayerReticleWindow::Serialize( TGStream *stream ) {
	if ( !NamedReticleWindow::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( frontPane != NULL ? frontPane->GetObjID() : 0 );
	stream->WriteID( subsystemMarker != NULL ? subsystemMarker->GetObjID() : 0 );
	stream->WriteID( barPane != NULL ? barPane->GetObjID() : 0 );
	stream->WriteID( frameIcon != NULL ? frameIcon->GetObjID() : 0 );
	stream->WriteBool( lockBlinking );
	stream->WriteFloat( lastBlinkTime );
	stream->WriteFloat( blinkInterval );
	stream->WriteBool( lockBarsLit );
	return true;
}

/*
================
PlayerReticleWindow::UnSerialize
================
*/
// FUNCTION: STBC 0x00513320
bool PlayerReticleWindow::UnSerialize( TGStream *stream ) {
	if ( !NamedReticleWindow::UnSerialize( stream ) ) {
		return false;
	}
	frontPane = (TGPane *)stream->ReadID();
	subsystemMarker = (TGIcon *)stream->ReadID();
	barPane = (TGPane *)stream->ReadID();
	frameIcon = (TGIcon *)stream->ReadID();
	lockBlinking = stream->ReadBool();
	lastBlinkTime = stream->ReadFloat();
	blinkInterval = stream->ReadFloat();
	lockBarsLit = stream->ReadBool();
	return true;
}

/*
================
PlayerReticleWindow::FixUpPointers
================
*/
// FUNCTION: STBC 0x005133c0
bool PlayerReticleWindow::FixUpPointers( void ) {
	if ( !NamedReticleWindow::FixUpPointers() ) {
		return false;
	}
	if ( frontPane != NULL && GetTGObjectPtr( (long)frontPane ) == NULL ) {
		return false;
	}
	if ( subsystemMarker != NULL && GetTGObjectPtr( (long)subsystemMarker ) == NULL ) {
		return false;
	}
	if ( barPane != NULL && GetTGObjectPtr( (long)barPane ) == NULL ) {
		return false;
	}
	if ( frameIcon != NULL && GetTGObjectPtr( (long)frameIcon ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
PlayerReticleWindow::PostFixUp
================
*/
// FUNCTION: STBC 0x00513440
void PlayerReticleWindow::PostFixUp( void ) {
	NamedReticleWindow::PostFixUp();
	frontPane = ( frontPane != NULL ) ? (TGPane *)GetTGObjectPtr( (long)frontPane ) : NULL;
	subsystemMarker = ( subsystemMarker != NULL ) ? (TGIcon *)GetTGObjectPtr( (long)subsystemMarker ) : NULL;
	barPane = ( barPane != NULL ) ? (TGPane *)GetTGObjectPtr( (long)barPane ) : NULL;
	frameIcon = ( frameIcon != NULL ) ? (TGIcon *)GetTGObjectPtr( (long)frameIcon ) : NULL;
}
