/*
===============================================================================

	RandomAI.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "AILog.h"
#include "PyEmbed.h"
#include "RandomAI.h"
#include "TGStream.h"
#include "TGSystemWrapperClass.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00491da0 _$E32
// FUNCTION: STBC 0x00491db0 _$E29
// FUNCTION: STBC 0x00491dc0 _$E31
// FUNCTION: STBC 0x00491dd0 _$E30
// FUNCTION: STBC 0x00491de0 _$E38
// FUNCTION: STBC 0x00491df0 _$E35
// FUNCTION: STBC 0x00491e00 _$E37
// FUNCTION: STBC 0x00491e10 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00491e20 _$E96
// FUNCTION: STBC 0x00491e30 _$E95
// FUNCTION: STBC 0x00491e40 _$E100
// FUNCTION: STBC 0x00491e50 _$E99
// FUNCTION: STBC 0x00491e60 _$E104
// FUNCTION: STBC 0x00491e70 _$E103
// FUNCTION: STBC 0x00491e80 _$E108
// FUNCTION: STBC 0x00491e90 _$E107
// FUNCTION: STBC 0x00491ea0 _$E112
// FUNCTION: STBC 0x00491eb0 _$E111
// FUNCTION: STBC 0x00491ec0 _$E116
// FUNCTION: STBC 0x00491ed0 _$E115
// FUNCTION: STBC 0x00491ee0 _$E138
// FUNCTION: STBC 0x00491ef0 _$E137
// FUNCTION: STBC 0x00491f00 _$E145
// FUNCTION: STBC 0x00491f10 _$E144
// FUNCTION: STBC 0x00491f20 _$E158
// FUNCTION: STBC 0x00491f30 _$E157
// FUNCTION: STBC 0x00491f40 _$E163
// FUNCTION: STBC 0x00491f50 _$E162
// FUNCTION: STBC 0x00491f60 _$E170
// FUNCTION: STBC 0x00491f70 _$E169
// FUNCTION: STBC 0x00491f80 _$E174
// FUNCTION: STBC 0x00491f90 _$E173
// FUNCTION: STBC 0x00491fa0 _$E178
// FUNCTION: STBC 0x00491fb0 _$E177
// FUNCTION: STBC 0x00491fc0 _$E185
// FUNCTION: STBC 0x00491fd0 _$E184
// FUNCTION: STBC 0x00491fe0 _$E195
// FUNCTION: STBC 0x00491ff0 _$E194
// FUNCTION: STBC 0x00492000 _$E199
// FUNCTION: STBC 0x00492010 _$E198
// FUNCTION: STBC 0x00492020 _$E204
// FUNCTION: STBC 0x00492030 _$E203
// FUNCTION: STBC 0x00492040 _$E216
// FUNCTION: STBC 0x00492050 _$E215
// FUNCTION: STBC 0x00492060 _$E220
// FUNCTION: STBC 0x00492070 _$E219
// FUNCTION: STBC 0x00492080 _$E224
// FUNCTION: STBC 0x00492090 _$E223
// FUNCTION: STBC 0x004920a0 _$E231
// FUNCTION: STBC 0x004920b0 _$E230
// FUNCTION: STBC 0x004920c0 _$E235
// FUNCTION: STBC 0x004920d0 _$E234
// FUNCTION: STBC 0x004920e0 _$E241
// FUNCTION: STBC 0x004920f0 _$E240
// FUNCTION: STBC 0x00492100 _$E245
// FUNCTION: STBC 0x00492110 _$E244
// FUNCTION: STBC 0x00492120 _$E249
// FUNCTION: STBC 0x00492130 _$E248
// FUNCTION: STBC 0x00492140 _$E253
// FUNCTION: STBC 0x00492150 _$E252
// FUNCTION: STBC 0x00492160 _$E257
// FUNCTION: STBC 0x00492170 _$E256
// FUNCTION: STBC 0x00492180 _$E261
// FUNCTION: STBC 0x00492190 _$E260
// FUNCTION: STBC 0x004921a0 _$E265
// FUNCTION: STBC 0x004921b0 _$E264
// FUNCTION: STBC 0x004921c0 _$E269
// FUNCTION: STBC 0x004921d0 _$E268
// FUNCTION: STBC 0x004921e0 _$E273
// FUNCTION: STBC 0x004921f0 _$E272
// FUNCTION: STBC 0x00492200 _$E277
// FUNCTION: STBC 0x00492210 _$E276
// FUNCTION: STBC 0x00492220 _$E281
// FUNCTION: STBC 0x00492230 _$E280
// FUNCTION: STBC 0x00492240 _$E286
// FUNCTION: STBC 0x00492250 _$E285
// FUNCTION: STBC 0x00492260 _$E290
// FUNCTION: STBC 0x00492270 _$E289
// FUNCTION: STBC 0x00492280 _$E295
// FUNCTION: STBC 0x00492290 _$E294
// FUNCTION: STBC 0x004922a0 _$E299
// FUNCTION: STBC 0x004922b0 _$E298
// FUNCTION: STBC 0x004922c0 _$E303
// FUNCTION: STBC 0x004922d0 _$E302
// FUNCTION: STBC 0x004922e0 _$E307
// FUNCTION: STBC 0x004922f0 _$E306
// FUNCTION: STBC 0x00492300 _$E311
// FUNCTION: STBC 0x00492310 _$E310
// FUNCTION: STBC 0x00492320 _$E316
// FUNCTION: STBC 0x00492330 _$E315
// FUNCTION: STBC 0x00492340 _$E320
// FUNCTION: STBC 0x00492350 _$E319
// FUNCTION: STBC 0x00492360 _$E324
// FUNCTION: STBC 0x00492370 _$E323
// FUNCTION: STBC 0x004923b0 _$E328
// FUNCTION: STBC 0x004923c0 _$E327
// FUNCTION: STBC 0x004923d0 _$E334
// FUNCTION: STBC 0x004923e0 _$E333
// FUNCTION: STBC 0x004923f0 _$E339
// FUNCTION: STBC 0x00492400 _$E338
// FUNCTION: STBC 0x00492410 _$E344
// FUNCTION: STBC 0x00492420 _$E343
// FUNCTION: STBC 0x00492430 _$E348
// FUNCTION: STBC 0x00492440 _$E347
// FUNCTION: STBC 0x00492450 _$E353
// FUNCTION: STBC 0x00492460 _$E352
// FUNCTION: STBC 0x00492470 _$E357
// FUNCTION: STBC 0x00492480 _$E356
// FUNCTION: STBC 0x00492490 _$E361
// FUNCTION: STBC 0x004924a0 _$E360
// FUNCTION: STBC 0x004924b0 _$E366
// FUNCTION: STBC 0x004924c0 _$E365
// FUNCTION: STBC 0x004924d0 _$E370
// FUNCTION: STBC 0x004924e0 _$E369
// FUNCTION: STBC 0x004924f0 _$E375
// FUNCTION: STBC 0x00492500 _$E374
// FUNCTION: STBC 0x00492510 _$E379
// FUNCTION: STBC 0x00492520 _$E378
// FUNCTION: STBC 0x00492530 _$E383
// FUNCTION: STBC 0x00492540 _$E382
// FUNCTION: STBC 0x00492550 _$E388
// FUNCTION: STBC 0x00492560 _$E387
// FUNCTION: STBC 0x00492570 _$E393
// FUNCTION: STBC 0x00492580 _$E392
// FUNCTION: STBC 0x00492590 _$E397
// FUNCTION: STBC 0x004925a0 _$E396
// FUNCTION: STBC 0x004925b0 _$E401
// FUNCTION: STBC 0x004925c0 _$E400
// FUNCTION: STBC 0x004925d0 _$E405
// FUNCTION: STBC 0x004925e0 _$E404
// FUNCTION: STBC 0x004925f0 _$E409
// FUNCTION: STBC 0x00492600 _$E408
// FUNCTION: STBC 0x00492610 _$E413
// FUNCTION: STBC 0x00492620 _$E412
// FUNCTION: STBC 0x00492630 _$E417
// FUNCTION: STBC 0x00492640 _$E416
// FUNCTION: STBC 0x00492650 _$E421
// FUNCTION: STBC 0x00492660 _$E420
// FUNCTION: STBC 0x00492670 _$E425
// FUNCTION: STBC 0x00492680 _$E424
// FUNCTION: STBC 0x00492690 _$E430
// FUNCTION: STBC 0x004926a0 _$E429
// FUNCTION: STBC 0x004926b0 _$E434
// FUNCTION: STBC 0x004926c0 _$E433
// FUNCTION: STBC 0x004926d0 _$E439
// FUNCTION: STBC 0x004926e0 _$E438
// FUNCTION: STBC 0x004926f0 _$E444
// FUNCTION: STBC 0x00492700 _$E443
// FUNCTION: STBC 0x00492710 _$E448
// FUNCTION: STBC 0x00492720 _$E447
// FUNCTION: STBC 0x00492730 _$E453
// FUNCTION: STBC 0x00492740 _$E452
// FUNCTION: STBC 0x00492750 _$E457
// FUNCTION: STBC 0x00492760 _$E456

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00492380 _$E468
// FUNCTION: STBC 0x004923a0 _$E467

// FUNCTION: STBC 0x00491310 _$E460
// FUNCTION: STBC 0x00491320 _$E459
static AICreateFunctionRegistration randomAIRegistration( AI_TYPE_RANDOM, RandomAI::Create );

/*
================
RandomAI::RandomAI
================
*/
// FUNCTION: STBC 0x00491370 ??0RandomAI@@QAE@PAVPhysicsObjectClass@@PAD@Z
RandomAI::RandomAI( PhysicsObjectClass *object, char *name_ ) : ArtificialIntelligence( object, name_ ),
	currentRan( false ), available( NULL ), count( 0 ), current( -1 ), dormantCount( 0 ), ais( NULL ) {
}

