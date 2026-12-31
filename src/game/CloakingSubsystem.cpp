/*
===============================================================================

	CloakingSubsystem.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "CloakingSubsystem.h"
#include "CloakingSubsystemProperty.h"
#include "Game.h"
#include <stdlib.h>
#include "ShipClass.h"
#include "UtopiaModule.h"
#include "SetClass.h"
#include "NiAlphaProperty.h"
#include "NiTextureModeProperty.h"
#include "NiVertexColorProperty.h"
#include "ShieldClass.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00560370 _$E598
// FUNCTION: STBC 0x00560390 _$E597

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0055e160 _$E36
// FUNCTION: STBC 0x0055e170 _$E33
// FUNCTION: STBC 0x0055e180 _$E35
// FUNCTION: STBC 0x0055e190 _$E34
// FUNCTION: STBC 0x0055e1a0 _$E42
// FUNCTION: STBC 0x0055e1b0 _$E39
// FUNCTION: STBC 0x0055e1c0 _$E41
// FUNCTION: STBC 0x0055e1d0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0055e1e0 _$E87
// FUNCTION: STBC 0x0055e1f0 _$E86
// FUNCTION: STBC 0x0055e200 _$E91
// FUNCTION: STBC 0x0055e210 _$E90
// FUNCTION: STBC 0x0055e7e0 _$E111
// FUNCTION: STBC 0x0055e7f0 _$E110
// FUNCTION: STBC 0x0055edf0 _$E115
// FUNCTION: STBC 0x0055ee00 _$E114
// FUNCTION: STBC 0x0055f0f0 _$E119
// FUNCTION: STBC 0x0055f100 _$E118
// FUNCTION: STBC 0x0055f3c0 _$E123
// FUNCTION: STBC 0x0055f3d0 _$E122
// FUNCTION: STBC 0x0055f750 _$E129
// FUNCTION: STBC 0x0055f760 _$E128
// FUNCTION: STBC 0x0055fb70 _$E140
// FUNCTION: STBC 0x0055fb80 _$E139
// FUNCTION: STBC 0x0055fb90 _$E154
// FUNCTION: STBC 0x0055fba0 _$E153
// FUNCTION: STBC 0x0055fbb0 _$E159
// FUNCTION: STBC 0x0055fbc0 _$E158
// FUNCTION: STBC 0x0055fbd0 _$E168
// FUNCTION: STBC 0x0055fbe0 _$E167
// FUNCTION: STBC 0x0055fbf0 _$E172
// FUNCTION: STBC 0x0055fc00 _$E171
// FUNCTION: STBC 0x0055fc10 _$E179
// FUNCTION: STBC 0x0055fc20 _$E178
// FUNCTION: STBC 0x0055fc30 _$E186
// FUNCTION: STBC 0x0055fc40 _$E185
// FUNCTION: STBC 0x0055fc50 _$E196
// FUNCTION: STBC 0x0055fc60 _$E195
// FUNCTION: STBC 0x0055fc70 _$E200
// FUNCTION: STBC 0x0055fc80 _$E199
// FUNCTION: STBC 0x0055fc90 _$E205
// FUNCTION: STBC 0x0055fca0 _$E204
// FUNCTION: STBC 0x0055fcb0 _$E210
// FUNCTION: STBC 0x0055fcc0 _$E209
// FUNCTION: STBC 0x0055fcd0 _$E219
// FUNCTION: STBC 0x0055fce0 _$E218
// FUNCTION: STBC 0x0055fcf0 _$E223
// FUNCTION: STBC 0x0055fd00 _$E222
// FUNCTION: STBC 0x0055fd10 _$E230
// FUNCTION: STBC 0x0055fd20 _$E229
// FUNCTION: STBC 0x0055fd30 _$E234
// FUNCTION: STBC 0x0055fd40 _$E233
// FUNCTION: STBC 0x0055fd50 _$E240
// FUNCTION: STBC 0x0055fd60 _$E239
// FUNCTION: STBC 0x0055fd70 _$E244
// FUNCTION: STBC 0x0055fd80 _$E243
// FUNCTION: STBC 0x0055fd90 _$E248
// FUNCTION: STBC 0x0055fda0 _$E247
// FUNCTION: STBC 0x0055fdd0 _$E252
// FUNCTION: STBC 0x0055fde0 _$E251
// FUNCTION: STBC 0x0055fdf0 _$E256
// FUNCTION: STBC 0x0055fe00 _$E255
// FUNCTION: STBC 0x0055fe10 _$E260
// FUNCTION: STBC 0x0055fe20 _$E259
// FUNCTION: STBC 0x0055fe30 _$E264
// FUNCTION: STBC 0x0055fe40 _$E263
// FUNCTION: STBC 0x0055fe50 _$E268
// FUNCTION: STBC 0x0055fe60 _$E267
// FUNCTION: STBC 0x0055fe70 _$E272
// FUNCTION: STBC 0x0055fe80 _$E271
// FUNCTION: STBC 0x0055fe90 _$E276
// FUNCTION: STBC 0x0055fea0 _$E275
// FUNCTION: STBC 0x0055feb0 _$E281
// FUNCTION: STBC 0x0055fec0 _$E280
// FUNCTION: STBC 0x0055fed0 _$E286
// FUNCTION: STBC 0x0055fee0 _$E285
// FUNCTION: STBC 0x0055fef0 _$E290
// FUNCTION: STBC 0x0055ff00 _$E289
// FUNCTION: STBC 0x0055ff10 _$E295
// FUNCTION: STBC 0x0055ff20 _$E294
// FUNCTION: STBC 0x0055ff30 _$E299
// FUNCTION: STBC 0x0055ff40 _$E298
// FUNCTION: STBC 0x0055ff50 _$E303
// FUNCTION: STBC 0x0055ff60 _$E302
// FUNCTION: STBC 0x0055ff70 _$E307
// FUNCTION: STBC 0x0055ff80 _$E306
// FUNCTION: STBC 0x0055ff90 _$E311
// FUNCTION: STBC 0x0055ffa0 _$E310
// FUNCTION: STBC 0x0055ffb0 _$E316
// FUNCTION: STBC 0x0055ffc0 _$E315
// FUNCTION: STBC 0x0055ffd0 _$E320
// FUNCTION: STBC 0x0055ffe0 _$E319
// FUNCTION: STBC 0x0055fff0 _$E324
// FUNCTION: STBC 0x00560000 _$E323
// FUNCTION: STBC 0x00560010 _$E328
// FUNCTION: STBC 0x00560020 _$E327
// FUNCTION: STBC 0x00560030 _$E334
// FUNCTION: STBC 0x00560040 _$E333
// FUNCTION: STBC 0x00560050 _$E339
// FUNCTION: STBC 0x00560060 _$E338
// FUNCTION: STBC 0x00560070 _$E344
// FUNCTION: STBC 0x00560080 _$E343
// FUNCTION: STBC 0x00560090 _$E348
// FUNCTION: STBC 0x005600a0 _$E347
// FUNCTION: STBC 0x005600b0 _$E353
// FUNCTION: STBC 0x005600c0 _$E352
// FUNCTION: STBC 0x005600d0 _$E357
// FUNCTION: STBC 0x005600e0 _$E356
// FUNCTION: STBC 0x005600f0 _$E361
// FUNCTION: STBC 0x00560100 _$E360
// FUNCTION: STBC 0x00560110 _$E366
// FUNCTION: STBC 0x00560120 _$E365
// FUNCTION: STBC 0x00560130 _$E370
// FUNCTION: STBC 0x00560140 _$E369
// FUNCTION: STBC 0x00560150 _$E375
// FUNCTION: STBC 0x00560160 _$E374
// FUNCTION: STBC 0x00560170 _$E379
// FUNCTION: STBC 0x00560180 _$E378
// FUNCTION: STBC 0x00560190 _$E383
// FUNCTION: STBC 0x005601a0 _$E382
// FUNCTION: STBC 0x005601b0 _$E388
// FUNCTION: STBC 0x005601c0 _$E387
// FUNCTION: STBC 0x005601d0 _$E393
// FUNCTION: STBC 0x005601e0 _$E392
// FUNCTION: STBC 0x005601f0 _$E397
// FUNCTION: STBC 0x00560200 _$E396
// FUNCTION: STBC 0x00560210 _$E401
// FUNCTION: STBC 0x00560220 _$E400
// FUNCTION: STBC 0x00560230 _$E406
// FUNCTION: STBC 0x00560240 _$E405
// FUNCTION: STBC 0x00560250 _$E410
// FUNCTION: STBC 0x00560260 _$E409
// FUNCTION: STBC 0x00560270 _$E414
// FUNCTION: STBC 0x00560280 _$E413
// FUNCTION: STBC 0x00560290 _$E418
// FUNCTION: STBC 0x005602a0 _$E417
// FUNCTION: STBC 0x005602b0 _$E422
// FUNCTION: STBC 0x005602c0 _$E421
// FUNCTION: STBC 0x005602d0 _$E431
// FUNCTION: STBC 0x005602e0 _$E430
// FUNCTION: STBC 0x005602f0 _$E436
// FUNCTION: STBC 0x00560300 _$E435
// FUNCTION: STBC 0x00560310 _$E440
// FUNCTION: STBC 0x00560320 _$E439
// FUNCTION: STBC 0x00560330 _$E445
// FUNCTION: STBC 0x00560340 _$E444
// FUNCTION: STBC 0x00560350 _$E450
// FUNCTION: STBC 0x00560360 _$E449
// FUNCTION: STBC 0x005603a0 _$E520
// FUNCTION: STBC 0x005603b0 _$E519
// FUNCTION: STBC 0x005603c0 _$E525
// FUNCTION: STBC 0x005603d0 _$E524
// FUNCTION: STBC 0x005603e0 _$E529
// FUNCTION: STBC 0x005603f0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0055e230 _$E584
// FUNCTION: STBC 0x0055e240 _$E580
// FUNCTION: STBC 0x0055e250 _$E583
// FUNCTION: STBC 0x0055e260 _$E581

// DATA: STBC 0x008e4e1c
float CloakingSubsystem::cloakTime = 5.0f;

// DATA: STBC 0x008e4e20
float CloakingSubsystem::shieldDelay = 1.0f;

// DATA: STBC 0x0098b850
TGEventHandlerTable CloakingSubsystem::classHandlers;

/*
================
CloakingSubsystem::GetProperty
================
*/
// FUNCTION: STBC 0x0055e220
CloakingSubsystemProperty *CloakingSubsystem::GetProperty( void ) {
	return (CloakingSubsystemProperty *)property;
}

