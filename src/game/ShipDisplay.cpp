/*
===============================================================================

	ShipDisplay.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ShipDisplay.h"
#include "Game.h"
#include "PyEmbed.h"
#include "SetClass.h"
#include "ShipClass.h"
#include "STColors.h"
#include "STFillGauge.h"
#include "ShieldsDisplay.h"
#include "DamageDisplay.h"
#include "ShipSubsystem.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x005478a0 _$E619
// FUNCTION: STBC 0x005478c0 _$E618

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00546910 _$E87
// FUNCTION: STBC 0x00546920 _$E86
// FUNCTION: STBC 0x00546930 _$E91
// FUNCTION: STBC 0x00546940 _$E90
// FUNCTION: STBC 0x00546950 _$E111
// FUNCTION: STBC 0x00546960 _$E110
// FUNCTION: STBC 0x00546970 _$E115
// FUNCTION: STBC 0x00546980 _$E114
// FUNCTION: STBC 0x00546990 _$E119
// FUNCTION: STBC 0x005469a0 _$E118
// FUNCTION: STBC 0x005469b0 _$E123
// FUNCTION: STBC 0x005469c0 _$E122
// FUNCTION: STBC 0x00546c30 _$E129
// FUNCTION: STBC 0x00546c40 _$E128
// FUNCTION: STBC 0x005470c0 _$E140
// FUNCTION: STBC 0x005470d0 _$E139
// FUNCTION: STBC 0x005470e0 _$E154
// FUNCTION: STBC 0x005470f0 _$E153
// FUNCTION: STBC 0x00547100 _$E159
// FUNCTION: STBC 0x00547110 _$E158
// FUNCTION: STBC 0x00547120 _$E168
// FUNCTION: STBC 0x00547130 _$E167
// FUNCTION: STBC 0x00547140 _$E172
// FUNCTION: STBC 0x00547150 _$E171
// FUNCTION: STBC 0x00547160 _$E179
// FUNCTION: STBC 0x00547170 _$E178
// FUNCTION: STBC 0x00547180 _$E186
// FUNCTION: STBC 0x00547190 _$E185
// FUNCTION: STBC 0x005471a0 _$E196
// FUNCTION: STBC 0x005471b0 _$E195
// FUNCTION: STBC 0x005471c0 _$E200
// FUNCTION: STBC 0x005471d0 _$E199
// FUNCTION: STBC 0x005471e0 _$E205
// FUNCTION: STBC 0x005471f0 _$E204
// FUNCTION: STBC 0x00547200 _$E210
// FUNCTION: STBC 0x00547210 _$E209
// FUNCTION: STBC 0x00547220 _$E219
// FUNCTION: STBC 0x00547230 _$E218
// FUNCTION: STBC 0x00547240 _$E223
// FUNCTION: STBC 0x00547250 _$E222
// FUNCTION: STBC 0x00547260 _$E230
// FUNCTION: STBC 0x00547270 _$E229
// FUNCTION: STBC 0x00547280 _$E234
// FUNCTION: STBC 0x00547290 _$E233
// FUNCTION: STBC 0x005472a0 _$E240
// FUNCTION: STBC 0x005472b0 _$E239
// FUNCTION: STBC 0x005472c0 _$E244
// FUNCTION: STBC 0x005472d0 _$E243
// FUNCTION: STBC 0x005472e0 _$E248
// FUNCTION: STBC 0x005472f0 _$E247
// FUNCTION: STBC 0x00547300 _$E252
// FUNCTION: STBC 0x00547310 _$E251
// FUNCTION: STBC 0x00547320 _$E256
// FUNCTION: STBC 0x00547330 _$E255
// FUNCTION: STBC 0x00547340 _$E260
// FUNCTION: STBC 0x00547350 _$E259
// FUNCTION: STBC 0x00547360 _$E264
// FUNCTION: STBC 0x00547370 _$E263
// FUNCTION: STBC 0x00547380 _$E268
// FUNCTION: STBC 0x00547390 _$E267
// FUNCTION: STBC 0x005473a0 _$E272
// FUNCTION: STBC 0x005473b0 _$E271
// FUNCTION: STBC 0x005473c0 _$E276
// FUNCTION: STBC 0x005473d0 _$E275
// FUNCTION: STBC 0x005473e0 _$E281
// FUNCTION: STBC 0x005473f0 _$E280
// FUNCTION: STBC 0x00547400 _$E286
// FUNCTION: STBC 0x00547410 _$E285
// FUNCTION: STBC 0x00547420 _$E290
// FUNCTION: STBC 0x00547430 _$E289
// FUNCTION: STBC 0x00547440 _$E295
// FUNCTION: STBC 0x00547450 _$E294
// FUNCTION: STBC 0x00547460 _$E299
// FUNCTION: STBC 0x00547470 _$E298
// FUNCTION: STBC 0x00547480 _$E303
// FUNCTION: STBC 0x00547490 _$E302
// FUNCTION: STBC 0x005474a0 _$E307
// FUNCTION: STBC 0x005474b0 _$E306
// FUNCTION: STBC 0x005474c0 _$E311
// FUNCTION: STBC 0x005474d0 _$E310
// FUNCTION: STBC 0x005474e0 _$E316
// FUNCTION: STBC 0x005474f0 _$E315
// FUNCTION: STBC 0x00547500 _$E320
// FUNCTION: STBC 0x00547510 _$E319
// FUNCTION: STBC 0x00547520 _$E324
// FUNCTION: STBC 0x00547530 _$E323
// FUNCTION: STBC 0x00547540 _$E328
// FUNCTION: STBC 0x00547550 _$E327
// FUNCTION: STBC 0x00547560 _$E334
// FUNCTION: STBC 0x00547570 _$E333
// FUNCTION: STBC 0x00547580 _$E339
// FUNCTION: STBC 0x00547590 _$E338
// FUNCTION: STBC 0x005475a0 _$E344
// FUNCTION: STBC 0x005475b0 _$E343
// FUNCTION: STBC 0x005475c0 _$E348
// FUNCTION: STBC 0x005475d0 _$E347
// FUNCTION: STBC 0x005475e0 _$E353
// FUNCTION: STBC 0x005475f0 _$E352
// FUNCTION: STBC 0x00547600 _$E357
// FUNCTION: STBC 0x00547610 _$E356
// FUNCTION: STBC 0x00547620 _$E361
// FUNCTION: STBC 0x00547630 _$E360
// FUNCTION: STBC 0x00547640 _$E366
// FUNCTION: STBC 0x00547650 _$E365
// FUNCTION: STBC 0x00547660 _$E370
// FUNCTION: STBC 0x00547670 _$E369
// FUNCTION: STBC 0x00547680 _$E375
// FUNCTION: STBC 0x00547690 _$E374
// FUNCTION: STBC 0x005476a0 _$E379
// FUNCTION: STBC 0x005476b0 _$E378
// FUNCTION: STBC 0x005476c0 _$E383
// FUNCTION: STBC 0x005476d0 _$E382
// FUNCTION: STBC 0x005476e0 _$E388
// FUNCTION: STBC 0x005476f0 _$E387
// FUNCTION: STBC 0x00547700 _$E393
// FUNCTION: STBC 0x00547710 _$E392
// FUNCTION: STBC 0x00547720 _$E397
// FUNCTION: STBC 0x00547730 _$E396
// FUNCTION: STBC 0x00547740 _$E401
// FUNCTION: STBC 0x00547750 _$E400
// FUNCTION: STBC 0x00547760 _$E406
// FUNCTION: STBC 0x00547770 _$E405
// FUNCTION: STBC 0x00547780 _$E410
// FUNCTION: STBC 0x00547790 _$E409
// FUNCTION: STBC 0x005477a0 _$E414
// FUNCTION: STBC 0x005477b0 _$E413
// FUNCTION: STBC 0x005477c0 _$E418
// FUNCTION: STBC 0x005477d0 _$E417
// FUNCTION: STBC 0x005477e0 _$E422
// FUNCTION: STBC 0x005477f0 _$E421
// FUNCTION: STBC 0x00547800 _$E431
// FUNCTION: STBC 0x00547810 _$E430
// FUNCTION: STBC 0x00547820 _$E436
// FUNCTION: STBC 0x00547830 _$E435
// FUNCTION: STBC 0x00547840 _$E440
// FUNCTION: STBC 0x00547850 _$E439
// FUNCTION: STBC 0x00547860 _$E445
// FUNCTION: STBC 0x00547870 _$E444
// FUNCTION: STBC 0x00547880 _$E450
// FUNCTION: STBC 0x00547890 _$E449
// FUNCTION: STBC 0x005478d0 _$E520
// FUNCTION: STBC 0x005478e0 _$E519
// FUNCTION: STBC 0x005478f0 _$E525
// FUNCTION: STBC 0x00547900 _$E524
// FUNCTION: STBC 0x00547910 _$E529
// FUNCTION: STBC 0x00547920 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00546890 _$E36
// FUNCTION: STBC 0x005468a0 _$E33
// FUNCTION: STBC 0x005468b0 _$E35
// FUNCTION: STBC 0x005468c0 _$E34
// FUNCTION: STBC 0x005468d0 _$E42
// FUNCTION: STBC 0x005468e0 _$E39
// FUNCTION: STBC 0x005468f0 _$E41
// FUNCTION: STBC 0x00546900 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x005469d0 _$E606
// FUNCTION: STBC 0x005469e0 _$E602
// FUNCTION: STBC 0x005469f0 _$E605
// FUNCTION: STBC 0x00546a00 _$E603
// DATA: STBC 0x0098aa00
TGEventHandlerTable ShipDisplay::classHandlers;

/*
================
ShipDisplay::Cast

The object as a ShipDisplay; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00546A20
ShipDisplay *ShipDisplay::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_SHIP_DISPLAY ) ) {
		return (ShipDisplay *)object;
	}
	return NULL;
}

/*
================
ShipDisplay::ShipDisplay

A window showing no ship yet; the scripts build its parts, and the health
gauge they make shows the ship's combined condition.
================
*/
// FUNCTION: STBC 0x00546a50 ??0ShipDisplay@@QAE@XZ
ShipDisplay::ShipDisplay( void ) : STStylizedWindow( "StylizedWindow", "NormalStyle", NULL, 0.0f, 0.0f, NULL, false, 0.0f, 0.0f, &g_kInterfaceBorderColor ) {
	shipID = 0;
	shieldsDisplay = NULL;
	damageDisplay = NULL;
	healthGauge = NULL;
	TGPane::GetFirstChild()->SetNotBatchChildPolys( true );
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.ShipDisplay", "Create", NULL, NULL, "(O)", self );
	Py_DECREF( self );
	STFillGauge *gauge = healthGauge;
	gauge->valueFunction = (GaugeValueFunction)&ShipSubsystem::GetCombinedConditionPercentage;
	gauge->maxFunction = NULL;
	flags |= TGUIO_NO_FOCUS | TGUIO_ALWAYS_HANDLE_EVENTS;
}

