/*
===============================================================================

	SubtitleAction.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "SubtitleAction.h"
#include "SubtitleWindow.h"
#include "TopWindow.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0055caf0 _$E87
// FUNCTION: STBC 0x0055cb00 _$E86
// FUNCTION: STBC 0x0055cb10 _$E91
// FUNCTION: STBC 0x0055cb20 _$E90
// FUNCTION: STBC 0x0055cb30 _$E111
// FUNCTION: STBC 0x0055cb40 _$E110
// FUNCTION: STBC 0x0055cb50 _$E115
// FUNCTION: STBC 0x0055cb60 _$E114
// FUNCTION: STBC 0x0055cb70 _$E119
// FUNCTION: STBC 0x0055cb80 _$E118
// FUNCTION: STBC 0x0055cb90 _$E123
// FUNCTION: STBC 0x0055cba0 _$E122
// FUNCTION: STBC 0x0055cbb0 _$E129
// FUNCTION: STBC 0x0055cbc0 _$E128
// FUNCTION: STBC 0x0055cbd0 _$E140
// FUNCTION: STBC 0x0055cbe0 _$E139
// FUNCTION: STBC 0x0055cbf0 _$E154
// FUNCTION: STBC 0x0055cc00 _$E153
// FUNCTION: STBC 0x0055cc10 _$E159
// FUNCTION: STBC 0x0055cc20 _$E158
// FUNCTION: STBC 0x0055cc30 _$E168
// FUNCTION: STBC 0x0055cc40 _$E167
// FUNCTION: STBC 0x0055cc50 _$E172
// FUNCTION: STBC 0x0055cc60 _$E171
// FUNCTION: STBC 0x0055cc70 _$E179
// FUNCTION: STBC 0x0055cc80 _$E178
// FUNCTION: STBC 0x0055cc90 _$E186
// FUNCTION: STBC 0x0055cca0 _$E185
// FUNCTION: STBC 0x0055ccb0 _$E196
// FUNCTION: STBC 0x0055ccc0 _$E195
// FUNCTION: STBC 0x0055ccd0 _$E200
// FUNCTION: STBC 0x0055cce0 _$E199
// FUNCTION: STBC 0x0055ccf0 _$E205
// FUNCTION: STBC 0x0055cd00 _$E204
// FUNCTION: STBC 0x0055cd10 _$E210
// FUNCTION: STBC 0x0055cd20 _$E209
// FUNCTION: STBC 0x0055cd30 _$E219
// FUNCTION: STBC 0x0055cd40 _$E218
// FUNCTION: STBC 0x0055cd50 _$E223
// FUNCTION: STBC 0x0055cd60 _$E222
// FUNCTION: STBC 0x0055cd70 _$E230
// FUNCTION: STBC 0x0055cd80 _$E229
// FUNCTION: STBC 0x0055cd90 _$E234
// FUNCTION: STBC 0x0055cda0 _$E233
// FUNCTION: STBC 0x0055cdb0 _$E240
// FUNCTION: STBC 0x0055cdc0 _$E239
// FUNCTION: STBC 0x0055cdd0 _$E244
// FUNCTION: STBC 0x0055cde0 _$E243
// FUNCTION: STBC 0x0055cdf0 _$E248
// FUNCTION: STBC 0x0055ce00 _$E247
// FUNCTION: STBC 0x0055ce10 _$E252
// FUNCTION: STBC 0x0055ce20 _$E251
// FUNCTION: STBC 0x0055ce30 _$E256
// FUNCTION: STBC 0x0055ce40 _$E255
// FUNCTION: STBC 0x0055ce50 _$E260
// FUNCTION: STBC 0x0055ce60 _$E259
// FUNCTION: STBC 0x0055ce70 _$E264
// FUNCTION: STBC 0x0055ce80 _$E263
// FUNCTION: STBC 0x0055ce90 _$E268
// FUNCTION: STBC 0x0055cea0 _$E267
// FUNCTION: STBC 0x0055ceb0 _$E272
// FUNCTION: STBC 0x0055cec0 _$E271
// FUNCTION: STBC 0x0055ced0 _$E276
// FUNCTION: STBC 0x0055cee0 _$E275
// FUNCTION: STBC 0x0055cef0 _$E281
// FUNCTION: STBC 0x0055cf00 _$E280
// FUNCTION: STBC 0x0055cf10 _$E286
// FUNCTION: STBC 0x0055cf20 _$E285
// FUNCTION: STBC 0x0055cf60 _$E290
// FUNCTION: STBC 0x0055cf70 _$E289
// FUNCTION: STBC 0x0055cf80 _$E295
// FUNCTION: STBC 0x0055cf90 _$E294
// FUNCTION: STBC 0x0055cfa0 _$E299
// FUNCTION: STBC 0x0055cfb0 _$E298
// FUNCTION: STBC 0x0055cfc0 _$E303
// FUNCTION: STBC 0x0055cfd0 _$E302
// FUNCTION: STBC 0x0055cfe0 _$E307
// FUNCTION: STBC 0x0055cff0 _$E306
// FUNCTION: STBC 0x0055d000 _$E311
// FUNCTION: STBC 0x0055d010 _$E310
// FUNCTION: STBC 0x0055d020 _$E316
// FUNCTION: STBC 0x0055d030 _$E315
// FUNCTION: STBC 0x0055d040 _$E320
// FUNCTION: STBC 0x0055d050 _$E319
// FUNCTION: STBC 0x0055d060 _$E324
// FUNCTION: STBC 0x0055d070 _$E323
// FUNCTION: STBC 0x0055d080 _$E328
// FUNCTION: STBC 0x0055d090 _$E327
// FUNCTION: STBC 0x0055d0a0 _$E334
// FUNCTION: STBC 0x0055d0b0 _$E333
// FUNCTION: STBC 0x0055d0c0 _$E339
// FUNCTION: STBC 0x0055d0d0 _$E338
// FUNCTION: STBC 0x0055d0e0 _$E344
// FUNCTION: STBC 0x0055d0f0 _$E343
// FUNCTION: STBC 0x0055d100 _$E348
// FUNCTION: STBC 0x0055d110 _$E347
// FUNCTION: STBC 0x0055d120 _$E353
// FUNCTION: STBC 0x0055d130 _$E352
// FUNCTION: STBC 0x0055d140 _$E357
// FUNCTION: STBC 0x0055d150 _$E356
// FUNCTION: STBC 0x0055d160 _$E361
// FUNCTION: STBC 0x0055d170 _$E360
// FUNCTION: STBC 0x0055d180 _$E366
// FUNCTION: STBC 0x0055d190 _$E365
// FUNCTION: STBC 0x0055d1a0 _$E370
// FUNCTION: STBC 0x0055d1b0 _$E369
// FUNCTION: STBC 0x0055d1c0 _$E375
// FUNCTION: STBC 0x0055d1d0 _$E374
// FUNCTION: STBC 0x0055d1e0 _$E379
// FUNCTION: STBC 0x0055d1f0 _$E378
// FUNCTION: STBC 0x0055d200 _$E383
// FUNCTION: STBC 0x0055d210 _$E382
// FUNCTION: STBC 0x0055d220 _$E388
// FUNCTION: STBC 0x0055d230 _$E387
// FUNCTION: STBC 0x0055d240 _$E393
// FUNCTION: STBC 0x0055d250 _$E392
// FUNCTION: STBC 0x0055d260 _$E397
// FUNCTION: STBC 0x0055d270 _$E396
// FUNCTION: STBC 0x0055d280 _$E401
// FUNCTION: STBC 0x0055d290 _$E400
// FUNCTION: STBC 0x0055d2a0 _$E406
// FUNCTION: STBC 0x0055d2b0 _$E405
// FUNCTION: STBC 0x0055d2c0 _$E410
// FUNCTION: STBC 0x0055d2d0 _$E409
// FUNCTION: STBC 0x0055d2e0 _$E414
// FUNCTION: STBC 0x0055d2f0 _$E413
// FUNCTION: STBC 0x0055d300 _$E418
// FUNCTION: STBC 0x0055d310 _$E417
// FUNCTION: STBC 0x0055d320 _$E422
// FUNCTION: STBC 0x0055d330 _$E421
// FUNCTION: STBC 0x0055d340 _$E431
// FUNCTION: STBC 0x0055d350 _$E430
// FUNCTION: STBC 0x0055d360 _$E436
// FUNCTION: STBC 0x0055d370 _$E435
// FUNCTION: STBC 0x0055d380 _$E440
// FUNCTION: STBC 0x0055d390 _$E439
// FUNCTION: STBC 0x0055d3a0 _$E445
// FUNCTION: STBC 0x0055d3b0 _$E444
// FUNCTION: STBC 0x0055d3c0 _$E450
// FUNCTION: STBC 0x0055d3d0 _$E449
// FUNCTION: STBC 0x0055d3e0 _$E520
// FUNCTION: STBC 0x0055d3f0 _$E519
// FUNCTION: STBC 0x0055d400 _$E525
// FUNCTION: STBC 0x0055d410 _$E524
// FUNCTION: STBC 0x0055d420 _$E529
// FUNCTION: STBC 0x0055d430 _$E528

// <iostream>'s statics: the ios_base::Init and _Winit quads and the locale id pair.
// FUNCTION: STBC 0x0055ca70 _$E36
// FUNCTION: STBC 0x0055ca80 _$E33
// FUNCTION: STBC 0x0055ca90 _$E35
// FUNCTION: STBC 0x0055caa0 _$E34
// FUNCTION: STBC 0x0055cab0 _$E42
// FUNCTION: STBC 0x0055cac0 _$E39
// FUNCTION: STBC 0x0055cad0 _$E41
// FUNCTION: STBC 0x0055cae0 _$E40
// FUNCTION: STBC 0x0055cf30 _$E575
// FUNCTION: STBC 0x0055cf50 _$E574

/*
================
SubtitleAction::SubtitleAction

The text is the database's string for the key.
================
*/
// FUNCTION: STBC 0x0055c690 ??0SubtitleAction@@QAE@PAVTGLocalizationDatabase@@PADM@Z
SubtitleAction::SubtitleAction( TGLocalizationDatabase *database, char *key, float durationScale_ ) : text( "" ) {
	paragraph = NULL;
	text.Assign( database->GetString( key ) );
	lineID = 0;
	durationScale = durationScale_;
}

