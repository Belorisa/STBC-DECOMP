/*
===============================================================================

	WarpSet.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdlib.h>

#include "WarpSet.h"
#include "BridgeSet.h"
#include "CameraObjectClass.h"
#include "Game.h"
#include "MainWindow.h"
#include "SetManager.h"
#include "ShipClass.h"
#include "StarSphere.h"
#include "TopWindow.h"
#include "ViewScreenObject.h"
#include "WarpTrail.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004d8850 _$E598
// FUNCTION: STBC 0x004d8870 _$E597

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004d7630 _$E36
// FUNCTION: STBC 0x004d7640 _$E33
// FUNCTION: STBC 0x004d7650 _$E35
// FUNCTION: STBC 0x004d7660 _$E34
// FUNCTION: STBC 0x004d7670 _$E42
// FUNCTION: STBC 0x004d7680 _$E39
// FUNCTION: STBC 0x004d7690 _$E41
// FUNCTION: STBC 0x004d76a0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004d76b0 _$E87
// FUNCTION: STBC 0x004d76c0 _$E86
// FUNCTION: STBC 0x004d76d0 _$E91
// FUNCTION: STBC 0x004d76e0 _$E90
// FUNCTION: STBC 0x004d76f0 _$E111
// FUNCTION: STBC 0x004d7700 _$E110
// FUNCTION: STBC 0x004d7ab0 _$E115
// FUNCTION: STBC 0x004d7ac0 _$E114
// FUNCTION: STBC 0x004d7f20 _$E119
// FUNCTION: STBC 0x004d7f30 _$E118
// FUNCTION: STBC 0x004d8030 _$E123
// FUNCTION: STBC 0x004d8040 _$E122
// FUNCTION: STBC 0x004d8050 _$E129
// FUNCTION: STBC 0x004d8060 _$E128
// FUNCTION: STBC 0x004d8070 _$E140
// FUNCTION: STBC 0x004d8080 _$E139
// FUNCTION: STBC 0x004d8090 _$E154
// FUNCTION: STBC 0x004d80a0 _$E153
// FUNCTION: STBC 0x004d80b0 _$E159
// FUNCTION: STBC 0x004d80c0 _$E158
// FUNCTION: STBC 0x004d80d0 _$E168
// FUNCTION: STBC 0x004d80e0 _$E167
// FUNCTION: STBC 0x004d80f0 _$E172
// FUNCTION: STBC 0x004d8100 _$E171
// FUNCTION: STBC 0x004d8110 _$E179
// FUNCTION: STBC 0x004d8120 _$E178
// FUNCTION: STBC 0x004d8130 _$E186
// FUNCTION: STBC 0x004d8140 _$E185
// FUNCTION: STBC 0x004d8150 _$E196
// FUNCTION: STBC 0x004d8160 _$E195
// FUNCTION: STBC 0x004d8170 _$E200
// FUNCTION: STBC 0x004d8180 _$E199
// FUNCTION: STBC 0x004d8190 _$E205
// FUNCTION: STBC 0x004d81a0 _$E204
// FUNCTION: STBC 0x004d81b0 _$E210
// FUNCTION: STBC 0x004d81c0 _$E209
// FUNCTION: STBC 0x004d81d0 _$E219
// FUNCTION: STBC 0x004d81e0 _$E218
// FUNCTION: STBC 0x004d81f0 _$E223
// FUNCTION: STBC 0x004d8200 _$E222
// FUNCTION: STBC 0x004d8210 _$E230
// FUNCTION: STBC 0x004d8220 _$E229
// FUNCTION: STBC 0x004d8230 _$E234
// FUNCTION: STBC 0x004d8240 _$E233
// FUNCTION: STBC 0x004d8250 _$E240
// FUNCTION: STBC 0x004d8260 _$E239
// FUNCTION: STBC 0x004d8270 _$E244
// FUNCTION: STBC 0x004d8280 _$E243
// FUNCTION: STBC 0x004d8290 _$E248
// FUNCTION: STBC 0x004d82a0 _$E247
// FUNCTION: STBC 0x004d82b0 _$E252
// FUNCTION: STBC 0x004d82c0 _$E251
// FUNCTION: STBC 0x004d82d0 _$E256
// FUNCTION: STBC 0x004d82e0 _$E255
// FUNCTION: STBC 0x004d82f0 _$E260
// FUNCTION: STBC 0x004d8300 _$E259
// FUNCTION: STBC 0x004d8310 _$E264
// FUNCTION: STBC 0x004d8320 _$E263
// FUNCTION: STBC 0x004d8330 _$E268
// FUNCTION: STBC 0x004d8340 _$E267
// FUNCTION: STBC 0x004d8350 _$E272
// FUNCTION: STBC 0x004d8360 _$E271
// FUNCTION: STBC 0x004d8370 _$E276
// FUNCTION: STBC 0x004d8380 _$E275
// FUNCTION: STBC 0x004d8390 _$E281
// FUNCTION: STBC 0x004d83a0 _$E280
// FUNCTION: STBC 0x004d83b0 _$E286
// FUNCTION: STBC 0x004d83c0 _$E285
// FUNCTION: STBC 0x004d83d0 _$E290
// FUNCTION: STBC 0x004d83e0 _$E289
// FUNCTION: STBC 0x004d83f0 _$E295
// FUNCTION: STBC 0x004d8400 _$E294
// FUNCTION: STBC 0x004d8410 _$E299
// FUNCTION: STBC 0x004d8420 _$E298
// FUNCTION: STBC 0x004d8430 _$E303
// FUNCTION: STBC 0x004d8440 _$E302
// FUNCTION: STBC 0x004d8450 _$E307
// FUNCTION: STBC 0x004d8460 _$E306
// FUNCTION: STBC 0x004d8470 _$E311
// FUNCTION: STBC 0x004d8480 _$E310
// FUNCTION: STBC 0x004d8490 _$E316
// FUNCTION: STBC 0x004d84a0 _$E315
// FUNCTION: STBC 0x004d84b0 _$E320
// FUNCTION: STBC 0x004d84c0 _$E319
// FUNCTION: STBC 0x004d84d0 _$E324
// FUNCTION: STBC 0x004d84e0 _$E323
// FUNCTION: STBC 0x004d84f0 _$E328
// FUNCTION: STBC 0x004d8500 _$E327
// FUNCTION: STBC 0x004d8510 _$E334
// FUNCTION: STBC 0x004d8520 _$E333
// FUNCTION: STBC 0x004d8530 _$E339
// FUNCTION: STBC 0x004d8540 _$E338
// FUNCTION: STBC 0x004d8550 _$E344
// FUNCTION: STBC 0x004d8560 _$E343
// FUNCTION: STBC 0x004d8570 _$E348
// FUNCTION: STBC 0x004d8580 _$E347
// FUNCTION: STBC 0x004d8590 _$E353
// FUNCTION: STBC 0x004d85a0 _$E352
// FUNCTION: STBC 0x004d85b0 _$E357
// FUNCTION: STBC 0x004d85c0 _$E356
// FUNCTION: STBC 0x004d85d0 _$E361
// FUNCTION: STBC 0x004d85e0 _$E360
// FUNCTION: STBC 0x004d85f0 _$E366
// FUNCTION: STBC 0x004d8600 _$E365
// FUNCTION: STBC 0x004d8610 _$E370
// FUNCTION: STBC 0x004d8620 _$E369
// FUNCTION: STBC 0x004d8630 _$E375
// FUNCTION: STBC 0x004d8640 _$E374
// FUNCTION: STBC 0x004d8650 _$E379
// FUNCTION: STBC 0x004d8660 _$E378
// FUNCTION: STBC 0x004d8670 _$E383
// FUNCTION: STBC 0x004d8680 _$E382
// FUNCTION: STBC 0x004d8690 _$E388
// FUNCTION: STBC 0x004d86a0 _$E387
// FUNCTION: STBC 0x004d86b0 _$E393
// FUNCTION: STBC 0x004d86c0 _$E392
// FUNCTION: STBC 0x004d86d0 _$E397
// FUNCTION: STBC 0x004d86e0 _$E396
// FUNCTION: STBC 0x004d86f0 _$E401
// FUNCTION: STBC 0x004d8700 _$E400
// FUNCTION: STBC 0x004d8710 _$E406
// FUNCTION: STBC 0x004d8720 _$E405
// FUNCTION: STBC 0x004d8730 _$E410
// FUNCTION: STBC 0x004d8740 _$E409
// FUNCTION: STBC 0x004d8750 _$E414
// FUNCTION: STBC 0x004d8760 _$E413
// FUNCTION: STBC 0x004d8770 _$E418
// FUNCTION: STBC 0x004d8780 _$E417
// FUNCTION: STBC 0x004d8790 _$E422
// FUNCTION: STBC 0x004d87a0 _$E421
// FUNCTION: STBC 0x004d87b0 _$E431
// FUNCTION: STBC 0x004d87c0 _$E430
// FUNCTION: STBC 0x004d87d0 _$E436
// FUNCTION: STBC 0x004d87e0 _$E435
// FUNCTION: STBC 0x004d87f0 _$E440
// FUNCTION: STBC 0x004d8800 _$E439
// FUNCTION: STBC 0x004d8810 _$E445
// FUNCTION: STBC 0x004d8820 _$E444
// FUNCTION: STBC 0x004d8830 _$E450
// FUNCTION: STBC 0x004d8840 _$E449
// FUNCTION: STBC 0x004d8880 _$E520
// FUNCTION: STBC 0x004d8890 _$E519
// FUNCTION: STBC 0x004d88a0 _$E525
// FUNCTION: STBC 0x004d88b0 _$E524
// FUNCTION: STBC 0x004d88c0 _$E529
// FUNCTION: STBC 0x004d88d0 _$E528

// The handler table's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004d7710 _$E585
// FUNCTION: STBC 0x004d7720 _$E581
// FUNCTION: STBC 0x004d7730 _$E584
// FUNCTION: STBC 0x004d7740 _$E582
// DATA: STBC 0x00985870
TGEventHandlerTable WarpSet::classHandlers;

/*
================
WarpSet::Cast

The object as a WarpSet; NULL when it is none.
================
*/
// FUNCTION: STBC 0x004d7760
WarpSet *WarpSet::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_WARP_SET ) ) {
		return (WarpSet *)object;
	}
	return NULL;
}

