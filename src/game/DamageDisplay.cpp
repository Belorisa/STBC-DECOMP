/*
===============================================================================

	DamageDisplay.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "DamageDisplay.h"
#include "DamageIcon.h"
#include "GraphicsModeInfo.h"
#include "ShipProperty.h"
#include "SubsystemProperty.h"
#include "TGIconGroup.h"
#include "TGIconManager.h"
#include "TGUIModule.h"
#include "EngineProperty.h"
#include "HullClass.h"
#include "PhaserBank.h"
#include "PowerSubsystem.h"
#include "PulseWeapon.h"
#include "SensorSubsystem.h"
#include "ShieldClass.h"
#include "TorpedoTube.h"
#include "PyEmbed.h"
#include "ShipClass.h"
#include "ShipDisplay.h"
#include "ShipSubsystem.h"
#include "TGEventManager.h"
#include "TGEvent.h"
#include "TGObjPtrEvent.h"
#include "TGEventHandlerTable.h"
#include "STColors.h"
#include "TGStream.h"
#include "TGTimer.h"
#include "TGTimerManager.h"
#include "UtopiaModule.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00542180 _$E561
// FUNCTION: STBC 0x005421a0 _$E560

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005403d0 _$E32
// FUNCTION: STBC 0x005403e0 _$E29
// FUNCTION: STBC 0x005403f0 _$E31
// FUNCTION: STBC 0x00540400 _$E30
// FUNCTION: STBC 0x00540410 _$E38
// FUNCTION: STBC 0x00540420 _$E35
// FUNCTION: STBC 0x00540430 _$E37
// FUNCTION: STBC 0x00540440 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00540450 _$E68
// FUNCTION: STBC 0x00540460 _$E67
// FUNCTION: STBC 0x00540470 _$E72
// FUNCTION: STBC 0x00540480 _$E71
// FUNCTION: STBC 0x00540490 _$E76
// FUNCTION: STBC 0x005404a0 _$E75
// FUNCTION: STBC 0x005404b0 _$E80
// FUNCTION: STBC 0x005404c0 _$E79
// FUNCTION: STBC 0x005404d0 _$E84
// FUNCTION: STBC 0x005404e0 _$E83
// FUNCTION: STBC 0x005404f0 _$E88
// FUNCTION: STBC 0x00540500 _$E87
// FUNCTION: STBC 0x00540a80 _$E110
// FUNCTION: STBC 0x00540a90 _$E109
// FUNCTION: STBC 0x005418a0 _$E117
// FUNCTION: STBC 0x005418b0 _$E116
// FUNCTION: STBC 0x005418c0 _$E130
// FUNCTION: STBC 0x005418d0 _$E129
// FUNCTION: STBC 0x005418e0 _$E135
// FUNCTION: STBC 0x005418f0 _$E134
// FUNCTION: STBC 0x00541900 _$E142
// FUNCTION: STBC 0x00541910 _$E141
// FUNCTION: STBC 0x00541920 _$E146
// FUNCTION: STBC 0x00541930 _$E145
// FUNCTION: STBC 0x00541940 _$E150
// FUNCTION: STBC 0x00541950 _$E149
// FUNCTION: STBC 0x00541960 _$E157
// FUNCTION: STBC 0x00541970 _$E156
// FUNCTION: STBC 0x00541980 _$E167
// FUNCTION: STBC 0x00541990 _$E166
// FUNCTION: STBC 0x005419a0 _$E171
// FUNCTION: STBC 0x005419b0 _$E170
// FUNCTION: STBC 0x005419c0 _$E176
// FUNCTION: STBC 0x005419d0 _$E175
// FUNCTION: STBC 0x005419e0 _$E188
// FUNCTION: STBC 0x005419f0 _$E187
// FUNCTION: STBC 0x00541a00 _$E192
// FUNCTION: STBC 0x00541a10 _$E191
// FUNCTION: STBC 0x00541a20 _$E196
// FUNCTION: STBC 0x00541a30 _$E195
// FUNCTION: STBC 0x00541a40 _$E203
// FUNCTION: STBC 0x00541a50 _$E202
// FUNCTION: STBC 0x00541a60 _$E207
// FUNCTION: STBC 0x00541a70 _$E206
// FUNCTION: STBC 0x00541a80 _$E213
// FUNCTION: STBC 0x00541a90 _$E212
// FUNCTION: STBC 0x00541aa0 _$E217
// FUNCTION: STBC 0x00541ab0 _$E216
// FUNCTION: STBC 0x00541ac0 _$E221
// FUNCTION: STBC 0x00541ad0 _$E220
// FUNCTION: STBC 0x00541ae0 _$E225
// FUNCTION: STBC 0x00541af0 _$E224
// FUNCTION: STBC 0x00541b00 _$E229
// FUNCTION: STBC 0x00541b10 _$E228
// FUNCTION: STBC 0x00541b20 _$E233
// FUNCTION: STBC 0x00541b30 _$E232
// FUNCTION: STBC 0x00541b40 _$E237
// FUNCTION: STBC 0x00541b50 _$E236
// FUNCTION: STBC 0x00541b60 _$E241
// FUNCTION: STBC 0x00541b70 _$E240
// FUNCTION: STBC 0x00541b80 _$E245
// FUNCTION: STBC 0x00541b90 _$E244
// FUNCTION: STBC 0x00541ba0 _$E249
// FUNCTION: STBC 0x00541bb0 _$E248
// FUNCTION: STBC 0x00541bc0 _$E253
// FUNCTION: STBC 0x00541bd0 _$E252
// FUNCTION: STBC 0x00541be0 _$E258
// FUNCTION: STBC 0x00541bf0 _$E257
// FUNCTION: STBC 0x00541c00 _$E262
// FUNCTION: STBC 0x00541c10 _$E261
// FUNCTION: STBC 0x00541c20 _$E267
// FUNCTION: STBC 0x00541c30 _$E266
// FUNCTION: STBC 0x00541c40 _$E271
// FUNCTION: STBC 0x00541c50 _$E270
// FUNCTION: STBC 0x00541c60 _$E275
// FUNCTION: STBC 0x00541c70 _$E274
// FUNCTION: STBC 0x00541c80 _$E279
// FUNCTION: STBC 0x00541c90 _$E278
// FUNCTION: STBC 0x00541ca0 _$E283
// FUNCTION: STBC 0x00541cb0 _$E282
// FUNCTION: STBC 0x00541cc0 _$E288
// FUNCTION: STBC 0x00541cd0 _$E287
// FUNCTION: STBC 0x00541ce0 _$E292
// FUNCTION: STBC 0x00541cf0 _$E291
// FUNCTION: STBC 0x00541d00 _$E296
// FUNCTION: STBC 0x00541d10 _$E295
// FUNCTION: STBC 0x00541d20 _$E300
// FUNCTION: STBC 0x00541d30 _$E299
// FUNCTION: STBC 0x00541d40 _$E306
// FUNCTION: STBC 0x00541d50 _$E305
// FUNCTION: STBC 0x00541d60 _$E311
// FUNCTION: STBC 0x00541d70 _$E310
// FUNCTION: STBC 0x00541d80 _$E316
// FUNCTION: STBC 0x00541d90 _$E315
// FUNCTION: STBC 0x00541da0 _$E320
// FUNCTION: STBC 0x00541db0 _$E319
// FUNCTION: STBC 0x00541dc0 _$E325
// FUNCTION: STBC 0x00541dd0 _$E324
// FUNCTION: STBC 0x00541de0 _$E329
// FUNCTION: STBC 0x00541df0 _$E328
// FUNCTION: STBC 0x00541e00 _$E333
// FUNCTION: STBC 0x00541e10 _$E332
// FUNCTION: STBC 0x00541e20 _$E338
// FUNCTION: STBC 0x00541e30 _$E337
// FUNCTION: STBC 0x00541e40 _$E342
// FUNCTION: STBC 0x00541e50 _$E341
// FUNCTION: STBC 0x00541e60 _$E347
// FUNCTION: STBC 0x00541e70 _$E346
// FUNCTION: STBC 0x00541ec0 _$E351
// FUNCTION: STBC 0x00541ed0 _$E350
// FUNCTION: STBC 0x00541ee0 _$E355
// FUNCTION: STBC 0x00541ef0 _$E354
// FUNCTION: STBC 0x00541f00 _$E360
// FUNCTION: STBC 0x00541f10 _$E359
// FUNCTION: STBC 0x00541f20 _$E365
// FUNCTION: STBC 0x00541f30 _$E364
// FUNCTION: STBC 0x00541f40 _$E369
// FUNCTION: STBC 0x00541f50 _$E368
// FUNCTION: STBC 0x00541f60 _$E373
// FUNCTION: STBC 0x00541f70 _$E372
// FUNCTION: STBC 0x00541f80 _$E377
// FUNCTION: STBC 0x00541f90 _$E376
// FUNCTION: STBC 0x00541fa0 _$E381
// FUNCTION: STBC 0x00541fb0 _$E380
// FUNCTION: STBC 0x00541fc0 _$E385
// FUNCTION: STBC 0x00541fd0 _$E384
// FUNCTION: STBC 0x00541fe0 _$E389
// FUNCTION: STBC 0x00541ff0 _$E388
// FUNCTION: STBC 0x00542000 _$E393
// FUNCTION: STBC 0x00542010 _$E392
// FUNCTION: STBC 0x00542020 _$E397
// FUNCTION: STBC 0x00542030 _$E396
// FUNCTION: STBC 0x00542040 _$E402
// FUNCTION: STBC 0x00542050 _$E401
// FUNCTION: STBC 0x00542060 _$E406
// FUNCTION: STBC 0x00542070 _$E405
// FUNCTION: STBC 0x00542080 _$E411
// FUNCTION: STBC 0x00542090 _$E410
// FUNCTION: STBC 0x005420a0 _$E416
// FUNCTION: STBC 0x005420b0 _$E415
// FUNCTION: STBC 0x005421b0 _$E530
// FUNCTION: STBC 0x005421c0 _$E529
// FUNCTION: STBC 0x005421d0 _$E535
// FUNCTION: STBC 0x005421e0 _$E534
// FUNCTION: STBC 0x005421f0 _$E539
// FUNCTION: STBC 0x00542200 _$E538

// The handler table's dynamic initialiser and its exit-time destructor.
// FUNCTION: STBC 0x00540510 _$E545
// FUNCTION: STBC 0x00540520 _$E541
// FUNCTION: STBC 0x00540530 _$E544
// FUNCTION: STBC 0x00540540 _$E542
// DATA: STBC 0x0098a4e8
TGEventHandlerTable DamageDisplay::classHandlers;

// The handler table's dynamic initialiser and its exit-time destructor.
// FUNCTION: STBC 0x00540560 _$E550
// FUNCTION: STBC 0x00540570 _$E547
// FUNCTION: STBC 0x00540580 _$E549
// FUNCTION: STBC 0x00540590 _$E548
// DATA: STBC 0x0098a580
TGEventHandlerTable DamageIcon::classHandlers;

// How long a damaged subsystem's icon blinks, and the blink period (invented names).
// DATA: STBC 0x00891a1c
static const float BLINK_TIME = 6.0f;
// DATA: STBC 0x00891a20
static const float BLINK_PERIOD = 1.0f;
// The damage icons are drawn at this fraction of the ship icon (invented name).
// Const, as retail keeps it in .rdata, and external: ResetPosition copies it
// to a local, which a file static's readers don't (0x5408FA).
// DATA: STBC 0x00891a24
extern const float ICON_SCALE = 0.85f;

/*
================
DamageIcon::Cast

The object as a DamageIcon; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005405b0
DamageIcon *DamageIcon::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_DAMAGE_ICON ) ) {
		return (DamageIcon *)object;
	}
	return NULL;
}

/*
================
DamageDisplay::Cast

The object as a DamageDisplay; NULL when it is none.
================
*/
// FUNCTION: STBC 0x005405E0
DamageDisplay *DamageDisplay::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_DAMAGE_DISPLAY ) ) {
		return (DamageDisplay *)object;
	}
	return NULL;
}

