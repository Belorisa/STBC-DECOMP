/*
===============================================================================

	SequenceAI.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "AILog.h"
#include "PyEmbed.h"
#include "SequenceAI.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004932a0 _$E36
// FUNCTION: STBC 0x004932b0 _$E33
// FUNCTION: STBC 0x004932c0 _$E35
// FUNCTION: STBC 0x004932d0 _$E34
// FUNCTION: STBC 0x004932e0 _$E42
// FUNCTION: STBC 0x004932f0 _$E39
// FUNCTION: STBC 0x00493300 _$E41
// FUNCTION: STBC 0x00493310 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00493320 _$E87
// FUNCTION: STBC 0x00493330 _$E86
// FUNCTION: STBC 0x00493340 _$E91
// FUNCTION: STBC 0x00493350 _$E90
// FUNCTION: STBC 0x00493360 _$E111
// FUNCTION: STBC 0x00493370 _$E110
// FUNCTION: STBC 0x00493380 _$E115
// FUNCTION: STBC 0x00493390 _$E114
// FUNCTION: STBC 0x004933a0 _$E119
// FUNCTION: STBC 0x004933b0 _$E118
// FUNCTION: STBC 0x004933c0 _$E123
// FUNCTION: STBC 0x004933d0 _$E122
// FUNCTION: STBC 0x004933e0 _$E129
// FUNCTION: STBC 0x004933f0 _$E128
// FUNCTION: STBC 0x00493400 _$E140
// FUNCTION: STBC 0x00493410 _$E139
// FUNCTION: STBC 0x00493420 _$E154
// FUNCTION: STBC 0x00493430 _$E153
// FUNCTION: STBC 0x00493440 _$E159
// FUNCTION: STBC 0x00493450 _$E158
// FUNCTION: STBC 0x00493460 _$E168
// FUNCTION: STBC 0x00493470 _$E167
// FUNCTION: STBC 0x00493480 _$E172
// FUNCTION: STBC 0x00493490 _$E171
// FUNCTION: STBC 0x004934a0 _$E179
// FUNCTION: STBC 0x004934b0 _$E178
// FUNCTION: STBC 0x004934c0 _$E186
// FUNCTION: STBC 0x004934d0 _$E185
// FUNCTION: STBC 0x004934e0 _$E196
// FUNCTION: STBC 0x004934f0 _$E195
// FUNCTION: STBC 0x00493500 _$E200
// FUNCTION: STBC 0x00493510 _$E199
// FUNCTION: STBC 0x00493520 _$E205
// FUNCTION: STBC 0x00493530 _$E204
// FUNCTION: STBC 0x00493540 _$E210
// FUNCTION: STBC 0x00493550 _$E209
// FUNCTION: STBC 0x00493560 _$E219
// FUNCTION: STBC 0x00493570 _$E218
// FUNCTION: STBC 0x00493580 _$E223
// FUNCTION: STBC 0x00493590 _$E222
// FUNCTION: STBC 0x004935a0 _$E230
// FUNCTION: STBC 0x004935b0 _$E229
// FUNCTION: STBC 0x004935c0 _$E234
// FUNCTION: STBC 0x004935d0 _$E233
// FUNCTION: STBC 0x004935e0 _$E240
// FUNCTION: STBC 0x004935f0 _$E239
// FUNCTION: STBC 0x00493600 _$E244
// FUNCTION: STBC 0x00493610 _$E243
// FUNCTION: STBC 0x00493620 _$E248
// FUNCTION: STBC 0x00493630 _$E247
// FUNCTION: STBC 0x00493640 _$E252
// FUNCTION: STBC 0x00493650 _$E251
// FUNCTION: STBC 0x00493660 _$E256
// FUNCTION: STBC 0x00493670 _$E255
// FUNCTION: STBC 0x00493680 _$E260
// FUNCTION: STBC 0x00493690 _$E259
// FUNCTION: STBC 0x004936a0 _$E264
// FUNCTION: STBC 0x004936b0 _$E263
// FUNCTION: STBC 0x004936c0 _$E268
// FUNCTION: STBC 0x004936d0 _$E267
// FUNCTION: STBC 0x004936e0 _$E272
// FUNCTION: STBC 0x004936f0 _$E271
// FUNCTION: STBC 0x00493700 _$E276
// FUNCTION: STBC 0x00493710 _$E275
// FUNCTION: STBC 0x00493720 _$E281
// FUNCTION: STBC 0x00493730 _$E280
// FUNCTION: STBC 0x00493740 _$E286
// FUNCTION: STBC 0x00493750 _$E285
// FUNCTION: STBC 0x00493760 _$E290
// FUNCTION: STBC 0x00493770 _$E289
// FUNCTION: STBC 0x00493780 _$E295
// FUNCTION: STBC 0x00493790 _$E294
// FUNCTION: STBC 0x004937a0 _$E299
// FUNCTION: STBC 0x004937b0 _$E298
// FUNCTION: STBC 0x004937c0 _$E303
// FUNCTION: STBC 0x004937d0 _$E302
// FUNCTION: STBC 0x004937e0 _$E307
// FUNCTION: STBC 0x004937f0 _$E306
// FUNCTION: STBC 0x00493800 _$E311
// FUNCTION: STBC 0x00493810 _$E310
// FUNCTION: STBC 0x00493820 _$E316
// FUNCTION: STBC 0x00493830 _$E315
// FUNCTION: STBC 0x00493840 _$E320
// FUNCTION: STBC 0x00493850 _$E319
// FUNCTION: STBC 0x00493860 _$E324
// FUNCTION: STBC 0x00493870 _$E323
// FUNCTION: STBC 0x00493880 _$E328
// FUNCTION: STBC 0x00493890 _$E327
// FUNCTION: STBC 0x004938d0 _$E334
// FUNCTION: STBC 0x004938e0 _$E333
// FUNCTION: STBC 0x004938f0 _$E339
// FUNCTION: STBC 0x00493900 _$E338
// FUNCTION: STBC 0x00493910 _$E344
// FUNCTION: STBC 0x00493920 _$E343
// FUNCTION: STBC 0x00493930 _$E348
// FUNCTION: STBC 0x00493940 _$E347
// FUNCTION: STBC 0x00493950 _$E353
// FUNCTION: STBC 0x00493960 _$E352
// FUNCTION: STBC 0x00493970 _$E357
// FUNCTION: STBC 0x00493980 _$E356
// FUNCTION: STBC 0x00493990 _$E361
// FUNCTION: STBC 0x004939a0 _$E360
// FUNCTION: STBC 0x004939b0 _$E366
// FUNCTION: STBC 0x004939c0 _$E365
// FUNCTION: STBC 0x004939d0 _$E370
// FUNCTION: STBC 0x004939e0 _$E369
// FUNCTION: STBC 0x004939f0 _$E375
// FUNCTION: STBC 0x00493a00 _$E374
// FUNCTION: STBC 0x00493a10 _$E379
// FUNCTION: STBC 0x00493a20 _$E378
// FUNCTION: STBC 0x00493a30 _$E383
// FUNCTION: STBC 0x00493a40 _$E382
// FUNCTION: STBC 0x00493a50 _$E388
// FUNCTION: STBC 0x00493a60 _$E387
// FUNCTION: STBC 0x00493a70 _$E393
// FUNCTION: STBC 0x00493a80 _$E392
// FUNCTION: STBC 0x00493a90 _$E397
// FUNCTION: STBC 0x00493aa0 _$E396
// FUNCTION: STBC 0x00493ab0 _$E401
// FUNCTION: STBC 0x00493ac0 _$E400
// FUNCTION: STBC 0x00493ad0 _$E406
// FUNCTION: STBC 0x00493ae0 _$E405
// FUNCTION: STBC 0x00493af0 _$E410
// FUNCTION: STBC 0x00493b00 _$E409
// FUNCTION: STBC 0x00493b10 _$E414
// FUNCTION: STBC 0x00493b20 _$E413
// FUNCTION: STBC 0x00493b30 _$E418
// FUNCTION: STBC 0x00493b40 _$E417
// FUNCTION: STBC 0x00493b50 _$E422
// FUNCTION: STBC 0x00493b60 _$E421
// FUNCTION: STBC 0x00493b70 _$E431
// FUNCTION: STBC 0x00493b80 _$E430
// FUNCTION: STBC 0x00493b90 _$E436
// FUNCTION: STBC 0x00493ba0 _$E435
// FUNCTION: STBC 0x00493bb0 _$E440
// FUNCTION: STBC 0x00493bc0 _$E439
// FUNCTION: STBC 0x00493bd0 _$E445
// FUNCTION: STBC 0x00493be0 _$E444
// FUNCTION: STBC 0x00493bf0 _$E450
// FUNCTION: STBC 0x00493c00 _$E449
// FUNCTION: STBC 0x00493c10 _$E520
// FUNCTION: STBC 0x00493c20 _$E519
// FUNCTION: STBC 0x00493c30 _$E525
// FUNCTION: STBC 0x00493c40 _$E524
// FUNCTION: STBC 0x00493c50 _$E529
// FUNCTION: STBC 0x00493c60 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004938a0 _$E583
// FUNCTION: STBC 0x004938c0 _$E582

// FUNCTION: STBC 0x00492770 _$E572
// FUNCTION: STBC 0x00492780 _$E571
static AICreateFunctionRegistration sequenceAIRegistration( AI_TYPE_SEQUENCE, SequenceAI::Create );

/*
================
SequenceAI::SequenceAI
================
*/
// FUNCTION: STBC 0x004927d0 ??0SequenceAI@@QAE@PAVPhysicsObjectClass@@PAD@Z
SequenceAI::SequenceAI( PhysicsObjectClass *object, char *name_ ) : ArtificialIntelligence( object, name_ ),
	count( 0 ), current( -1 ), ais( NULL ), loopsLeft( 1 ), loopCount( 1 ),
	resetIfInterrupted( false ), doubleCheckAllDone( false ), skipDormant( false ) {
}