/*
================
CloakingSubsystem::Cast

The object as a CloakingSubsystem; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0055e280
CloakingSubsystem *CloakingSubsystem::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_CLOAKING_SUBSYSTEM ) ) {
		return (CloakingSubsystem *)object;
	}
	return NULL;
}

/*
================
CloakingSubsystem::CloakingSubsystem

A device that starts decloaked. One created locally, rather than for an
object a packet describes, starts off.
================
*/
// FUNCTION: STBC 0x0055e2b0
CloakingSubsystem::CloakingSubsystem( long id ) : PoweredSubsystem( id ) {
	cloaked = false;
	tryingToCloak = false;
	cloakState = 0;
	cloakTimeElapsed = 0.0f;
	if ( g_kUtopiaModule.IsMultiplayer() ) {
		if ( !g_kUtopiaModule.IsProcessingPackets() && id == 0 ) {
			TurnOff();
		}
	} else if ( id == 0 ) {
		TurnOff();
	}
	powerMode = POWER_MODE_STEAL_FROM_RESERVE;
}

/*
================
CloakingSubsystem::~CloakingSubsystem
================
*/
// FUNCTION: STBC 0x0055e430
// FUNCTION: STBC 0x0055e400 ??_GCloakingSubsystem@@UAEPAXI@Z
CloakingSubsystem::~CloakingSubsystem( void ) {
}