/*
================
DamageIcon::DamageIcon

An icon of the group for the subsystem, with no timers running.
================
*/
// FUNCTION: STBC 0x00540610 ??0DamageIcon@@QAE@PADHPAVShipSubsystem@@PAVNiColorA@@@Z
DamageIcon::DamageIcon( char *groupName, int iconNum, ShipSubsystem *subsystem_, NiColorA *color ) : TGIcon( groupName, iconNum, color ) {
	subsystem = subsystem_;
	blinkTimerID = 0;
	expireTimerID = 0;
	expireEventID = 0;
	blinking = false;
}

/*
================
DamageIcon::~DamageIcon

Takes the timers down.
================
*/
// FUNCTION: STBC 0x00540730 ??1DamageIcon@@UAE@XZ
DamageIcon::~DamageIcon() {
	if ( expireTimerID != 0 ) {
		g_kTimerManager.DeleteTimer( expireTimerID );
	}
	if ( blinkTimerID != 0 ) {
		g_kTimerManager.DeleteTimer( blinkTimerID );
	}
}

/*
================
DamageIcon::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x005407a0
void DamageIcon::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&DamageIcon::HandleExpire, "DamageIcon::HandleExpire" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&DamageIcon::HandleBlink, "DamageIcon::HandleBlink" );
}

/*
================
DamageIcon::RegisterHandlers
================
*/
// FUNCTION: STBC 0x005407d0
void DamageIcon::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_DAMAGE_ICON_EXPIRE, "DamageIcon::HandleExpire" );
	AddMethodHandlerForClass( &classHandlers, ET_DAMAGE_ICON_BLINK, "DamageIcon::HandleBlink" );
}

