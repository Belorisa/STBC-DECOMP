/*
===============================================================================

	PriorityListAI.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "AILog.h"
#include "PriorityListAI.h"
#include "PyEmbed.h"
#include "TGStream.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00490940 _$E32
// FUNCTION: STBC 0x00490950 _$E29
// FUNCTION: STBC 0x00490960 _$E31
// FUNCTION: STBC 0x00490970 _$E30
// FUNCTION: STBC 0x00490980 _$E38
// FUNCTION: STBC 0x00490990 _$E35
// FUNCTION: STBC 0x004909a0 _$E37
// FUNCTION: STBC 0x004909b0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004909c0 _$E96
// FUNCTION: STBC 0x004909d0 _$E95
// FUNCTION: STBC 0x004909e0 _$E100
// FUNCTION: STBC 0x004909f0 _$E99
// FUNCTION: STBC 0x00490a00 _$E104
// FUNCTION: STBC 0x00490a10 _$E103
// FUNCTION: STBC 0x00490a20 _$E108
// FUNCTION: STBC 0x00490a30 _$E107
// FUNCTION: STBC 0x00490a40 _$E112
// FUNCTION: STBC 0x00490a50 _$E111
// FUNCTION: STBC 0x00490a60 _$E116
// FUNCTION: STBC 0x00490a70 _$E115
// FUNCTION: STBC 0x00490a80 _$E138
// FUNCTION: STBC 0x00490a90 _$E137
// FUNCTION: STBC 0x00490aa0 _$E145
// FUNCTION: STBC 0x00490ab0 _$E144
// FUNCTION: STBC 0x00490ac0 _$E158
// FUNCTION: STBC 0x00490ad0 _$E157
// FUNCTION: STBC 0x00490ae0 _$E163
// FUNCTION: STBC 0x00490af0 _$E162
// FUNCTION: STBC 0x00490b00 _$E170
// FUNCTION: STBC 0x00490b10 _$E169
// FUNCTION: STBC 0x00490b20 _$E174
// FUNCTION: STBC 0x00490b30 _$E173
// FUNCTION: STBC 0x00490b40 _$E178
// FUNCTION: STBC 0x00490b50 _$E177
// FUNCTION: STBC 0x00490b60 _$E185
// FUNCTION: STBC 0x00490b70 _$E184
// FUNCTION: STBC 0x00490b80 _$E195
// FUNCTION: STBC 0x00490b90 _$E194
// FUNCTION: STBC 0x00490ba0 _$E199
// FUNCTION: STBC 0x00490bb0 _$E198
// FUNCTION: STBC 0x00490bc0 _$E204
// FUNCTION: STBC 0x00490bd0 _$E203
// FUNCTION: STBC 0x00490be0 _$E216
// FUNCTION: STBC 0x00490bf0 _$E215
// FUNCTION: STBC 0x00490c00 _$E220
// FUNCTION: STBC 0x00490c10 _$E219
// FUNCTION: STBC 0x00490c20 _$E224
// FUNCTION: STBC 0x00490c30 _$E223
// FUNCTION: STBC 0x00490c40 _$E231
// FUNCTION: STBC 0x00490c50 _$E230
// FUNCTION: STBC 0x00490c60 _$E235
// FUNCTION: STBC 0x00490c70 _$E234
// FUNCTION: STBC 0x00490c80 _$E241
// FUNCTION: STBC 0x00490c90 _$E240
// FUNCTION: STBC 0x00490ca0 _$E245
// FUNCTION: STBC 0x00490cb0 _$E244
// FUNCTION: STBC 0x00490cc0 _$E249
// FUNCTION: STBC 0x00490cd0 _$E248
// FUNCTION: STBC 0x00490ce0 _$E253
// FUNCTION: STBC 0x00490cf0 _$E252
// FUNCTION: STBC 0x00490d00 _$E257
// FUNCTION: STBC 0x00490d10 _$E256
// FUNCTION: STBC 0x00490d20 _$E261
// FUNCTION: STBC 0x00490d30 _$E260
// FUNCTION: STBC 0x00490d40 _$E265
// FUNCTION: STBC 0x00490d50 _$E264
// FUNCTION: STBC 0x00490d60 _$E269
// FUNCTION: STBC 0x00490d70 _$E268
// FUNCTION: STBC 0x00490d80 _$E273
// FUNCTION: STBC 0x00490d90 _$E272
// FUNCTION: STBC 0x00490da0 _$E277
// FUNCTION: STBC 0x00490db0 _$E276
// FUNCTION: STBC 0x00490dc0 _$E281
// FUNCTION: STBC 0x00490dd0 _$E280
// FUNCTION: STBC 0x00490de0 _$E286
// FUNCTION: STBC 0x00490df0 _$E285
// FUNCTION: STBC 0x00490e00 _$E290
// FUNCTION: STBC 0x00490e10 _$E289
// FUNCTION: STBC 0x00490e20 _$E295
// FUNCTION: STBC 0x00490e30 _$E294
// FUNCTION: STBC 0x00490e40 _$E299
// FUNCTION: STBC 0x00490e50 _$E298
// FUNCTION: STBC 0x00490e60 _$E303
// FUNCTION: STBC 0x00490e70 _$E302
// FUNCTION: STBC 0x00490e80 _$E307
// FUNCTION: STBC 0x00490e90 _$E306
// FUNCTION: STBC 0x00490ea0 _$E311
// FUNCTION: STBC 0x00490eb0 _$E310
// FUNCTION: STBC 0x00490ec0 _$E316
// FUNCTION: STBC 0x00490ed0 _$E315
// FUNCTION: STBC 0x00490ee0 _$E320
// FUNCTION: STBC 0x00490ef0 _$E319
// FUNCTION: STBC 0x00490f00 _$E324
// FUNCTION: STBC 0x00490f10 _$E323
// FUNCTION: STBC 0x00490f20 _$E328
// FUNCTION: STBC 0x00490f30 _$E327
// FUNCTION: STBC 0x00490f40 _$E334
// FUNCTION: STBC 0x00490f50 _$E333
// FUNCTION: STBC 0x00490f90 _$E339
// FUNCTION: STBC 0x00490fa0 _$E338
// FUNCTION: STBC 0x00490fb0 _$E344
// FUNCTION: STBC 0x00490fc0 _$E343
// FUNCTION: STBC 0x00490fd0 _$E348
// FUNCTION: STBC 0x00490fe0 _$E347
// FUNCTION: STBC 0x00490ff0 _$E353
// FUNCTION: STBC 0x00491000 _$E352
// FUNCTION: STBC 0x00491010 _$E357
// FUNCTION: STBC 0x00491020 _$E356
// FUNCTION: STBC 0x00491030 _$E361
// FUNCTION: STBC 0x00491040 _$E360
// FUNCTION: STBC 0x00491050 _$E366
// FUNCTION: STBC 0x00491060 _$E365
// FUNCTION: STBC 0x00491070 _$E370
// FUNCTION: STBC 0x00491080 _$E369
// FUNCTION: STBC 0x00491090 _$E375
// FUNCTION: STBC 0x004910a0 _$E374
// FUNCTION: STBC 0x004910b0 _$E379
// FUNCTION: STBC 0x004910c0 _$E378
// FUNCTION: STBC 0x004910d0 _$E383
// FUNCTION: STBC 0x004910e0 _$E382
// FUNCTION: STBC 0x004910f0 _$E388
// FUNCTION: STBC 0x00491100 _$E387
// FUNCTION: STBC 0x00491110 _$E393
// FUNCTION: STBC 0x00491120 _$E392
// FUNCTION: STBC 0x00491130 _$E397
// FUNCTION: STBC 0x00491140 _$E396
// FUNCTION: STBC 0x00491150 _$E401
// FUNCTION: STBC 0x00491160 _$E400
// FUNCTION: STBC 0x00491170 _$E405
// FUNCTION: STBC 0x00491180 _$E404
// FUNCTION: STBC 0x00491190 _$E409
// FUNCTION: STBC 0x004911a0 _$E408
// FUNCTION: STBC 0x004911b0 _$E413
// FUNCTION: STBC 0x004911c0 _$E412
// FUNCTION: STBC 0x004911d0 _$E417
// FUNCTION: STBC 0x004911e0 _$E416
// FUNCTION: STBC 0x004911f0 _$E421
// FUNCTION: STBC 0x00491200 _$E420
// FUNCTION: STBC 0x00491210 _$E425
// FUNCTION: STBC 0x00491220 _$E424
// FUNCTION: STBC 0x00491230 _$E430
// FUNCTION: STBC 0x00491240 _$E429
// FUNCTION: STBC 0x00491250 _$E434
// FUNCTION: STBC 0x00491260 _$E433
// FUNCTION: STBC 0x00491270 _$E439
// FUNCTION: STBC 0x00491280 _$E438
// FUNCTION: STBC 0x00491290 _$E444
// FUNCTION: STBC 0x004912a0 _$E443
// FUNCTION: STBC 0x004912b0 _$E448
// FUNCTION: STBC 0x004912c0 _$E447
// FUNCTION: STBC 0x004912d0 _$E453
// FUNCTION: STBC 0x004912e0 _$E452
// FUNCTION: STBC 0x004912f0 _$E457
// FUNCTION: STBC 0x00491300 _$E456

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00490f60 _$E468
// FUNCTION: STBC 0x00490f80 _$E467

// FUNCTION: STBC 0x0048fc50 _$E460
// FUNCTION: STBC 0x0048fc60 _$E459
static AICreateFunctionRegistration priorityListAIRegistration( AI_TYPE_PRIORITY_LIST, PriorityListAI::Create );

/*
================
PriorityListAI::PriorityListAI
================
*/
// FUNCTION: STBC 0x0048fcb0 ??0PriorityListAI@@QAE@PAVPhysicsObjectClass@@PAD@Z
PriorityListAI::PriorityListAI( PhysicsObjectClass *object, char *name_ ) : ArtificialIntelligence( object, name_ ) {
	currentAI = NULL;
	count = 0;
	capacity = 0;
	entries = NULL;
}

