/*
===============================================================================

	NamedReticleWindow.cpp

	The reticle with a name: the target reticles the map window adds.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ReticleWindow.h"
#include "BaseObjectClass.h"
#include "GraphicsModeInfo.h"
#include "ObjectGroup.h"
#include "SensorSubsystem.h"
#include "STColors.h"
#include "Game.h"
#include "ShipClass.h"
#include "HullClass.h"
#include "ReticleManagerWindow.h"
#include "SetManager.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00511410 _$E605
// FUNCTION: STBC 0x00511430 _$E604

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0050fdf0 _$E87
// FUNCTION: STBC 0x0050fe00 _$E86
// FUNCTION: STBC 0x0050fe10 _$E91
// FUNCTION: STBC 0x0050fe20 _$E90
// FUNCTION: STBC 0x0050fe30 _$E111
// FUNCTION: STBC 0x0050fe40 _$E110
// FUNCTION: STBC 0x005102f0 _$E115
// FUNCTION: STBC 0x00510300 _$E114
// FUNCTION: STBC 0x00510830 _$E119
// FUNCTION: STBC 0x00510840 _$E118
// FUNCTION: STBC 0x00510850 _$E123
// FUNCTION: STBC 0x00510860 _$E122
// FUNCTION: STBC 0x00510b40 _$E129
// FUNCTION: STBC 0x00510b50 _$E128
// FUNCTION: STBC 0x00510c30 _$E140
// FUNCTION: STBC 0x00510c40 _$E139
// FUNCTION: STBC 0x00510c50 _$E154
// FUNCTION: STBC 0x00510c60 _$E153
// FUNCTION: STBC 0x00510c70 _$E159
// FUNCTION: STBC 0x00510c80 _$E158
// FUNCTION: STBC 0x00510c90 _$E168
// FUNCTION: STBC 0x00510ca0 _$E167
// FUNCTION: STBC 0x00510cb0 _$E172
// FUNCTION: STBC 0x00510cc0 _$E171
// FUNCTION: STBC 0x00510cd0 _$E179
// FUNCTION: STBC 0x00510ce0 _$E178
// FUNCTION: STBC 0x00510cf0 _$E186
// FUNCTION: STBC 0x00510d00 _$E185
// FUNCTION: STBC 0x00510d10 _$E196
// FUNCTION: STBC 0x00510d20 _$E195
// FUNCTION: STBC 0x00510d30 _$E200
// FUNCTION: STBC 0x00510d40 _$E199
// FUNCTION: STBC 0x00510d50 _$E205
// FUNCTION: STBC 0x00510d60 _$E204
// FUNCTION: STBC 0x00510d70 _$E210
// FUNCTION: STBC 0x00510d80 _$E209
// FUNCTION: STBC 0x00510d90 _$E219
// FUNCTION: STBC 0x00510da0 _$E218
// FUNCTION: STBC 0x00510db0 _$E223
// FUNCTION: STBC 0x00510dc0 _$E222
// FUNCTION: STBC 0x00510dd0 _$E230
// FUNCTION: STBC 0x00510de0 _$E229
// FUNCTION: STBC 0x00510df0 _$E234
// FUNCTION: STBC 0x00510e00 _$E233
// FUNCTION: STBC 0x00510e10 _$E240
// FUNCTION: STBC 0x00510e20 _$E239
// FUNCTION: STBC 0x00510e30 _$E244
// FUNCTION: STBC 0x00510e40 _$E243
// FUNCTION: STBC 0x00510e50 _$E248
// FUNCTION: STBC 0x00510e60 _$E247
// FUNCTION: STBC 0x00510e70 _$E252
// FUNCTION: STBC 0x00510e80 _$E251
// FUNCTION: STBC 0x00510e90 _$E256
// FUNCTION: STBC 0x00510ea0 _$E255
// FUNCTION: STBC 0x00510eb0 _$E260
// FUNCTION: STBC 0x00510ec0 _$E259
// FUNCTION: STBC 0x00510ed0 _$E264
// FUNCTION: STBC 0x00510ee0 _$E263
// FUNCTION: STBC 0x00510ef0 _$E268
// FUNCTION: STBC 0x00510f00 _$E267
// FUNCTION: STBC 0x00510f10 _$E272
// FUNCTION: STBC 0x00510f20 _$E271
// FUNCTION: STBC 0x00510f30 _$E276
// FUNCTION: STBC 0x00510f40 _$E275
// FUNCTION: STBC 0x00510f50 _$E281
// FUNCTION: STBC 0x00510f60 _$E280
// FUNCTION: STBC 0x00510f70 _$E286
// FUNCTION: STBC 0x00510f80 _$E285
// FUNCTION: STBC 0x00510f90 _$E290
// FUNCTION: STBC 0x00510fa0 _$E289
// FUNCTION: STBC 0x00510fb0 _$E295
// FUNCTION: STBC 0x00510fc0 _$E294
// FUNCTION: STBC 0x00510fd0 _$E299
// FUNCTION: STBC 0x00510fe0 _$E298
// FUNCTION: STBC 0x00510ff0 _$E303
// FUNCTION: STBC 0x00511000 _$E302
// FUNCTION: STBC 0x00511010 _$E307
// FUNCTION: STBC 0x00511020 _$E306
// FUNCTION: STBC 0x00511030 _$E311
// FUNCTION: STBC 0x00511040 _$E310
// FUNCTION: STBC 0x00511050 _$E316
// FUNCTION: STBC 0x00511060 _$E315
// FUNCTION: STBC 0x00511070 _$E320
// FUNCTION: STBC 0x00511080 _$E319
// FUNCTION: STBC 0x00511090 _$E324
// FUNCTION: STBC 0x005110a0 _$E323
// FUNCTION: STBC 0x005110b0 _$E328
// FUNCTION: STBC 0x005110c0 _$E327
// FUNCTION: STBC 0x005110d0 _$E334
// FUNCTION: STBC 0x005110e0 _$E333
// FUNCTION: STBC 0x005110f0 _$E339
// FUNCTION: STBC 0x00511100 _$E338
// FUNCTION: STBC 0x00511110 _$E344
// FUNCTION: STBC 0x00511120 _$E343
// FUNCTION: STBC 0x00511130 _$E348
// FUNCTION: STBC 0x00511140 _$E347
// FUNCTION: STBC 0x00511150 _$E353
// FUNCTION: STBC 0x00511160 _$E352
// FUNCTION: STBC 0x00511170 _$E357
// FUNCTION: STBC 0x00511180 _$E356
// FUNCTION: STBC 0x00511190 _$E361
// FUNCTION: STBC 0x005111a0 _$E360
// FUNCTION: STBC 0x005111b0 _$E366
// FUNCTION: STBC 0x005111c0 _$E365
// FUNCTION: STBC 0x005111d0 _$E370
// FUNCTION: STBC 0x005111e0 _$E369
// FUNCTION: STBC 0x005111f0 _$E375
// FUNCTION: STBC 0x00511200 _$E374
// FUNCTION: STBC 0x00511210 _$E379
// FUNCTION: STBC 0x00511220 _$E378
// FUNCTION: STBC 0x00511230 _$E383
// FUNCTION: STBC 0x00511240 _$E382
// FUNCTION: STBC 0x00511250 _$E388
// FUNCTION: STBC 0x00511260 _$E387
// FUNCTION: STBC 0x00511270 _$E393
// FUNCTION: STBC 0x00511280 _$E392
// FUNCTION: STBC 0x00511290 _$E397
// FUNCTION: STBC 0x005112a0 _$E396
// FUNCTION: STBC 0x005112b0 _$E401
// FUNCTION: STBC 0x005112c0 _$E400
// FUNCTION: STBC 0x005112d0 _$E406
// FUNCTION: STBC 0x005112e0 _$E405
// FUNCTION: STBC 0x005112f0 _$E410
// FUNCTION: STBC 0x00511300 _$E409
// FUNCTION: STBC 0x00511310 _$E414
// FUNCTION: STBC 0x00511320 _$E413
// FUNCTION: STBC 0x00511330 _$E418
// FUNCTION: STBC 0x00511340 _$E417
// FUNCTION: STBC 0x00511350 _$E422
// FUNCTION: STBC 0x00511360 _$E421
// FUNCTION: STBC 0x00511370 _$E431
// FUNCTION: STBC 0x00511380 _$E430
// FUNCTION: STBC 0x00511390 _$E436
// FUNCTION: STBC 0x005113a0 _$E435
// FUNCTION: STBC 0x005113b0 _$E440
// FUNCTION: STBC 0x005113c0 _$E439
// FUNCTION: STBC 0x005113d0 _$E445
// FUNCTION: STBC 0x005113e0 _$E444
// FUNCTION: STBC 0x005113f0 _$E450
// FUNCTION: STBC 0x00511400 _$E449
// FUNCTION: STBC 0x00511470 _$E520
// FUNCTION: STBC 0x00511480 _$E519
// FUNCTION: STBC 0x00511490 _$E525
// FUNCTION: STBC 0x005114a0 _$E524
// FUNCTION: STBC 0x005114b0 _$E529
// FUNCTION: STBC 0x005114c0 _$E528

// The icons of the reticle's bars in the LCARS icon group (invented names).
#define RETICLE_BAR_ICON		200
#define RETICLE_FRAME_ICON		0x78

// The bars' height in pixels (invented name).
#define RETICLE_BAR_PIXELS		3.0f

// The name and bars' layout, in pixels (invented names).
#define RETICLE_TEXT_GAP		3.0f	// between the arrow and the name
#define RETICLE_BAR_OFFSET		73.0f	// the bars' left edge from the reticle's, left of the arrow
#define RETICLE_BAR_WIDTH		70.0f
#define RETICLE_BAR_GAP			5.0f	// between the reticle and the bars above it
#define RETICLE_NAME_RAISE		7.0f

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0050fd80 _$E33
// FUNCTION: STBC 0x0050fda0 _$E34
// FUNCTION: STBC 0x0050fd90 _$E35
// FUNCTION: STBC 0x0050fd70 _$E36
// FUNCTION: STBC 0x0050fdc0 _$E39
// FUNCTION: STBC 0x0050fde0 _$E40
// FUNCTION: STBC 0x0050fdd0 _$E41
// FUNCTION: STBC 0x0050fdb0 _$E42

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0050fe60 _$E588
// FUNCTION: STBC 0x0050fe80 _$E589
// FUNCTION: STBC 0x0050fe70 _$E591
// FUNCTION: STBC 0x0050fe50 _$E592
// DATA: STBC 0x00987968
TGEventHandlerTable NamedReticleWindow::classHandlers;

/*
================
NamedReticleWindow::NamedReticleWindow

The name, two half-transparent bars in the full and the empty condition
colours, and the frame, in a pane in front of the reticle; the reticle
follows ship identification, group and name changes.
================
*/
// FUNCTION: STBC 0x0050fea0
NamedReticleWindow::NamedReticleWindow( void ) {
	namePane = new TGPane( 1.0f, 1.0f );
	namePane->AddChild( new TGParagraph( "", 1.0f, NULL, "", 0.0f, TGPF_READ_ONLY ), 0.0f, 0.0f, false );

	float pixelHeight = 1.0f / g_kIconManager.GetScreenHeight();
	char *lcarsGroup = GraphicsModeInfo::GetCurrentMode()->GetLcarsString();

	NiColorA color = g_pConditionColors[19];
	color.a = 0.5f;
	TGIcon *bar = new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color );
	bar->Resize( 0.0f, pixelHeight * RETICLE_BAR_PIXELS, false );
	namePane->AddChild( bar, 0.0f, 0.0f, false );

	color = g_pConditionColors[1];
	color.a = 0.5f;
	bar = new TGIcon( lcarsGroup, RETICLE_BAR_ICON, &color );
	bar->Resize( 0.0f, pixelHeight * RETICLE_BAR_PIXELS, false );
	namePane->AddChild( bar, 0.0f, 0.0f, false );

	namePane->AddChild( new TGIcon( lcarsGroup, RETICLE_FRAME_ICON ) );
	PrependChild( namePane );

	g_kEventManager.AddBroadcastMethodHandler( ET_SENSORS_SHIP_IDENTIFIED, this, "NamedReticleWindow::HandleShipIdentified" );
	g_kEventManager.AddBroadcastMethodHandler( ET_OBJECT_GROUP_CHANGED, this, "NamedReticleWindow::HandleObjectGroupChanged" );
	g_kEventManager.AddBroadcastMethodHandler( ET_NAME_CHANGE, this, "NamedReticleWindow::HandleNameChange" );
}