/*
================
DamageIcon::HandleExpire

The six seconds are over: the icon stops blinking and shows its colour for
good.
================
*/
// FUNCTION: STBC 0x00540800
void DamageIcon::HandleExpire( TGEvent *event ) {
	expireTimerID = 0;
	expireEventID = 0;
	StopBlinking();
	UpdateColor( false );
	if ( subsystem->GetConditionPercentage() <= 1.0f ) {
		SetVisible( true );
	} else {
		SetNotVisible( false );
	}
	CallNextHandler( event );
}

/*
================
DamageIcon::HandleBlink

Shows the icon when it is hidden and hides it when it shows.
================
*/
// FUNCTION: STBC 0x00540870
void DamageIcon::HandleBlink( TGEvent *event ) {
	int wasVisible = IsVisible();
	UpdateColor( false );
	if ( wasVisible ) {
		SetNotVisible( false );
	} else {
		SetVisible( true );
	}
}

/*
================
DamageIcon::ResetPosition

Puts the icon back where its subsystem's property places it on the ship's
icon: the property's position scaled to the icon pane, relative to the
ship icon's centre.
================
*/
// FUNCTION: STBC 0x005408b0 ?ResetPosition@DamageIcon@@QAEXXZ
void DamageIcon::ResetPosition( void ) {
	if ( subsystem == NULL ) {
		return;
	}
	SubsystemProperty *property = subsystem->GetProperty();
	NiPoint2 position;
	property->GetPosition2D( &position.x, &position.y );
	// MATCH-PENDING: R17, the two sizes and shipProperty as locals: only the operand order of the x alignment below shows
	// them (retail 0x5409AB); the scale's copy is retail's own (0x5408FA)
	int screenWidth = GraphicsModeInfo::GetCurrentMode()->GetWidth();
	int screenHeight = GraphicsModeInfo::GetCurrentMode()->GetHeight();
	position.x /= (unsigned int)screenWidth;
	position.y /= (unsigned int)screenHeight;
	float scale = ICON_SCALE;
	position.x *= scale;
	position.y *= scale;

	ShipClass *ship = ( (DamageDisplay *)parent )->GetShip();
	if ( ship == NULL ) {
		return;
	}
	ShipProperty *shipProperty = ship->GetShipProperty();
	if ( shipProperty == NULL ) {
		return;
	}
	int species = shipProperty->GetSpecies();
	TGIconGroup *group = g_kIconManager.GetIconGroup( "ShipIcons" );
	float iconWidth = group->GetIconScreenWidth( species ) * ICON_SCALE;
	float iconHeight = group->GetIconScreenHeight( species ) * ICON_SCALE;
	TGPane *pane = parent;
	float x = TGUIModule::PixelAlignValue( ( pane->GetWidth() - iconWidth ) * 0.5f );
	float y = TGUIModule::PixelAlignValue( ( pane->GetHeight() - iconHeight ) * 0.5f, false );
	position.x += x - pane->GetLeft();
	position.y += y - pane->GetTop();
	SetPosition( position.x - bounds.width * 0.5f, position.y - bounds.height * 0.5f, false );
}