/*
================
RandomAI::CreatePythonInstance
================
*/
// FUNCTION: STBC 0x004913b0
PyObject *RandomAI::CreatePythonInstance( void ) {
	return PyEmbed::NewShadowInstance( this, "RandomAI" );
}

/*
================
RandomAI::GetAIType
================
*/
// FUNCTION: STBC 0x004913c0
int RandomAI::GetAIType( void ) {
	return AI_TYPE_RANDOM;
}

/*
================
RandomAI::IsAIType
================
*/
// FUNCTION: STBC 0x004913d0
bool RandomAI::IsAIType( int type ) {
	return type == AI_TYPE_RANDOM ? true : false;
}

/*
================
RandomAI::~RandomAI

Deletes the AIs.
================
*/
// FUNCTION: STBC 0x00491400
// FUNCTION: STBC 0x004913e0 ??_GRandomAI@@UAEPAXI@Z
RandomAI::~RandomAI( void ) {
	for ( int i = 0; i < count; i++ ) {
		delete ais[i];
	}
	delete [] ais;
	delete [] available;
}

/*
================
RandomAI::AddAI

The AI's parent becomes this RandomAI.
================
*/
// FUNCTION: STBC 0x00491490
void RandomAI::AddAI( ArtificialIntelligence *ai ) {
	ArtificialIntelligence **newAIs = new ArtificialIntelligence *[count + 1];
	memcpy( newAIs, ais, count * sizeof( ArtificialIntelligence * ) );
	delete [] ais;
	ais = newAIs;
	ais[count] = ai->GetOptimizedVersion();
	ais[count]->SetParentID( GetID() );
	count++;

	delete [] available;
	available = new bool[count];
	ResetAvailable();
}