/*
================
CloakingSubsystem::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0055e4a0
void CloakingSubsystem::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&CloakingSubsystem::StartCloakingHandler, "CloakingSubsystem::StartCloakingHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&CloakingSubsystem::StopCloakingHandler, "CloakingSubsystem::StopCloakingHandler" );
}

/*
================
CloakingSubsystem::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0055e4d0
void CloakingSubsystem::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_START_CLOAKING, "CloakingSubsystem::StartCloakingHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_STOP_CLOAKING, "CloakingSubsystem::StopCloakingHandler" );
}

/*
================
CloakingSubsystem::Update

A cloak or decloak in progress advances by the time, as a fraction of the
cloak time, and completes at either end. A device that is on then starts the
cloak it is trying to make, ends the one it no longer wants, or gives up a
cloak whose power has dropped.
================
*/
// FUNCTION: STBC 0x0055e500
void CloakingSubsystem::Update( float deltaTime ) {
	PoweredSubsystem::Update( deltaTime );
	float fraction;
	switch ( cloakState ) {
	case 2:
		cloakTimeElapsed += deltaTime;
		fraction = cloakTimeElapsed / cloakTime;
		if ( fraction >= 1.0f ) {
			fraction = 1.0f;
			CompleteCloak();
		}
		ApplyCloakFraction( fraction );
		break;
	case 5:
		cloakTimeElapsed -= deltaTime;
		fraction = cloakTimeElapsed / cloakTime;
		if ( fraction <= 0.0f ) {
			fraction = 0.0f;
			CompleteDecloak();
		}
		ApplyCloakFraction( fraction );
		break;
	}
	if ( !IsOn() ) {
		// BUG: redundant: the subsystem was already updated above
		PoweredSubsystem::Update( deltaTime );
		return;
	}
	bool notCloaking = !( IsCloaking() || cloakState == 3 );
	bool notDecloaking = !( IsDecloaking() || cloakState == 0 );
	if ( tryingToCloak == true && notCloaking ) {
		StartTransition( true );
		return;
	}
	if ( tryingToCloak || !notDecloaking ) {
		if ( cloakState == CLOAK_STATE_CLOAKED && powerPercentage < 0.8f ) {
			StopCloaking();
		} else {
			return;
		}
	}
	StartTransition( false );
}

