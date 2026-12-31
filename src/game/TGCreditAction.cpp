/*
===============================================================================

	TGCreditAction.cpp

===============================================================================
*/

#include <iostream>
#include "TGCreditAction.h"
// ahead of the panes: retail registers NiTextureProperty (0x6B12C0) before NiAVObject
// (0x6B12E0), an icon group's header and then TGIconManager.h's NiCamera.h. Which header
// brings the pair is a best guess: this one reads both
#include "TGFontGroup.h"
#include "TGPane.h"
#include "TGParagraph.h"
#include "TGStream.h"
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006b24f0 _$E477
// FUNCTION: STBC 0x006b2510 _$E476

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006b1160 _$E36
// FUNCTION: STBC 0x006b1170 _$E33
// FUNCTION: STBC 0x006b1180 _$E35
// FUNCTION: STBC 0x006b1190 _$E34
// FUNCTION: STBC 0x006b11a0 _$E42
// FUNCTION: STBC 0x006b11b0 _$E39
// FUNCTION: STBC 0x006b11c0 _$E41
// FUNCTION: STBC 0x006b11d0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006b11e0 _$E89
// FUNCTION: STBC 0x006b11f0 _$E88
// FUNCTION: STBC 0x006b1200 _$E96
// FUNCTION: STBC 0x006b1210 _$E95
// FUNCTION: STBC 0x006b1220 _$E110
// FUNCTION: STBC 0x006b1230 _$E109
// FUNCTION: STBC 0x006b1240 _$E114
// FUNCTION: STBC 0x006b1250 _$E113
// FUNCTION: STBC 0x006b1260 _$E118
// FUNCTION: STBC 0x006b1270 _$E117
// FUNCTION: STBC 0x006b1280 _$E122
// FUNCTION: STBC 0x006b1290 _$E121
// FUNCTION: STBC 0x006b12a0 _$E126
// FUNCTION: STBC 0x006b12b0 _$E125
// FUNCTION: STBC 0x006b12c0 _$E131
// FUNCTION: STBC 0x006b12d0 _$E130
// FUNCTION: STBC 0x006b12e0 _$E157
// FUNCTION: STBC 0x006b12f0 _$E156
// FUNCTION: STBC 0x006b1300 _$E161
// FUNCTION: STBC 0x006b1310 _$E160
// FUNCTION: STBC 0x006b1320 _$E166
// FUNCTION: STBC 0x006b1330 _$E165
// FUNCTION: STBC 0x006b1340 _$E175
// FUNCTION: STBC 0x006b1350 _$E174
// FUNCTION: STBC 0x006b1360 _$E179
// FUNCTION: STBC 0x006b1370 _$E178
// FUNCTION: STBC 0x006b1380 _$E183
// FUNCTION: STBC 0x006b1390 _$E182
// FUNCTION: STBC 0x006b13a0 _$E190
// FUNCTION: STBC 0x006b13b0 _$E189
// FUNCTION: STBC 0x006b13c0 _$E208
// FUNCTION: STBC 0x006b13d0 _$E207
// FUNCTION: STBC 0x006b13e0 _$E212
// FUNCTION: STBC 0x006b13f0 _$E211
// FUNCTION: STBC 0x006b1400 _$E217
// FUNCTION: STBC 0x006b1410 _$E216
// FUNCTION: STBC 0x006b1420 _$E222
// FUNCTION: STBC 0x006b1430 _$E221
// FUNCTION: STBC 0x006b1440 _$E231
// FUNCTION: STBC 0x006b1450 _$E230
// FUNCTION: STBC 0x006b1460 _$E235
// FUNCTION: STBC 0x006b1470 _$E234
// FUNCTION: STBC 0x006b1480 _$E242
// FUNCTION: STBC 0x006b1490 _$E241
// FUNCTION: STBC 0x006b14a0 _$E246
// FUNCTION: STBC 0x006b14b0 _$E245
// FUNCTION: STBC 0x006b14c0 _$E252
// FUNCTION: STBC 0x006b14d0 _$E251
// FUNCTION: STBC 0x006b14e0 _$E256
// FUNCTION: STBC 0x006b14f0 _$E255
// FUNCTION: STBC 0x006b1500 _$E260
// FUNCTION: STBC 0x006b1510 _$E259
// FUNCTION: STBC 0x006b1520 _$E264
// FUNCTION: STBC 0x006b1530 _$E263
// FUNCTION: STBC 0x006b1540 _$E268
// FUNCTION: STBC 0x006b1550 _$E267
// FUNCTION: STBC 0x006b1560 _$E272
// FUNCTION: STBC 0x006b1570 _$E271
// FUNCTION: STBC 0x006b1580 _$E276
// FUNCTION: STBC 0x006b1590 _$E275
// FUNCTION: STBC 0x006b15a0 _$E280
// FUNCTION: STBC 0x006b15b0 _$E279
// FUNCTION: STBC 0x006b15c0 _$E284
// FUNCTION: STBC 0x006b15d0 _$E283
// FUNCTION: STBC 0x006b15e0 _$E288
// FUNCTION: STBC 0x006b15f0 _$E287
// FUNCTION: STBC 0x006b1600 _$E293
// FUNCTION: STBC 0x006b1610 _$E292
// FUNCTION: STBC 0x006b1620 _$E298
// FUNCTION: STBC 0x006b1630 _$E297
// FUNCTION: STBC 0x006b1640 _$E302
// FUNCTION: STBC 0x006b1650 _$E301
// FUNCTION: STBC 0x006b1660 _$E307
// FUNCTION: STBC 0x006b1670 _$E306
// FUNCTION: STBC 0x006b1680 _$E311
// FUNCTION: STBC 0x006b1690 _$E310
// FUNCTION: STBC 0x006b16a0 _$E315
// FUNCTION: STBC 0x006b16b0 _$E314
// FUNCTION: STBC 0x006b16c0 _$E319
// FUNCTION: STBC 0x006b16d0 _$E318
// FUNCTION: STBC 0x006b16e0 _$E323
// FUNCTION: STBC 0x006b16f0 _$E322
// FUNCTION: STBC 0x006b1700 _$E328
// FUNCTION: STBC 0x006b1710 _$E327
// FUNCTION: STBC 0x006b1720 _$E332
// FUNCTION: STBC 0x006b1730 _$E331
// FUNCTION: STBC 0x006b1740 _$E336
// FUNCTION: STBC 0x006b1750 _$E335
// FUNCTION: STBC 0x006b1760 _$E340
// FUNCTION: STBC 0x006b1770 _$E339
// FUNCTION: STBC 0x006b1780 _$E346
// FUNCTION: STBC 0x006b1790 _$E345
// FUNCTION: STBC 0x006b17a0 _$E351
// FUNCTION: STBC 0x006b17b0 _$E350
// FUNCTION: STBC 0x006b17c0 _$E356
// FUNCTION: STBC 0x006b17d0 _$E355
// FUNCTION: STBC 0x006b17e0 _$E360
// FUNCTION: STBC 0x006b17f0 _$E359
// FUNCTION: STBC 0x006b1800 _$E365
// FUNCTION: STBC 0x006b1810 _$E364
// FUNCTION: STBC 0x006b1820 _$E369
// FUNCTION: STBC 0x006b1830 _$E368
// FUNCTION: STBC 0x006b1840 _$E373
// FUNCTION: STBC 0x006b1850 _$E372
// FUNCTION: STBC 0x006b1860 _$E378
// FUNCTION: STBC 0x006b1870 _$E377
// FUNCTION: STBC 0x006b1880 _$E382
// FUNCTION: STBC 0x006b1890 _$E381
// FUNCTION: STBC 0x006b18a0 _$E387
// FUNCTION: STBC 0x006b18b0 _$E386
// FUNCTION: STBC 0x006b18c0 _$E391
// FUNCTION: STBC 0x006b18d0 _$E390
// FUNCTION: STBC 0x006b18e0 _$E395
// FUNCTION: STBC 0x006b18f0 _$E394
// FUNCTION: STBC 0x006b1900 _$E400
// FUNCTION: STBC 0x006b1910 _$E399
// FUNCTION: STBC 0x006b1920 _$E404
// FUNCTION: STBC 0x006b1930 _$E403
// FUNCTION: STBC 0x006b1940 _$E408
// FUNCTION: STBC 0x006b1950 _$E407
// FUNCTION: STBC 0x006b1960 _$E413
// FUNCTION: STBC 0x006b1970 _$E412
// FUNCTION: STBC 0x006b1980 _$E417
// FUNCTION: STBC 0x006b1990 _$E416
// FUNCTION: STBC 0x006b19a0 _$E421
// FUNCTION: STBC 0x006b19b0 _$E420
// FUNCTION: STBC 0x006b19c0 _$E425
// FUNCTION: STBC 0x006b19d0 _$E424
// FUNCTION: STBC 0x006b19e0 _$E429
// FUNCTION: STBC 0x006b19f0 _$E428
// FUNCTION: STBC 0x006b1a00 _$E438
// FUNCTION: STBC 0x006b1a10 _$E437
// FUNCTION: STBC 0x006b1a20 _$E443
// FUNCTION: STBC 0x006b1a30 _$E442
// FUNCTION: STBC 0x006b1a40 _$E447
// FUNCTION: STBC 0x006b1a50 _$E446
// FUNCTION: STBC 0x006b1a60 _$E452
// FUNCTION: STBC 0x006b1a70 _$E451
// FUNCTION: STBC 0x006b1a80 _$E457
// FUNCTION: STBC 0x006b1a90 _$E456