/*
================
RandomAI::GetAllAIsInTree
================
*/
// FUNCTION: STBC 0x00491520
void RandomAI::GetAllAIsInTree( NiTList<ArtificialIntelligence *> &ais_ ) {
	ais_.AddTail( this );
	for ( int i = 0; i < count; i++ ) {
		ais[i]->GetAllAIsInTree( ais_ );
	}
}

/*
================
RandomAI::GetFocusAIs
================
*/
// FUNCTION: STBC 0x004915a0
void RandomAI::GetFocusAIs( NiTList<ArtificialIntelligence *> &ais_ ) {
	if ( HasFocus() ) {
		ais_.AddTail( this );
		// The AIs with the focus add their whole trees, not their focus
		// AIs.
		for ( int i = 0; i < count; i++ ) {
			if ( ais[i]->HasFocus() ) {
				ais[i]->GetAllAIsInTree( ais_ );
			}
		}
	}
}

/*
================
RandomAI::SetActive

Starts over: every AI is available again.
================
*/
// FUNCTION: STBC 0x00491620
void RandomAI::SetActive( void ) {
	AILog log( "RandomAI(%s)::SetActive", name );
	active = true;
	Reset();
}

/*
================
RandomAI::SetInactive

The active flag stays set.
================
*/
// FUNCTION: STBC 0x00491690
void RandomAI::SetInactive( void ) {
	AILog log( "RandomAI(%s)::SetInactive", name );
	if ( current >= 0 && current < count && ais[current]->IsActive() ) {
		ais[current]->SetInactive();
	}
}