/*
================
CloakingSubsystem::ApplyCloakFraction

The cloak is part-way done: the player's ambient light follows the fraction,
and the ship's tree fades by what is left.
================
*/
// FUNCTION: STBC 0x0055e640
void CloakingSubsystem::ApplyCloakFraction( float fraction ) {
	if ( fraction >= 0.0f && fraction <= 1.0f ) {
		ShipClass *ship = GetParentShip();
		if ( ship == Game::GetCurrentPlayer() ) {
			ambientLight->SetDimmer( fraction / 3.0f );
		}
		SetFadeAlpha( 1.0f - fraction, ship->GetNiObject() );
	}
}

/*
================
CloakingSubsystem::MakeShipCloakable

Makes the ship's tree cloakable. The player's ship, whose model stays
visible, is also lit by an ambient light of its own that fades in with the
cloak.
================
*/
// FUNCTION: STBC 0x0055e6b0
void CloakingSubsystem::MakeShipCloakable( void ) {
	ShipClass *ship = GetParentShip();
	ship->AddClonedModel();
	NiAVObject *object = ship->GetNiObject();
	PrepareFade( object );
	object->UpdateProperties();
	if ( ship == Game::GetCurrentPlayer() ) {
		if ( ambientLight == NULL ) {
			ambientLight = new NiAmbientLight;
		}
		ambientLight->SetDimmer( 0.0f );
		ambientLight->AttachAffectedNode( NiDynamicCast( NiNode, object ) );
		object->UpdateEffects();
	}
}

/*
================
CloakingSubsystem::UndoShipCloakable

The decloak's end: the ship's tree gives up what the cloak did to it, and
the ambient light lets go of the nodes it lit.
================
*/
// FUNCTION: STBC 0x0055e800
void CloakingSubsystem::UndoShipCloakable( void ) {
	ShipClass *ship = GetParentShip();
	ship->RemoveClonedModel();
	if ( ambientLight != NULL ) {
		ambientLight->DetachAllAffectedNodes();
	}
	ship->GetNiObject()->UpdateProperties();
	ship->MarkGeometryChanged( NULL );
}