/*
================
SequenceAI::~SequenceAI

Deletes the AIs.
================
*/
// FUNCTION: STBC 0x00492870
// FUNCTION: STBC 0x00492850 ??_GSequenceAI@@UAEPAXI@Z
SequenceAI::~SequenceAI( void ) {
	for ( int i = 0; i < count; i++ ) {
		delete ais[i];
	}
	delete [] ais;
}

/*
================
SequenceAI::AddAI

The AI's parent becomes this sequence.
================
*/
// FUNCTION: STBC 0x004928f0
void SequenceAI::AddAI( ArtificialIntelligence *ai ) {
	ArtificialIntelligence **newAIs = new ArtificialIntelligence *[count + 1];
	memcpy( newAIs, ais, count * sizeof( ArtificialIntelligence * ) );
	delete [] ais;
	ais = newAIs;
	ais[count] = ai->GetOptimizedVersion();
	ais[count]->SetParentID( GetID() );
	count++;
}

/*
================
SequenceAI::RemoveAI
================
*/
// FUNCTION: STBC 0x00492960
void SequenceAI::RemoveAI( ArtificialIntelligence *ai ) {
	for ( int i = 0; i < count; i++ ) {
		if ( ais[i] == ai ) {
			RemoveAIByIndex( i );
			return;
		}
	}
}