/*
================
WarpSet::WarpSet

A warp tunnel of the given number of trails (or the default), round a star
sphere backdrop.
================
*/
// FUNCTION: STBC 0x004d7790 ??0WarpSet@@QAE@H@Z
WarpSet::WarpSet( int numTrails_ ) {
	trails = NULL;
	SetNumTrails( numTrails_ != 0 ? numTrails_ : defaultNumTrails, true );

	StarSphere *stars = new StarSphere;
	stars->SetName( "Star Backdrop" );
	stars->SetTranslate( &NiPoint3( 0.0f, 0.0f, 0.0f ) );
	stars->AlignToVectors( NiPoint3( g_kModelForward ), NiPoint3( g_kModelUp ) );
	stars->SetTextureFileName( "data/stars.tga" );
	stars->SetTargetPolyCount( 256 );
	stars->SetHorizontalSpan( 1.0f );
	stars->SetVerticalSpan( 1.0f );
	stars->SetSphereRadius( 300.0f );
	stars->SetTextureHTile( 22.0f );
	stars->SetTextureVTile( 11.0f );
	stars->Rebuild();
	AddBackdropToSet( stars, "Star Backdrop" );
	stars->Update( 0.0f );
	forceUpdate = false;
	// BUG: redundant: AddBackdropToSet already keeps the star sphere
	starSphere = stars;
}