/*
================
SubtitleAction::SubtitleAction

Shows the paragraph instead of a text.
================
*/
// FUNCTION: STBC 0x0055c720 ??0SubtitleAction@@QAE@PAVTGParagraph@@M@Z
SubtitleAction::SubtitleAction( TGParagraph *paragraph_, float durationScale_ ) : text( "" ) {
	paragraph = paragraph_;
	durationScale = durationScale_;
	lineID = 0;
}

/*
================
SubtitleAction::SubtitleAction
================
*/
// FUNCTION: STBC 0x0055c790 ??0SubtitleAction@@QAE@PADM@Z
SubtitleAction::SubtitleAction( char *text_, float durationScale_ ) : text( "" ) {
	paragraph = NULL;
	text.AssignC( text_ );
	lineID = 0;
	durationScale = durationScale_;
}

/*
================
SubtitleAction::Play

A duration that is not positive leaves the action running until it is
skipped or completed from outside.
================
*/
// FUNCTION: STBC 0x0055c810
void SubtitleAction::Play( void ) {
	SubtitleWindow *window = (SubtitleWindow *)TopWindow::topWindow->FindMainWindow( MWT_SUBTITLE );
	if ( paragraph != NULL ) {
		lineID = window->AddParagraph( paragraph );
	} else {
		lineID = window->AddLine( &text );
	}
	if ( duration > 0.0f ) {
		SetDuration( durationScale * duration );
		TGTimedAction::Play();
	}
}

