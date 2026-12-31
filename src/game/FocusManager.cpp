/*
===============================================================================

	FocusManager.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "FocusManager.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0044dd60 _$E557
// FUNCTION: STBC 0x0044dd80 _$E556

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0044d8a0 _$E36
// FUNCTION: STBC 0x0044d8b0 _$E33
// FUNCTION: STBC 0x0044d8c0 _$E35
// FUNCTION: STBC 0x0044d8d0 _$E34
// FUNCTION: STBC 0x0044d8e0 _$E42
// FUNCTION: STBC 0x0044d8f0 _$E39
// FUNCTION: STBC 0x0044d900 _$E41
// FUNCTION: STBC 0x0044d910 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0044d920 _$E87
// FUNCTION: STBC 0x0044d930 _$E86
// FUNCTION: STBC 0x0044d940 _$E91
// FUNCTION: STBC 0x0044d950 _$E90
// FUNCTION: STBC 0x0044d960 _$E111
// FUNCTION: STBC 0x0044d970 _$E110
// FUNCTION: STBC 0x0044d980 _$E115
// FUNCTION: STBC 0x0044d990 _$E114
// FUNCTION: STBC 0x0044d9a0 _$E119
// FUNCTION: STBC 0x0044d9b0 _$E118
// FUNCTION: STBC 0x0044d9c0 _$E123
// FUNCTION: STBC 0x0044d9d0 _$E122
// FUNCTION: STBC 0x0044d9e0 _$E129
// FUNCTION: STBC 0x0044d9f0 _$E128
// FUNCTION: STBC 0x0044da00 _$E140
// FUNCTION: STBC 0x0044da10 _$E139
// FUNCTION: STBC 0x0044da20 _$E154
// FUNCTION: STBC 0x0044da30 _$E153
// FUNCTION: STBC 0x0044da40 _$E159
// FUNCTION: STBC 0x0044da50 _$E158
// FUNCTION: STBC 0x0044da60 _$E168
// FUNCTION: STBC 0x0044da70 _$E167
// FUNCTION: STBC 0x0044da80 _$E172
// FUNCTION: STBC 0x0044da90 _$E171
// FUNCTION: STBC 0x0044daa0 _$E179
// FUNCTION: STBC 0x0044dab0 _$E178
// FUNCTION: STBC 0x0044dac0 _$E186
// FUNCTION: STBC 0x0044dad0 _$E185
// FUNCTION: STBC 0x0044dae0 _$E196
// FUNCTION: STBC 0x0044daf0 _$E195
// FUNCTION: STBC 0x0044db00 _$E200
// FUNCTION: STBC 0x0044db10 _$E199
// FUNCTION: STBC 0x0044db20 _$E205
// FUNCTION: STBC 0x0044db30 _$E204
// FUNCTION: STBC 0x0044db40 _$E210
// FUNCTION: STBC 0x0044db50 _$E209
// FUNCTION: STBC 0x0044db60 _$E219
// FUNCTION: STBC 0x0044db70 _$E218
// FUNCTION: STBC 0x0044db80 _$E223
// FUNCTION: STBC 0x0044db90 _$E222
// FUNCTION: STBC 0x0044dba0 _$E230
// FUNCTION: STBC 0x0044dbb0 _$E229
// FUNCTION: STBC 0x0044dbc0 _$E234
// FUNCTION: STBC 0x0044dbd0 _$E233
// FUNCTION: STBC 0x0044dbe0 _$E240
// FUNCTION: STBC 0x0044dbf0 _$E239
// FUNCTION: STBC 0x0044dc00 _$E244
// FUNCTION: STBC 0x0044dc10 _$E243
// FUNCTION: STBC 0x0044dc20 _$E248
// FUNCTION: STBC 0x0044dc30 _$E247
// FUNCTION: STBC 0x0044dc80 _$E252
// FUNCTION: STBC 0x0044dc90 _$E251
// FUNCTION: STBC 0x0044dcc0 _$E256
// FUNCTION: STBC 0x0044dcd0 _$E255
// FUNCTION: STBC 0x0044dce0 _$E260
// FUNCTION: STBC 0x0044dcf0 _$E259
// FUNCTION: STBC 0x0044dd00 _$E264
// FUNCTION: STBC 0x0044dd10 _$E263
// FUNCTION: STBC 0x0044dd20 _$E268
// FUNCTION: STBC 0x0044dd30 _$E267
// FUNCTION: STBC 0x0044dd40 _$E272
// FUNCTION: STBC 0x0044dd50 _$E271
// FUNCTION: STBC 0x0044dd90 _$E276
// FUNCTION: STBC 0x0044dda0 _$E275
// FUNCTION: STBC 0x0044ddb0 _$E281
// FUNCTION: STBC 0x0044ddc0 _$E280
// FUNCTION: STBC 0x0044ddd0 _$E286
// FUNCTION: STBC 0x0044dde0 _$E285
// FUNCTION: STBC 0x0044ddf0 _$E290
// FUNCTION: STBC 0x0044de00 _$E289
// FUNCTION: STBC 0x0044de10 _$E295
// FUNCTION: STBC 0x0044de20 _$E294
// FUNCTION: STBC 0x0044de30 _$E299
// FUNCTION: STBC 0x0044de40 _$E298
// FUNCTION: STBC 0x0044de50 _$E303
// FUNCTION: STBC 0x0044de60 _$E302
// FUNCTION: STBC 0x0044de70 _$E307
// FUNCTION: STBC 0x0044de80 _$E306
// FUNCTION: STBC 0x0044de90 _$E311
// FUNCTION: STBC 0x0044dea0 _$E310
// FUNCTION: STBC 0x0044deb0 _$E316
// FUNCTION: STBC 0x0044dec0 _$E315
// FUNCTION: STBC 0x0044ded0 _$E320
// FUNCTION: STBC 0x0044dee0 _$E319
// FUNCTION: STBC 0x0044def0 _$E324
// FUNCTION: STBC 0x0044df00 _$E323
// FUNCTION: STBC 0x0044df10 _$E328
// FUNCTION: STBC 0x0044df20 _$E327
// FUNCTION: STBC 0x0044df30 _$E334
// FUNCTION: STBC 0x0044df40 _$E333
// FUNCTION: STBC 0x0044df50 _$E339
// FUNCTION: STBC 0x0044df60 _$E338
// FUNCTION: STBC 0x0044df70 _$E344
// FUNCTION: STBC 0x0044df80 _$E343
// FUNCTION: STBC 0x0044df90 _$E348
// FUNCTION: STBC 0x0044dfa0 _$E347
// FUNCTION: STBC 0x0044dfb0 _$E353
// FUNCTION: STBC 0x0044dfc0 _$E352
// FUNCTION: STBC 0x0044dfd0 _$E357
// FUNCTION: STBC 0x0044dfe0 _$E356
// FUNCTION: STBC 0x0044dff0 _$E361
// FUNCTION: STBC 0x0044e000 _$E360
// FUNCTION: STBC 0x0044e010 _$E366
// FUNCTION: STBC 0x0044e020 _$E365
// FUNCTION: STBC 0x0044e030 _$E370
// FUNCTION: STBC 0x0044e040 _$E369
// FUNCTION: STBC 0x0044e050 _$E375
// FUNCTION: STBC 0x0044e060 _$E374
// FUNCTION: STBC 0x0044e070 _$E379
// FUNCTION: STBC 0x0044e080 _$E378
// FUNCTION: STBC 0x0044e090 _$E383
// FUNCTION: STBC 0x0044e0a0 _$E382
// FUNCTION: STBC 0x0044e0b0 _$E388
// FUNCTION: STBC 0x0044e0c0 _$E387
// FUNCTION: STBC 0x0044e0d0 _$E393
// FUNCTION: STBC 0x0044e0e0 _$E392
// FUNCTION: STBC 0x0044e0f0 _$E397
// FUNCTION: STBC 0x0044e100 _$E396
// FUNCTION: STBC 0x0044e110 _$E401
// FUNCTION: STBC 0x0044e120 _$E400
// FUNCTION: STBC 0x0044e130 _$E406
// FUNCTION: STBC 0x0044e140 _$E405
// FUNCTION: STBC 0x0044e150 _$E410
// FUNCTION: STBC 0x0044e160 _$E409
// FUNCTION: STBC 0x0044e170 _$E414
// FUNCTION: STBC 0x0044e180 _$E413
// FUNCTION: STBC 0x0044e190 _$E418
// FUNCTION: STBC 0x0044e1a0 _$E417
// FUNCTION: STBC 0x0044e1b0 _$E422
// FUNCTION: STBC 0x0044e1c0 _$E421
// FUNCTION: STBC 0x0044e1d0 _$E431
// FUNCTION: STBC 0x0044e1e0 _$E430
// FUNCTION: STBC 0x0044e1f0 _$E436
// FUNCTION: STBC 0x0044e200 _$E435
// FUNCTION: STBC 0x0044e210 _$E440
// FUNCTION: STBC 0x0044e220 _$E439
// FUNCTION: STBC 0x0044e230 _$E445
// FUNCTION: STBC 0x0044e240 _$E444
// FUNCTION: STBC 0x0044e250 _$E450
// FUNCTION: STBC 0x0044e260 _$E449
// FUNCTION: STBC 0x0044e270 _$E520
// FUNCTION: STBC 0x0044e280 _$E519
// FUNCTION: STBC 0x0044e290 _$E525
// FUNCTION: STBC 0x0044e2a0 _$E524
// FUNCTION: STBC 0x0044e2b0 _$E529
// FUNCTION: STBC 0x0044e2c0 _$E528

// The focus manager (the SWIG variable g_kFocusManager).
// FUNCTION: STBC 0x0044d1a0 _$E546
// FUNCTION: STBC 0x0044d1b0 _$E543
// FUNCTION: STBC 0x0044d1c0 _$E545
// FUNCTION: STBC 0x0044d1d0 _$E544
// DATA: STBC 0x009803a0
FocusManager	g_kFocusManager;

/*
================
FocusManager::FocusManager
================
*/
// FUNCTION: STBC 0x0044d1e0
FocusManager::FocusManager( void ) : tabOrder( 2 ) {
}