/*
================
PriorityListAI::CreatePythonInstance
================
*/
// FUNCTION: STBC 0x0048fce0
PyObject *PriorityListAI::CreatePythonInstance( void ) {
	return PyEmbed::NewShadowInstance( this, "PriorityListAI" );
}

/*
================
PriorityListAI::GetAIType
================
*/
// FUNCTION: STBC 0x0048fcf0
int PriorityListAI::GetAIType( void ) {
	return AI_TYPE_PRIORITY_LIST;
}

/*
================
PriorityListAI::IsAIType
================
*/
// FUNCTION: STBC 0x0048fd00
bool PriorityListAI::IsAIType( int type ) {
	return type == AI_TYPE_PRIORITY_LIST ? true : false;
}

/*
================
PriorityListAI::~PriorityListAI

Deletes the AIs.
================
*/
// FUNCTION: STBC 0x0048fd30
// FUNCTION: STBC 0x0048fd10 ??_GPriorityListAI@@UAEPAXI@Z
PriorityListAI::~PriorityListAI( void ) {
	for ( int i = 0; i < count; i++ ) {
		delete entries[i].ai;
		entries[i].ai = NULL;
	}
	delete [] entries;
	count = 0;
	capacity = 0;
	currentAI = NULL;
}

/*
================
PriorityListAI::AddAI

The AI's parent becomes this list.
================
*/
// FUNCTION: STBC 0x0048fdd0
void PriorityListAI::AddAI( ArtificialIntelligence *ai, int priority ) {
	int index;
	for ( index = 0; index < count; index++ ) {
		if ( entries[index].priority > priority ) {
			break;
		}
	}

	if ( count >= capacity ) {
		PriorityListEntry *newEntries = new PriorityListEntry[capacity + 1];
		memcpy( newEntries, entries, count * sizeof( PriorityListEntry ) );
		memset( &newEntries[capacity], 0, sizeof( PriorityListEntry ) );
		delete [] entries;
		entries = newEntries;
		capacity++;
	}

	memmove( &entries[index + 1], &entries[index], ( count - index ) * sizeof( PriorityListEntry ) );
	entries[index].ai = ai->GetOptimizedVersion();
	entries[index].ai->SetParentID( GetID() );
	entries[index].priority = priority;
	count++;
}

