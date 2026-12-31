/*
===============================================================================

	TGButtonBase.cpp

===============================================================================
*/

#include <iostream>
// first: retail registers NiAccumulator (0x73EDF0) ahead of NiExtraData (0x73EE10)
#include "NiMain.h"
#include "TGButtonBase.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGKeyboardEvent.h"
#include "TGMouseEvent.h"
#include "TGRootPane.h"
#include "TGStream.h"
#include "NiPoint2.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0073ed50 _$E36
// FUNCTION: STBC 0x0073ed60 _$E33
// FUNCTION: STBC 0x0073ed70 _$E35
// FUNCTION: STBC 0x0073ed80 _$E34
// FUNCTION: STBC 0x0073ed90 _$E42
// FUNCTION: STBC 0x0073eda0 _$E39
// FUNCTION: STBC 0x0073edb0 _$E41
// FUNCTION: STBC 0x0073edc0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0073edd0 _$E75
// FUNCTION: STBC 0x0073ede0 _$E74
// FUNCTION: STBC 0x0073edf0 _$E79
// FUNCTION: STBC 0x0073ee00 _$E78
// FUNCTION: STBC 0x0073ee10 _$E99
// FUNCTION: STBC 0x0073ee20 _$E98
// FUNCTION: STBC 0x0073ee30 _$E103
// FUNCTION: STBC 0x0073ee40 _$E102
// FUNCTION: STBC 0x0073ee50 _$E107
// FUNCTION: STBC 0x0073ee60 _$E106
// FUNCTION: STBC 0x0073ee70 _$E111
// FUNCTION: STBC 0x0073ee80 _$E110
// FUNCTION: STBC 0x0073ee90 _$E117
// FUNCTION: STBC 0x0073eea0 _$E116
// FUNCTION: STBC 0x0073eeb0 _$E128
// FUNCTION: STBC 0x0073eec0 _$E127
// FUNCTION: STBC 0x0073eed0 _$E142
// FUNCTION: STBC 0x0073eee0 _$E141
// FUNCTION: STBC 0x0073eef0 _$E147
// FUNCTION: STBC 0x0073ef00 _$E146
// FUNCTION: STBC 0x0073ef10 _$E156
// FUNCTION: STBC 0x0073ef20 _$E155
// FUNCTION: STBC 0x0073ef30 _$E160
// FUNCTION: STBC 0x0073ef40 _$E159
// FUNCTION: STBC 0x0073ef50 _$E167
// FUNCTION: STBC 0x0073ef60 _$E166
// FUNCTION: STBC 0x0073ef70 _$E174
// FUNCTION: STBC 0x0073ef80 _$E173
// FUNCTION: STBC 0x0073ef90 _$E184
// FUNCTION: STBC 0x0073efa0 _$E183
// FUNCTION: STBC 0x0073efb0 _$E188
// FUNCTION: STBC 0x0073efc0 _$E187
// FUNCTION: STBC 0x0073efd0 _$E193
// FUNCTION: STBC 0x0073efe0 _$E192
// FUNCTION: STBC 0x0073eff0 _$E198
// FUNCTION: STBC 0x0073f000 _$E197
// FUNCTION: STBC 0x0073f010 _$E207
// FUNCTION: STBC 0x0073f020 _$E206
// FUNCTION: STBC 0x0073f030 _$E211
// FUNCTION: STBC 0x0073f040 _$E210
// FUNCTION: STBC 0x0073f050 _$E218
// FUNCTION: STBC 0x0073f060 _$E217
// FUNCTION: STBC 0x0073f070 _$E222
// FUNCTION: STBC 0x0073f080 _$E221
// FUNCTION: STBC 0x0073f090 _$E228
// FUNCTION: STBC 0x0073f0a0 _$E227
// FUNCTION: STBC 0x0073f0b0 _$E232
// FUNCTION: STBC 0x0073f0c0 _$E231
// FUNCTION: STBC 0x0073f0d0 _$E236
// FUNCTION: STBC 0x0073f0e0 _$E235
// FUNCTION: STBC 0x0073f0f0 _$E240
// FUNCTION: STBC 0x0073f100 _$E239
// FUNCTION: STBC 0x0073f110 _$E244
// FUNCTION: STBC 0x0073f120 _$E243
// FUNCTION: STBC 0x0073f130 _$E248
// FUNCTION: STBC 0x0073f140 _$E247
// FUNCTION: STBC 0x0073f150 _$E252
// FUNCTION: STBC 0x0073f160 _$E251
// FUNCTION: STBC 0x0073f170 _$E256
// FUNCTION: STBC 0x0073f180 _$E255
// FUNCTION: STBC 0x0073f190 _$E260
// FUNCTION: STBC 0x0073f1a0 _$E259
// FUNCTION: STBC 0x0073f1b0 _$E264
// FUNCTION: STBC 0x0073f1c0 _$E263
// FUNCTION: STBC 0x0073f1d0 _$E269
// FUNCTION: STBC 0x0073f1e0 _$E268
// FUNCTION: STBC 0x0073f1f0 _$E274
// FUNCTION: STBC 0x0073f200 _$E273
// FUNCTION: STBC 0x0073f210 _$E278
// FUNCTION: STBC 0x0073f220 _$E277
// FUNCTION: STBC 0x0073f230 _$E283
// FUNCTION: STBC 0x0073f240 _$E282
// FUNCTION: STBC 0x0073f250 _$E287
// FUNCTION: STBC 0x0073f260 _$E286
// FUNCTION: STBC 0x0073f270 _$E291
// FUNCTION: STBC 0x0073f280 _$E290
// FUNCTION: STBC 0x0073f290 _$E295
// FUNCTION: STBC 0x0073f2a0 _$E294
// FUNCTION: STBC 0x0073f2b0 _$E299
// FUNCTION: STBC 0x0073f2c0 _$E298
// FUNCTION: STBC 0x0073f2d0 _$E304
// FUNCTION: STBC 0x0073f2e0 _$E303
// FUNCTION: STBC 0x0073f2f0 _$E308
// FUNCTION: STBC 0x0073f300 _$E307
// FUNCTION: STBC 0x0073f310 _$E312
// FUNCTION: STBC 0x0073f320 _$E311
// FUNCTION: STBC 0x0073f330 _$E316
// FUNCTION: STBC 0x0073f340 _$E315
// FUNCTION: STBC 0x0073f350 _$E322
// FUNCTION: STBC 0x0073f360 _$E321
// FUNCTION: STBC 0x0073f370 _$E327
// FUNCTION: STBC 0x0073f380 _$E326
// FUNCTION: STBC 0x0073f390 _$E332
// FUNCTION: STBC 0x0073f3a0 _$E331
// FUNCTION: STBC 0x0073f3b0 _$E336
// FUNCTION: STBC 0x0073f3c0 _$E335
// FUNCTION: STBC 0x0073f3d0 _$E341
// FUNCTION: STBC 0x0073f3e0 _$E340
// FUNCTION: STBC 0x0073f3f0 _$E345
// FUNCTION: STBC 0x0073f400 _$E344
// FUNCTION: STBC 0x0073f410 _$E349
// FUNCTION: STBC 0x0073f420 _$E348
// FUNCTION: STBC 0x0073f430 _$E354
// FUNCTION: STBC 0x0073f440 _$E353
// FUNCTION: STBC 0x0073f450 _$E358
// FUNCTION: STBC 0x0073f460 _$E357
// FUNCTION: STBC 0x0073f470 _$E363
// FUNCTION: STBC 0x0073f480 _$E362
// FUNCTION: STBC 0x0073f490 _$E367
// FUNCTION: STBC 0x0073f4a0 _$E366
// FUNCTION: STBC 0x0073f4b0 _$E371
// FUNCTION: STBC 0x0073f4c0 _$E370
// FUNCTION: STBC 0x0073f4d0 _$E376
// FUNCTION: STBC 0x0073f4e0 _$E375
// FUNCTION: STBC 0x0073f4f0 _$E381
// FUNCTION: STBC 0x0073f500 _$E380
// FUNCTION: STBC 0x0073f510 _$E385
// FUNCTION: STBC 0x0073f520 _$E384
// FUNCTION: STBC 0x0073f530 _$E389
// FUNCTION: STBC 0x0073f540 _$E388
// FUNCTION: STBC 0x0073f550 _$E394
// FUNCTION: STBC 0x0073f560 _$E393
// FUNCTION: STBC 0x0073f570 _$E398
// FUNCTION: STBC 0x0073f580 _$E397
// FUNCTION: STBC 0x0073f590 _$E402
// FUNCTION: STBC 0x0073f5a0 _$E401
// FUNCTION: STBC 0x0073f5b0 _$E406
// FUNCTION: STBC 0x0073f5c0 _$E405
// FUNCTION: STBC 0x0073f5d0 _$E410
// FUNCTION: STBC 0x0073f5e0 _$E409
// FUNCTION: STBC 0x0073f5f0 _$E419
// FUNCTION: STBC 0x0073f600 _$E418
// FUNCTION: STBC 0x0073f610 _$E424
// FUNCTION: STBC 0x0073f620 _$E423
// FUNCTION: STBC 0x0073f630 _$E428
// FUNCTION: STBC 0x0073f640 _$E427
// FUNCTION: STBC 0x0073f650 _$E433
// FUNCTION: STBC 0x0073f660 _$E432
// FUNCTION: STBC 0x0073f670 _$E438
// FUNCTION: STBC 0x0073f680 _$E437

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0073fd20 _$E471
// FUNCTION: STBC 0x0073fd40 _$E470

