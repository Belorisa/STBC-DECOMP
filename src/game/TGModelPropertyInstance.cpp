/*
===============================================================================

	TGModelPropertyInstance.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGModelPropertyInstance.h"
#include "TGModelProperty.h"
#include "TGModelPropertyManager.h"
#include "TGStream.h"
#include "NiMain.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006ed680 _$E32
// FUNCTION: STBC 0x006ed690 _$E29
// FUNCTION: STBC 0x006ed6a0 _$E31
// FUNCTION: STBC 0x006ed6b0 _$E30
// FUNCTION: STBC 0x006ed6c0 _$E38
// FUNCTION: STBC 0x006ed6d0 _$E35
// FUNCTION: STBC 0x006ed6e0 _$E37
// FUNCTION: STBC 0x006ed6f0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006ed700 _$E76
// FUNCTION: STBC 0x006ed710 _$E75
// FUNCTION: STBC 0x006ed720 _$E80
// FUNCTION: STBC 0x006ed730 _$E79
// FUNCTION: STBC 0x006ed740 _$E84
// FUNCTION: STBC 0x006ed750 _$E83
// FUNCTION: STBC 0x006ed760 _$E88
// FUNCTION: STBC 0x006ed770 _$E87
// FUNCTION: STBC 0x006ed780 _$E92
// FUNCTION: STBC 0x006ed790 _$E91
// FUNCTION: STBC 0x006ed7a0 _$E96
// FUNCTION: STBC 0x006ed7b0 _$E95
// FUNCTION: STBC 0x006ed7c0 _$E118
// FUNCTION: STBC 0x006ed7d0 _$E117
// FUNCTION: STBC 0x006ed810 _$E125
// FUNCTION: STBC 0x006ed820 _$E124
// FUNCTION: STBC 0x006ed830 _$E138
// FUNCTION: STBC 0x006ed840 _$E137
// FUNCTION: STBC 0x006ed850 _$E143
// FUNCTION: STBC 0x006ed860 _$E142
// FUNCTION: STBC 0x006ed870 _$E150
// FUNCTION: STBC 0x006ed880 _$E149
// FUNCTION: STBC 0x006ed890 _$E154
// FUNCTION: STBC 0x006ed8a0 _$E153
// FUNCTION: STBC 0x006ed8b0 _$E158
// FUNCTION: STBC 0x006ed8c0 _$E157
// FUNCTION: STBC 0x006ed8d0 _$E165
// FUNCTION: STBC 0x006ed8e0 _$E164
// FUNCTION: STBC 0x006ed8f0 _$E175
// FUNCTION: STBC 0x006ed900 _$E174
// FUNCTION: STBC 0x006ed910 _$E179
// FUNCTION: STBC 0x006ed920 _$E178
// FUNCTION: STBC 0x006ed930 _$E184
// FUNCTION: STBC 0x006ed940 _$E183
// FUNCTION: STBC 0x006ed950 _$E196
// FUNCTION: STBC 0x006ed960 _$E195
// FUNCTION: STBC 0x006ed970 _$E200
// FUNCTION: STBC 0x006ed980 _$E199
// FUNCTION: STBC 0x006ed990 _$E204
// FUNCTION: STBC 0x006ed9a0 _$E203
// FUNCTION: STBC 0x006ed9b0 _$E211
// FUNCTION: STBC 0x006ed9c0 _$E210
// FUNCTION: STBC 0x006ed9d0 _$E215
// FUNCTION: STBC 0x006ed9e0 _$E214
// FUNCTION: STBC 0x006ed9f0 _$E221
// FUNCTION: STBC 0x006eda00 _$E220
// FUNCTION: STBC 0x006eda10 _$E225
// FUNCTION: STBC 0x006eda20 _$E224
// FUNCTION: STBC 0x006eda30 _$E229
// FUNCTION: STBC 0x006eda40 _$E228
// FUNCTION: STBC 0x006eda50 _$E233
// FUNCTION: STBC 0x006eda60 _$E232
// FUNCTION: STBC 0x006eda70 _$E237
// FUNCTION: STBC 0x006eda80 _$E236
// FUNCTION: STBC 0x006eda90 _$E241
// FUNCTION: STBC 0x006edaa0 _$E240
// FUNCTION: STBC 0x006edab0 _$E245
// FUNCTION: STBC 0x006edac0 _$E244
// FUNCTION: STBC 0x006edad0 _$E249
// FUNCTION: STBC 0x006edae0 _$E248
// FUNCTION: STBC 0x006edaf0 _$E253
// FUNCTION: STBC 0x006edb00 _$E252
// FUNCTION: STBC 0x006edb10 _$E257
// FUNCTION: STBC 0x006edb20 _$E256
// FUNCTION: STBC 0x006edb30 _$E261
// FUNCTION: STBC 0x006edb40 _$E260
// FUNCTION: STBC 0x006edb50 _$E266
// FUNCTION: STBC 0x006edb60 _$E265
// FUNCTION: STBC 0x006edb70 _$E270
// FUNCTION: STBC 0x006edb80 _$E269
// FUNCTION: STBC 0x006edb90 _$E275
// FUNCTION: STBC 0x006edba0 _$E274
// FUNCTION: STBC 0x006edbb0 _$E279
// FUNCTION: STBC 0x006edbc0 _$E278
// FUNCTION: STBC 0x006edbd0 _$E283
// FUNCTION: STBC 0x006edbe0 _$E282
// FUNCTION: STBC 0x006edbf0 _$E287
// FUNCTION: STBC 0x006edc00 _$E286
// FUNCTION: STBC 0x006edc10 _$E291
// FUNCTION: STBC 0x006edc20 _$E290
// FUNCTION: STBC 0x006edc30 _$E296
// FUNCTION: STBC 0x006edc40 _$E295
// FUNCTION: STBC 0x006edc50 _$E300
// FUNCTION: STBC 0x006edc60 _$E299
// FUNCTION: STBC 0x006edc70 _$E304
// FUNCTION: STBC 0x006edc80 _$E303
// FUNCTION: STBC 0x006edc90 _$E308
// FUNCTION: STBC 0x006edca0 _$E307
// FUNCTION: STBC 0x006edcb0 _$E314
// FUNCTION: STBC 0x006edcc0 _$E313
// FUNCTION: STBC 0x006edcd0 _$E319
// FUNCTION: STBC 0x006edce0 _$E318
// FUNCTION: STBC 0x006edcf0 _$E324
// FUNCTION: STBC 0x006edd00 _$E323
// FUNCTION: STBC 0x006edd10 _$E328
// FUNCTION: STBC 0x006edd20 _$E327
// FUNCTION: STBC 0x006edd30 _$E333
// FUNCTION: STBC 0x006edd40 _$E332
// FUNCTION: STBC 0x006edd50 _$E337
// FUNCTION: STBC 0x006edd60 _$E336
// FUNCTION: STBC 0x006edd70 _$E341
// FUNCTION: STBC 0x006edd80 _$E340
// FUNCTION: STBC 0x006edd90 _$E346
// FUNCTION: STBC 0x006edda0 _$E345
// FUNCTION: STBC 0x006eddb0 _$E350
// FUNCTION: STBC 0x006eddc0 _$E349
// FUNCTION: STBC 0x006eddd0 _$E355
// FUNCTION: STBC 0x006edde0 _$E354
// FUNCTION: STBC 0x006eddf0 _$E359
// FUNCTION: STBC 0x006ede00 _$E358
// FUNCTION: STBC 0x006ede10 _$E363
// FUNCTION: STBC 0x006ede20 _$E362
// FUNCTION: STBC 0x006ede30 _$E368
// FUNCTION: STBC 0x006ede40 _$E367
// FUNCTION: STBC 0x006ede50 _$E373
// FUNCTION: STBC 0x006ede60 _$E372
// FUNCTION: STBC 0x006ede70 _$E377
// FUNCTION: STBC 0x006ede80 _$E376
// FUNCTION: STBC 0x006ede90 _$E381
// FUNCTION: STBC 0x006edea0 _$E380
// FUNCTION: STBC 0x006edeb0 _$E385
// FUNCTION: STBC 0x006edec0 _$E384
// FUNCTION: STBC 0x006eded0 _$E389
// FUNCTION: STBC 0x006edee0 _$E388
// FUNCTION: STBC 0x006edef0 _$E393
// FUNCTION: STBC 0x006edf00 _$E392
// FUNCTION: STBC 0x006edf10 _$E397
// FUNCTION: STBC 0x006edf20 _$E396
// FUNCTION: STBC 0x006edf30 _$E401
// FUNCTION: STBC 0x006edf40 _$E400
// FUNCTION: STBC 0x006edf50 _$E405
// FUNCTION: STBC 0x006edf60 _$E404
// FUNCTION: STBC 0x006edf70 _$E410
// FUNCTION: STBC 0x006edf80 _$E409
// FUNCTION: STBC 0x006edf90 _$E414
// FUNCTION: STBC 0x006edfa0 _$E413
// FUNCTION: STBC 0x006edfb0 _$E419
// FUNCTION: STBC 0x006edfc0 _$E418
// FUNCTION: STBC 0x006edfd0 _$E424
// FUNCTION: STBC 0x006edfe0 _$E423

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006ed7e0 _$E432
// FUNCTION: STBC 0x006ed800 _$E431

/*
================
TGModelPropertyInstance::TGModelPropertyInstance

Takes a reference on the template and places a copy of it.
================
*/
// FUNCTION: STBC 0x006ed380 ??0TGModelPropertyInstance@@QAE@PAVTGModelProperty@@PAD@Z
TGModelPropertyInstance::TGModelPropertyInstance( TGModelProperty *template_, char *hardpointName_ ) {
	property = NULL;
	hardpointName = NULL;
	if ( hardpointName_ != NULL ) {
		hardpointName = new char[strlen( hardpointName_ ) + 1];
		strcpy( hardpointName, hardpointName_ );
	}

	originalTemplate = template_;
	if ( template_ != NULL ) {
		template_->IncRefCount();
	}
	property = template_->Duplicate();
}