/*
================
PriorityListAI::RemoveAIByPriority
================
*/
// FUNCTION: STBC 0x0048fec0
void PriorityListAI::RemoveAIByPriority( int priority ) {
	for ( int i = 0; i < count; i++ ) {
		if ( entries[i].priority == priority ) {
			ArtificialIntelligence *ai = entries[i].ai;
			if ( currentAI == ai ) {
				currentAI = NULL;
			}
			if ( ai->HasFocus() ) {
				ai->LostFocus();
			}
			if ( ai->IsActive() ) {
				ai->SetInactive();
			}
			delete ai;

			memmove( &entries[i], &entries[i + 1], ( count - ( i + 1 ) ) * sizeof( PriorityListEntry ) );
			count--;
			memset( &entries[count], 0, sizeof( PriorityListEntry ) );
			return;
		}
	}
}

/*
================
PriorityListAI::RemoveAI
================
*/
// FUNCTION: STBC 0x0048ff80
void PriorityListAI::RemoveAI( ArtificialIntelligence *ai ) {
	for ( int i = 0; i < count; i++ ) {
		if ( entries[i].ai == ai ) {
			if ( currentAI == ai ) {
				currentAI = NULL;
			}
			if ( ai->HasFocus() ) {
				ai->LostFocus();
			}
			if ( ai->IsActive() ) {
				ai->SetInactive();
			}
			delete ai;

			memmove( &entries[i], &entries[i + 1], ( count - ( i + 1 ) ) * sizeof( PriorityListEntry ) );
			count--;
			memset( &entries[count], 0, sizeof( PriorityListEntry ) );
			return;
		}
	}
}