/*
================
TGButtonBase::Cast

The object as a button; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0073f6e0
TGButtonBase *TGButtonBase::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( TGBUTTONBASE_TYPE ) ) {
		return (TGButtonBase *)object;
	}
	return NULL;
}

/*
================
TGButtonBase::TGButtonBase

A disabled button without events.
================
*/
// FUNCTION: STBC 0x0073f710
TGButtonBase::TGButtonBase( float width, float height ) : TGPane( width, height ) {
	activationEvent = NULL;
	mouseDownEvent = NULL;
	mouseUpEvent = NULL;
	TGUIObject::SetEnabled( false );
}

/*
================
TGButtonBase::~TGButtonBase
================
*/
// FUNCTION: STBC 0x0073f770
TGButtonBase::~TGButtonBase( void ) {
	ClearActivationEvent();
	// BUG: the mouse up event is never released.
	SetMouseDownEvent( NULL );
}

/*
================
TGButtonBase::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0073f7d0
void TGButtonBase::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TGButtonBase::MouseHandler, "TGButtonBase::MouseHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&TGButtonBase::KeyboardHandler, "TGButtonBase::KeyboardHandler" );
}

/*
================
TGButtonBase::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0073f800
void TGButtonBase::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_MOUSE, "TGButtonBase::MouseHandler" );
	AddMethodHandlerForClass( &classHandlers, ET_KEYBOARD, "TGButtonBase::KeyboardHandler" );
}

/*
================
TGButtonBase::MouseHandler

A left button press over the button grabs the mouse and selects it; the
release ends the click, sending the activation event when the pointer is
still over the button.
================
*/
// FUNCTION: STBC 0x0073f830
void TGButtonBase::MouseHandler( TGMouseEvent *event ) {
	if ( !IsCompletelyVisible() ) {
		if ( g_kRootWindow.GetMouseGrabOwner() == this ) {
			SetNotSelected( true );
			g_kRootWindow.ReleaseMouse( this );
			event->SetHandled();
		}
		return;
	}
	if ( !IsEnabled() ) {
		return;
	}

	NiPoint2 point;
	event->GetPosition( &point );
	bool inside = IsWithin( &point );
	if ( inside ) {
		g_kRootWindow.SetMouseObject( this );
		event->SetHandled();
	}

	if ( !event->IsButtonEvent() ) {
		return;
	}
	int buttons = event->GetFlags();
	if ( !( buttons & MEF_BUTTON_LEFT ) ) {
		return;
	}

	if ( g_kRootWindow.GetMouseGrabOwner() == this ) {
		if ( buttons & MEF_BUTTON_UP ) {
			ClearMouseDown( inside );
			event->SetHandled();
		}
		return;
	}
	if ( buttons & MEF_BUTTON_DOWN ) {
		g_kRootWindow.GrabMouse( this );
		SetSelected( true );
		if ( GetParent() != NULL && GetParent() != UI_NO_PARENT ) {
			GetParent()->SetFocus( this, true );
		}
		SendMouseDownEvent();
	}
	if ( buttons & MEF_BUTTON_UP ) {
		SetNotSelected( true );
	}
	event->SetHandled();
}

