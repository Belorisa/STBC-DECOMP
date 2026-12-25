/*
===============================================================================

	ConditionEventCreator.cpp

===============================================================================
*/

#include <iostream>
#include <stdio.h>

#include "ConditionEventCreator.h"
#include "TGStream.h"
#include "NiTList.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0047b7e0 _$E434
// FUNCTION: STBC 0x0047b800 _$E433

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0047b380 _$E32
// FUNCTION: STBC 0x0047b390 _$E29
// FUNCTION: STBC 0x0047b3a0 _$E31
// FUNCTION: STBC 0x0047b3b0 _$E30
// FUNCTION: STBC 0x0047b3c0 _$E38
// FUNCTION: STBC 0x0047b3d0 _$E35
// FUNCTION: STBC 0x0047b3e0 _$E37
// FUNCTION: STBC 0x0047b3f0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0047b400 _$E65
// FUNCTION: STBC 0x0047b410 _$E64
// FUNCTION: STBC 0x0047b420 _$E69
// FUNCTION: STBC 0x0047b430 _$E68
// FUNCTION: STBC 0x0047b440 _$E73
// FUNCTION: STBC 0x0047b450 _$E72
// FUNCTION: STBC 0x0047b460 _$E77
// FUNCTION: STBC 0x0047b470 _$E76
// FUNCTION: STBC 0x0047b480 _$E81
// FUNCTION: STBC 0x0047b490 _$E80
// FUNCTION: STBC 0x0047b4a0 _$E85
// FUNCTION: STBC 0x0047b4b0 _$E84
// FUNCTION: STBC 0x0047b4c0 _$E107
// FUNCTION: STBC 0x0047b4d0 _$E106
// FUNCTION: STBC 0x0047b4e0 _$E114
// FUNCTION: STBC 0x0047b4f0 _$E113
// FUNCTION: STBC 0x0047b500 _$E127
// FUNCTION: STBC 0x0047b510 _$E126
// FUNCTION: STBC 0x0047b520 _$E132
// FUNCTION: STBC 0x0047b530 _$E131
// FUNCTION: STBC 0x0047b540 _$E219
// FUNCTION: STBC 0x0047b550 _$E218
// FUNCTION: STBC 0x0047b560 _$E223
// FUNCTION: STBC 0x0047b570 _$E222
// FUNCTION: STBC 0x0047b580 _$E227
// FUNCTION: STBC 0x0047b590 _$E226
// FUNCTION: STBC 0x0047b5a0 _$E234
// FUNCTION: STBC 0x0047b5b0 _$E233
// FUNCTION: STBC 0x0047b5c0 _$E256
// FUNCTION: STBC 0x0047b5d0 _$E255
// FUNCTION: STBC 0x0047b5e0 _$E260
// FUNCTION: STBC 0x0047b5f0 _$E259
// FUNCTION: STBC 0x0047b600 _$E137
// FUNCTION: STBC 0x0047b610 _$E136
// FUNCTION: STBC 0x0047b620 _$E245
// FUNCTION: STBC 0x0047b630 _$E244
// FUNCTION: STBC 0x0047b640 _$E249
// FUNCTION: STBC 0x0047b650 _$E248
// FUNCTION: STBC 0x0047b660 _$E272
// FUNCTION: STBC 0x0047b670 _$E271
// FUNCTION: STBC 0x0047b680 _$E279
// FUNCTION: STBC 0x0047b690 _$E278
// FUNCTION: STBC 0x0047b6a0 _$E319
// FUNCTION: STBC 0x0047b6b0 _$E318
// FUNCTION: STBC 0x0047b6c0 _$E325
// FUNCTION: STBC 0x0047b6d0 _$E324
// FUNCTION: STBC 0x0047b6e0 _$E264
// FUNCTION: STBC 0x0047b6f0 _$E263
// FUNCTION: STBC 0x0047b700 _$E268
// FUNCTION: STBC 0x0047b710 _$E267
// FUNCTION: STBC 0x0047b720 _$E283
// FUNCTION: STBC 0x0047b730 _$E282
// FUNCTION: STBC 0x0047b740 _$E287
// FUNCTION: STBC 0x0047b750 _$E286
// FUNCTION: STBC 0x0047b760 _$E291
// FUNCTION: STBC 0x0047b770 _$E290
// FUNCTION: STBC 0x0047b780 _$E295
// FUNCTION: STBC 0x0047b790 _$E294
// FUNCTION: STBC 0x0047b7a0 _$E299
// FUNCTION: STBC 0x0047b7b0 _$E298
// FUNCTION: STBC 0x0047b7c0 _$E303
// FUNCTION: STBC 0x0047b7d0 _$E302
// FUNCTION: STBC 0x0047b810 _$E307
// FUNCTION: STBC 0x0047b820 _$E306
// FUNCTION: STBC 0x0047b830 _$E311
// FUNCTION: STBC 0x0047b840 _$E310
// FUNCTION: STBC 0x0047b850 _$E142
// FUNCTION: STBC 0x0047b860 _$E141
// FUNCTION: STBC 0x0047b870 _$E315
// FUNCTION: STBC 0x0047b880 _$E314
// FUNCTION: STBC 0x0047b890 _$E147
// FUNCTION: STBC 0x0047b8a0 _$E146
// FUNCTION: STBC 0x0047b8b0 _$E329
// FUNCTION: STBC 0x0047b8c0 _$E328
// FUNCTION: STBC 0x0047b8d0 _$E333
// FUNCTION: STBC 0x0047b8e0 _$E332
// FUNCTION: STBC 0x0047b8f0 _$E337
// FUNCTION: STBC 0x0047b900 _$E336
// FUNCTION: STBC 0x0047b910 _$E341
// FUNCTION: STBC 0x0047b920 _$E340
// FUNCTION: STBC 0x0047b930 _$E156
// FUNCTION: STBC 0x0047b940 _$E155
// FUNCTION: STBC 0x0047b950 _$E345
// FUNCTION: STBC 0x0047b960 _$E344
// FUNCTION: STBC 0x0047b970 _$E349
// FUNCTION: STBC 0x0047b980 _$E348
// FUNCTION: STBC 0x0047b990 _$E353
// FUNCTION: STBC 0x0047b9a0 _$E352
// FUNCTION: STBC 0x0047b9b0 _$E162
// FUNCTION: STBC 0x0047b9c0 _$E161
// FUNCTION: STBC 0x0047b9d0 _$E167
// FUNCTION: STBC 0x0047b9e0 _$E166
// FUNCTION: STBC 0x0047b9f0 _$E177
// FUNCTION: STBC 0x0047ba00 _$E176
// FUNCTION: STBC 0x0047ba10 _$E357
// FUNCTION: STBC 0x0047ba20 _$E356
// FUNCTION: STBC 0x0047ba30 _$E182
// FUNCTION: STBC 0x0047ba40 _$E181
// FUNCTION: STBC 0x0047ba50 _$E361
// FUNCTION: STBC 0x0047ba60 _$E360
// FUNCTION: STBC 0x0047ba70 _$E365
// FUNCTION: STBC 0x0047ba80 _$E364
// FUNCTION: STBC 0x0047ba90 _$E187
// FUNCTION: STBC 0x0047baa0 _$E186
// FUNCTION: STBC 0x0047bab0 _$E369
// FUNCTION: STBC 0x0047bac0 _$E368
// FUNCTION: STBC 0x0047bad0 _$E172
// FUNCTION: STBC 0x0047bae0 _$E171
// FUNCTION: STBC 0x0047baf0 _$E373
// FUNCTION: STBC 0x0047bb00 _$E372
// FUNCTION: STBC 0x0047bb10 _$E377
// FUNCTION: STBC 0x0047bb20 _$E376
// FUNCTION: STBC 0x0047bb30 _$E192
// FUNCTION: STBC 0x0047bb40 _$E191
// FUNCTION: STBC 0x0047bb50 _$E197
// FUNCTION: STBC 0x0047bb60 _$E196
// FUNCTION: STBC 0x0047bb70 _$E381
// FUNCTION: STBC 0x0047bb80 _$E380
// FUNCTION: STBC 0x0047bb90 _$E385
// FUNCTION: STBC 0x0047bba0 _$E384
// FUNCTION: STBC 0x0047bbb0 _$E389
// FUNCTION: STBC 0x0047bbc0 _$E388
// FUNCTION: STBC 0x0047bbd0 _$E393
// FUNCTION: STBC 0x0047bbe0 _$E392
// FUNCTION: STBC 0x0047bbf0 _$E397
// FUNCTION: STBC 0x0047bc00 _$E396
// FUNCTION: STBC 0x0047bc10 _$E401
// FUNCTION: STBC 0x0047bc20 _$E400
// FUNCTION: STBC 0x0047bc30 _$E405
// FUNCTION: STBC 0x0047bc40 _$E404
// FUNCTION: STBC 0x0047bc50 _$E409
// FUNCTION: STBC 0x0047bc60 _$E408
// FUNCTION: STBC 0x0047bc70 _$E202
// FUNCTION: STBC 0x0047bc80 _$E201
// FUNCTION: STBC 0x0047bc90 _$E413
// FUNCTION: STBC 0x0047bca0 _$E412
// FUNCTION: STBC 0x0047bcb0 _$E207
// FUNCTION: STBC 0x0047bcc0 _$E206
// FUNCTION: STBC 0x0047bcd0 _$E212
// FUNCTION: STBC 0x0047bce0 _$E211
// FUNCTION: STBC 0x0047bcf0 _$E417
// FUNCTION: STBC 0x0047bd00 _$E416
// FUNCTION: STBC 0x0047bd10 _$E422
// FUNCTION: STBC 0x0047bd20 _$E421
// FUNCTION: STBC 0x0047bd30 _$E426
// FUNCTION: STBC 0x0047bd40 _$E425