/*
================
CloakingSubsystem::PrepareFade

Makes the tree fade-able: every triangle shape gets white vertex colours
when it has none, alpha blending, a texture mode and a vertex colour
property that takes the colours into the lighting.
================
*/
// FUNCTION: STBC 0x0055e840
void CloakingSubsystem::PrepareFade( NiObject *object ) {
	NiTriShape *shape = NiDynamicCast( NiTriShape, object );
	if ( shape ) {
		NiGeometryData *data = shape->GetShapeData();
		unsigned short count = data->GetVertexCount();
		if ( !data->GetColors() ) {
			NiColorA *colors = new NiColorA[count];
			unsigned int textureSets = data->GetTextureSets();
			data->SetData( count, data->GetVertices(), data->GetNormals(), colors, data->GetTextures() );
			data->SetTextureSets( textureSets );
			for ( unsigned short i = 0; i < count; i++ ) {
				colors[i] = NiColorA::WHITE;
			}
			NiAlphaProperty *newAlpha = new NiAlphaProperty;
			newAlpha->SetAlphaBlending( true );
			shape->AttachProperty( newAlpha );
		}
		NiAlphaProperty *alpha = NiDynamicCast( NiAlphaProperty, shape->GetProperty( NiAlphaProperty::GetType() ) );
		if ( !alpha ) {
			alpha = new NiAlphaProperty;
			shape->AttachProperty( alpha );
		}
		alpha->SetAlphaBlending( true );

		NiTextureModeProperty *textureMode = NiDynamicCast( NiTextureModeProperty, shape->GetProperty( NiTextureModeProperty::GetType() ) );
		if ( !textureMode ) {
			textureMode = new NiTextureModeProperty;
			shape->AttachProperty( textureMode );
		}
		textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE_VERTEX );

		NiVertexColorProperty *vertexColor = NiDynamicCast( NiVertexColorProperty, shape->GetProperty( NiVertexColorProperty::GetType() ) );
		if ( !vertexColor ) {
			vertexColor = new NiVertexColorProperty;
			shape->AttachProperty( vertexColor );
		}
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_AMB_DIFF );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E_A_D );
	}
	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			PrepareFade( node->GetAt( i ) );
		}
	}
}

/*
================
CloakingSubsystem::SetFadeAlpha

Sets the alpha of every vertex colour in the tree for the fade: flickering
while the cloak is under way. The player's ship is kept visible by a
floor.
================
*/
// FUNCTION: STBC 0x0055ee10
void CloakingSubsystem::SetFadeAlpha( float fraction, NiObject *object ) {
	NiTriShape *shape = NiDynamicCast( NiTriShape, object );
	if ( shape != NULL ) {
		NiGeometryData *data = shape->GetShapeData();
		unsigned short count = data->GetVertexCount();
		NiColorA *colors = data->GetColors();
		if ( colors != NULL ) {
			if ( GetParentShip() == Game::GetCurrentPlayer() ) {
				if ( count > 0 ) {
					float alpha = fraction;
					for ( unsigned short i = 0; i < count; i++ ) {
						if ( IsCloaking() || IsCloaked() == true ) {
							if ( fraction > 0.4f ) {
								alpha = ( fraction - 0.4f ) + NiUnitRandom() * 0.4f;
							} else {
								alpha = NiUnitRandom() * 0.4f;
							}
							alpha = alpha * fraction;
						}
						if ( IsDecloaking() ) {
							alpha = ( ( fraction * 1.4f - 0.4f ) + NiUnitRandom() * 0.4f ) * fraction;
						}
						// BUG: the floor is added to alpha itself: outside the cloak's states
						// it builds up from vertex to vertex
						alpha = alpha + 0.3f;
						if ( alpha > 1.0f ) {
							alpha = 1.0f;
						} else if ( alpha < 0.0f ) {
							alpha = 0.0f;
						}
						colors[i].a = alpha;
					}
				}
			} else {
				if ( count > 0 ) {
					float alpha = fraction;
					for ( unsigned short i = 0; i < count; i++ ) {
						if ( IsCloaking() || IsCloaked() == true ) {
							if ( fraction > 0.4f ) {
								alpha = ( fraction - 0.4f ) + NiUnitRandom() * 0.4f;
							} else {
								alpha = NiUnitRandom() * 0.4f;
							}
							alpha = alpha * fraction;
						}
						if ( IsDecloaking() ) {
							alpha = ( ( fraction * 1.4f - 0.4f ) + NiUnitRandom() * 0.4f ) * fraction;
							if ( alpha > 1.0f ) {
								alpha = 1.0f;
							} else if ( alpha < 0.0f ) {
								alpha = 0.0f;
							}
						}
						colors[i].a = alpha;
					}
				}
			}
			shape->GetShapeData()->IncRevisionID();
		}
	}
	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			SetFadeAlpha( fraction, node->GetAt( i ) );
		}
	}
}

/*
================
CloakingSubsystem::SetParentShip
================
*/
// FUNCTION: STBC 0x0055f0d0
void CloakingSubsystem::SetParentShip( ShipClass *ship ) {
	PoweredSubsystem::SetParentShip( ship );
	SetPowerWanted( 0.0f );
}