/*
================
NamedReticleWindow::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00510310
void NamedReticleWindow::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&NamedReticleWindow::HandleShipIdentified, "NamedReticleWindow::HandleShipIdentified" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&NamedReticleWindow::HandleObjectGroupChanged, "NamedReticleWindow::HandleObjectGroupChanged" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&NamedReticleWindow::HandleNameChange, "NamedReticleWindow::HandleNameChange" );
}

/*
================
NamedReticleWindow::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00510350
void NamedReticleWindow::RegisterHandlers( void ) {
}

/*
================
NamedReticleWindow::UpdateReticle

Hides the reticle when its object is gone, or is outside the rendered set
while the map is not zoomed; places it otherwise.
================
*/
// FUNCTION: STBC 0x00510360
void NamedReticleWindow::UpdateReticle( float time ) {
	if ( targetID == 0 ) {
		return;
	}
	ObjectClass *object = ObjectClass::GetObjectByID( NULL, targetID );
	if ( object == NULL ) {
		targetID = 0;
		SetNotVisible();
		return;
	}
	if ( !ReticleManagerWindow::GetReticleManagerWindow()->IsZoomed() && object->GetContainingSet() != g_kSetManager.GetRenderedSet() ) {
		SetNotVisible();
		return;
	}
	PlaceWithName( object );
}

