/*
===============================================================================

	WarpEngineSubsystem.cpp

===============================================================================
*/

#include <iostream>
#include <math.h>
#include "WarpEngineSubsystem.h"
#include "AIManager.h"
#include "ArtificialIntelligence.h"
#include "NiMain.h"
#include "CloakingSubsystem.h"
#include "PlacementObject.h"
#include "ShipClass.h"
#include "TGAction.h"
#include "TGEvent.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGStream.h"
#include "UtopiaModule.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0056f7c0 _$E523
// FUNCTION: STBC 0x0056f7e0 _$E522

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0056ddb0 _$E104
// FUNCTION: STBC 0x0056ddc0 _$E103
// FUNCTION: STBC 0x0056ddd0 _$E108
// FUNCTION: STBC 0x0056dde0 _$E107
// FUNCTION: STBC 0x0056ef40 _$E112
// FUNCTION: STBC 0x0056ef50 _$E111
// FUNCTION: STBC 0x0056ef60 _$E116
// FUNCTION: STBC 0x0056ef70 _$E115
// FUNCTION: STBC 0x0056ef80 _$E120
// FUNCTION: STBC 0x0056ef90 _$E119
// FUNCTION: STBC 0x0056efa0 _$E124
// FUNCTION: STBC 0x0056efb0 _$E123
// FUNCTION: STBC 0x0056efc0 _$E139
// FUNCTION: STBC 0x0056efd0 _$E138
// FUNCTION: STBC 0x0056efe0 _$E146
// FUNCTION: STBC 0x0056eff0 _$E145
// FUNCTION: STBC 0x0056f000 _$E159
// FUNCTION: STBC 0x0056f010 _$E158
// FUNCTION: STBC 0x0056f020 _$E164
// FUNCTION: STBC 0x0056f030 _$E163
// FUNCTION: STBC 0x0056f040 _$E171
// FUNCTION: STBC 0x0056f050 _$E170
// FUNCTION: STBC 0x0056f060 _$E175
// FUNCTION: STBC 0x0056f070 _$E174
// FUNCTION: STBC 0x0056f080 _$E179
// FUNCTION: STBC 0x0056f090 _$E178
// FUNCTION: STBC 0x0056f0a0 _$E186
// FUNCTION: STBC 0x0056f0b0 _$E185
// FUNCTION: STBC 0x0056f0c0 _$E196
// FUNCTION: STBC 0x0056f0d0 _$E195
// FUNCTION: STBC 0x0056f0e0 _$E200
// FUNCTION: STBC 0x0056f0f0 _$E199
// FUNCTION: STBC 0x0056f100 _$E205
// FUNCTION: STBC 0x0056f110 _$E204
// FUNCTION: STBC 0x0056f120 _$E214
// FUNCTION: STBC 0x0056f130 _$E213
// FUNCTION: STBC 0x0056f140 _$E218
// FUNCTION: STBC 0x0056f150 _$E217
// FUNCTION: STBC 0x0056f160 _$E222
// FUNCTION: STBC 0x0056f170 _$E221
// FUNCTION: STBC 0x0056f180 _$E229
// FUNCTION: STBC 0x0056f190 _$E228
// FUNCTION: STBC 0x0056f1a0 _$E233
// FUNCTION: STBC 0x0056f1b0 _$E232
// FUNCTION: STBC 0x0056f1c0 _$E239
// FUNCTION: STBC 0x0056f1d0 _$E238
// FUNCTION: STBC 0x0056f1e0 _$E243
// FUNCTION: STBC 0x0056f1f0 _$E242
// FUNCTION: STBC 0x0056f200 _$E247
// FUNCTION: STBC 0x0056f210 _$E246
// FUNCTION: STBC 0x0056f220 _$E251
// FUNCTION: STBC 0x0056f230 _$E250
// FUNCTION: STBC 0x0056f240 _$E255
// FUNCTION: STBC 0x0056f250 _$E254
// FUNCTION: STBC 0x0056f260 _$E259
// FUNCTION: STBC 0x0056f270 _$E258
// FUNCTION: STBC 0x0056f280 _$E263
// FUNCTION: STBC 0x0056f290 _$E262
// FUNCTION: STBC 0x0056f2a0 _$E267
// FUNCTION: STBC 0x0056f2b0 _$E266
// FUNCTION: STBC 0x0056f2c0 _$E271
// FUNCTION: STBC 0x0056f2d0 _$E270
// FUNCTION: STBC 0x0056f2e0 _$E275
// FUNCTION: STBC 0x0056f2f0 _$E274
// FUNCTION: STBC 0x0056f300 _$E279
// FUNCTION: STBC 0x0056f310 _$E278
// FUNCTION: STBC 0x0056f320 _$E284
// FUNCTION: STBC 0x0056f330 _$E283
// FUNCTION: STBC 0x0056f340 _$E288
// FUNCTION: STBC 0x0056f350 _$E287
// FUNCTION: STBC 0x0056f360 _$E293
// FUNCTION: STBC 0x0056f370 _$E292
// FUNCTION: STBC 0x0056f380 _$E297
// FUNCTION: STBC 0x0056f390 _$E296
// FUNCTION: STBC 0x0056f3a0 _$E301
// FUNCTION: STBC 0x0056f3b0 _$E300
// FUNCTION: STBC 0x0056f3c0 _$E305
// FUNCTION: STBC 0x0056f3d0 _$E304
// FUNCTION: STBC 0x0056f3e0 _$E309
// FUNCTION: STBC 0x0056f3f0 _$E308
// FUNCTION: STBC 0x0056f400 _$E314
// FUNCTION: STBC 0x0056f410 _$E313
// FUNCTION: STBC 0x0056f420 _$E318
// FUNCTION: STBC 0x0056f430 _$E317
// FUNCTION: STBC 0x0056f440 _$E322
// FUNCTION: STBC 0x0056f450 _$E321
// FUNCTION: STBC 0x0056f460 _$E326
// FUNCTION: STBC 0x0056f470 _$E325
// FUNCTION: STBC 0x0056f480 _$E332
// FUNCTION: STBC 0x0056f490 _$E331
// FUNCTION: STBC 0x0056f4a0 _$E337
// FUNCTION: STBC 0x0056f4b0 _$E336
// FUNCTION: STBC 0x0056f4c0 _$E342
// FUNCTION: STBC 0x0056f4d0 _$E341
// FUNCTION: STBC 0x0056f4e0 _$E346
// FUNCTION: STBC 0x0056f4f0 _$E345
// FUNCTION: STBC 0x0056f500 _$E351
// FUNCTION: STBC 0x0056f510 _$E350
// FUNCTION: STBC 0x0056f520 _$E355
// FUNCTION: STBC 0x0056f530 _$E354
// FUNCTION: STBC 0x0056f540 _$E359
// FUNCTION: STBC 0x0056f550 _$E358
// FUNCTION: STBC 0x0056f560 _$E364
// FUNCTION: STBC 0x0056f570 _$E363
// FUNCTION: STBC 0x0056f580 _$E368
// FUNCTION: STBC 0x0056f590 _$E367
// FUNCTION: STBC 0x0056f5a0 _$E373
// FUNCTION: STBC 0x0056f5b0 _$E372
// FUNCTION: STBC 0x0056f5c0 _$E377
// FUNCTION: STBC 0x0056f5d0 _$E376
// FUNCTION: STBC 0x0056f5e0 _$E381
// FUNCTION: STBC 0x0056f5f0 _$E380
// FUNCTION: STBC 0x0056f600 _$E386
// FUNCTION: STBC 0x0056f610 _$E385
// FUNCTION: STBC 0x0056f620 _$E391
// FUNCTION: STBC 0x0056f630 _$E390
// FUNCTION: STBC 0x0056f640 _$E395
// FUNCTION: STBC 0x0056f650 _$E394
// FUNCTION: STBC 0x0056f660 _$E399
// FUNCTION: STBC 0x0056f670 _$E398
// FUNCTION: STBC 0x0056f680 _$E403
// FUNCTION: STBC 0x0056f690 _$E402
// FUNCTION: STBC 0x0056f6a0 _$E407
// FUNCTION: STBC 0x0056f6b0 _$E406
// FUNCTION: STBC 0x0056f6c0 _$E411
// FUNCTION: STBC 0x0056f6d0 _$E410
// FUNCTION: STBC 0x0056f6e0 _$E415
// FUNCTION: STBC 0x0056f6f0 _$E414
// FUNCTION: STBC 0x0056f700 _$E419
// FUNCTION: STBC 0x0056f710 _$E418
// FUNCTION: STBC 0x0056f720 _$E423
// FUNCTION: STBC 0x0056f730 _$E422
// FUNCTION: STBC 0x0056f740 _$E428
// FUNCTION: STBC 0x0056f750 _$E427
// FUNCTION: STBC 0x0056f760 _$E432
// FUNCTION: STBC 0x0056f770 _$E431
// FUNCTION: STBC 0x0056f780 _$E437
// FUNCTION: STBC 0x0056f790 _$E436
// FUNCTION: STBC 0x0056f7a0 _$E442
// FUNCTION: STBC 0x0056f7b0 _$E441
// FUNCTION: STBC 0x0056f7f0 _$E498
// FUNCTION: STBC 0x0056f800 _$E497
// FUNCTION: STBC 0x0056f810 _$E503
// FUNCTION: STBC 0x0056f820 _$E502
// FUNCTION: STBC 0x0056f830 _$E507
// FUNCTION: STBC 0x0056f840 _$E506

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0056dd30 _$E32
// FUNCTION: STBC 0x0056dd40 _$E29
// FUNCTION: STBC 0x0056dd50 _$E31
// FUNCTION: STBC 0x0056dd60 _$E30
// FUNCTION: STBC 0x0056dd70 _$E38
// FUNCTION: STBC 0x0056dd80 _$E35
// FUNCTION: STBC 0x0056dd90 _$E37
// FUNCTION: STBC 0x0056dda0 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0056ddf0 _$E513
// FUNCTION: STBC 0x0056de00 _$E509
// FUNCTION: STBC 0x0056de10 _$E512
// FUNCTION: STBC 0x0056de20 _$E510