/*
================
TGButtonBase::KeyboardHandler

Enter presses an enabled button: down selects it, up sends the activation
event.
================
*/
// FUNCTION: STBC 0x0073f9a0
void TGButtonBase::KeyboardHandler( TGKeyboardEvent *event ) {
	unsigned short unicode = event->GetUnicode();
	int keyState = event->GetKeyState();
	if ( unicode == '\r' && IsEnabled() ) {
		if ( keyState == KS_KEYDOWN ) {
			SetSelected( true );
		} else if ( keyState == KS_KEYUP ) {
			SetNotSelected( true );
			SendActivationEvent();
		}
		event->SetHandled();
	}
	if ( !event->EventHandled() ) {
		CallNextHandler( event );
	}
}

/*
================
TGButtonBase::SetActivationEvent
================
*/
// FUNCTION: STBC 0x0073fa10
void TGButtonBase::SetActivationEvent( TGEvent *event ) {
	if ( event != NULL ) {
		event->IncRefCount();
	}
	ClearActivationEvent();
	activationEvent = event;
}

/*
================
TGButtonBase::ClearActivationEvent
================
*/
// FUNCTION: STBC 0x0073fa40
void TGButtonBase::ClearActivationEvent( void ) {
	if ( activationEvent != NULL ) {
		activationEvent->DecRefCount();
		activationEvent = NULL;
	}
}