/*
================
RandomAI::GotFocus
================
*/
// FUNCTION: STBC 0x00491710
void RandomAI::GotFocus( void ) {
	AILog log( "RandomAI(%s)::GotFocus", GetName() );
	focus = true;
}

/*
================
RandomAI::LostFocus
================
*/
// FUNCTION: STBC 0x00491740
void RandomAI::LostFocus( void ) {
	AILog log( "RandomAI(%s)::LostFocus", name );
	if ( current >= 0 && current < count && ais[current]->HasFocus() ) {
		ais[current]->LostFocus();
	}
	focus = false;
}

/*
================
RandomAI::IsInterruptable
================
*/
// FUNCTION: STBC 0x004917c0
bool RandomAI::IsInterruptable( void ) {
	bool result = true;
	result &= interruptable;
	if ( result && IsActive() && current >= 0 && current < count ) {
		result &= ais[current]->IsInterruptable();
	}
	return result;
}

/*
================
RandomAI::Update

Runs the current AI, picking one first when there is none. An AI that
ends before it was ever active is passed over for another pick at once.
================
*/
// FUNCTION: STBC 0x004917f0
int RandomAI::Update( double time ) {
	AILog log( "RandomAI(%s)::Update, contains %d", name, count );
	if ( ( current < 0 || current >= count ) && !PickNextAI() ) {
		if ( dormantCount != 0 ) {
			return US_DORMANT;
		}
		return US_DONE;
	}

	while ( true ) {
		ArtificialIntelligence *ai = ais[current];
		if ( !ai->IsActive() ) {
			ai->SetActive();
		}
		if ( !ai->HasFocus() ) {
			ai->GotFocus();
		}

		int status = ai->Update( time );
		switch ( status ) {
		case US_DORMANT:
			dormantCount++;
			// fall through
		case US_DONE:
			ai->LostFocus();
			ai->SetInactive();
			if ( currentRan ) {
				return status;
			}
			available[current] = false;
			break;
		case US_ACTIVE:
			currentRan = true;
			// fall through
		default:
			return status;
		}
		if ( !PickNextAI() ) {
			break;
		}
	}

	if ( dormantCount != 0 ) {
		return US_DORMANT;
	}
	return US_DONE;
}

/*
================
RandomAI::Reset
================
*/
// FUNCTION: STBC 0x00491940
void RandomAI::Reset( void ) {
	ResetAvailable();
	SetCurrentAI( -1 );
}

/*
================
RandomAI::IsDormant
================
*/
// FUNCTION: STBC 0x00491960
bool RandomAI::IsDormant( void ) {
	if ( current >= 0 && current < count ) {
		return ais[current]->IsDormant();
	}
	return false;
}

/*
================
RandomAI::PickNextAI
================
*/
// FUNCTION: STBC 0x00491980
bool RandomAI::PickNextAI( void ) {
	SetCurrentAI( -1 );

	int availableCount = 0;
	int i;
	for ( i = 0; i < count; i++ ) {
		availableCount += available[i];
	}

	bool *tried = new bool[count];
	memset( tried, 0, count );
	int triedCount = 0;
	while ( triedCount < availableCount ) {
		int index;
		do {
			// TG: the random number is unsigned in retail (GetRandomNumber
			// itself divides unsigned); the shared declaration says int.
			index = (unsigned int)g_kSystemWrapper.GetRandomNumber( count ) % count;
		} while ( !available[index] || tried[index] );
		tried[index] = true;
		if ( !ais[index]->IsDormant() ) {
			SetCurrentAI( index );
			break;
		}
		available[index] = false;
		dormantCount++;
		triedCount++;
	}
	delete [] tried;

	return current != -1;
}