// DATA: STBC 0x008e5328
float WarpEngineSubsystem::warpEffectTime = 2.0f;

// DATA: STBC 0x008e532c
float WarpEngineSubsystem::warpSpeed = 700.0f;

// DATA: STBC 0x0098c400
TGEventHandlerTable WarpEngineSubsystem::classHandlers;

/*
================
WarpEngineSubsystem::Cast

The object as a WarpEngineSubsystem; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0056de40
WarpEngineSubsystem *WarpEngineSubsystem::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_WARP_ENGINE_SUBSYSTEM ) ) {
		return (WarpEngineSubsystem *)object;
	}
	return NULL;
}

/*
================
WarpEngineSubsystem::WarpEngineSubsystem

Engines out of warp, without a warp sequence, a placement or an AI.
================
*/
// FUNCTION: STBC 0x0056de70
WarpEngineSubsystem::WarpEngineSubsystem( long id ) : PoweredSubsystem( id ) {
	warpState = 0;
	stateTimeLeft = 0.0f;
	shipInvincible = false;
	aiID = 0;
	pendingKeepOldAI = false;
	unknownD1 = false;
	warpSequenceID = 0;
	stretchSteps = 0;
	placement = NULL;
	exitPoint = NiPoint3::ZERO;
}

/*
================
WarpEngineSubsystem::GetObjType
================
*/
// FUNCTION: STBC 0x0056def0
int WarpEngineSubsystem::GetObjType( void ) {
	return CT_WARP_ENGINE_SUBSYSTEM;
}

