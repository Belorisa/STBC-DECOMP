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
// FUNCTION: STBC 0x006ed700 _$E60
// FUNCTION: STBC 0x006ed710 _$E59
// FUNCTION: STBC 0x006ed720 _$E64
// FUNCTION: STBC 0x006ed730 _$E63
// FUNCTION: STBC 0x006ed740 _$E68
// FUNCTION: STBC 0x006ed750 _$E67
// FUNCTION: STBC 0x006ed760 _$E72
// FUNCTION: STBC 0x006ed770 _$E71
// FUNCTION: STBC 0x006ed780 _$E76
// FUNCTION: STBC 0x006ed790 _$E75
// FUNCTION: STBC 0x006ed7a0 _$E80
// FUNCTION: STBC 0x006ed7b0 _$E79
// FUNCTION: STBC 0x006ed7c0 _$E102
// FUNCTION: STBC 0x006ed7d0 _$E101
// FUNCTION: STBC 0x006ed810 _$E109
// FUNCTION: STBC 0x006ed820 _$E108
// FUNCTION: STBC 0x006ed830 _$E122
// FUNCTION: STBC 0x006ed840 _$E121
// FUNCTION: STBC 0x006ed850 _$E127
// FUNCTION: STBC 0x006ed860 _$E126
// FUNCTION: STBC 0x006ed870 _$E214
// FUNCTION: STBC 0x006ed880 _$E213
// FUNCTION: STBC 0x006ed890 _$E218
// FUNCTION: STBC 0x006ed8a0 _$E217
// FUNCTION: STBC 0x006ed8b0 _$E222
// FUNCTION: STBC 0x006ed8c0 _$E221
// FUNCTION: STBC 0x006ed8d0 _$E229
// FUNCTION: STBC 0x006ed8e0 _$E228
// FUNCTION: STBC 0x006ed8f0 _$E251
// FUNCTION: STBC 0x006ed900 _$E250
// FUNCTION: STBC 0x006ed910 _$E255
// FUNCTION: STBC 0x006ed920 _$E254
// FUNCTION: STBC 0x006ed930 _$E132
// FUNCTION: STBC 0x006ed940 _$E131
// FUNCTION: STBC 0x006ed950 _$E240
// FUNCTION: STBC 0x006ed960 _$E239
// FUNCTION: STBC 0x006ed970 _$E244
// FUNCTION: STBC 0x006ed980 _$E243
// FUNCTION: STBC 0x006ed990 _$E267
// FUNCTION: STBC 0x006ed9a0 _$E266
// FUNCTION: STBC 0x006ed9b0 _$E274
// FUNCTION: STBC 0x006ed9c0 _$E273
// FUNCTION: STBC 0x006ed9d0 _$E314
// FUNCTION: STBC 0x006ed9e0 _$E313
// FUNCTION: STBC 0x006ed9f0 _$E320
// FUNCTION: STBC 0x006eda00 _$E319
// FUNCTION: STBC 0x006eda10 _$E259
// FUNCTION: STBC 0x006eda20 _$E258
// FUNCTION: STBC 0x006eda30 _$E263
// FUNCTION: STBC 0x006eda40 _$E262
// FUNCTION: STBC 0x006eda50 _$E278
// FUNCTION: STBC 0x006eda60 _$E277
// FUNCTION: STBC 0x006eda70 _$E282
// FUNCTION: STBC 0x006eda80 _$E281
// FUNCTION: STBC 0x006eda90 _$E286
// FUNCTION: STBC 0x006edaa0 _$E285
// FUNCTION: STBC 0x006edab0 _$E290
// FUNCTION: STBC 0x006edac0 _$E289
// FUNCTION: STBC 0x006edad0 _$E294
// FUNCTION: STBC 0x006edae0 _$E293
// FUNCTION: STBC 0x006edaf0 _$E298
// FUNCTION: STBC 0x006edb00 _$E297
// FUNCTION: STBC 0x006edb10 _$E302
// FUNCTION: STBC 0x006edb20 _$E301
// FUNCTION: STBC 0x006edb30 _$E306
// FUNCTION: STBC 0x006edb40 _$E305
// FUNCTION: STBC 0x006edb50 _$E137
// FUNCTION: STBC 0x006edb60 _$E136
// FUNCTION: STBC 0x006edb70 _$E310
// FUNCTION: STBC 0x006edb80 _$E309
// FUNCTION: STBC 0x006edb90 _$E142
// FUNCTION: STBC 0x006edba0 _$E141
// FUNCTION: STBC 0x006edbb0 _$E324
// FUNCTION: STBC 0x006edbc0 _$E323
// FUNCTION: STBC 0x006edbd0 _$E328
// FUNCTION: STBC 0x006edbe0 _$E327
// FUNCTION: STBC 0x006edbf0 _$E332
// FUNCTION: STBC 0x006edc00 _$E331
// FUNCTION: STBC 0x006edc10 _$E336
// FUNCTION: STBC 0x006edc20 _$E335
// FUNCTION: STBC 0x006edc30 _$E151
// FUNCTION: STBC 0x006edc40 _$E150
// FUNCTION: STBC 0x006edc50 _$E340
// FUNCTION: STBC 0x006edc60 _$E339
// FUNCTION: STBC 0x006edc70 _$E344
// FUNCTION: STBC 0x006edc80 _$E343
// FUNCTION: STBC 0x006edc90 _$E348
// FUNCTION: STBC 0x006edca0 _$E347
// FUNCTION: STBC 0x006edcb0 _$E157
// FUNCTION: STBC 0x006edcc0 _$E156
// FUNCTION: STBC 0x006edcd0 _$E162
// FUNCTION: STBC 0x006edce0 _$E161
// FUNCTION: STBC 0x006edcf0 _$E172
// FUNCTION: STBC 0x006edd00 _$E171
// FUNCTION: STBC 0x006edd10 _$E352
// FUNCTION: STBC 0x006edd20 _$E351
// FUNCTION: STBC 0x006edd30 _$E177
// FUNCTION: STBC 0x006edd40 _$E176
// FUNCTION: STBC 0x006edd50 _$E356
// FUNCTION: STBC 0x006edd60 _$E355
// FUNCTION: STBC 0x006edd70 _$E360
// FUNCTION: STBC 0x006edd80 _$E359
// FUNCTION: STBC 0x006edd90 _$E182
// FUNCTION: STBC 0x006edda0 _$E181
// FUNCTION: STBC 0x006eddb0 _$E364
// FUNCTION: STBC 0x006eddc0 _$E363
// FUNCTION: STBC 0x006eddd0 _$E167
// FUNCTION: STBC 0x006edde0 _$E166
// FUNCTION: STBC 0x006eddf0 _$E368
// FUNCTION: STBC 0x006ede00 _$E367
// FUNCTION: STBC 0x006ede10 _$E372
// FUNCTION: STBC 0x006ede20 _$E371
// FUNCTION: STBC 0x006ede30 _$E187
// FUNCTION: STBC 0x006ede40 _$E186
// FUNCTION: STBC 0x006ede50 _$E192
// FUNCTION: STBC 0x006ede60 _$E191
// FUNCTION: STBC 0x006ede70 _$E376
// FUNCTION: STBC 0x006ede80 _$E375
// FUNCTION: STBC 0x006ede90 _$E380
// FUNCTION: STBC 0x006edea0 _$E379
// FUNCTION: STBC 0x006edeb0 _$E384
// FUNCTION: STBC 0x006edec0 _$E383
// FUNCTION: STBC 0x006eded0 _$E388
// FUNCTION: STBC 0x006edee0 _$E387
// FUNCTION: STBC 0x006edef0 _$E392
// FUNCTION: STBC 0x006edf00 _$E391
// FUNCTION: STBC 0x006edf10 _$E396
// FUNCTION: STBC 0x006edf20 _$E395
// FUNCTION: STBC 0x006edf30 _$E400
// FUNCTION: STBC 0x006edf40 _$E399
// FUNCTION: STBC 0x006edf50 _$E404
// FUNCTION: STBC 0x006edf60 _$E403
// FUNCTION: STBC 0x006edf70 _$E197
// FUNCTION: STBC 0x006edf80 _$E196
// FUNCTION: STBC 0x006edf90 _$E408
// FUNCTION: STBC 0x006edfa0 _$E407
// FUNCTION: STBC 0x006edfb0 _$E202
// FUNCTION: STBC 0x006edfc0 _$E201
// FUNCTION: STBC 0x006edfd0 _$E207
// FUNCTION: STBC 0x006edfe0 _$E206

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006ed7e0 _$E416
// FUNCTION: STBC 0x006ed800 _$E415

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
		originalTemplate = (TGModelProperty *)TGObject::LoadObject( stream, 0 );
		originalTemplate = (TGModelProperty *)originalTemplate->GetObjID();
	}

	if ( stream->ReadBool() == true ) {
		property = originalTemplate;
	} else {
		property = (TGModelProperty *)TGObject::LoadObject( stream, 0 );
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