/*
================
NamedReticleWindow::PlaceWithName

Places the reticle on the object, then its name and bars.
================
*/
// FUNCTION: STBC 0x005103d0
void NamedReticleWindow::PlaceWithName( ObjectClass *object ) {
	PlaceOnObject( object );
	LayOutName( object );
}

/*
================
NamedReticleWindow::LayOutName

Lays the name, the condition bars and the frame out around the reticle.
While the target arrow shows, the name goes beside the arrow (to the right
for the arrow's icons 0, 3 and 5, to the left otherwise, and lower for a
ship at the bottom edge) with the bars under it. Otherwise the bars go
centred above the reticle and the name above them; without a ship, the
name alone sits above the reticle. The frame covers the name.
================
*/
// FUNCTION: STBC 0x005103f0
void NamedReticleWindow::LayOutName( ObjectClass *object ) {
	TGParagraph *name = (TGParagraph *)namePane->GetNthChild( 0 );
	TGIcon *fullBar = (TGIcon *)namePane->GetNthChild( 1 );
	TGIcon *emptyBar = (TGIcon *)namePane->GetNthChild( 2 );
	TGIcon *frame = (TGIcon *)namePane->GetNthChild( 3 );
	float pixelHeight = 1.0f / g_kIconManager.GetScreenHeight();
	float nameWidth = name->GetWidth();
	float nameHeight = name->GetHeight();

	bool isShip;
	float condition;
	if ( object->IsTypeOf( CT_SHIP ) ) {
		isShip = true;
		// MATCH-PENDING: R17, the cast is held in the named local ship only for the registers: the chained Cast( object )->GetHull() takes the hull into eax where retail takes it into edx (and swaps edx/eax at the rectangle loads below); no copy or store of its own shows the local in retail
		ShipClass *ship = ShipClass::Cast( object );
		condition = ship->GetHull()->GetConditionPercentage();
	} else {
		isShip = false;
		condition = 0.0f;
	}

	if ( targetArrow->IsVisible() ) {
		float pixelWidth = 1.0f / g_kIconManager.GetScreenWidth();
		float pixelHeight = 1.0f / g_kIconManager.GetScreenHeight();
		float nameX;
		float nameY;
		float barX;
		switch ( targetArrow->GetIconNum() ) {
		case 0:
		case 3:
			barX = nameX = pixelWidth * RETICLE_TEXT_GAP + reticleRect.width + reticleRect.left;
			nameY = reticleRect.top;
			break;
		case 5:
			barX = nameX = pixelWidth * RETICLE_TEXT_GAP + reticleRect.width + reticleRect.left;
			nameY = reticleRect.top;
			if ( isShip ) {
				nameY -= pixelHeight * RETICLE_NAME_RAISE;
			}
			break;
		case 1:
		case 2:
		case 4:
			nameX = reticleRect.left - nameWidth - pixelWidth * RETICLE_TEXT_GAP;
			nameY = reticleRect.top;
			barX = reticleRect.left - pixelWidth * RETICLE_BAR_OFFSET;
			break;
		case 6:
		case 7:
			nameX = reticleRect.left - nameWidth - pixelWidth * RETICLE_TEXT_GAP;
			nameY = reticleRect.top;
			barX = reticleRect.left - pixelWidth * RETICLE_BAR_OFFSET;
			if ( isShip ) {
				nameY -= pixelHeight * RETICLE_NAME_RAISE;
			}
			break;
		}
		if ( isShip ) {
			float barWidth = pixelWidth * RETICLE_BAR_WIDTH;
			float fullWidth = barWidth * condition;
			fullBar->SetVisible();
			float barHeight = pixelHeight * RETICLE_BAR_PIXELS;
			fullBar->Resize( fullWidth, barHeight );
			float barY = pixelHeight * 2.0f + nameY + nameHeight;
			fullBar->SetPosition( barX, barY );
			emptyBar->SetVisible();
			emptyBar->Resize( barWidth - fullWidth, barHeight );
			emptyBar->SetPosition( barX, barY );
		}
		name->SetPosition( nameX, nameY );
		name->Layout();
	} else if ( isShip ) {
		float barWidth = 1.0f / g_kIconManager.GetScreenWidth() * RETICLE_BAR_WIDTH;
		float barX = ( reticleRect.width - barWidth ) * 0.5f;
		float fullWidth = barWidth * condition;
		fullBar->SetVisible();
		float barHeight = pixelHeight * RETICLE_BAR_PIXELS;
		fullBar->Resize( fullWidth, barHeight );
		float barGap = pixelHeight * RETICLE_BAR_GAP;
		fullBar->SetPosition( barX + reticleRect.left, reticleRect.top - barGap );
		emptyBar->SetVisible();
		emptyBar->Resize( barWidth - fullWidth, barHeight );
		emptyBar->SetPosition( fullWidth + barX + reticleRect.left, reticleRect.top - barGap );
		name->SetPosition( ( reticleRect.GetWidth() - nameWidth ) * 0.5f + reticleRect.GetLeft(), reticleRect.GetTop() - nameHeight - pixelHeight * RETICLE_NAME_RAISE );
	} else {
		name->SetPosition( ( reticleRect.GetWidth() - nameWidth ) * 0.5f + reticleRect.GetLeft(), reticleRect.GetTop() - nameHeight );
		name->RecalcBounds();
		fullBar->SetNotVisible();
		emptyBar->SetNotVisible();
	}
	frame->SetPosition( name->GetLeft(), name->GetTop(), false );
	frame->Resize( name->GetWidth(), name->GetHeight() );
}