/*
================
TGButtonBase::SendActivationEvent

Posts a copy of the activation event.
================
*/
// FUNCTION: STBC 0x0073fa60
void TGButtonBase::SendActivationEvent( void ) {
	if ( activationEvent != NULL ) {
		g_kEventManager.AddEvent( activationEvent->Duplicate() );
	}
}

/*
================
TGButtonBase::SetMouseDownEvent
================
*/
// FUNCTION: STBC 0x0073fa80
void TGButtonBase::SetMouseDownEvent( TGEvent *event ) {
	if ( mouseDownEvent != NULL ) {
		mouseDownEvent->DecRefCount();
	}
	mouseDownEvent = event;
	if ( event != NULL ) {
		event->IncRefCount();
	}
}

/*
================
TGButtonBase::SendMouseDownEvent
================
*/
// FUNCTION: STBC 0x0073fab0
void TGButtonBase::SendMouseDownEvent( void ) {
	if ( mouseDownEvent != NULL ) {
		g_kEventManager.AddEvent( mouseDownEvent->Duplicate() );
	}
}

/*
================
TGButtonBase::SetMouseUpEvent
================
*/
// FUNCTION: STBC 0x0073fad0
void TGButtonBase::SetMouseUpEvent( TGEvent *event ) {
	if ( mouseUpEvent != NULL ) {
		mouseUpEvent->DecRefCount();
	}
	mouseUpEvent = event;
	if ( event != NULL ) {
		event->IncRefCount();
	}
}