/*
================
RandomAI::ResetAvailable
================
*/
// FUNCTION: STBC 0x00491a50
void RandomAI::ResetAvailable( void ) {
	for ( int i = 0; i < count; i++ ) {
		available[i] = true;
	}
	dormantCount = 0;
}

/*
================
RandomAI::SetCurrentAI
================
*/
// FUNCTION: STBC 0x00491a80
void RandomAI::SetCurrentAI( int index ) {
	if ( current >= 0 && current < count && ais[current]->IsActive() ) {
		ais[current]->SetInactive();
	}
	current = index;
	if ( IsActive() && index >= 0 && index < count ) {
		ais[current]->SetActive();
		ais[current]->Reset();
	}
	currentRan = false;
}

/*
================
RandomAI::Serialize

The AIs' own results are not checked.
================
*/
// FUNCTION: STBC 0x00491ae0
bool RandomAI::Serialize( TGStream *stream ) {
	bool result = true;
	result &= ArtificialIntelligence::Serialize( stream );
	if ( result ) {
		stream->WriteChar( currentRan );
		stream->WriteInt( count );
		stream->WriteInt( current );
		int i;
		for ( i = 0; i < count; i++ ) {
			stream->WriteChar( available[i] );
		}
		stream->WriteInt( dormantCount );
		for ( i = 0; i < count; i++ ) {
			ais[i]->Serialize( stream );
		}
	}
	return result;
}

/*
================
RandomAI::RandomAI
================
*/
// FUNCTION: STBC 0x00491b70 ??0RandomAI@@QAE@PAVTGStream@@PA_N@Z
RandomAI::RandomAI( TGStream *stream, bool *ok ) : ArtificialIntelligence( stream, ok ),
	currentRan( false ), available( NULL ), count( 0 ), current( -1 ), dormantCount( 0 ), ais( NULL ) {
	if ( *ok ) {
		char flag = stream->ReadChar();
		if ( flag == true || flag == false ) {
			currentRan = flag != 0;
		} else {
			*ok = false;
		}
		if ( *ok ) {
			count = stream->ReadInt();
			current = stream->ReadInt();
			int i;
			if ( count != 0 ) {
				available = new bool[count];
				for ( i = 0; i < count; i++ ) {
					flag = stream->ReadChar();
					if ( flag == true || flag == false ) {
						available[i] = flag != 0;
					} else {
						*ok = false;
					}
				}
			}
			dormantCount = stream->ReadInt();
			ais = new ArtificialIntelligence *[count];
			for ( i = 0; i < count; i++ ) {
				ais[i] = CreateFromStream( stream );
				if ( ais[i] == NULL ) {
					*ok = false;
				}
			}
		}
	}
}

/*
================
RandomAI::Create
================
*/
// FUNCTION: STBC 0x00491cb0
ArtificialIntelligence *RandomAI::Create( TGStream *stream ) {
	bool ok = true;
	RandomAI *ai = new RandomAI( stream, &ok );
	if ( !ok ) {
		delete ai;
		ai = NULL;
	}
	return ai;
}

/*
================
RandomAI::FixUpPointers
================
*/
// FUNCTION: STBC 0x00491d30
bool RandomAI::FixUpPointers( void ) {
	for ( int i = 0; i < count; i++ ) {
		if ( ais[i] != NULL && !ais[i]->FixUpPointers() ) {
			return false;
		}
	}
	return true;
}

/*
================
RandomAI::PostFixUp
================
*/
// FUNCTION: STBC 0x00491d70
void RandomAI::PostFixUp( void ) {
	for ( int i = 0; i < count; i++ ) {
		if ( ais[i] != NULL ) {
			ais[i]->PostFixUp();
		}
	}
}