/*
================
WarpEngineSubsystem::GetClassName
================
*/
// FUNCTION: STBC 0x0056df60
char *WarpEngineSubsystem::GetClassName( void ) {
	return "WarpEngineSubsystem";
}

/*
================
WarpEngineSubsystem::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x0056df70
char *WarpEngineSubsystem::GetSwigTypeName( void ) {
	return "_p_WarpEngineSubsystem";
}

/*
================
WarpEngineSubsystem::GetPythonClassName
================
*/
// FUNCTION: STBC 0x0056df80
char *WarpEngineSubsystem::GetPythonClassName( void ) {
	return "WarpEngineSubsystemPtr";
}

/*
================
WarpEngineSubsystem::GetClassHandlers
================
*/
// FUNCTION: STBC 0x0056df90
TGEventHandlerTable *WarpEngineSubsystem::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
WarpEngineSubsystem::~WarpEngineSubsystem
================
*/
// FUNCTION: STBC 0x0056dfd0
// FUNCTION: STBC 0x0056dfa0 ??_GWarpEngineSubsystem@@UAEPAXI@Z
WarpEngineSubsystem::~WarpEngineSubsystem( void ) {
	ClearAI();
}

/*
================
WarpEngineSubsystem::Update

Drives the warp through its states: each initiated state moves on to its
beginning; while the warp begins, the model is stretched along its
forward axis a step per update (six steps) and pushed forward by a fifth
of its radius, then the warp ends; while it ends, the ship flies forward
at the warp speed. While the dewarp begins and ends, the ship is carried
toward the exit (in multiplayer it flies there), and while it ends the
stretch is undone a step per update. Then the children update.
================
*/
// FUNCTION: STBC 0x0056e030
void WarpEngineSubsystem::Update( float deltaTime ) {
	PoweredSubsystem::Update( deltaTime );

	ShipClass *ship = parentShip;
	NiAVObject *model = parentShip->GetNiObject();
	NiMatrix3 scale;
	switch ( warpState ) {
	case WES_WARP_INITIATED:
		TransitionToState( WES_WARP_BEGINNING );
		break;
	case WES_WARP_BEGINNING:
		if ( stretchSteps < 6 && parentShip->HasClonedModel() ) {
			scale.MakeDiagonal( 1.0f, 1.25f, 1.0f );
			model->ApplyTransform( scale, NiPoint3::ZERO, false );
			float radius = model->GetWorldBound().radius;
			NiPoint3 offset = ( radius * 0.2f ) * parentShip->GetWorldForward();
			ship->GetNode()->ApplyTransform( NiMatrix3::IDENTITY, offset, true );
			ship->MarkGeometryChanged( NULL );
			model->GetWorldBound().needUpdate = true;
			stretchSteps++;
		} else {
			TransitionToState( WES_WARP_ENDING );
		}
		break;
	case WES_WARP_ENDING:
		ship->SetVelocity( &( ship->GetWorldForward() * warpSpeed ) );
		break;
	case WES_DEWARP_INITIATED:
		TransitionToState( WES_DEWARP_BEGINNING );
		break;
	case WES_DEWARP_BEGINNING:
		if ( g_kUtopiaModule.IsMultiplayer() ) {
			float speed = ( exitPoint - ship->GetWorldLocation() ).Length() / stateTimeLeft;
			ship->SetVelocity( &( speed * ship->GetWorldForward() ) );
			stateTimeLeft -= deltaTime;
		} else if ( placement == NULL ) {
			ship->SetVelocity( &( ship->GetWorldForward() * warpSpeed ) );
		} else {
			NiPoint3 offset = placement->GetWorldLocation() - GetWarpExitLocation();
			float fraction = stateTimeLeft / warpEffectTime;
			if ( fraction < 0.0f ) {
				fraction = 0.0f;
			}
			ship->SetVelocity( &NiPoint3::ZERO );
			offset = offset * ( 1.0f - fraction );
			ship->SetTranslate( &( offset + GetWarpExitLocation() ) );
			stateTimeLeft -= deltaTime;
		}
		break;
	case WES_DEWARP_ENDING:
		if ( g_kUtopiaModule.IsMultiplayer() ) {
			float speed = ( exitPoint - ship->GetWorldLocation() ).Length() / stateTimeLeft;
			ship->SetVelocity( &( speed * ship->GetWorldForward() ) );
			stateTimeLeft -= deltaTime;
		} else if ( placement == NULL ) {
			ship->SetVelocity( &( ship->GetWorldForward() * warpSpeed ) );
		} else {
			NiPoint3 offset = placement->GetWorldLocation() - GetWarpExitLocation();
			float fraction = stateTimeLeft / warpEffectTime;
			if ( fraction < 0.0f ) {
				fraction = 0.0f;
			}
			ship->SetVelocity( &NiPoint3::ZERO );
			offset = offset * ( 1.0f - fraction );
			ship->SetTranslate( &( offset + GetWarpExitLocation() ) );
			stateTimeLeft -= deltaTime;
		}
		if ( stretchSteps > 0 && parentShip->HasClonedModel() ) {
			scale.MakeDiagonal( 1.0f, 0.8f, 1.0f );
			model->ApplyTransform( scale, NiPoint3::ZERO, false );
			float radius = model->GetWorldBound().radius;
			NiPoint3 offset = -( radius * 0.2f ) * parentShip->GetWorldForward();
			ship->GetNode()->ApplyTransform( NiMatrix3::IDENTITY, offset, true );
			parentShip->MarkGeometryChanged( NULL );
			model->GetWorldBound().needUpdate = true;
			stretchSteps--;
		}
		break;
	}

	for ( int i = 0; i < GetNumChildSubsystems(); i++ ) {
		ShipSubsystem *child = GetChildSubsystem( i );
		if ( child != NULL ) {
			child->Update( deltaTime );
		}
	}
}