/*
================
CloakingSubsystem::StartTransition

Starts the cloak (true) or the decloak (false). A cloak that can start is a
sequence: the shields go off, and after the shield delay the ship is told
the cloak is beginning. False when the device is disabled. A decloak tells
the ship at once.
================
*/
// FUNCTION: STBC 0x0055f110
bool CloakingSubsystem::StartTransition( bool cloak ) {
	ShipClass *ship = parentShip;
	if ( cloak == true ) {
		if ( IsDisabled() == true ) {
			return false;
		}
		TGSequence *sequence = new TGSequence;
		TGSequence *shieldsOff = NULL;
		if ( ship->GetShields() != NULL ) {
			shieldsOff = new TGSequence;
			TGBoolEvent *shieldEvent = new TGBoolEvent;
			shieldEvent->SetBool( false );
			shieldEvent->SetEventType( ET_SHIELDS_SET_STATE );
			shieldEvent->SetSource( this );
			shieldEvent->SetDestination( parentShip->GetShields() );
			shieldsOff->AddCompletedEvent( shieldEvent );
			sequence->AddAction( shieldsOff );
		}
		TGSequence *begin = new TGSequence;
		TGEvent *event = new TGEvent;
		event->SetSource( this );
		event->SetDestination( parentShip );
		event->SetEventType( ET_CLOAK_BEGINNING );
		begin->AddCompletedEvent( event );
		if ( shieldsOff != NULL ) {
			sequence->AddAction( begin, shieldsOff, shieldDelay );
		} else {
			sequence->AddAction( begin );
		}
		sequence->Play();
		if ( cloakState != 5 ) {
			cloakTimeElapsed = 0.0f;
		}
		cloakState = 2;
		BeginCloak();
	} else {
		TGEvent *event = new TGEvent;
		event->SetSource( this );
		event->SetDestination( ship );
		event->SetEventType( ET_DECLOAK_BEGINNING );
		g_kEventManager.AddEvent( event );
		if ( cloakState != 2 ) {
			cloakTimeElapsed = cloakTime;
		}
		cloakState = 5;
		BeginDecloak();
	}
	return true;
}

/*
================
CloakingSubsystem::StartCloaking

Switches the device on; the ship tries to cloak.
================
*/
// FUNCTION: STBC 0x0055f360
void CloakingSubsystem::StartCloaking( void ) {
	TurnOn();
	tryingToCloak = true;
}

/*
================
CloakingSubsystem::StopCloaking

A device that is cloaking or cloaked announces the change; either way it
is switched off.
================
*/
// FUNCTION: STBC 0x0055f380
void CloakingSubsystem::StopCloaking( void ) {
	if ( IsCloaking() || cloaked == true ) {
		StartTransition( false );
	}
	tryingToCloak = false;
	TurnOff();
}

/*
================
CloakingSubsystem::InstantCloak

A device that is not cloaked switches on and cloaks at once: the ship is
hidden, except for the player's, and the shields go off.
================
*/
// FUNCTION: STBC 0x0055f3e0
void CloakingSubsystem::InstantCloak( void ) {
	ShipClass *ship = GetParentShip();
	if ( cloaked != true ) {
		StartCloaking();
		MakeShipCloakable();
		if ( ship != Game::GetCurrentPlayer() ) {
			ship->GetNiObject()->SetAppCulled( true );
		}
		TGSequence *sequence = new TGSequence;
		if ( GetParentShip()->GetShields() != NULL ) {
			TGSequence *shieldsOff = new TGSequence;
			TGBoolEvent *shieldEvent = new TGBoolEvent;
			shieldEvent->SetBool( false );
			shieldEvent->SetEventType( ET_SHIELDS_SET_STATE );
			shieldEvent->SetSource( this );
			shieldEvent->SetDestination( GetParentShip()->GetShields() );
			shieldsOff->AddCompletedEvent( shieldEvent );
			sequence->AddAction( shieldsOff );
		}
		sequence->Play();
		TGEvent *event = new TGEvent;
		event->SetSource( this );
		event->SetDestination( GetParentShip() );
		event->SetEventType( ET_CLOAK_COMPLETED );
		g_kEventManager.AddEvent( event );
		cloakState = CLOAK_STATE_CLOAKED;
		cloaked = true;
	}
}

/*
================
CloakingSubsystem::InstantDecloak

A cloaked device stops cloaking and the ship is shown again, except for
the player's, whose model was never hidden. The ship is told that it has
decloaked.
================
*/
// FUNCTION: STBC 0x0055f560
void CloakingSubsystem::InstantDecloak( void ) {
	if ( cloaked ) {
		StopCloaking();
		ShipClass *ship = GetParentShip();
		cloaked = false;
		if ( ship != Game::GetCurrentPlayer() ) {
			ship->GetNiObject()->SetAppCulled( false );
		}
		TGEvent *event = new TGEvent;
		event->SetSource( this );
		event->SetDestination( GetParentShip() );
		event->SetEventType( ET_DECLOAK_COMPLETED );
		g_kEventManager.AddEvent( event );
	}
}