// The dynamic initialisers of the two statics, and the list's exit-time
// destructor.
// FUNCTION: STBC 0x006b1aa0 _$E460
// FUNCTION: STBC 0x006b1ab0 _$E459
// FUNCTION: STBC 0x006b1ae0 _$E466
// FUNCTION: STBC 0x006b1af0 _$E462
// FUNCTION: STBC 0x006b1b20 _$E465
// FUNCTION: STBC 0x006b1b30 _$E463
// DATA: STBC 0x00995c40
NiColorA TGCreditAction::defaultColor( 1.0f, 1.0f, 1.0f, 0.0f );
// DATA: STBC 0x00995c80
NiTList<TGCreditAction *> TGCreditAction::credits( 2 );

/*
================
TGCreditAction::TGCreditAction
================
*/
// FUNCTION: STBC 0x006b1ba0 ??0TGCreditAction@@QAE@PAVTGString@@PAVTGPane@@MMMMMHHH@Z
TGCreditAction::TGCreditAction( TGString *string, TGPane *pane, float left_, float top_, float duration_,
		float fadeIn_, float fadeOut_, int fontSize_, int horizontalJustify_, int verticalJustify_ ) : text( "" ) {
	text = *string;
	if ( pane != NULL ) {
		paneID = pane->GetObjID();
	} else {
		paneID = 0;
	}
	left = left_;
	top = top_;
	SetDuration( duration_ );
	fontSize = fontSize_;
	fadeIn = fadeIn_;
	fadeOut = fadeOut_;
	horizontalJustify = horizontalJustify_;
	verticalJustify = verticalJustify_;
	paragraphID = 0;
	color = defaultColor;
	useRealTime = true;
	credits.AddTail( this );
}