/*
================
PriorityListAI::GetAllAIsInTree
================
*/
// FUNCTION: STBC 0x00490030
void PriorityListAI::GetAllAIsInTree( NiTList<ArtificialIntelligence *> &ais ) {
	ais.AddTail( this );
	for ( int i = 0; i < count; i++ ) {
		entries[i].ai->GetAllAIsInTree( ais );
	}
}

/*
================
PriorityListAI::GetFocusAIs
================
*/
// FUNCTION: STBC 0x004900b0
void PriorityListAI::GetFocusAIs( NiTList<ArtificialIntelligence *> &ais ) {
	if ( HasFocus() ) {
		ais.AddTail( this );
		for ( int i = 0; i < count; i++ ) {
			if ( entries[i].ai->HasFocus() ) {
				entries[i].ai->GetFocusAIs( ais );
			}
		}
	}
}

/*
================
PriorityListAI::SetActive

Activates the AIs up to the current one that are not done.
================
*/
// FUNCTION: STBC 0x00490140
void PriorityListAI::SetActive( void ) {
	AILog log( "PriorityListAI(%s)::SetActive", name );
	active = true;
	for ( int i = 0; i < count; i++ ) {
		PriorityListEntry *entry = &entries[i];
		ArtificialIntelligence *ai = entry->ai;
		if ( !entry->done && !ai->IsActive() ) {
			ai->SetActive();
		}
		if ( ai == currentAI ) {
			break;
		}
	}
}