/*
================
DamageIcon::UpdateColor

Shows the icon in the colour of its subsystem's state and hides it while the
subsystem is whole or not targetable. A damaged subsystem's icon gets the
timers that make it blink and, six seconds later, stop.
================
*/
// FUNCTION: STBC 0x00540aa0
void DamageIcon::UpdateColor( bool startTimers ) {
	float condition = subsystem->GetConditionPercentage();
	if ( condition < 1.0f && subsystem->IsTargetable() ) {
		if ( !blinking ) {
			SetVisible( true );
		}
		if ( condition <= 0.0f ) {
			SetColor( &g_kDamageDisplayDestroyedColor );
			return;
		}
		if ( subsystem->IsDisabled() == true ) {
			SetColor( &g_kDamageDisplayDisabledColor );
		} else {
			SetColor( &g_kDamageDisplayDamagedColor );
		}
		if ( startTimers == true ) {
			bool hadExpireTimer = expireTimerID != 0;
			if ( hadExpireTimer == true ) {
				StopExpireTimer();
			}

			TGEvent *expireEvent = new TGEvent;
			expireEvent->SetSource( this );
			expireEvent->SetDestination( this );
			expireEvent->SetEventType( ET_DAMAGE_ICON_EXPIRE );
			TGTimer *expireTimer = new TGTimer;
			expireTimer->SetTimerStart( g_kUtopiaModule.GetGameTime() + BLINK_TIME );
			expireTimer->SetEvent( expireEvent );
			g_kTimerManager.AddTimer( expireTimer );
			expireTimerID = expireTimer->GetObjID();
			expireEventID = expireEvent->GetObjID();

			if ( !hadExpireTimer && blinkTimerID == 0 ) {
				TGEvent *blinkEvent = new TGEvent;
				blinkEvent->SetSource( this );
				blinkEvent->SetDestination( this );
				blinkEvent->SetEventType( ET_DAMAGE_ICON_BLINK );
				TGTimer *blinkTimer = new TGTimer;
				blinkTimer->SetTimerStart( g_kUtopiaModule.GetGameTime() + BLINK_PERIOD );
				blinkTimer->SetDuration( TIMER_FOREVER );
				blinkTimer->SetDelay( BLINK_PERIOD );
				blinkTimer->SetEvent( blinkEvent );
				g_kTimerManager.AddTimer( blinkTimer );
				blinkTimerID = blinkTimer->GetObjID();
				blinking = true;
			}
		}
	} else {
		SetNotVisible( false );
	}
}