/*
================
TGButtonBase::SendMouseUpEvent
================
*/
// FUNCTION: STBC 0x0073fb00
void TGButtonBase::SendMouseUpEvent( void ) {
	if ( mouseUpEvent != NULL ) {
		g_kEventManager.AddEvent( mouseUpEvent->Duplicate() );
	}
}

/*
================
TGButtonBase::ClearMouseDown

Ends a click: deselects the button, sends the activation event when asked,
then the mouse up event, and lets the mouse go.
================
*/
// FUNCTION: STBC 0x0073fb20
void TGButtonBase::ClearMouseDown( bool sendActivation ) {
	SetNotSelected( true );
	if ( sendActivation ) {
		SendActivationEvent();
	}
	SendMouseUpEvent();
	g_kRootWindow.ReleaseMouse( this );
}

/*
================
TGButtonBase::SetDisabled

A button disabled in the middle of a click lets the mouse go.
================
*/
// FUNCTION: STBC 0x0073fb60
void TGButtonBase::SetDisabled( bool layout ) {
	if ( g_kRootWindow.GetMouseGrabOwner() == this ) {
		g_kRootWindow.ReleaseMouse( this );
	}
	TGPane::SetDisabled( layout );
}

/*
================
TGButtonBase::Serialize

The events are saved as their IDs.
================
*/
// FUNCTION: STBC 0x0073fb90
bool TGButtonBase::Serialize( TGStream *stream ) {
	if ( !TGPane::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( activationEvent != NULL ? activationEvent->GetObjID() : 0 );
	stream->WriteID( mouseDownEvent != NULL ? mouseDownEvent->GetObjID() : 0 );
	stream->WriteID( mouseUpEvent != NULL ? mouseUpEvent->GetObjID() : 0 );
	return true;
}

/*
================
TGButtonBase::UnSerialize

Keeps the IDs in the pointers until PostFixUp.
================
*/
// FUNCTION: STBC 0x0073fc10
bool TGButtonBase::UnSerialize( TGStream *stream ) {
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	activationEvent = (TGEvent *)stream->ReadID();
	mouseDownEvent = (TGEvent *)stream->ReadID();
	mouseUpEvent = (TGEvent *)stream->ReadID();
	return true;
}

/*
================
TGButtonBase::FixUpPointers

Fails until the events the stream named are loaded.
================
*/
// FUNCTION: STBC 0x0073fc60
bool TGButtonBase::FixUpPointers( void ) {
	if ( !TGPane::FixUpPointers() ) {
		return false;
	}
	if ( activationEvent != NULL && TGEvent::GetTGEventPtr( (long)activationEvent ) == NULL ) {
		return false;
	}
	if ( mouseDownEvent != NULL && TGEvent::GetTGEventPtr( (long)mouseDownEvent ) == NULL ) {
		return false;
	}
	if ( mouseUpEvent != NULL && TGEvent::GetTGEventPtr( (long)mouseUpEvent ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TGButtonBase::PostFixUp

Replaces the IDs with the events.
================
*/
// FUNCTION: STBC 0x0073fcc0
void TGButtonBase::PostFixUp( void ) {
	TGPane::PostFixUp();
	activationEvent = activationEvent != NULL ? TGEvent::GetTGEventPtr( (long)activationEvent ) : NULL;
	mouseDownEvent = mouseDownEvent != NULL ? TGEvent::GetTGEventPtr( (long)mouseDownEvent ) : NULL;
	mouseUpEvent = mouseUpEvent != NULL ? TGEvent::GetTGEventPtr( (long)mouseUpEvent ) : NULL;
}

// The class handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x0073f690 _$E461
// FUNCTION: STBC 0x0073f6a0 _$E457
// FUNCTION: STBC 0x0073f6b0 _$E460
// FUNCTION: STBC 0x0073f6c0 _$E458
// DATA: STBC 0x0099e318
TGEventHandlerTable TGButtonBase::classHandlers;