/*
================
WarpSet::WarpSet

The ID constructor of the stream loader: no trails yet.
================
*/
// FUNCTION: STBC 0x004d7a00 ??0WarpSet@@QAE@J@Z
WarpSet::WarpSet( long id ) : SetClass( id ) {
	numTrails = 0;
	trails = NULL;
}

/*
================
WarpSet::~WarpSet
================
*/
// FUNCTION: STBC 0x004d7a30
WarpSet::~WarpSet( void ) {
	DeleteTrails();
}

/*
================
WarpSet::Create
================
*/
// FUNCTION: STBC 0x004d7a80
WarpSet *WarpSet::Create( void ) {
	return new WarpSet;
}

// DATA: STBC 0x008e0e74
int WarpSet::defaultNumTrails = 400;

// The tunnel the trails fly through, in the set's frame (invented names):
// they spread across x and z, come from y = 100 and leave at y = -100.
#define TUNNEL_HALF_WIDTH		30.0f
#define TUNNEL_START			100.0f
#define TUNNEL_END				-100.0f
// The depth of the stretch a trail starts in (invented name).
#define TRAIL_START_DEPTH		10.0f
// The trails fly towards the camera at this many units a second (invented name).
#define TRAIL_SPEED				30.0f
// At most this many trails go back to the start in one update (invented name).
#define MAX_TRAILS_PLACED		50