/*
================
TGModelPropertyInstance::TGModelPropertyInstance
================
*/
// FUNCTION: STBC 0x006ed420 ??0TGModelPropertyInstance@@QAE@XZ
TGModelPropertyInstance::TGModelPropertyInstance( void ) {
	property = NULL;
	originalTemplate = NULL;
	hardpointName = NULL;
}

/*
================
TGModelPropertyInstance::~TGModelPropertyInstance
================
*/
// FUNCTION: STBC 0x006ed440 ??1TGModelPropertyInstance@@UAE@XZ
TGModelPropertyInstance::~TGModelPropertyInstance( void ) {
	if ( originalTemplate != NULL ) {
		originalTemplate->DecRefCount();
	}
	if ( hardpointName != NULL ) {
		delete[] hardpointName;
		hardpointName = NULL;
	}
	property->DecRefCount();
}

/*
================
TGModelPropertyInstance::UseOriginalTemplate

Goes back to the template the instance started from.
================
*/
// FUNCTION: STBC 0x006ed480 ?UseOriginalTemplate@TGModelPropertyInstance@@QAEXXZ
void TGModelPropertyInstance::UseOriginalTemplate( void ) {
	property->DecRefCount();
	property = originalTemplate;
	property->IncRefCount();
}

/*
================
TGModelPropertyInstance::SetProperty
================
*/
// FUNCTION: STBC 0x006ed4a0 ?SetProperty@TGModelPropertyInstance@@QAEXPAVTGModelProperty@@@Z
void TGModelPropertyInstance::SetProperty( TGModelProperty *property_ ) {
	if ( property != NULL ) {
		property->DecRefCount();
	}
	property = property_;
	if ( property != NULL ) {
		property->IncRefCount();
	}
}