/*
================
CloakingSubsystem::ReapplyCloak

While the ship is cloaked, cloaking or decloaking, makes its tree cloakable
again and reapplies the fade for the cloak's progress
(WarpEngineSubsystem::TransitionToState calls it).
================
*/
// FUNCTION: STBC 0x0055f5f0
void CloakingSubsystem::ReapplyCloak( void ) {
	if ( cloaked || IsCloaking() || IsDecloaking() ) {
		MakeShipCloakable();
		float fraction = cloakTimeElapsed / cloakTime;
		if ( fraction >= 1.0f ) {
			fraction = 1.0f;
		}
		ApplyCloakFraction( fraction );
	}
}

/*
================
CloakingSubsystem::BeginCloak

The cloak starts: the ship is made cloakable and the cloak sound plays
from its node in the region of its set.
================
*/
// FUNCTION: STBC 0x0055f660
void CloakingSubsystem::BeginCloak( void ) {
	MakeShipCloakable();
	cloakState = 2;
	SetClass *set = GetParentShip()->GetContainingSet();
	if ( set != NULL ) {
		TGSoundRegion *region = TGSoundRegion::GetRegion( set->GetName() );
		if ( region != NULL ) {
			TGSound *sound = g_kSoundManager.GetSound( "Cloak" );
			if ( sound != NULL ) {
				sound->AttachToNode( GetParentShip()->GetNode() );
				region->AddSound( sound );
				sound->Play( true );
			}
		}
	}
}

/*
================
CloakingSubsystem::CompleteCloak

The cloak is complete: the ship is told, and its model is hidden, except for
the player's.
================
*/
// FUNCTION: STBC 0x0055f6d0
void CloakingSubsystem::CompleteCloak( void ) {
	ShipClass *ship = GetParentShip();
	cloakState = CLOAK_STATE_CLOAKED;
	TGEvent *event = new TGEvent;
	event->SetSource( this );
	event->SetDestination( ship );
	event->SetEventType( ET_CLOAK_COMPLETED );
	g_kEventManager.AddEvent( event );
	if ( ship != Game::GetCurrentPlayer() ) {
		ship->GetNiObject()->SetAppCulled( true );
	}
	cloaked = true;
}

/*
================
CloakingSubsystem::BeginDecloak

The decloak starts: the ship's model shows again, except for the player's,
and the uncloak sound plays from its node.
================
*/
// FUNCTION: STBC 0x0055f770
void CloakingSubsystem::BeginDecloak( void ) {
	ShipClass *ship = GetParentShip();
	cloaked = false;
	if ( ship != Game::GetCurrentPlayer() ) {
		ship->GetNiObject()->SetAppCulled( false );
	}
	cloakState = 5;
	SetClass *set = ship->GetContainingSet();
	if ( set != NULL ) {
		TGSoundRegion *region = TGSoundRegion::GetRegion( set->GetName() );
		if ( region != NULL ) {
			TGSound *sound = g_kSoundManager.GetSound( "Uncloak" );
			if ( sound != NULL ) {
				sound->AttachToNode( GetParentShip()->GetNode() );
				region->AddSound( sound );
				sound->Play( true );
			}
		}
	}
}

/*
================
CloakingSubsystem::CompleteDecloak

The decloak is complete: the ship is told. A ship with shields has them
switched back on after the shield delay, and the shields are asked for power
if they have none wanted.
================
*/
// FUNCTION: STBC 0x0055f7f0
void CloakingSubsystem::CompleteDecloak( void ) {
	cloakState = 0;
	TGEvent *event = new TGEvent;
	event->SetSource( this );
	event->SetDestination( GetParentShip() );
	event->SetEventType( ET_DECLOAK_COMPLETED );
	g_kEventManager.AddEvent( event );

	ShieldClass *shields = GetParentShip()->GetShields();
	if ( shields != NULL ) {
		TGBoolEvent *shieldEvent = new TGBoolEvent;
		shieldEvent->SetSource( this );
		shieldEvent->SetDestination( shields );
		shieldEvent->SetBool( true );
		shieldEvent->SetEventType( ET_SHIELDS_SET_STATE );
		TGTimer *timer = new TGTimer;
		timer->SetTimerStart( g_kUtopiaModule.GetGameTime() + shieldDelay );
		timer->SetEvent( shieldEvent );
		g_kTimerManager.AddTimer( timer );
		if ( shields->GetPowerPercentageWanted() <= 0.0f ) {
			shields->SetPowerPercentageWanted( 1.0f );
		}
	}
	UndoShipCloakable();
}