/*
================
ShipDisplay::ResizeUI

Has the scripts redo the display's sizes.
================
*/
// FUNCTION: STBC 0x00546C50
void ShipDisplay::ResizeUI( void ) {
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.ShipDisplay", "ResizeUI", NULL, NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
ShipDisplay::RepositionUI

Has the scripts redo the display's layout.
================
*/
// FUNCTION: STBC 0x00546C90
void ShipDisplay::RepositionUI( void ) {
	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.ShipDisplay", "RepositionUI", NULL, NULL, "(O)", self );
	Py_DECREF( self );
}

/*
================
ShipDisplay::SetShipID

Stops listening to the ship shown, has the scripts show the ship with the
ID, and listens to that ship's destruction and to ships leaving a set.
================
*/
// FUNCTION: STBC 0x00546CD0
void ShipDisplay::SetShipID( long id ) {
	if ( shipID != 0 ) {
		ShipClass *oldShip = ShipClass::GetObjectByID( NULL, shipID );
		g_kEventManager.RemoveBroadcastHandler( ET_OBJECT_DESTROYED, this, "ShipDisplay::HandleShipDestroyed", oldShip );
		g_kEventManager.RemoveBroadcastHandler( ET_EXITED_SET, this, "ShipDisplay::HandleShipExitedSet" );
	}

	PyObject *self = GetPythonInstance();
	PyEmbed::CallFunction( "Tactical.Interface.ShipDisplay", "SetShipID", NULL, NULL, "Oi", self, id );
	Py_DECREF( self );

	if ( shipID != 0 ) {
		ShipClass *ship = ShipClass::GetObjectByID( NULL, shipID );
		g_kEventManager.AddBroadcastMethodHandler( ET_OBJECT_DESTROYED, this, "ShipDisplay::HandleShipDestroyed", ship );
		g_kEventManager.AddBroadcastMethodHandler( ET_EXITED_SET, this, "ShipDisplay::HandleShipExitedSet" );
	}
}

/*
================
ShipDisplay::AddTargetChangeEvent

Listens to the player changing target.
================
*/
// FUNCTION: STBC 0x00546DC0
void ShipDisplay::AddTargetChangeEvent( void ) {
	ShipClass *player = ShipClass::Cast( Game::GetCurrentGame()->GetPlayer() );
	g_kEventManager.AddBroadcastMethodHandler( ET_TARGET_WAS_CHANGED, this, "ShipDisplay::HandleChangeTarget", player );
}

/*
================
ShipDisplay::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00546df0
void ShipDisplay::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ShipDisplay::HandleShipDestroyed, "ShipDisplay::HandleShipDestroyed" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ShipDisplay::HandleShipExitedSet, "ShipDisplay::HandleShipExitedSet" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ShipDisplay::HandleChangeTarget, "ShipDisplay::HandleChangeTarget" );
}

/*
================
ShipDisplay::RegisterHandlers

The display's handlers are added for each instance, not to the class's table.
================
*/
// FUNCTION: STBC 0x00546e30
void ShipDisplay::RegisterHandlers( void ) {
}

/*
================
ShipDisplay::HandleShipDestroyed

The ship shown is gone: shows none.
================
*/
// FUNCTION: STBC 0x00546e40
void ShipDisplay::HandleShipDestroyed( TGEvent *event ) {
	SetShipID( 0 );
	CallNextHandler( event );
}

/*
================
ShipDisplay::HandleShipExitedSet

Shows no ship when it no longer lies in the set of the player's ship.
================
*/
// FUNCTION: STBC 0x00546e60
void ShipDisplay::HandleShipExitedSet( TGEvent *event ) {
	if ( Game::GetCurrentGame() == NULL ) {
		CallNextHandler( event );
		return;
	}
	ShipClass *player = ShipClass::Cast( Game::GetCurrentGame()->GetPlayer() );
	ObjectClass *ship = ObjectClass::GetObjectByID( NULL, GetShipID() );
	if ( player == NULL || player->GetContainingSet() != ship->GetContainingSet() ) {
		SetShipID( 0 );
	}
	CallNextHandler( event );
}

/*
================
ShipDisplay::HandleChangeTarget

Shows the player's new target, or no ship when the target is none.
================
*/
// FUNCTION: STBC 0x00546ec0
void ShipDisplay::HandleChangeTarget( TGEvent *event ) {
	ShipClass *player = Game::GetCurrentGame()->GetPlayer();
	if ( player != NULL ) {
		ShipClass *target = ShipClass::Cast( player->GetTarget() );
		if ( target != NULL ) {
			SetShipID( target->GetObjID() );
		} else {
			SetShipID( 0 );
		}
	}
	CallNextHandler( event );
}

/*
================
ShipDisplay::Serialize

The window, then the ship's ID and the IDs of the parts.
================
*/
// FUNCTION: STBC 0x00546f00
bool ShipDisplay::Serialize( TGStream *stream ) {
	if ( !STStylizedWindow::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( shipID );
	stream->WriteID( GetSavedID( shieldsDisplay ) );
	stream->WriteID( GetSavedID( damageDisplay ) );
	stream->WriteID( GetSavedID( healthGauge ) );
	return true;
}

/*
================
ShipDisplay::UnSerialize

The window, then the ship's ID and the IDs of the parts.
================
*/
// FUNCTION: STBC 0x00546f90
bool ShipDisplay::UnSerialize( TGStream *stream ) {
	if ( !STStylizedWindow::UnSerialize( stream ) ) {
		return false;
	}
	shipID = stream->ReadID();
	shieldsDisplay = (ShieldsDisplay *)stream->ReadID();
	damageDisplay = (DamageDisplay *)stream->ReadID();
	healthGauge = (STFillGauge *)stream->ReadID();
	return true;
}

/*
================
ShipDisplay::FixUpPointers

BUG: looks for the object of ID 0 once for each part that is set, not for
the part's saved ID, so a part that was saved fails the fix-up whenever there
is an object of ID 0.
================
*/
// FUNCTION: STBC 0x00546ff0 ?FixUpPointers@ShipDisplay@@UAE_NXZ
bool ShipDisplay::FixUpPointers( void ) {
	if ( !TGUIObject::FixUpPointers() ) {
		return false;
	}
	if ( shieldsDisplay != NULL && TGObject::GetTGObjectPtr( 0 ) != NULL ) {
		return false;
	}
	if ( damageDisplay != NULL && TGObject::GetTGObjectPtr( 0 ) != NULL ) {
		return false;
	}
	if ( healthGauge != NULL && TGObject::GetTGObjectPtr( 0 ) != NULL ) {
		return false;
	}
	return true;
}

/*
================
ShipDisplay::PostFixUp

The parts' pointers are the objects of the saved IDs.
================
*/
// FUNCTION: STBC 0x00547060 ?PostFixUp@ShipDisplay@@UAEXXZ
void ShipDisplay::PostFixUp( void ) {
	TGUIObject::PostFixUp();
	shieldsDisplay = (ShieldsDisplay *)GetSavedObject( (long)shieldsDisplay );
	damageDisplay = (DamageDisplay *)GetSavedObject( (long)damageDisplay );
	healthGauge = (STFillGauge *)GetSavedObject( (long)healthGauge );
}