/*
================
TGModelPropertyInstance::SetOriginalTemplate
================
*/
// FUNCTION: STBC 0x006ed4d0 ?SetOriginalTemplate@TGModelPropertyInstance@@QAEXPAVTGModelProperty@@@Z
void TGModelPropertyInstance::SetOriginalTemplate( TGModelProperty *template_ ) {
	if ( originalTemplate != NULL ) {
		originalTemplate->DecRefCount();
	}
	originalTemplate = template_;
	if ( originalTemplate != NULL ) {
		originalTemplate->IncRefCount();
	}
}

/*
================
TGModelPropertyInstance::Serialize

A template the manager keeps is written by its ID, any other whole; the
property follows the same way unless it is the template itself.
================
*/
// FUNCTION: STBC 0x006ed500
bool TGModelPropertyInstance::Serialize( TGStream *stream ) {
	if ( g_kModelPropertyManager.IsGlobalTemplate( originalTemplate ) || g_kModelPropertyManager.IsLocalTemplate( originalTemplate ) ) {
		stream->WriteBool( true );
		stream->WriteID( TGObject::GetSavedID( originalTemplate ) );
	} else {
		stream->WriteBool( false );
		if ( !originalTemplate->Serialize( stream ) ) {
			return false;
		}
	}

	if ( property == originalTemplate ) {
		stream->WriteBool( true );
	} else {
		stream->WriteBool( false );
		property->Serialize( stream );
	}
	stream->WriteAllocatedString( hardpointName );
	return true;
}

/*
================
TGModelPropertyInstance::UnSerialize

The template is kept as its ID until PostFixUp.
================
*/
// FUNCTION: STBC 0x006ed5c0
bool TGModelPropertyInstance::UnSerialize( TGStream *stream ) {
	if ( stream->ReadBool() == true ) {
		originalTemplate = (TGModelProperty *)stream->ReadID();
	} else {
		originalTemplate = (TGModelProperty *)TGObject::UnSerializeObject( stream, 0 );
		originalTemplate = (TGModelProperty *)originalTemplate->GetObjID();
	}

	if ( stream->ReadBool() == true ) {
		property = originalTemplate;
	} else {
		property = (TGModelProperty *)TGObject::UnSerializeObject( stream, 0 );
	}
	hardpointName = stream->ReadAllocatedString( -1 );
	return true;
}

/*
================
TGModelPropertyInstance::FixUpPointers
================
*/
// FUNCTION: STBC 0x006ed630
bool TGModelPropertyInstance::FixUpPointers( void ) {
	if ( originalTemplate != NULL && TGObject::GetSavedObject( (long)originalTemplate ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TGModelPropertyInstance::PostFixUp

Turns the template's ID back into the template.
================
*/
// FUNCTION: STBC 0x006ed650
void TGModelPropertyInstance::PostFixUp( void ) {
	bool isTemplate = false;
	if ( property == originalTemplate ) {
		isTemplate = true;
	}
	originalTemplate = (TGModelProperty *)TGObject::GetSavedObject( (long)originalTemplate );
	if ( isTemplate ) {
		property = originalTemplate;
	}
}