/*
================
FocusManager::~FocusManager
================
*/
// FUNCTION: STBC 0x0044d210
FocusManager::~FocusManager( void ) {
}

/*
================
FocusManager::AddObjectToTabOrder

Puts the object's ID at the end of the tab order, unless the object or
one of its parents is in it already. IDs whose objects are gone are
dropped on the way.
================
*/
// FUNCTION: STBC 0x0044d260
void FocusManager::AddObjectToTabOrder( TGUIObject *object ) {
	NiTListIterator item = tabOrder.GetHeadPos();
	while ( item != NULL ) {
		long id = tabOrder.Get( item );
		NiTListIterator next = tabOrder.GetNextPos( item );
		TGUIObject *other = static_cast<TGUIObject *>( TGObject::GetTGObjectPtr( id ) );
		if ( other != NULL ) {
			if ( object == other ) {
				return;
			}
			for ( TGPane *parent = object->GetParent(); parent != NULL && parent != UI_NO_PARENT; parent = parent->GetParent() ) {
				if ( parent == other ) {
					return;
				}
			}
		} else {
			tabOrder.RemovePos( item );
		}
		item = next;
	}
	tabOrder.AddTail( object->GetObjID() );
}

/*
================
FocusManager::RemoveObjectFromTabOrder

Takes the object's ID out of the tab order, if it is listed.
================
*/
// FUNCTION: STBC 0x0044d3b0
void FocusManager::RemoveObjectFromTabOrder( TGUIObject *object ) {
	if ( object != NULL ) {
		tabOrder.Remove( object->GetObjID() );
	}
}