/*
================
WarpEngineSubsystem::SetAI
================
*/
// FUNCTION: STBC 0x0056e700
void WarpEngineSubsystem::SetAI( ArtificialIntelligence *ai, bool keepOldAI, bool unknown2 ) {
	ClearAI( true, NULL );
	if ( warpState != 0 ) {
		aiID = aiManager.AddAI( ai, true );
		pendingKeepOldAI = keepOldAI;
		unknownD1 = unknown2;
	} else if ( GetParentShip() != NULL ) {
		GetParentShip()->SetAI( ai, keepOldAI, unknown2 );
	}
}

/*
================
WarpEngineSubsystem::ClearAI

Forgets the AI the engines keep; with unknown, removes it from the AI
manager too. Another AI than the one kept is left alone.
================
*/
// FUNCTION: STBC 0x0056e770
void WarpEngineSubsystem::ClearAI( bool deleteAI, ArtificialIntelligence *ai ) {
	if ( ai != NULL && ai->GetID() != aiID ) {
		return;
	}

	if ( deleteAI ) {
		ArtificialIntelligence *engineAI = ArtificialIntelligence::GetAIByID( aiID );
		if ( engineAI != NULL ) {
			aiManager.RemoveAI( engineAI, true );
		}
	}
	aiID = 0;
	pendingKeepOldAI = false;
	unknownD1 = false;
}