/*
================
TGCreditAction::TGCreditAction

The load's constructor: the members come from UnSerialize.
================
*/
// FUNCTION: STBC 0x006b1e00 ??0TGCreditAction@@QAE@J@Z
TGCreditAction::TGCreditAction( long id ) : TGTimedAction( id ), text( "" ) {
	paragraphID = 0;
	paneID = 0;
	credits.AddTail( this );
}

/*
================
TGCreditAction::~TGCreditAction

Takes the paragraph out of the pane and deletes it.
================
*/
// FUNCTION: STBC 0x006b1f30
TGCreditAction::~TGCreditAction( void ) {
	if ( paragraphID != 0 && paneID != 0 ) {
		TGPane *pane = (TGPane *)TGObject::GetTGObjectPtr( paneID );
		TGParagraph *paragraph = (TGParagraph *)TGObject::GetTGObjectPtr( paragraphID );
		if ( pane != NULL ) {
			if ( paragraph != NULL ) {
				pane->RemoveChild( paragraph );
				delete paragraph;
			}
		} else if ( paragraph != NULL ) {
			delete paragraph;
		}
	}
	credits.Remove( this );
}

/*
================
TGCreditAction::Play

Makes the paragraph, transparent, and puts it in the pane; the action
lasts its fades as well as its duration.
================
*/
// FUNCTION: STBC 0x006b20b0
void TGCreditAction::Play( void ) {
	NiColorA startColor = color;
	startColor.a = 0.0f;
	TGParagraph *paragraph = new TGParagraph( &text, 1.0f, &startColor, "Crillee", (float)fontSize, TGPF_READ_ONLY | TGPF_WORD_WRAP );
	paragraphID = paragraph->GetObjID();

	float x;
	switch ( horizontalJustify ) {
		case JUSTIFY_LEFT:
		case JUSTIFY_TOP:
			x = left;
			break;
		case JUSTIFY_RIGHT:
		case JUSTIFY_BOTTOM:
			x = left - paragraph->GetWidth();
			break;
		case JUSTIFY_CENTER:
			x = ( 1.0f - paragraph->GetWidth() ) * 0.5f;
			break;
	}

	float y;
	switch ( verticalJustify ) {
		case JUSTIFY_LEFT:
		case JUSTIFY_TOP:
			y = top;
			break;
		case JUSTIFY_RIGHT:
		case JUSTIFY_BOTTOM:
			y = top - paragraph->GetHeight();
			break;
		case JUSTIFY_CENTER:
			y = ( 1.0f - paragraph->GetHeight() ) * 0.5f;
			break;
	}

	TGPane *pane = (TGPane *)TGObject::GetTGObjectPtr( paneID );
	if ( pane != NULL ) {
		pane->InsertChild( BIGGEST_POSITIVE_INT, paragraph, x, y );
	}

	duration += fadeIn + fadeOut;
	TGTimedAction::Play();
	duration -= fadeIn + fadeOut;
}

