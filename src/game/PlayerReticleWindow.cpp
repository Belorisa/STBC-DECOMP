/*
===============================================================================

	PlayerReticleWindow.cpp

	The player's reticle: the named reticle on the player's target, with a
	marker on the targeted subsystem and the lock bars.

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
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
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
#include "TGModelUtils.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00511550 _$E68
// FUNCTION: STBC 0x00511560 _$E67
// FUNCTION: STBC 0x00511570 _$E72
// FUNCTION: STBC 0x00511580 _$E71
// FUNCTION: STBC 0x00511590 _$E76
// FUNCTION: STBC 0x005115a0 _$E75
// FUNCTION: STBC 0x005115b0 _$E80
// FUNCTION: STBC 0x005115c0 _$E79
// FUNCTION: STBC 0x005115d0 _$E84
// FUNCTION: STBC 0x005115e0 _$E83
// FUNCTION: STBC 0x005115f0 _$E88
// FUNCTION: STBC 0x00511600 _$E87
// FUNCTION: STBC 0x00511610 _$E110
// FUNCTION: STBC 0x00511620 _$E109
// FUNCTION: STBC 0x00512fc0 _$E117
// FUNCTION: STBC 0x00512fd0 _$E116
// FUNCTION: STBC 0x00512fe0 _$E130
// FUNCTION: STBC 0x00512ff0 _$E129
// FUNCTION: STBC 0x00513000 _$E135
// FUNCTION: STBC 0x00513010 _$E134
// FUNCTION: STBC 0x005134d0 _$E142
// FUNCTION: STBC 0x005134e0 _$E141
// FUNCTION: STBC 0x005134f0 _$E146
// FUNCTION: STBC 0x00513500 _$E145
// FUNCTION: STBC 0x00513510 _$E150
// FUNCTION: STBC 0x00513520 _$E149
// FUNCTION: STBC 0x00513530 _$E157
// FUNCTION: STBC 0x00513540 _$E156
// FUNCTION: STBC 0x00513550 _$E167
// FUNCTION: STBC 0x00513560 _$E166
// FUNCTION: STBC 0x00513570 _$E171
// FUNCTION: STBC 0x00513580 _$E170
// FUNCTION: STBC 0x00513590 _$E176
// FUNCTION: STBC 0x005135a0 _$E175
// FUNCTION: STBC 0x005135b0 _$E188
// FUNCTION: STBC 0x005135c0 _$E187
// FUNCTION: STBC 0x005135d0 _$E192
// FUNCTION: STBC 0x005135e0 _$E191
// FUNCTION: STBC 0x005135f0 _$E196
// FUNCTION: STBC 0x00513600 _$E195
// FUNCTION: STBC 0x00513610 _$E203
// FUNCTION: STBC 0x00513620 _$E202
// FUNCTION: STBC 0x00513630 _$E207
// FUNCTION: STBC 0x00513640 _$E206
// FUNCTION: STBC 0x00513650 _$E213
// FUNCTION: STBC 0x00513660 _$E212
// FUNCTION: STBC 0x00513670 _$E217
// FUNCTION: STBC 0x00513680 _$E216
// FUNCTION: STBC 0x00513690 _$E221
// FUNCTION: STBC 0x005136a0 _$E220
// FUNCTION: STBC 0x005136b0 _$E225
// FUNCTION: STBC 0x005136c0 _$E224
// FUNCTION: STBC 0x005136d0 _$E229
// FUNCTION: STBC 0x005136e0 _$E228
// FUNCTION: STBC 0x005136f0 _$E233
// FUNCTION: STBC 0x00513700 _$E232
// FUNCTION: STBC 0x00513710 _$E237
// FUNCTION: STBC 0x00513720 _$E236
// FUNCTION: STBC 0x00513730 _$E241
// FUNCTION: STBC 0x00513740 _$E240
// FUNCTION: STBC 0x00513750 _$E245
// FUNCTION: STBC 0x00513760 _$E244
// FUNCTION: STBC 0x00513770 _$E249
// FUNCTION: STBC 0x00513780 _$E248
// FUNCTION: STBC 0x00513790 _$E253
// FUNCTION: STBC 0x005137a0 _$E252
// FUNCTION: STBC 0x005137b0 _$E258
// FUNCTION: STBC 0x005137c0 _$E257
// FUNCTION: STBC 0x005137d0 _$E262
// FUNCTION: STBC 0x005137e0 _$E261
// FUNCTION: STBC 0x005137f0 _$E267
// FUNCTION: STBC 0x00513800 _$E266
// FUNCTION: STBC 0x00513810 _$E271
// FUNCTION: STBC 0x00513820 _$E270
// FUNCTION: STBC 0x00513830 _$E275
// FUNCTION: STBC 0x00513840 _$E274
// FUNCTION: STBC 0x00513850 _$E279
// FUNCTION: STBC 0x00513860 _$E278
// FUNCTION: STBC 0x00513870 _$E283
// FUNCTION: STBC 0x00513880 _$E282
// FUNCTION: STBC 0x00513890 _$E288
// FUNCTION: STBC 0x005138a0 _$E287
// FUNCTION: STBC 0x005138b0 _$E292
// FUNCTION: STBC 0x005138c0 _$E291
// FUNCTION: STBC 0x005138d0 _$E296
// FUNCTION: STBC 0x005138e0 _$E295
// FUNCTION: STBC 0x005138f0 _$E300
// FUNCTION: STBC 0x00513900 _$E299
// FUNCTION: STBC 0x00513910 _$E306
// FUNCTION: STBC 0x00513920 _$E305
// FUNCTION: STBC 0x00513930 _$E311
// FUNCTION: STBC 0x00513940 _$E310
// FUNCTION: STBC 0x00513950 _$E316
// FUNCTION: STBC 0x00513960 _$E315
// FUNCTION: STBC 0x00513970 _$E320
// FUNCTION: STBC 0x00513980 _$E319
// FUNCTION: STBC 0x00513990 _$E325
// FUNCTION: STBC 0x005139a0 _$E324
// FUNCTION: STBC 0x005139b0 _$E329
// FUNCTION: STBC 0x005139c0 _$E328
// FUNCTION: STBC 0x005139d0 _$E333
// FUNCTION: STBC 0x005139e0 _$E332
// FUNCTION: STBC 0x005139f0 _$E338
// FUNCTION: STBC 0x00513a00 _$E337
// FUNCTION: STBC 0x00513a10 _$E342
// FUNCTION: STBC 0x00513a20 _$E341
// FUNCTION: STBC 0x00513a30 _$E347
// FUNCTION: STBC 0x00513a40 _$E346
// FUNCTION: STBC 0x00513a50 _$E351
// FUNCTION: STBC 0x00513a60 _$E350
// FUNCTION: STBC 0x00513a70 _$E355
// FUNCTION: STBC 0x00513a80 _$E354
// FUNCTION: STBC 0x00513a90 _$E360
// FUNCTION: STBC 0x00513aa0 _$E359
// FUNCTION: STBC 0x00513ab0 _$E365
// FUNCTION: STBC 0x00513ac0 _$E364
// FUNCTION: STBC 0x00513ad0 _$E369
// FUNCTION: STBC 0x00513ae0 _$E368
// FUNCTION: STBC 0x00513af0 _$E373
// FUNCTION: STBC 0x00513b00 _$E372
// FUNCTION: STBC 0x00513b10 _$E377
// FUNCTION: STBC 0x00513b20 _$E376
// FUNCTION: STBC 0x00513b30 _$E381
// FUNCTION: STBC 0x00513b40 _$E380
// FUNCTION: STBC 0x00513b50 _$E385
// FUNCTION: STBC 0x00513b60 _$E384
// FUNCTION: STBC 0x00513b70 _$E389
// FUNCTION: STBC 0x00513b80 _$E388
// FUNCTION: STBC 0x00513b90 _$E393
// FUNCTION: STBC 0x00513ba0 _$E392
// FUNCTION: STBC 0x00513bb0 _$E397
// FUNCTION: STBC 0x00513bc0 _$E396
// FUNCTION: STBC 0x00513bd0 _$E402
// FUNCTION: STBC 0x00513be0 _$E401
// FUNCTION: STBC 0x00513bf0 _$E406
// FUNCTION: STBC 0x00513c00 _$E405
// FUNCTION: STBC 0x00513c10 _$E411
// FUNCTION: STBC 0x00513c20 _$E410
// FUNCTION: STBC 0x00513c30 _$E416
// FUNCTION: STBC 0x00513c40 _$E415
// FUNCTION: STBC 0x00513cb0 _$E503
// FUNCTION: STBC 0x00513cc0 _$E502
// FUNCTION: STBC 0x00513cd0 _$E508
// FUNCTION: STBC 0x00513ce0 _$E507
// FUNCTION: STBC 0x00513cf0 _$E512
// FUNCTION: STBC 0x00513d00 _$E511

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
// FUNCTION: STBC 0x00513c50 _$E528
// FUNCTION: STBC 0x00513c70 _$E527

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005114d0 _$E32
// FUNCTION: STBC 0x005114e0 _$E29
// FUNCTION: STBC 0x005114f0 _$E31
// FUNCTION: STBC 0x00511500 _$E30
// FUNCTION: STBC 0x00511510 _$E38
// FUNCTION: STBC 0x00511520 _$E35
// FUNCTION: STBC 0x00511530 _$E37
// FUNCTION: STBC 0x00511540 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00511630 _$E518
// FUNCTION: STBC 0x00511640 _$E514
// FUNCTION: STBC 0x00511650 _$E517
// FUNCTION: STBC 0x00511660 _$E515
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
PlayerReticleWindow::PlayerReticleWindow( void ) {
	// MATCH-PENDING: R17, two spellings only the inline budget shows: every icon by TGIcon::Create (the game's other C++ writes new), and the
	// six bars added with InsertChild, the rest with AddChild (0x51193A, 0x511BB7, 0x511BF9)
	frontPane = new TGPane( 1.0f, 1.0f );
	frontPane->AddChild( new TGParagraph( "", 1.0f, NULL, "", 0.0f, TGPF_READ_ONLY ) );

	char *lcarsGroup = GraphicsModeInfo::GetCurrentMode()->GetLcarsString();
	frameIcon = TGIcon::Create( lcarsGroup, RETICLE_FRAME_ICON );
	frontPane->AddChild( frameIcon );
	barPane = new TGPane( 1.0f, 1.0f );
	TGPane *bars = barPane;
	frontPane->AddChild( bars, 0.0f, 0.0f, false );

	NiColorA color( 0.0f, 1.0f, 0.3f, 0.75f );
	bars->InsertChild( BIGGEST_POSITIVE_INT, TGIcon::Create( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->InsertChild( BIGGEST_POSITIVE_INT, TGIcon::Create( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->InsertChild( BIGGEST_POSITIVE_INT, TGIcon::Create( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->InsertChild( BIGGEST_POSITIVE_INT, TGIcon::Create( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->InsertChild( BIGGEST_POSITIVE_INT, TGIcon::Create( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	bars->InsertChild( BIGGEST_POSITIVE_INT, TGIcon::Create( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );

	TGIcon *left = TGIcon::Create( "ReticleTextures", 5, &color );
	TGIcon *right = TGIcon::Create( "ReticleTextures", 7, &color );
	bars->AddChild( left, 0.0f, 0.0f, false );
	bars->AddChild( right, 0.0f, 0.0f, false );
	left = TGIcon::Create( "ReticleTextures", 6, &color );
	right = TGIcon::Create( "ReticleTextures", 8, &color );
	bars->AddChild( left, 0.0f, 0.0f, false );
	bars->AddChild( right, 0.0f, 0.0f, false );

	color = NiColorA( 1.0f, 1.0f, 1.0f, 0.2f );
	for ( int i = 0; i < 14; i++ ) {
		bars->AddChild( TGIcon::Create( lcarsGroup, RETICLE_BAR_ICON, &color ), 0.0f, 0.0f, false );
	}
	for ( i = 0; i < 8; i++ ) {
		bars->AddChild( TGIcon::Create( lcarsGroup, RETICLE_FRAME_ICON ), 0.0f, 0.0f, false );
	}
	PrependChild( frontPane );

	color = NiColorA( 1.0f, 1.0f, 0.0f, 0.5f );
	subsystemMarker = TGIcon::Create( "ReticleTextures", 4, &color );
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
	} else {
		// MATCH-PENDING: R17, the camera is named: only the registers and an unshared tail show it (without the local 71.5)
		CameraObjectClass *camera = ( (BridgeSet *)g_kSetManager.GetRenderedSet() )->GetViewScreen()->GetRemoteCam();
		if ( camera->GetContainingSet() != target->GetContainingSet() ) {
			SetNotVisible();
			return;
		}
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
void PlayerReticleWindow::PlaceOnTarget( ObjectClass *target, float time ) {
	// MATCH-PENDING: R17, the target's location is a local of its own (name invented), apart from the aim vector: only the
	// x87 operand order shows it (0x51207F, 0x512100)
	PlaceWithName( target );
	ShipClass *player = Game::GetCurrentGame()->GetPlayer();
	// the location is fetched before the target subsystem: retail makes the
	// two calls in this order (GetWorldLocation through the vtable at
	// 0x511E8F, then GetTargetSubsystem at 0x511EAB)
	NiPoint3 location = target->GetWorldLocation();
	ShipSubsystem *subsystem = player->GetTargetSubsystem();
	if ( subsystem != NULL ) {
		NiPoint3 point = subsystem->GetDamagePoint();
		NiMatrix3 rotation = target->GetRotation();
		point = rotation * point;
		location += point;
	}
	NiPoint3 velocity = NiPoint3::ZERO;
	PhysicsObjectClass *physics = PhysicsObjectClass::Cast( target );
	if ( physics != NULL ) {
		velocity = physics->GetVelocity();
	}
	NiPoint3 aim;
	aim = location - player->GetWorldLocation();
	float distance = aim.Length();
	float speed;
	TorpedoSystem *torpedoes = player->GetTorpedoSystem();
	if ( torpedoes != NULL ) {
		speed = torpedoes->GetCurrentAmmoType()->GetLaunchSpeed();
		aim = aim + velocity * ( distance / speed );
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
			lastBlinkTime = time;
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
			lastBlinkTime = time;
		}
	}
	LayOutLockBars( player, target, lock );
}

// the lock at which the bars close in fully, and how fast they close in
// from there to a half (names invented)
#define FULL_LOCK				0.1f
#define LOCK_CLOSE_RATE			2.5f
// as NamedReticleWindow's: the gap between the arrow and the text, and how
// far the text drops for a ship, in pixels (names invented)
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
		NiPoint3 velocity = physics->GetVelocity();
		int speed = (int)( UtopiaModule::ConvertGameUnitsToKilometers( velocity.Length() ) * 3600.0f );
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
	// MATCH-PENDING: R17, the parentheses around the width are (invented): only the x87 schedule shows them (the one fdivr at 0x5125C2)
	float pixelWidth = 1.0f / ( g_kIconManager.GetScreenWidth() );
	bool isShip = target->IsTypeOf( CT_SHIP ) != false;
	if ( targetArrow->IsVisible() ) {
		// the text goes beside the arrow
		float gap = pixelWidth * RETICLE_TEXT_GAP;
		float x;
		float y;
		switch ( targetArrow->GetIconNum() ) {
			case 0:
			case 3:
				x = reticleRect.width + reticleRect.left + gap;
				y = textHeight + reticleRect.top;
				if ( isShip ) {
					y += pixelHeight * RETICLE_NAME_RAISE;
				}
				break;
			case 5:
				x = reticleRect.width + reticleRect.left + gap;
				y = textHeight + reticleRect.top;
				break;
			case 1:
			case 2:
			case 4:
				x = reticleRect.left - textWidth - gap;
				y = textHeight + reticleRect.top;
				if ( isShip ) {
					y += pixelHeight * RETICLE_NAME_RAISE;
				}
				break;
			case 6:
			case 7:
				x = reticleRect.left - textWidth - gap;
				y = textHeight + reticleRect.top;
				break;
		}
		name->SetPosition( x, y, true );
		barPane->SetNotVisible( true );
	} else {
		// the text goes under the reticle, the side bars along it
		barPane->SetVisible( true );
		float indent = ( reticleRect.width - textWidth ) * 0.5f;
		name->SetPosition( indent + reticleRect.left, pixelHeight * 2.0f + reticleRect.top + reticleRect.height, true );

		float cornerWidth = corners[0]->GetWidth();
		float cornerHeight = corners[0]->GetHeight();
		float left = reticleRect.left;
		float top = reticleRect.top;
		float right = left + reticleRect.width;
		float bottom = top + reticleRect.height;
		float barHeight = cornerHeight * 0.25f;
		float barWidth = cornerWidth * 0.25f;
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
			// MATCH-PENDING: R17, the brackets' variables are used again for the mirrors: only the frame's slots show it
			bracket24 = barPane->GetNthChild( 28 );
			bracket25 = barPane->GetNthChild( 29 );
			bracket26 = barPane->GetNthChild( 30 );
			bracket27 = barPane->GetNthChild( 31 );
			bracket0 = barPane->GetNthChild( 2 );
			bracket1 = barPane->GetNthChild( 3 );
			bracket0->SetVisible( false );
			bracket1->SetVisible( false );
			bracket24->SetVisible( false );
			bracket25->SetVisible( false );
			bracket26->SetVisible( false );
			bracket27->SetVisible( false );
			bracket0->Resize( barWidth, barHeight, false );
			bracket1->Resize( barWidth, barHeight, false );
			bracket24->Resize( barWidth, barHeight, false );
			bracket25->Resize( barWidth, barHeight, false );
			bracket26->Resize( barWidth, barHeight, false );
			bracket27->Resize( barWidth, barHeight, false );
			bracket0->SetPosition( rightX, y0, false );
			bracket1->SetPosition( rightX, y1, false );
			bracket24->SetPosition( rightX, y24, false );
			bracket25->SetPosition( rightX, y25, false );
			bracket26->SetPosition( rightX, y26, false );
			bracket27->SetPosition( rightX, y27, false );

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
				topBar->SetPosition( reticleRect.width * 0.5f + left - innerWidth / 6.0f, top, false );
				bottomBar->SetPosition( reticleRect.width * 0.5f + left - innerWidth / 6.0f, bottom - barHeight, false );

				TGUIObject *leftBar = barPane->GetNthChild( 6 );
				TGUIObject *leftBar2 = barPane->GetNthChild( 7 );
				leftBar->SetVisible( false );
				leftBar2->SetVisible( false );
				float lockBarHeight = cornerHeight * 0.5f;
				float lockBarWidth = cornerWidth * 0.75f;
				leftBar->Resize( lockBarWidth, lockBarHeight, false );
				leftBar2->Resize( lockBarWidth, lockBarHeight, false );
				float inset = barWidth * 1.5f;
				float leftX = inset + left;
				leftBar->SetPosition( leftX, reticleRect.GetHeight() * 0.5f + top - lockBarHeight, false );
				leftBar2->SetPosition( leftX, reticleRect.GetHeight() * 0.5f + top - 0.000833333f, false );

				TGUIObject *rightBar = barPane->GetNthChild( 8 );
				TGUIObject *rightBar2 = barPane->GetNthChild( 9 );
				rightBar->SetVisible( false );
				rightBar2->SetVisible( false );
				rightBar->Resize( lockBarWidth, lockBarHeight, false );
				rightBar2->Resize( lockBarWidth, lockBarHeight, false );
				float rightBarX = right - inset - lockBarWidth;
				rightBar->SetPosition( rightBarX, reticleRect.GetHeight() * 0.5f + top - lockBarHeight, false );
				rightBar2->SetPosition( rightBarX, reticleRect.GetHeight() * 0.5f + top - 0.000833333f, false );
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