/*
================
SubtitleAction::Completed
================
*/
// FUNCTION: STBC 0x0055c860
void SubtitleAction::Completed( void ) {
	SubtitleWindow *window = (SubtitleWindow *)TopWindow::topWindow->FindMainWindow( MWT_SUBTITLE );
	window->RemoveParagraph( lineID );
	TGTimedAction::Completed();
}

/*
================
SubtitleAction::Skip
================
*/
// FUNCTION: STBC 0x0055c890
void SubtitleAction::Skip( void ) {
	SubtitleWindow *window = (SubtitleWindow *)TopWindow::topWindow->FindMainWindow( MWT_SUBTITLE );
	window->RemoveParagraph( lineID );
	TGTimedAction::Skip();
}

/*
================
SubtitleAction::Serialize

A paragraph not shown yet is saved whole; a shown one by its ID, the
window holding it.
================
*/
// FUNCTION: STBC 0x0055c8c0
bool SubtitleAction::Serialize( TGStream *stream ) {
	if ( !TGTimedAction::Serialize( stream ) ) {
		return false;
	}
	TGObject::Log( "Saving SubtitleAction\n" );
	stream->WriteID( lineID );
	text.Serialize( stream );
	stream->WriteFloat( durationScale );
	if ( paragraph != NULL ) {
		stream->WriteBool( true );
		if ( lineID == 0 ) {
			paragraph->Serialize( stream );
		} else {
			stream->WriteID( paragraph->GetObjID() );
		}
	} else {
		stream->WriteBool( false );
	}
	return true;
}

/*
================
SubtitleAction::UnSerialize
================
*/
// FUNCTION: STBC 0x0055c960
bool SubtitleAction::UnSerialize( TGStream *stream ) {
	if ( !TGTimedAction::UnSerialize( stream ) ) {
		return false;
	}
	TGObject::Log( "Loading SubtitleAction\n" );
	lineID = stream->ReadID();
	text.UnSerialize( stream );
	durationScale = stream->ReadFloat();
	if ( stream->ReadBool() ) {
		if ( lineID == 0 ) {
			paragraph = (TGParagraph *)TGObject::UnSerializeObject( stream, 0 );
		} else {
			paragraph = (TGParagraph *)stream->ReadID();
		}
	} else {
		paragraph = NULL;
	}
	return true;
}

/*
================
SubtitleAction::FixUpPointers

Waits for a shown paragraph's object.
================
*/
// FUNCTION: STBC 0x0055c9f0
bool SubtitleAction::FixUpPointers( void ) {
	if ( !TGTimedAction::FixUpPointers() ) {
		return false;
	}
	if ( paragraph != NULL && lineID != 0 && TGObject::GetTGObjectPtr( (long)paragraph ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
SubtitleAction::PostFixUp

A shown paragraph's ID becomes the object again; a paragraph not shown yet
was loaded whole.
================
*/
// FUNCTION: STBC 0x0055ca30
void SubtitleAction::PostFixUp( void ) {
	TGTimedAction::PostFixUp();
	if ( lineID != 0 ) {
		paragraph = (TGParagraph *)TGObject::GetSavedObject( (long)paragraph );
	} else if ( paragraph == NULL ) {
		// BUG: redundant: stores NULL into a paragraph already NULL
		paragraph = NULL;
	}
}