/*
================
CloakingSubsystem::TurnOff

Switching off a device that is cloaked, or trying to, stops the cloaking.
================
*/
// FUNCTION: STBC 0x0055f930
void CloakingSubsystem::TurnOff( void ) {
	if ( IsOn() ) {
		PoweredSubsystem::TurnOff();
		if ( cloakState == CLOAK_STATE_CLOAKED || tryingToCloak == true ) {
			StopCloaking();
			StartTransition( false );
		}
	}
}

/*
================
CloakingSubsystem::WriteNetState

After PoweredSubsystem's state, whether the subsystem is trying to cloak.
================
*/
// FUNCTION: STBC 0x0055f970
void CloakingSubsystem::WriteNetState( TGStream *stream ) {
	PoweredSubsystem::WriteNetState( stream );

	stream->WriteBool( tryingToCloak );
	stream->GetPos();
}

/*
================
CloakingSubsystem::ReadNetState

Reads what WriteNetState writes.
================
*/
// FUNCTION: STBC 0x0055f9a0
void CloakingSubsystem::ReadNetState( TGStream *stream ) {
	PoweredSubsystem::ReadNetState( stream );

	tryingToCloak = stream->ReadBool();
	stream->GetPos();
}

/*
================
CloakingSubsystem::StartCloakingHandler

The ship tries to cloak. unknownB8 is clear while the change is made.
================
*/
// FUNCTION: STBC 0x0055f9d0
void CloakingSubsystem::StartCloakingHandler( TGEvent *event ) {
	unknownB8 = false;
	tryingToCloak = true;
	StartTransition( true );
	unknownB8 = true;
	CallNextHandler( event );
}

/*
================
CloakingSubsystem::StopCloakingHandler

The ship stops trying to cloak. unknownB8 is clear while the change is made.
================
*/
// FUNCTION: STBC 0x0055fa00
void CloakingSubsystem::StopCloakingHandler( TGEvent *event ) {
	unknownB8 = false;
	tryingToCloak = false;
	StartTransition( false );
	unknownB8 = true;
	CallNextHandler( event );
}

/*
================
CloakingSubsystem::Serialize
================
*/
// FUNCTION: STBC 0x0055fa30
bool CloakingSubsystem::Serialize( TGStream *stream ) {
	if ( !PoweredSubsystem::Serialize( stream ) ) {
		return false;
	}

	stream->WriteBool( cloaked );
	stream->WriteBool( tryingToCloak );
	stream->WriteLong( cloakState );
	stream->WriteFloat( cloakTimeElapsed );
	stream->WriteBool( unknownB8 );
	return true;
}

/*
================
CloakingSubsystem::UnSerialize
================
*/
// FUNCTION: STBC 0x0055faa0
bool CloakingSubsystem::UnSerialize( TGStream *stream ) {
	if ( !PoweredSubsystem::UnSerialize( stream ) ) {
		return false;
	}

	cloaked = stream->ReadBool();
	tryingToCloak = stream->ReadBool();
	cloakState = stream->ReadLong();
	cloakTimeElapsed = stream->ReadFloat();
	unknownB8 = stream->ReadBool();
	return true;
}

/*
================
CloakingSubsystem::RestoreCloakState

A cloaked device is cloaked again at once; one caught cloaking or
decloaking is snapped to the start of that transition, keeping
cloakTimeElapsed.
================
*/
// FUNCTION: STBC 0x0055fb00
void CloakingSubsystem::RestoreCloakState( void ) {
	if ( cloaked ) {
		cloaked = false;
		InstantCloak();
		return;
	}

	float savedTime = cloakTimeElapsed;
	if ( cloakState == 2 ) {
		InstantDecloak();
		StartCloaking();
	} else if ( cloakState == 5 ) {
		InstantCloak();
		StopCloaking();
	}
	cloakTimeElapsed = savedTime;
}