/*
================
WarpSet::PlaceTrail
================
*/
// FUNCTION: STBC 0x004d7ad0
void WarpSet::PlaceTrail( int index, bool anywhere ) {
	float x = rand() * ( 2.0f * TUNNEL_HALF_WIDTH / RAND_MAX ) - TUNNEL_HALF_WIDTH;
	float y = rand() * ( 2.0f * TRAIL_START_DEPTH / RAND_MAX ) - TRAIL_START_DEPTH;
	if ( !anywhere ) {
		y += TUNNEL_START;
	} else {
		y += rand() * ( 2.0f * TUNNEL_START / RAND_MAX ) - TUNNEL_START;
	}
	float z = rand() * ( 2.0f * TUNNEL_HALF_WIDTH / RAND_MAX ) - TUNNEL_HALF_WIDTH;
	trails[index]->SetTranslate( NiPoint3( x, y, z ) );
}

/*
================
WarpSet::Update

The set's objects step; then, while someone sees the set, the trails fly
towards the camera by the game's frame step, and those past the tunnel's
end go back to its start. A set whose ships are all gone stops the trails
unless it is told to keep updating. The frame step is the real frame time
while the options window covers a paused game, or while forced.
================
*/
// FUNCTION: STBC 0x004d7b90
void WarpSet::Update( float time ) {
	float step = UtopiaApp::GetApp()->GetGameFrameStep();
	if ( TopWindow::GetTopWindow() != NULL ) {
		MainWindow *options = TopWindow::GetTopWindow()->FindMainWindow( MWT_OPTIONS );
		if ( ( options != NULL && UtopiaApp::GetApp()->IsGamePaused() && !options->IsCompletelyVisible() ) || forceUpdate ) {
			step = UtopiaApp::GetApp()->GetFrameTime();
		}
	}

	SetClass::Update( time );

	if ( !forceUpdate ) {
		// BUG: redundant: the ships are fetched and dropped
		objectTable.GetObjects( CT_SHIP );
		if ( objectTable.GetNumObjects( CT_SHIP ) == 0 ) {
			return;
		}
	}
	if ( GetViewingCamera() == NULL ) {
		return;
	}

	int placed = 0;
	for ( int i = 0; i < numTrails; i++ ) {
		NiPoint3 position = trails[i]->GetTranslate();
		position.y -= step * TRAIL_SPEED;
		trails[i]->SetTranslate( position );
		if ( !IsTrailInTunnel( i ) && placed < MAX_TRAILS_PLACED ) {
			PlaceTrail( i, false );
			placed++;
		}
	}
}

/*
================
WarpSet::IsTrailInTunnel
================
*/
// FUNCTION: STBC 0x004d7cd0
bool WarpSet::IsTrailInTunnel( int index ) {
	if ( trails[index]->GetTranslate().y > TUNNEL_END ) {
		return true;
	}
	return false;
}