/*
================
PriorityListAI::SetInactive
================
*/
// FUNCTION: STBC 0x004901e0
void PriorityListAI::SetInactive( void ) {
	AILog log( "PriorityListAI(%s)::SetInactive", name );
	active = false;
	for ( int i = 0; i < count; i++ ) {
		PriorityListEntry *entry = &entries[i];
		if ( entry->ai->IsActive() ) {
			entry->ai->SetInactive();
		}
	}
}

/*
================
PriorityListAI::GotFocus

The focus goes to the current AI only when it updates.
================
*/
// FUNCTION: STBC 0x00490270
void PriorityListAI::GotFocus( void ) {
	AILog log( "PriorityListAI(%s)::GotFocus", GetName() );
	focus = true;
}

/*
================
PriorityListAI::LostFocus
================
*/
// FUNCTION: STBC 0x004902a0
void PriorityListAI::LostFocus( void ) {
	AILog log( "PriorityListAI(%s)::LostFocus", name );
	if ( currentAI != NULL && currentAI->HasFocus() ) {
		currentAI->LostFocus();
	}
	focus = false;
}

/*
================
PriorityListAI::IsInterruptable

Interruptable only when the current AI is too, while the list is active.
================
*/
// FUNCTION: STBC 0x00490310
bool PriorityListAI::IsInterruptable( void ) {
	bool result = true;
	result &= interruptable;
	if ( result && IsActive() && currentAI != NULL ) {
		result &= currentAI->IsInterruptable();
	}
	return result;
}

/*
================
PriorityListAI::Update

Runs the first AI that is not done and can take over: one that is not
dormant, while the current AI can be interrupted. An active AI ends the
update and deactivates the AIs after it; otherwise the next one is tried.
================
*/
// FUNCTION: STBC 0x00490340
int PriorityListAI::Update( double time ) {
	AILog log( "PriorityListAI(%s)::Update, contains %d", name, count );
	int dormantCount = 0;
	for ( int i = 0; i < count; i++ ) {
		if ( entries[i].done ) {
			continue;
		}
		ArtificialIntelligence *ai = entries[i].ai;
		if ( !ai->IsActive() ) {
			ai->SetActive();
		}
		if ( ai != currentAI ) {
			if ( currentAI != NULL && !currentAI->IsInterruptable() ) {
				continue;
			}
			if ( !ai->IsDormant() ) {
				if ( currentAI != NULL && currentAI->HasFocus() ) {
					currentAI->LostFocus();
				}
				currentAI = ai;
				if ( !ai->IsActive() ) {
					ai->SetActive();
				}
			} else {
				dormantCount++;
				continue;
			}
		}
		if ( !ai->HasFocus() ) {
			ai->GotFocus();
		}

		switch ( ai->Update( time ) ) {
		case US_ACTIVE: {
			for ( int j = i + 1; j < count; j++ ) {
				if ( entries[j].ai->IsActive() ) {
					entries[j].ai->SetInactive();
				}
			}
			return US_ACTIVE;
		}
		case US_DONE:
			entries[i].done = true;
			break;
		case US_DORMANT:
			dormantCount++;
			break;
		}

		if ( ai->HasFocus() ) {
			ai->LostFocus();
		}
		if ( ai == currentAI ) {
			currentAI = NULL;
		}
	}

	if ( dormantCount != 0 ) {
		return US_DORMANT;
	}
	return US_DONE;
}

/*
================
PriorityListAI::Reset

Resets every AI and activates the ones up to the current one again.
================
*/
// FUNCTION: STBC 0x004904f0
void PriorityListAI::Reset( void ) {
	bool beforeCurrent = true;
	for ( int i = 0; i < count; i++ ) {
		ArtificialIntelligence *ai = entries[i].ai;
		ai->Reset();
		entries[i].done = false;
		if ( IsActive() && beforeCurrent && !ai->IsActive() ) {
			ai->SetActive();
		}
		if ( currentAI == ai ) {
			beforeCurrent = false;
		}
	}
}