/*
================
FocusManager::RemoveAllObjects

Empties the tab order.
================
*/
// FUNCTION: STBC 0x0044d4c0
void FocusManager::RemoveAllObjects( void ) {
	tabOrder.RemoveAll();
}

/*
================
FocusManager::RemoveAllObjectsUnder

Takes every listed object that sits below the pane out of the tab order,
and the pane itself. An ID with no object is dropped.
================
*/
// FUNCTION: STBC 0x0044d510
void FocusManager::RemoveAllObjectsUnder( TGUIObject *root ) {
	NiTListIterator item = tabOrder.GetHeadPos();
	if ( root != NULL ) {
		while ( item != NULL ) {
			long id = tabOrder.Get( item );
			NiTListIterator next = tabOrder.GetNextPos( item );
			TGUIObject *object = static_cast<TGUIObject *>( TGObject::GetTGObjectPtr( id ) );
			if ( object != NULL ) {
				for ( TGPane *parent = object->GetParent(); parent != NULL && parent != UI_NO_PARENT; parent = parent->GetParent() ) {
					if ( parent == root ) {
						RemoveObjectFromTabOrder( object );
						break;
					}
				}
			} else {
				tabOrder.RemovePos( item );
			}
			item = next;
		}
		RemoveObjectFromTabOrder( root );
	}
}