/*
================
TGCreditAction::UpdateFades
================
*/
// FUNCTION: STBC 0x006b2210
void TGCreditAction::UpdateFades( float time ) {
	NiTListIterator pos = credits.GetHeadPos();
	while ( pos != NULL ) {
		TGCreditAction *credit = credits.GetNext( pos );
		if ( credit != NULL && credit->startTime > ACTION_NOT_PLAYING ) {
			float alpha = 1.0f;
			float elapsed = time - credit->startTime;
			if ( time - credit->startTime < credit->fadeIn ) {
				alpha = ( 1.0f / credit->fadeIn ) * ( time - credit->startTime );
			} else if ( credit->fadeIn + credit->duration < elapsed ) {
				alpha = 1.0f - ( elapsed - credit->fadeIn - credit->duration ) * ( 1.0f / credit->fadeOut );
			}
			NiColorA fadeColor = credit->color;
			fadeColor.a = alpha;
			if ( credit->paragraphID != 0 ) {
				TGParagraph *paragraph = (TGParagraph *)TGObject::GetTGObjectPtr( credit->paragraphID );
				if ( paragraph != NULL ) {
					paragraph->SetColor( &fadeColor );
				} else {
					credits.Remove( credit );
				}
			}
		}
	}
}

/*
================
TGCreditAction::Serialize
================
*/
// FUNCTION: STBC 0x006b23c0
bool TGCreditAction::Serialize( TGStream *stream ) {
	if ( !TGTimedAction::Serialize( stream ) ) {
		return false;
	}
	if ( !text.Serialize( stream ) ) {
		return false;
	}
	stream->WriteInt( fontSize );
	stream->WriteID( paragraphID );
	stream->WriteID( paneID );
	stream->WriteFloat( left );
	stream->WriteFloat( top );
	stream->WriteFloat( fadeIn );
	stream->WriteFloat( fadeOut );
	stream->WriteInt( horizontalJustify );
	stream->WriteInt( verticalJustify );
	return true;
}

/*
================
TGCreditAction::UnSerialize
================
*/
// FUNCTION: STBC 0x006b2460
bool TGCreditAction::UnSerialize( TGStream *stream ) {
	if ( !TGTimedAction::UnSerialize( stream ) ) {
		return false;
	}
	if ( !text.UnSerialize( stream ) ) {
		return false;
	}
	fontSize = stream->ReadInt();
	paragraphID = stream->ReadID();
	paneID = stream->ReadID();
	left = stream->ReadFloat();
	top = stream->ReadFloat();
	fadeIn = stream->ReadFloat();
	fadeOut = stream->ReadFloat();
	horizontalJustify = stream->ReadInt();
	verticalJustify = stream->ReadInt();
	return true;
}