/*
================
NamedReticleWindow::SetTargetID

Follows the object, and shows its name, or "Unknown" while the player's
sensors have not identified it.
================
*/
// FUNCTION: STBC 0x00510870
void NamedReticleWindow::SetTargetID( long id ) {
	TGParagraph *name = (TGParagraph *)namePane->GetNthChild( 0 );
	ObjectClass *oldTarget = ObjectClass::GetObjectByID( NULL, id );
	if ( oldTarget != NULL ) {
		g_kEventManager.RemoveBroadcastHandler( ET_SENSORS_SHIP_IDENTIFIED, this, "NamedReticleWindow::HandleShipIdentified", oldTarget );
	}
	ReticleWindow::SetTargetID( id );

	ObjectClass *object = ObjectClass::GetObjectByID( NULL, id );
	if ( object != NULL ) {
		UpdateNameColor();

		bool known = true;
		if ( Game::GetCurrentGame() != NULL ) {
			ShipClass *player = ShipClass::Cast( Game::GetCurrentGame()->GetPlayer() );
			if ( player != NULL && player != object && player->GetSensorSubsystem() != NULL ) {
				known = player->GetSensorSubsystem()->IsObjectKnown( object );
			}
		}
		TGLocalizationDatabase *database = g_kLocalizationManager.Load( "data/TGL/Ships.tgl", true );
		if ( known == true ) {
			name->SetString( &object->GetDisplayName(), false );
		} else {
			TGString *unknownName = database->GetString( "Unknown" );
			name->SetString( unknownName, false );
		}
		name->RecalcBounds( true );
		g_kLocalizationManager.Unload( database );
	}
}