/*
================
ConditionEventCreator::Serialize
================
*/
// FUNCTION: STBC 0x0047b030 ?Serialize@ConditionEventCreator@@UAE_NPAVTGStream@@@Z
bool ConditionEventCreator::Serialize( TGStream *stream ) {
	if ( !TGObject::Serialize( stream ) ) {
		return false;
	}
	if ( !TGConditionHandler::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( event != NULL ? event->GetObjID() : 0 );
	return true;
}

/*
================
ConditionEventCreator::UnSerialize
================
*/
// FUNCTION: STBC 0x0047b090 ?UnSerialize@ConditionEventCreator@@UAE_NPAVTGStream@@@Z
bool ConditionEventCreator::UnSerialize( TGStream *stream ) {
	if ( !TGConditionHandler::UnSerialize( stream ) ) {
		return false;
	}
	event = (TGEvent *)stream->ReadID();
	return true;
}

/*
================
ConditionEventCreator::FixUpPointers

Fails while the saved event has not been loaded.
================
*/
// FUNCTION: STBC 0x0047b0c0 ?FixUpPointers@ConditionEventCreator@@UAE_NXZ
bool ConditionEventCreator::FixUpPointers( void ) {
	if ( !TGConditionHandler::FixUpPointers() ) {
		return false;
	}
	if ( event != NULL && TGEvent::GetTGEventPtr( (long)event ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
ConditionEventCreator::PostFixUp
================
*/
// FUNCTION: STBC 0x0047b0f0 ?PostFixUp@ConditionEventCreator@@UAEXXZ
void ConditionEventCreator::PostFixUp( void ) {
	TGConditionHandler::PostFixUp();
	event = TGEvent::GetSavedEvent( (long)event );
}

/*
================
ConditionEventCreator::SaveConditionEventCreators

They are gathered from the object table first, for the count.
================
*/
// FUNCTION: STBC 0x0047b120
bool ConditionEventCreator::SaveConditionEventCreators( TGStream *stream ) {
	bool saved = true;
	NiTList<TGObject *> creators( LOAD_LIST_BLOCK );

	NiTMap<long, TGObject *> *objects = objectTable;
	NiTMapIterator pos = objects->GetFirstPos();
	while ( pos != NULL ) {
		long id;
		TGObject *object;
		objects->GetNext( pos, id, object );
		if ( object->IsTypeOf( CT_CONDITION_EVENT_CREATOR ) ) {
			creators.AddTail( object );
		}
	}

	stream->WriteInt( creators.GetSize() );
	char text[256];
	sprintf( text, "Saving %d ConditionEventCreator(s)\n", creators.GetSize() );
	Log( text );
	while ( !creators.IsEmpty() && saved ) {
		saved &= creators.RemoveHead()->Serialize( stream );
	}
	return saved;
}

/*
================
ConditionEventCreator::LoadConditionEventCreators

Reads what SaveConditionEventCreators wrote; once one fails, or is not a
ConditionEventCreator, the rest are skipped.
================
*/
// FUNCTION: STBC 0x0047b310
bool ConditionEventCreator::LoadConditionEventCreators( TGStream *stream ) {
	bool loaded = true;
	int count = stream->ReadInt();
	char text[256];
	sprintf( text, "Loading %d ConditionEventCreator(s)\n", count );
	Log( text );
	while ( --count >= 0 && loaded ) {
		TGObject *object = LoadObject( stream, 0 );
		if ( object == NULL || !object->IsTypeOf( CT_CONDITION_EVENT_CREATOR ) ) {
			loaded = false;
		}
	}
	return loaded;
}