/*
================
FocusManager::FocusObject

Gives the object the focus in its parent, the parent the focus in its
own, and so on up to the root.
================
*/
// FUNCTION: STBC 0x0044d620
void FocusManager::FocusObject( TGUIObject *object, bool layout ) {
	TGPane *parent;
	while ( ( parent = object->GetParent() ) != NULL && parent != UI_NO_PARENT ) {
		parent->TGPane::SetFocus( object, layout );
		layout = true;
		object = parent;
	}
}

/*
================
FocusManager::Tab

Moves the true focus to the next visible object of the tab order after
the one that holds it, wrapping around; from the start when the focus is
in none of them. IDs whose objects are gone are dropped on the way.
================
*/
// FUNCTION: STBC 0x0044d650
void FocusManager::Tab( void ) {
	TGUIObject *focus = g_kRootWindow.GetTrueFocus();
	NiTListIterator item = tabOrder.GetHeadPos();
	NiTListIterator pos = NULL;
	TGUIObject *holder = NULL;
	while ( item != NULL ) {
		long id = tabOrder.Get( item );
		NiTListIterator next = tabOrder.GetNextPos( item );
		TGUIObject *object = static_cast<TGUIObject *>( TGObject::GetTGObjectPtr( id ) );
		if ( object != NULL ) {
			TGPane *parent = focus->GetParent();
			if ( focus == object ) {
				holder = focus;
				pos = next;
				break;
			}
			for ( ; parent != NULL && parent != UI_NO_PARENT; parent = parent->GetParent() ) {
				if ( parent == object ) {
					holder = parent;
					break;
				}
			}
			if ( holder != NULL ) {
				pos = next;
				break;
			}
		} else {
			tabOrder.RemovePos( item );
		}
		item = next;
	}
	if ( holder == NULL || pos == NULL ) {
		pos = tabOrder.GetHeadPos();
		if ( pos == NULL ) {
			return;
		}
	}
	NiTListIterator start = pos;
	do {
		TGUIObject *object = static_cast<TGUIObject *>( TGObject::GetTGObjectPtr( tabOrder.Get( pos ) ) );
		if ( object != NULL && object->IsCompletelyVisible() ) {
			FocusObject( object, true );
			return;
		}
		pos = tabOrder.GetNextPos( pos );
		if ( pos == NULL ) {
			pos = tabOrder.GetHeadPos();
		}
	} while ( pos != start );
}

/*
================
FocusManager::Serialize

Saves the tab order: the number of IDs, then each ID.
================
*/
// FUNCTION: STBC 0x0044d7a0
bool FocusManager::Serialize( TGStream *stream ) {
	stream->WriteInt( tabOrder.GetSize() );
	NiTListIterator item = tabOrder.GetHeadPos();
	while ( item != NULL ) {
		stream->WriteID( tabOrder.GetNext( item ) );
	}
	return true;
}

/*
================
FocusManager::UnSerialize

Loads the tab order Serialize saved, in place of the current one.
================
*/
// FUNCTION: STBC 0x0044d7e0
bool FocusManager::UnSerialize( TGStream *stream ) {
	int count = stream->ReadInt();
	tabOrder.RemoveAll();
	for ( int i = 0; i < count; i++ ) {
		tabOrder.AddTail( stream->ReadID() );
	}
	return true;
}