/*
================
PriorityListAI::IsDormant

Dormant when every AI that is not done is, unless the current AI cannot
be interrupted; an empty list is not.
================
*/
// FUNCTION: STBC 0x00490560
bool PriorityListAI::IsDormant( void ) {
	AILog log( "PriorityListAI(%s)::IsDormant (no easy check)", name );
	if ( !IsActive() || currentAI == NULL || currentAI->IsInterruptable() ) {
		int dormantCount = 0;
		for ( int i = 0; i < count; i++ ) {
			PriorityListEntry *entry = &entries[i];
			if ( !entry->done ) {
				if ( !entry->ai->IsDormant() ) {
					return false;
				}
				dormantCount++;
			}
		}
		if ( dormantCount != 0 ) {
			return true;
		}
	}
	return false;
}

/*
================
PriorityListAI::Serialize

The current AI goes as its index (-1 for none), then each entry with its
AI after a flag.
================
*/
// FUNCTION: STBC 0x00490640
bool PriorityListAI::Serialize( TGStream *stream ) {
	bool result = true;
	result &= ArtificialIntelligence::Serialize( stream );
	if ( result ) {
		int current;
		for ( current = count - 1; current >= 0; current-- ) {
			if ( entries[current].ai == currentAI ) {
				break;
			}
		}
		stream->WriteInt( current );
		stream->WriteInt( count );
		for ( int i = 0; i < count; i++ ) {
			stream->WriteInt( entries[i].priority );
			stream->WriteChar( entries[i].done );
			if ( entries[i].ai != NULL ) {
				stream->WriteChar( true );
				result &= entries[i].ai->Serialize( stream );
			} else {
				stream->WriteChar( false );
			}
		}
	}
	return result;
}

/*
================
PriorityListAI::PriorityListAI
================
*/
// FUNCTION: STBC 0x00490710 ??0PriorityListAI@@QAE@PAVTGStream@@PA_N@Z
PriorityListAI::PriorityListAI( TGStream *stream, bool *ok ) : ArtificialIntelligence( stream, ok ) {
	currentAI = NULL;
	count = 0;
	capacity = 0;
	entries = NULL;
	if ( *ok ) {
		int current = stream->ReadInt();
		capacity = count = stream->ReadInt();
		entries = new PriorityListEntry[count];
		for ( int i = 0; i < count; i++ ) {
			entries[i].priority = stream->ReadInt();
			char done = stream->ReadChar();
			if ( done == true || done == false ) {
				entries[i].done = done != 0;
			} else {
				*ok = false;
			}
			if ( stream->ReadChar() ) {
				entries[i].ai = CreateFromStream( stream );
				if ( entries[i].ai == NULL ) {
					*ok = false;
				}
			}
		}
		// The bound admits an index one past the last entry.
		if ( *ok && current != -1 ) {
			if ( current >= 0 && current <= count ) {
				currentAI = entries[current].ai;
			} else {
				*ok = false;
			}
		}
	}
}

/*
================
PriorityListAI::Create
================
*/
// FUNCTION: STBC 0x00490850
ArtificialIntelligence *PriorityListAI::Create( TGStream *stream ) {
	bool ok = true;
	PriorityListAI *ai = new PriorityListAI( stream, &ok );
	if ( !ok ) {
		delete ai;
		ai = NULL;
	}
	return ai;
}

/*
================
PriorityListAI::FixUpPointers
================
*/
// FUNCTION: STBC 0x004908d0
bool PriorityListAI::FixUpPointers( void ) {
	for ( int i = 0; i < count; i++ ) {
		if ( entries[i].ai != NULL && !entries[i].ai->FixUpPointers() ) {
			return false;
		}
	}
	return true;
}

/*
================
PriorityListAI::PostFixUp
================
*/
// FUNCTION: STBC 0x00490910
void PriorityListAI::PostFixUp( void ) {
	for ( int i = 0; i < count; i++ ) {
		if ( entries[i].ai != NULL ) {
			entries[i].ai->PostFixUp();
		}
	}
}
