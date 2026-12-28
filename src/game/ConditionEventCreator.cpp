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
// FUNCTION: STBC 0x0047b7e0 _$E450
// FUNCTION: STBC 0x0047b800 _$E449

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
// FUNCTION: STBC 0x0047b400 _$E81
// FUNCTION: STBC 0x0047b410 _$E80
// FUNCTION: STBC 0x0047b420 _$E85
// FUNCTION: STBC 0x0047b430 _$E84
// FUNCTION: STBC 0x0047b440 _$E89
// FUNCTION: STBC 0x0047b450 _$E88
// FUNCTION: STBC 0x0047b460 _$E93
// FUNCTION: STBC 0x0047b470 _$E92
// FUNCTION: STBC 0x0047b480 _$E97
// FUNCTION: STBC 0x0047b490 _$E96
// FUNCTION: STBC 0x0047b4a0 _$E101
// FUNCTION: STBC 0x0047b4b0 _$E100
// FUNCTION: STBC 0x0047b4c0 _$E123
// FUNCTION: STBC 0x0047b4d0 _$E122
// FUNCTION: STBC 0x0047b4e0 _$E130
// FUNCTION: STBC 0x0047b4f0 _$E129
// FUNCTION: STBC 0x0047b500 _$E143
// FUNCTION: STBC 0x0047b510 _$E142
// FUNCTION: STBC 0x0047b520 _$E148
// FUNCTION: STBC 0x0047b530 _$E147
// FUNCTION: STBC 0x0047b540 _$E155
// FUNCTION: STBC 0x0047b550 _$E154
// FUNCTION: STBC 0x0047b560 _$E159
// FUNCTION: STBC 0x0047b570 _$E158
// FUNCTION: STBC 0x0047b580 _$E163
// FUNCTION: STBC 0x0047b590 _$E162
// FUNCTION: STBC 0x0047b5a0 _$E170
// FUNCTION: STBC 0x0047b5b0 _$E169
// FUNCTION: STBC 0x0047b5c0 _$E180
// FUNCTION: STBC 0x0047b5d0 _$E179
// FUNCTION: STBC 0x0047b5e0 _$E184
// FUNCTION: STBC 0x0047b5f0 _$E183
// FUNCTION: STBC 0x0047b600 _$E189
// FUNCTION: STBC 0x0047b610 _$E188
// FUNCTION: STBC 0x0047b620 _$E201
// FUNCTION: STBC 0x0047b630 _$E200
// FUNCTION: STBC 0x0047b640 _$E205
// FUNCTION: STBC 0x0047b650 _$E204
// FUNCTION: STBC 0x0047b660 _$E209
// FUNCTION: STBC 0x0047b670 _$E208
// FUNCTION: STBC 0x0047b680 _$E216
// FUNCTION: STBC 0x0047b690 _$E215
// FUNCTION: STBC 0x0047b6a0 _$E220
// FUNCTION: STBC 0x0047b6b0 _$E219
// FUNCTION: STBC 0x0047b6c0 _$E226
// FUNCTION: STBC 0x0047b6d0 _$E225
// FUNCTION: STBC 0x0047b6e0 _$E230
// FUNCTION: STBC 0x0047b6f0 _$E229
// FUNCTION: STBC 0x0047b700 _$E234
// FUNCTION: STBC 0x0047b710 _$E233
// FUNCTION: STBC 0x0047b720 _$E238
// FUNCTION: STBC 0x0047b730 _$E237
// FUNCTION: STBC 0x0047b740 _$E242
// FUNCTION: STBC 0x0047b750 _$E241
// FUNCTION: STBC 0x0047b760 _$E246
// FUNCTION: STBC 0x0047b770 _$E245
// FUNCTION: STBC 0x0047b780 _$E250
// FUNCTION: STBC 0x0047b790 _$E249
// FUNCTION: STBC 0x0047b7a0 _$E254
// FUNCTION: STBC 0x0047b7b0 _$E253
// FUNCTION: STBC 0x0047b7c0 _$E258
// FUNCTION: STBC 0x0047b7d0 _$E257
// FUNCTION: STBC 0x0047b810 _$E262
// FUNCTION: STBC 0x0047b820 _$E261
// FUNCTION: STBC 0x0047b830 _$E266
// FUNCTION: STBC 0x0047b840 _$E265
// FUNCTION: STBC 0x0047b850 _$E271
// FUNCTION: STBC 0x0047b860 _$E270
// FUNCTION: STBC 0x0047b870 _$E275
// FUNCTION: STBC 0x0047b880 _$E274
// FUNCTION: STBC 0x0047b890 _$E280
// FUNCTION: STBC 0x0047b8a0 _$E279
// FUNCTION: STBC 0x0047b8b0 _$E284
// FUNCTION: STBC 0x0047b8c0 _$E283
// FUNCTION: STBC 0x0047b8d0 _$E288
// FUNCTION: STBC 0x0047b8e0 _$E287
// FUNCTION: STBC 0x0047b8f0 _$E292
// FUNCTION: STBC 0x0047b900 _$E291
// FUNCTION: STBC 0x0047b910 _$E296
// FUNCTION: STBC 0x0047b920 _$E295
// FUNCTION: STBC 0x0047b930 _$E301
// FUNCTION: STBC 0x0047b940 _$E300
// FUNCTION: STBC 0x0047b950 _$E305
// FUNCTION: STBC 0x0047b960 _$E304
// FUNCTION: STBC 0x0047b970 _$E309
// FUNCTION: STBC 0x0047b980 _$E308
// FUNCTION: STBC 0x0047b990 _$E313
// FUNCTION: STBC 0x0047b9a0 _$E312
// FUNCTION: STBC 0x0047b9b0 _$E319
// FUNCTION: STBC 0x0047b9c0 _$E318
// FUNCTION: STBC 0x0047b9d0 _$E324
// FUNCTION: STBC 0x0047b9e0 _$E323
// FUNCTION: STBC 0x0047b9f0 _$E329
// FUNCTION: STBC 0x0047ba00 _$E328
// FUNCTION: STBC 0x0047ba10 _$E333
// FUNCTION: STBC 0x0047ba20 _$E332
// FUNCTION: STBC 0x0047ba30 _$E338
// FUNCTION: STBC 0x0047ba40 _$E337
// FUNCTION: STBC 0x0047ba50 _$E342
// FUNCTION: STBC 0x0047ba60 _$E341
// FUNCTION: STBC 0x0047ba70 _$E346
// FUNCTION: STBC 0x0047ba80 _$E345
// FUNCTION: STBC 0x0047ba90 _$E351
// FUNCTION: STBC 0x0047baa0 _$E350
// FUNCTION: STBC 0x0047bab0 _$E355
// FUNCTION: STBC 0x0047bac0 _$E354
// FUNCTION: STBC 0x0047bad0 _$E360
// FUNCTION: STBC 0x0047bae0 _$E359
// FUNCTION: STBC 0x0047baf0 _$E364
// FUNCTION: STBC 0x0047bb00 _$E363
// FUNCTION: STBC 0x0047bb10 _$E368
// FUNCTION: STBC 0x0047bb20 _$E367
// FUNCTION: STBC 0x0047bb30 _$E373
// FUNCTION: STBC 0x0047bb40 _$E372
// FUNCTION: STBC 0x0047bb50 _$E378
// FUNCTION: STBC 0x0047bb60 _$E377
// FUNCTION: STBC 0x0047bb70 _$E382
// FUNCTION: STBC 0x0047bb80 _$E381
// FUNCTION: STBC 0x0047bb90 _$E386
// FUNCTION: STBC 0x0047bba0 _$E385
// FUNCTION: STBC 0x0047bbb0 _$E390
// FUNCTION: STBC 0x0047bbc0 _$E389
// FUNCTION: STBC 0x0047bbd0 _$E394
// FUNCTION: STBC 0x0047bbe0 _$E393
// FUNCTION: STBC 0x0047bbf0 _$E398
// FUNCTION: STBC 0x0047bc00 _$E397
// FUNCTION: STBC 0x0047bc10 _$E402
// FUNCTION: STBC 0x0047bc20 _$E401
// FUNCTION: STBC 0x0047bc30 _$E406
// FUNCTION: STBC 0x0047bc40 _$E405
// FUNCTION: STBC 0x0047bc50 _$E410
// FUNCTION: STBC 0x0047bc60 _$E409
// FUNCTION: STBC 0x0047bc70 _$E415
// FUNCTION: STBC 0x0047bc80 _$E414
// FUNCTION: STBC 0x0047bc90 _$E419
// FUNCTION: STBC 0x0047bca0 _$E418
// FUNCTION: STBC 0x0047bcb0 _$E424
// FUNCTION: STBC 0x0047bcc0 _$E423
// FUNCTION: STBC 0x0047bcd0 _$E429
// FUNCTION: STBC 0x0047bce0 _$E428
// FUNCTION: STBC 0x0047bcf0 _$E433
// FUNCTION: STBC 0x0047bd00 _$E432
// FUNCTION: STBC 0x0047bd10 _$E438
// FUNCTION: STBC 0x0047bd20 _$E437
// FUNCTION: STBC 0x0047bd30 _$E442
// FUNCTION: STBC 0x0047bd40 _$E441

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
		TGObject *object = UnSerializeObject( stream, 0 );
		if ( object == NULL || !object->IsTypeOf( CT_CONDITION_EVENT_CREATOR ) ) {
			loaded = false;
		}
	}
	return loaded;
}