/*
================
WarpEngineSubsystem::TransitionToState

Enters a warp state: the ship is made invincible for the warp, stopped and
given its warp impulse, stripped of its cloned models while warping, moved
to the exit and squashed for the dewarp, and given its placement's
location, its AI back and its own invincibility when the warp is over.
================
*/
// FUNCTION: STBC 0x0056e7d0
void WarpEngineSubsystem::TransitionToState( int state ) {
	ShipClass *ship = GetParentShip();
	CloakingSubsystem *cloak = ship->GetCloakingSubsystem();
	if ( GetWarpState() == state ) {
		return;
	}
	switch ( state ) {
	case WES_WARP_INITIATED:
		shipInvincible = ship->IsInvincible();
		ship->SetInvincible( true );
		break;
	case WES_NOT_WARPING:
		while ( ship->GetClonedModelCount() > 0 ) {
			ship->RemoveClonedModel();
		}
		if ( cloak != NULL ) {
			cloak->ReapplyCloak();
		}
		ship->MarkGeometryChanged( NULL );
		ship->GetNiObject()->GetWorldBound().needUpdate = true;
		ship->GetNiObject()->Update( 0.0f );
		ship->SetVelocity( &NiPoint3::ZERO );
		if ( GetPlacement() != NULL ) {
			ship->SetTranslate( GetPlacement()->GetWorldLocation() );
		}
		placement = NULL;
		stateTimeLeft = 0.0f;
		if ( aiID != 0 ) {
			warpState = WES_NOT_WARPING;
			ArtificialIntelligence *ai = ArtificialIntelligence::GetAIByID( aiID );
			if ( ai != NULL ) {
				aiManager.RemoveAI( ai, false );
				ship->SetAI( ai, pendingKeepOldAI, unknownD1 );
			}
			ClearAI( false, NULL );
		}
		ship->SetInvincible( shipInvincible );
		shipInvincible = false;
		break;
	case WES_WARP_BEGINNING:
		stateTimeLeft = warpEffectTime;
		ship->AddClonedModel();
		stretchSteps = 0;
		ship->SetImpulse( 0.0f, ship->GetWorldForward(), 1 );
		break;
	case WES_WARPING:
		ship->SetVelocity( &NiPoint3::ZERO );
		while ( ship->GetClonedModelCount() > 0 ) {
			ship->RemoveClonedModel();
		}
		ship->MarkGeometryChanged( NULL );
		ship->GetNiObject()->GetWorldBound().needUpdate = true;
		break;
	case WES_DEWARP_INITIATED:
		ship->SetTranslate( GetWarpExitLocation() );
		ship->SetMatrixRotation( &GetWarpExitRotation() );
		ship->UpdateNodeOnly();
		break;
	case WES_DEWARP_BEGINNING:
		stateTimeLeft = warpEffectTime;
		ship->AddClonedModel();
		if ( GetParentShip()->HasClonedModel() ) {
			if ( cloak != NULL ) {
				cloak->ReapplyCloak();
			}
			stretchSteps = 6;
			NiMatrix3 squash;
			squash.MakeDiagonal( 1.0f, (float)pow( 1.25, stretchSteps ), 1.0f );
			ship->GetNiObject()->ApplyTransform( squash, NiPoint3::ZERO, false );
			ship->MarkGeometryChanged( NULL );
			ship->GetNiObject()->GetWorldBound().needUpdate = true;
		}
		break;
	case WES_DEWARP_ENDING:
		ship->SetVelocity( &NiPoint3::ZERO );
		break;
	}
	warpState = state;
}