/*
================
SequenceAI::RemoveAIByIndex
================
*/
// FUNCTION: STBC 0x00492990
void SequenceAI::RemoveAIByIndex( int index ) {
	if ( index >= 0 && index < count ) {
		ArtificialIntelligence *ai = ais[index];
		memmove( &ais[index], &ais[index + 1], ( count - ( index + 1 ) ) * sizeof( ArtificialIntelligence * ) );
		count--;
		ais[count] = NULL;
		delete ai;
	}
}

/*
================
SequenceAI::GetAI
================
*/
// FUNCTION: STBC 0x004929f0
ArtificialIntelligence *SequenceAI::GetAI( int index ) {
	if ( index >= 0 && index < count ) {
		return ais[index];
	}
	return NULL;
}

/*
================
SequenceAI::GetAllAIsInTree
================
*/
// FUNCTION: STBC 0x00492a10
void SequenceAI::GetAllAIsInTree( NiTList<ArtificialIntelligence *> &ais_ ) {
	ais_.AddTail( this );
	for ( int i = 0; i < count; i++ ) {
		ais[i]->GetAllAIsInTree( ais_ );
	}
}

/*
================
SequenceAI::GetFocusAIs
================
*/
// FUNCTION: STBC 0x00492a90
void SequenceAI::GetFocusAIs( NiTList<ArtificialIntelligence *> &ais_ ) {
	if ( HasFocus() ) {
		ais_.AddTail( this );
		for ( int i = 0; i < count; i++ ) {
			if ( ais[i]->HasFocus() ) {
				ais[i]->GetFocusAIs( ais_ );
			}
		}
	}
}