/*
================
DamageIcon::StopBlinking
================
*/
// FUNCTION: STBC 0x00540ce0
void DamageIcon::StopBlinking( void ) {
	if ( blinkTimerID != 0 ) {
		TGTimer *timer = TGTimer::GetTGTimerPtr( blinkTimerID );
		if ( timer != NULL ) {
			g_kTimerManager.DeleteTimer( timer );
		}
	}
	blinkTimerID = 0;
	blinking = false;
}

/*
================
DamageIcon::StopExpireTimer

Deletes the expire timer, or its event when the timer has gone off already.
================
*/
// FUNCTION: STBC 0x00540d10
void DamageIcon::StopExpireTimer( void ) {
	if ( expireTimerID != 0 ) {
		TGTimer *timer = TGTimer::GetTGTimerPtr( expireTimerID );
		if ( timer != NULL ) {
			g_kTimerManager.DeleteTimer( timer );
		} else {
			g_kEventManager.RemoveQueuedEvent( expireEventID );
		}
	}
	expireTimerID = 0;
	expireEventID = 0;
}

/*
================
DamageIcon::Serialize

The icon, then the subsystem's ID, the timers and the blink flag.
================
*/
// FUNCTION: STBC 0x00540d60 ?Serialize@DamageIcon@@UAE_NPAVTGStream@@@Z
bool DamageIcon::Serialize( TGStream *stream ) {
	if ( !TGIcon::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( subsystem != NULL ? subsystem->GetObjID() : 0 );
	stream->WriteID( blinkTimerID );
	stream->WriteID( expireTimerID );
	stream->WriteID( expireEventID );
	stream->WriteBool( blinking );
	return true;
}

/*
================
DamageIcon::UnSerialize

The icon, then the subsystem's ID, the timers and the blink flag.
================
*/
// FUNCTION: STBC 0x00540dd0 ?UnSerialize@DamageIcon@@UAE_NPAVTGStream@@@Z
bool DamageIcon::UnSerialize( TGStream *stream ) {
	if ( !TGIcon::UnSerialize( stream ) ) {
		return false;
	}
	subsystem = (ShipSubsystem *)stream->ReadID();
	blinkTimerID = stream->ReadID();
	expireTimerID = stream->ReadID();
	expireEventID = stream->ReadID();
	blinking = stream->ReadBool();
	return true;
}

/*
================
DamageIcon::FixUpPointers

The saved subsystem ID must name an object that still exists.
================
*/
// FUNCTION: STBC 0x00540e30 ?FixUpPointers@DamageIcon@@UAE_NXZ
bool DamageIcon::FixUpPointers( void ) {
	if ( !TGIcon::FixUpPointers() ) {
		return false;
	}
	if ( subsystem != NULL && TGObject::GetTGObjectPtr( (long)subsystem ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
DamageIcon::PostFixUp

The subsystem pointer is the object of the saved ID.
================
*/
// FUNCTION: STBC 0x00540e60 ?PostFixUp@DamageIcon@@UAEXXZ
void DamageIcon::PostFixUp( void ) {
	TGIcon::PostFixUp();
	subsystem = subsystem != NULL ? (ShipSubsystem *)TGObject::GetTGObjectPtr( (long)subsystem ) : NULL;
}

/*
================
DamageDisplay::DamageDisplay

An empty pane of the given size that takes no focus and draws its icons in
one batch.
================
*/
// FUNCTION: STBC 0x00540e90 ??0DamageDisplay@@QAE@MM@Z
DamageDisplay::DamageDisplay( float width, float height ) : TGPane( 0 ), damageIcons( 2 ) {
	timerID = 0;
	Resize( width, height, false );
	SetNoFocus();
	SetBatchChildPolys( false );
}

/*
================
DamageDisplay::~DamageDisplay

Takes the icons and the timer down.
================
*/
// FUNCTION: STBC 0x00541000 ??1DamageDisplay@@UAE@XZ
DamageDisplay::~DamageDisplay() {
	RemoveEvents();
}

/*
================
DamageDisplay::GetShip

The ship the ship display above shows.
================
*/
// FUNCTION: STBC 0x00541090
ShipClass *DamageDisplay::GetShip( void ) {
	ShipDisplay *shipDisplay = (ShipDisplay *)GetConceptualParent();
	if ( shipDisplay == NULL ) {
		return NULL;
	}
	return ShipClass::GetObjectByID( NULL, shipDisplay->GetShipID() );
}

/*
================
DamageDisplay::AddEvents

Listens to the ship's subsystems and starts a timer that sends the display
a refresh event each second (name invented: RemoveEvents' counterpart, which
removes what it adds).
================
*/
// FUNCTION: STBC 0x005410B0
void DamageDisplay::AddEvents( void ) {
	ShipClass *ship = GetShip();
	if ( ship != NULL ) {
		g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_DAMAGED, this, "DamageDisplay::HandleSubsystemEvents", ship );
		g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_DISABLED, this, "DamageDisplay::HandleSubsystemEvents", ship );
		g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_OPERATIONAL, this, "DamageDisplay::HandleSubsystemEvents", ship );
		g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_DESTROYED, this, "DamageDisplay::HandleSubsystemEvents", ship );

		TGTimer *timer = new TGTimer;
		// MATCH-PENDING: R17, the game time in a local used once: only the schedule shows it (the event's size is pushed at 0x54117A, after the timer's stores)
		float now = g_kUtopiaModule.GetGameTime();
		timer->SetTimerStart( now );
		timer->SetDuration( TIMER_FOREVER );
		timer->SetDelay( 1.0f );
		TGEvent *event = new TGEvent;
		event->SetEventType( ET_DAMAGE_DISPLAY_REFRESH );
		event->SetDestination( this );
		timer->SetEvent( event );
		timerID = timer->GetObjID();
		g_kTimerManager.AddTimer( timer );
	}
}