/*
================
NamedReticleWindow::RecalcTextBounds

Passes the call to the reticles among the children, and lays the name out.
================
*/
// FUNCTION: STBC 0x00510980
void NamedReticleWindow::RecalcTextBounds( void ) {
	TGParagraph *name = (TGParagraph *)namePane->GetNthChild( 0 );
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) ) {
			( (ReticleWindow *)child )->RecalcTextBounds();
		}
	}
	name->RecalcBounds( false );
}

/*
================
NamedReticleWindow::HandleShipIdentified

The object the event names was identified: shows its name when it is the
reticle's.
================
*/
// FUNCTION: STBC 0x005109e0
void NamedReticleWindow::HandleShipIdentified( TGObjPtrEvent *event ) {
	ObjectClass *object = ObjectClass::Cast( event->GetObjPtr() );
	ObjectClass *target = ObjectClass::GetObjectByID( NULL, targetID );
	if ( object == target && object != NULL ) {
		TGParagraph *name = TGParagraph::Cast( namePane->GetNthChild( 0 ) );
		if ( name != NULL ) {
			name->SetString( &target->GetDisplayName(), false );
			name->RecalcBounds( true );
		}
	}
}

/*
================
NamedReticleWindow::HandleNameChange

The event's destination changed its name: shows the new one when it is the
reticle's object.
================
*/
// FUNCTION: STBC 0x00510a50
void NamedReticleWindow::HandleNameChange( TGEvent *event ) {
	ObjectClass *object = ObjectClass::Cast( event->GetDestination() );
	ObjectClass *target = ObjectClass::GetObjectByID( NULL, targetID );
	if ( object == target && object != NULL ) {
		TGParagraph *name = TGParagraph::Cast( namePane->GetNthChild( 0 ) );
		if ( name != NULL ) {
			name->SetString( &target->GetDisplayName(), false );
			name->RecalcBounds( true );
		}
	}
}