/*
================
SequenceAI::SetActive
================
*/
// FUNCTION: STBC 0x00492b10
void SequenceAI::SetActive( void ) {
	AILog log( "SequenceAI(%s)::SetActive", name );
	active = true;
	if ( current >= 0 && !ais[current]->IsActive() ) {
		ais[current]->SetActive();
	}
}

/*
================
SequenceAI::SetInactive
================
*/
// FUNCTION: STBC 0x00492b90
void SequenceAI::SetInactive( void ) {
	AILog log( "SequenceAI(%s)::SetInactive", name );
	active = false;
	if ( current >= 0 && ais[current]->IsActive() ) {
		ais[current]->SetInactive();
	}
	if ( resetIfInterrupted ) {
		Reset();
	}
}

/*
================
SequenceAI::GotFocus
================
*/
// FUNCTION: STBC 0x00492c20
void SequenceAI::GotFocus( void ) {
	AILog log( "SequenceAI(%s)::GotFocus", GetName() );
	focus = true;
}

/*
================
SequenceAI::LostFocus
================
*/
// FUNCTION: STBC 0x00492c50
void SequenceAI::LostFocus( void ) {
	AILog log( "SequenceAI(%s)::LostFocus", name );
	if ( current >= 0 && ais[current]->HasFocus() ) {
		ais[current]->LostFocus();
	}
	focus = false;
}

/*
================
SequenceAI::IsInterruptable
================
*/
// FUNCTION: STBC 0x00492cd0
bool SequenceAI::IsInterruptable( void ) {
	bool result = true;
	result &= interruptable;
	if ( result && IsActive() && current >= 0 && current < count ) {
		result &= ais[current]->IsInterruptable();
	}
	return result;
}

/*
================
SequenceAI::Update

Updates the current AI and moves on while the AIs are done (or dormant
and skipped), each AI at most once per update. Any other status of the
current AI makes the sequence active.
================
*/
// FUNCTION: STBC 0x00492d00
int SequenceAI::Update( double time ) {
	AILog log( "SequenceAI(%s)::Update, contains %d", name, count );
	int updated = 0;
	int dormantCount = 0;
	while ( count != 0 && loopsLeft != 0 && updated < count ) {
		ArtificialIntelligence *ai;
		if ( current < 0 ) {
			ai = SetCurrentAI( 0 );
		} else {
			ai = ais[current];
		}
		if ( !ai->HasFocus() ) {
			ai->GotFocus();
		}

		int status = ai->Update( time );
		updated++;
		if ( status != US_DONE && ( status != US_DORMANT || !skipDormant ) ) {
			return US_ACTIVE;
		}

		ai->LostFocus();
		if ( status == US_DORMANT ) {
			dormantCount++;
		}
		int next = current + 1;
		if ( next >= count ) {
			if ( loopsLeft == LOOP_INFINITE || --loopsLeft > 0 ) {
				SetCurrentAI( 0 );
			}
		} else {
			SetCurrentAI( next );
		}
	}
	if ( dormantCount != 0 ) {
		return US_DORMANT;
	}

	if ( doubleCheckAllDone ) {
		doubleCheckAllDone = false;
		int status = Update( time );
		doubleCheckAllDone = true;
		return status;
	}
	return US_DONE;
}

/*
================
SequenceAI::Reset
================
*/
// FUNCTION: STBC 0x00492e90
void SequenceAI::Reset( void ) {
	loopsLeft = loopCount;
	SetCurrentAI( -1 );
}