/*
================
DamageDisplay::RemoveEvents

Deletes the timer and stops listening to the ship's subsystems.
================
*/
// FUNCTION: STBC 0x005411E0
void DamageDisplay::RemoveEvents( void ) {
	if ( timerID != 0 ) {
		g_kTimerManager.DeleteTimer( timerID );
		timerID = 0;
	}

	ShipClass *ship = GetShip();
	if ( ship != NULL ) {
		g_kEventManager.RemoveBroadcastHandler( ET_SUBSYSTEM_DAMAGED, this, "DamageDisplay::HandleSubsystemEvents", ship );
		g_kEventManager.RemoveBroadcastHandler( ET_SUBSYSTEM_DISABLED, this, "DamageDisplay::HandleSubsystemEvents", ship );
		g_kEventManager.RemoveBroadcastHandler( ET_SUBSYSTEM_OPERATIONAL, this, "DamageDisplay::HandleSubsystemEvents", ship );
		g_kEventManager.RemoveBroadcastHandler( ET_SUBSYSTEM_DESTROYED, this, "DamageDisplay::HandleSubsystemEvents", ship );
	}
}

/*
================
DamageDisplay::ResizeUI

Has the scripts redo the display's sizes.
================
*/
// FUNCTION: STBC 0x00541290
void DamageDisplay::ResizeUI( void ) {
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.DamageDisplay", "ResizeUI", NULL, NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
DamageDisplay::RepositionUI

Puts every damage icon back at its place, then lays the pane out.
================
*/
// FUNCTION: STBC 0x005412D0
void DamageDisplay::RepositionUI( void ) {
	unsigned int numChildren = GetNumChildren();
	for ( unsigned int i = 0; i < numChildren; i++ ) {
		( (DamageIcon *)GetNthChild( i ) )->ResetPosition();
	}
	Layout();
}

/*
================
DamageDisplay::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00541310
void DamageDisplay::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&DamageDisplay::HandleSubsystemEvents, "DamageDisplay::HandleSubsystemEvents" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&DamageDisplay::HandleDamageDisplayRefresh, "DamageDisplay::HandleDamageDisplayRefresh" );
}

/*
================
DamageDisplay::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00541340
void DamageDisplay::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_DAMAGE_DISPLAY_REFRESH, "DamageDisplay::HandleDamageDisplayRefresh" );
}

/*
================
DamageDisplay::HandleSubsystemEvents

A subsystem of the ship being damaged, disabled, made operational or
destroyed recolours its icon; damage starts the icon blinking.
================
*/
// FUNCTION: STBC 0x00541360
void DamageDisplay::HandleSubsystemEvents( TGEvent *event ) {
	bool damaged = false;
	ShipSubsystem *subsystem = NULL;
	switch ( event->GetEventType() ) {
	case ET_SUBSYSTEM_DAMAGED:
		subsystem = ShipSubsystem::Cast( ( (TGObjPtrEvent *)event )->GetObjPtr() );
		damaged = true;
		break;
	case ET_SUBSYSTEM_DISABLED:
	case ET_SUBSYSTEM_OPERATIONAL:
	case ET_SUBSYSTEM_DESTROYED:
		subsystem = ShipSubsystem::Cast( event->GetSource() );
		break;
	}
	if ( subsystem != NULL ) {
		NiTListIterator pos = damageIcons.GetHeadPos();
		while ( pos ) {
			DamageIcon *icon = damageIcons.GetNext( pos );
			if ( icon != NULL && icon->GetSubsystem() == subsystem ) {
				icon->UpdateColor( damaged );
				break;
			}
		}
	}
	CallNextHandler( event );
}

/*
================
DamageDisplay::HandleDamageDisplayRefresh

The display's timer recolours every icon.
================
*/
// FUNCTION: STBC 0x005413f0
void DamageDisplay::HandleDamageDisplayRefresh( TGEvent *event ) {
	NiTListIterator pos = damageIcons.GetHeadPos();
	while ( pos ) {
		DamageIcon *icon = damageIcons.GetNext( pos );
		if ( icon != NULL ) {
			icon->UpdateColor( false );
		}
	}
	CallNextHandler( event );
}

/*
================
DamageDisplay::UpdateForNewShip

Throws the icons away; when the ship display above has a ship, shows the new
ship's icons and listens to its subsystems, and when it has none hides the
display.
================
*/
// FUNCTION: STBC 0x00541420
void DamageDisplay::UpdateForNewShip( void ) {
	ShipDisplay *shipDisplay = (ShipDisplay *)GetConceptualParent();
	if ( shipDisplay != NULL ) {
		KillChildren();
		damageIcons.RemoveAll();
		if ( shipDisplay->GetShipID() == 0 ) {
			SetNotVisible( false );
			return;
		}
		RebuildIcons();
		RemoveEvents();
		AddEvents();
	}
}

/*
================
DamageDisplay::RebuildIcons

Throws the icons away and makes one for every subsystem of the ship, the
children of each included (name invented).
================
*/
// FUNCTION: STBC 0x005414B0
void DamageDisplay::RebuildIcons( void ) {
	NiTListIterator pos = damageIcons.GetHeadPos();
	while ( pos ) {
		DamageIcon *icon = damageIcons.GetNext( pos );
		if ( icon != NULL && icon->GetParent() != NULL ) {
			icon->GetParent()->DeleteChild( icon, false );
		}
	}
	damageIcons.RemoveAll();

	ShipClass *ship = GetShip();
	if ( ship != NULL ) {
		NiTListIterator subsystemPos = ship->GetSubsystemList().GetHeadPos();
		while ( subsystemPos ) {
			AddSubsystemIcons( ship->GetSubsystemList().GetNext( subsystemPos ) );
		}
	}
}

/*
================
DamageDisplay::AddSubsystemIcons

The subsystem's icon, placed and coloured, then the children's.
================
*/
// FUNCTION: STBC 0x00541550
void DamageDisplay::AddSubsystemIcons( ShipSubsystem *subsystem ) {
	if ( GetConceptualParent() != NULL && GetShip() != NULL ) {
		DamageIcon *icon = new DamageIcon( "DamageIcons", GetIconNumber( subsystem ), subsystem, NULL );
		damageIcons.AddTail( icon );
		AddChild( icon, 0.0f, 0.0f, false );
		icon->ResetPosition();
		icon->UpdateColor( false );
		for ( int i = 0; i < subsystem->GetNumChildSubsystems(); i++ ) {
			ShipSubsystem *child = subsystem->GetChildSubsystem( i );
			if ( child != NULL ) {
				AddSubsystemIcons( child );
			}
		}
	}
}

/*
================
DamageDisplay::GetIconNumber

The number of the subsystem's icon in the "DamageIcons" group, by its kind.
================
*/
// FUNCTION: STBC 0x00541660
int DamageDisplay::GetIconNumber( ShipSubsystem *subsystem ) {
	if ( subsystem->IsTypeOf( CT_HULL_SUBSYSTEM ) ) {
		return DamageIcon::DI_HULL;
	}
	if ( subsystem->IsTypeOf( CT_PHASER_BANK ) ) {
		return DamageIcon::DI_PHASER;
	}
	if ( subsystem->IsTypeOf( CT_POWER_SUBSYSTEM ) ) {
		return DamageIcon::DI_POWER;
	}
	if ( subsystem->IsTypeOf( CT_SENSOR_SUBSYSTEM ) ) {
		return DamageIcon::DI_SENSOR;
	}
	if ( subsystem->IsTypeOf( CT_SHIELD_SUBSYSTEM ) ) {
		return DamageIcon::DI_SHIELD;
	}
	if ( subsystem->IsTypeOf( CT_TORPEDO_TUBE ) ) {
		return DamageIcon::DI_TORPEDO;
	}
	if ( subsystem->IsTypeOf( CT_PULSE_WEAPON ) ) {
		return DamageIcon::DI_DISRUPTOR;
	}
	EngineProperty *engine = EngineProperty::Cast( subsystem->GetProperty() );
	if ( engine != NULL ) {
		return engine->GetEngineType() != EngineProperty::EP_IMPULSE ? DamageIcon::DI_WARP : DamageIcon::DI_IMPULSE;
	}
	return DamageIcon::DI_SYSTEM;
}

/*
================
DamageDisplay::Serialize

The pane, then the icons: a flag per entry, and the icon itself when there is one.
================
*/
// FUNCTION: STBC 0x00541730 ?Serialize@DamageDisplay@@UAE_NPAVTGStream@@@Z
bool DamageDisplay::Serialize( TGStream *stream ) {
	if ( !TGPane::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( damageIcons.GetSize() );
	NiTListIterator pos = damageIcons.GetHeadPos();
	while ( pos ) {
		DamageIcon *icon = damageIcons.GetNext( pos );
		if ( icon != NULL ) {
			stream->WriteBool( true );
			icon->Serialize( stream );
		} else {
			stream->WriteBool( false );
		}
	}
	return true;
}

/*
================
DamageDisplay::UnSerialize

The pane, then the icons: a flag per entry, and the icon itself when there is one.
================
*/
// FUNCTION: STBC 0x00541790 ?UnSerialize@DamageDisplay@@UAE_NPAVTGStream@@@Z
bool DamageDisplay::UnSerialize( TGStream *stream ) {
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	int count = stream->ReadLong();
	for ( int i = 0; i < count; i++ ) {
		if ( stream->ReadBool() == true ) {
			DamageIcon *icon = (DamageIcon *)UnSerializeObject( stream, 0 );
			damageIcons.AddTail( icon );
		} else {
			damageIcons.AddTail( NULL );
		}
	}
	return true;
}