/*
================
WarpEngineSubsystem::Warp

Only reports whether the engines are disabled; the warp itself is driven
by TransitionToState.
================
*/
// FUNCTION: STBC 0x0056ead0
bool WarpEngineSubsystem::Warp( void ) {
	if ( IsDisabled() ) {
		return true;
	}
	return false;
}

/*
================
WarpEngineSubsystem::GetWarpExitLocation

Where the ship leaves warp: in multiplayer, the exit point; otherwise the
placement's position; the ship's own when there is no placement. The
exit point and the placement's position are pulled back along the ship's
heading by the distance flown in half the warp effect's time.
================
*/
// FUNCTION: STBC 0x0056eae0 ?GetWarpExitLocation@WarpEngineSubsystem@@QAE?AVTGPoint3@@XZ
TGPoint3 WarpEngineSubsystem::GetWarpExitLocation( void ) {
	ShipClass *ship = GetParentShip();
	PlacementObject *exitPlacement = placement;
	if ( g_kUtopiaModule.IsMultiplayer() ) {
		NiPoint3 forward = ship->GetWorldRotation() * MODEL_FORWARD;
		float distance = warpEffectTime * warpSpeed * 0.5f;
		return exitPoint - forward * distance;
	}
	if ( exitPlacement != NULL ) {
		NiPoint3 forward = exitPlacement->GetWorldRotation() * MODEL_FORWARD;
		float distance = warpEffectTime * warpSpeed * 0.5f;
		return exitPlacement->GetTranslate() - forward * distance;
	}
	return ship->GetWorldLocation();
}