/*
================
WarpSet::GetViewingCamera
================
*/
// FUNCTION: STBC 0x004d7d00
CameraObjectClass *WarpSet::GetViewingCamera( void ) {
	SetClass *rendered = g_kSetManager.GetRenderedSet();
	BridgeSet *bridge = BridgeSet::Cast( rendered );
	if ( bridge != NULL && bridge->GetViewScreen() != NULL ) {
		CameraObjectClass *camera = bridge->GetViewScreen()->GetRemoteCam();
		if ( camera != NULL && camera->GetContainingSet() == this ) {
			return camera;
		}
	}
	if ( rendered == this ) {
		return rendered->GetActiveCamera();
	}
	return NULL;
}

/*
================
WarpSet::SetNumTrails

Replaces the trails with count new ones, placed anywhere along the tunnel
or at its start, under the effect root.
================
*/
// FUNCTION: STBC 0x004d7d50
void WarpSet::SetNumTrails( int count, bool anywhere ) {
	DeleteTrails();
	numTrails = count;
	if ( count > 0 ) {
		trails = new WarpTrail *[count];
		for ( int i = 0; i < numTrails; i++ ) {
			trails[i] = new WarpTrail;
			PlaceTrail( i, anywhere );
			effectRoot->AttachChild( trails[i], false );
		}
	}
}

/*
================
WarpSet::DeleteTrails
================
*/
// FUNCTION: STBC 0x004d7e20
void WarpSet::DeleteTrails( void ) {
	if ( trails != NULL ) {
		for ( int i = 0; i < numTrails; i++ ) {
			NiNode *parent = trails[i]->GetParent();
			if ( parent != NULL ) {
				parent->DetachChild( trails[i] );
			}
		}
		delete [] trails;
		trails = NULL;
	}
}

/*
================
WarpSet::AddObjectToSet

A ship coming in is hidden at the set's origin, unrotated; the player's
ship brings a new tunnel of trails.
================
*/
// FUNCTION: STBC 0x004d7eb0
bool WarpSet::AddObjectToSet( ObjectClass *object, char *name_ ) {
	ShipClass *ship = ShipClass::Cast( object );
	if ( ship != NULL ) {
		ship->SetHidden( true );
		ship->SetTranslate( &NiPoint3::ZERO );
		ship->SetMatrixRotation( NiMatrix3::IDENTITY );
		if ( ship == Game::GetCurrentPlayer() ) {
			SetNumTrails( numTrails, true );
		}
	}
	return SetClass::AddObjectToSet( object, name_ );
}

/*
================
WarpSet::RemoveObjectFromSet

A ship leaving is shown again, unless it is cloaked and not the player's.
================
*/
// FUNCTION: STBC 0x004d7f40
ObjectClass *WarpSet::RemoveObjectFromSet( long id ) {
	ShipClass *ship = ShipClass::Cast( GetObjectByID( id ) );
	if ( ship != NULL ) {
		if ( !ship->IsCloaked() || ( ship->IsCloaked() == true && ship == Game::GetCurrentPlayer() ) ) {
			ship->GetNode()->SetAppCulled( false );
		}
	}
	return SetClass::RemoveObjectFromSet( id );
}

/*
================
WarpSet::Serialize
================
*/
// FUNCTION: STBC 0x004d7fa0
bool WarpSet::Serialize( TGStream *stream ) {
	if ( !SetClass::Serialize( stream ) ) {
		return false;
	}
	stream->WriteInt( numTrails );
	return true;
}

/*
================
WarpSet::UnSerialize
================
*/
// FUNCTION: STBC 0x004d7fd0
bool WarpSet::UnSerialize( TGStream *stream ) {
	if ( !SetClass::UnSerialize( stream ) ) {
		return false;
	}
	if ( trails != NULL ) {
		DeleteTrails();
	}
	trails = NULL;
	numTrails = 0;
	forceUpdate = false;
	int count = stream->ReadInt();
	SetNumTrails( count, true );
	return true;
}