/*
================
NamedReticleWindow::Serialize
================
*/
// FUNCTION: STBC 0x00510ac0
bool NamedReticleWindow::Serialize( TGStream *stream ) {
	if ( !ReticleWindow::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( namePane != NULL ? namePane->GetObjID() : 0 );
	return true;
}

/*
================
NamedReticleWindow::UnSerialize
================
*/
// FUNCTION: STBC 0x00510b10
bool NamedReticleWindow::UnSerialize( TGStream *stream ) {
	if ( !ReticleWindow::UnSerialize( stream ) ) {
		return false;
	}
	namePane = (TGPane *)stream->ReadID();
	return true;
}

/*
================
NamedReticleWindow::FixUpPointers
================
*/
// FUNCTION: STBC 0x00510b60
bool NamedReticleWindow::FixUpPointers( void ) {
	if ( !ReticleWindow::FixUpPointers() ) {
		return false;
	}
	if ( namePane != NULL && GetTGObjectPtr( (long)namePane ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
NamedReticleWindow::PostFixUp
================
*/
// FUNCTION: STBC 0x00510b90
void NamedReticleWindow::PostFixUp( void ) {
	ReticleWindow::PostFixUp();
	namePane = ( namePane != NULL ) ? (TGPane *)GetTGObjectPtr( (long)namePane ) : NULL;
}

/*
================
NamedReticleWindow::UpdateNameColor

Colours the name with the object's affiliation.
================
*/
// FUNCTION: STBC 0x00510bc0
void NamedReticleWindow::UpdateNameColor( void ) {
	ObjectClass *object = ObjectClass::GetObjectByID( NULL, targetID );
	if ( object != NULL ) {
		TGParagraph *name = (TGParagraph *)namePane->GetNthChild( 0 );
		NiColorA color = *object->GetAffiliationColor();
		name->SetColor( &color );
	}
}

/*
================
NamedReticleWindow::HandleObjectGroupChanged

The object's group changed: the affiliation colour again.
================
*/
// FUNCTION: STBC 0x00510c20
void NamedReticleWindow::HandleObjectGroupChanged( TGEvent *event ) {
	UpdateNameColor();
}