/*
================
WarpEngineSubsystem::GetWarpExitRotation

The rotation of the placement the ship leaves warp at, or the ship's own
when there is none.
================
*/
// FUNCTION: STBC 0x0056ec70 ?GetWarpExitRotation@WarpEngineSubsystem@@QAE?AVTGMatrix3@@XZ
TGMatrix3 WarpEngineSubsystem::GetWarpExitRotation( void ) {
	ShipClass *ship = GetParentShip();
	if ( placement != NULL ) {
		return placement->GetWorldRotation();
	}
	return ship->GetWorldRotation();
}
/*
================
WarpEngineSubsystem::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0056ecd0
void WarpEngineSubsystem::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&WarpEngineSubsystem::SetWarpSequence, "WarpEngineSubsystem::SetWarpSequence" );
}

/*
================
WarpEngineSubsystem::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0056ecf0
void WarpEngineSubsystem::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_SET_WARP_SEQUENCE, "WarpEngineSubsystem::SetWarpSequence" );
}

/*
================
WarpEngineSubsystem::SetWarpSequence

The warp sequence is the event's source; none when the source is no
action.
================
*/
// FUNCTION: STBC 0x0056ed10
void WarpEngineSubsystem::SetWarpSequence( TGEvent *event ) {
	TGAction *sequence = TGAction::Cast( event->GetSource() );
	warpSequenceID = sequence != NULL ? sequence->GetObjID() : 0;
}

/*
================
WarpEngineSubsystem::Serialize

The warp state and exit, the placement by ID, the AI's flags and the warp
sequence's ID.
================
*/
// FUNCTION: STBC 0x0056ed40
bool WarpEngineSubsystem::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystem::Serialize( stream ) ) {
		return false;
	}

	stream->WriteBool( shipInvincible );
	stream->WriteFloat( stateTimeLeft );
	stream->WriteLong( warpState );
	stream->WriteLong( stretchSteps );
	if ( placement != NULL ) {
		stream->WriteID( placement->GetObjID() );
	} else {
		stream->WriteID( 0 );
	}
	stream->WriteFloat( exitPoint.x );
	stream->WriteFloat( exitPoint.y );
	stream->WriteFloat( exitPoint.z );
	stream->WriteLong( aiID );
	stream->WriteBool( pendingKeepOldAI );
	stream->WriteBool( unknownD1 );
	stream->WriteID( warpSequenceID );
	return true;
}

/*
================
WarpEngineSubsystem::UnSerialize

Reads what Serialize writes; the placement stays an ID until
PostFixUp.
================
*/
// FUNCTION: STBC 0x0056ee20
bool WarpEngineSubsystem::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystem::UnSerialize( stream ) ) {
		return false;
	}

	shipInvincible = stream->ReadBool();
	stateTimeLeft = stream->ReadFloat();
	warpState = stream->ReadLong();
	stretchSteps = stream->ReadLong();
	placement = (PlacementObject *)stream->ReadID();
	exitPoint.x = stream->ReadFloat();
	exitPoint.y = stream->ReadFloat();
	exitPoint.z = stream->ReadFloat();
	aiID = stream->ReadLong();
	pendingKeepOldAI = stream->ReadBool();
	unknownD1 = stream->ReadBool();
	warpSequenceID = stream->ReadID();
	return true;
}

/*
================
WarpEngineSubsystem::FixUpPointers

Fails when the placement has not been loaded.
================
*/
// FUNCTION: STBC 0x0056eee0
bool WarpEngineSubsystem::FixUpPointers( void ) {
	if ( !ShipSubsystem::FixUpPointers() ) {
		return false;
	}
	if ( placement != NULL && GetTGObjectPtr( (long)placement ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
WarpEngineSubsystem::PostFixUp

Turns the placement's ID back into the object.
================
*/
// FUNCTION: STBC 0x0056ef10
void WarpEngineSubsystem::PostFixUp( void ) {
	ShipSubsystem::PostFixUp();
	placement = (PlacementObject *)GetSavedObject( (long)placement );
}