/*
================
SequenceAI::IsDormant

Dormant when every AI is; an empty sequence is not.
================
*/
// FUNCTION: STBC 0x00492ea0
bool SequenceAI::IsDormant( void ) {
	AILog log( "SequenceAI(%s)::IsDormant (no easy check)", name );
	for ( int i = 0; i < count; i++ ) {
		if ( !ais[i]->IsDormant() ) {
			return false;
		}
	}
	if ( count == 0 ) {
		return false;
	}
	return true;
}

/*
================
SequenceAI::SetCurrentAI

Only a negative index is checked.
================
*/
// FUNCTION: STBC 0x00492f60
ArtificialIntelligence *SequenceAI::SetCurrentAI( int index ) {
	ArtificialIntelligence *ai = NULL;
	if ( current >= 0 && current < count ) {
		ai = ais[current];
		if ( ai->HasFocus() ) {
			ai->LostFocus();
		}
		if ( ai->IsActive() ) {
			ai->SetInactive();
		}
		ai = NULL;
	}
	current = index;
	if ( index >= 0 ) {
		ai = ais[index];
		ai->Reset();
		ai->SetActive();
	}
	return ai;
}

/*
================
SequenceAI::Serialize
================
*/
// FUNCTION: STBC 0x00492fc0
bool SequenceAI::Serialize( TGStream *stream ) {
	bool result = true;
	result &= ArtificialIntelligence::Serialize( stream );
	if ( result ) {
		stream->WriteInt( count );
		stream->WriteInt( current );
		for ( int i = 0; i < count; i++ ) {
			result &= ais[i]->Serialize( stream );
		}
		stream->WriteInt( loopsLeft );
		stream->WriteInt( loopCount );
		stream->WriteChar( resetIfInterrupted );
		stream->WriteChar( doubleCheckAllDone );
		stream->WriteChar( skipDormant );
	}
	return result;
}

/*
================
SequenceAI::SequenceAI
================
*/
// FUNCTION: STBC 0x00493060 ??0SequenceAI@@QAE@PAVTGStream@@PA_N@Z
SequenceAI::SequenceAI( TGStream *stream, bool *ok ) : ArtificialIntelligence( stream, ok ),
	count( 0 ), current( -1 ), ais( NULL ), loopsLeft( 1 ), loopCount( 1 ),
	resetIfInterrupted( false ), doubleCheckAllDone( false ), skipDormant( false ) {
	if ( *ok ) {
		count = stream->ReadInt();
		current = stream->ReadInt();
		ais = new ArtificialIntelligence *[count];
		for ( int i = 0; i < count; i++ ) {
			ais[i] = CreateFromStream( stream );
			if ( ais[i] == NULL ) {
				*ok = false;
			}
		}
		loopsLeft = stream->ReadInt();
		loopCount = stream->ReadInt();

		char flag = stream->ReadChar();
		if ( flag == true || flag == false ) {
			resetIfInterrupted = flag != 0;
		} else {
			*ok = false;
		}
		flag = stream->ReadChar();
		if ( flag == true || flag == false ) {
			doubleCheckAllDone = flag != 0;
		} else {
			*ok = false;
		}
		flag = stream->ReadChar();
		if ( flag == true || flag == false ) {
			skipDormant = flag != 0;
		} else {
			*ok = false;
		}
	}
}

/*
================
SequenceAI::Create
================
*/
// FUNCTION: STBC 0x004931b0
ArtificialIntelligence *SequenceAI::Create( TGStream *stream ) {
	bool ok = true;
	SequenceAI *ai = new SequenceAI( stream, &ok );
	if ( !ok ) {
		delete ai;
		ai = NULL;
	}
	return ai;
}

/*
================
SequenceAI::FixUpPointers
================
*/
// FUNCTION: STBC 0x00493230
bool SequenceAI::FixUpPointers( void ) {
	for ( int i = 0; i < count; i++ ) {
		if ( ais[i] != NULL && !ais[i]->FixUpPointers() ) {
			return false;
		}
	}
	return true;
}

/*
================
SequenceAI::PostFixUp
================
*/
// FUNCTION: STBC 0x00493270
void SequenceAI::PostFixUp( void ) {
	for ( int i = 0; i < count; i++ ) {
		if ( ais[i] != NULL ) {
			ais[i]->PostFixUp();
		}
	}
}
