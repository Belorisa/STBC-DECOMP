/*
===============================================================================

	STRoundedButton.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "STRoundedButton.h"
#include "STButton.h"
#include "STSubPane.h"
#include "STColors.h"
#include "InterfaceModule.h"
#include "TopWindow.h"
#include "PyEmbed.h"
#include "NiPoint2.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0052ec70 _$E87
// FUNCTION: STBC 0x0052ec80 _$E86
// FUNCTION: STBC 0x0052ec90 _$E91
// FUNCTION: STBC 0x0052eca0 _$E90
// FUNCTION: STBC 0x0052ecb0 _$E111
// FUNCTION: STBC 0x0052ecc0 _$E110
// FUNCTION: STBC 0x0052ecd0 _$E115
// FUNCTION: STBC 0x0052ece0 _$E114
// FUNCTION: STBC 0x0052ecf0 _$E119
// FUNCTION: STBC 0x0052ed00 _$E118
// FUNCTION: STBC 0x0052ed10 _$E123
// FUNCTION: STBC 0x0052ed20 _$E122
// FUNCTION: STBC 0x0052ed30 _$E129
// FUNCTION: STBC 0x0052ed40 _$E128
// FUNCTION: STBC 0x0052ed50 _$E140
// FUNCTION: STBC 0x0052ed60 _$E139
// FUNCTION: STBC 0x0052ed70 _$E154
// FUNCTION: STBC 0x0052ed80 _$E153
// FUNCTION: STBC 0x0052ed90 _$E159
// FUNCTION: STBC 0x0052eda0 _$E158
// FUNCTION: STBC 0x0052edb0 _$E168
// FUNCTION: STBC 0x0052edc0 _$E167
// FUNCTION: STBC 0x0052edd0 _$E172
// FUNCTION: STBC 0x0052ede0 _$E171
// FUNCTION: STBC 0x0052edf0 _$E179
// FUNCTION: STBC 0x0052ee00 _$E178
// FUNCTION: STBC 0x0052ee10 _$E186
// FUNCTION: STBC 0x0052ee20 _$E185
// FUNCTION: STBC 0x0052ee30 _$E196
// FUNCTION: STBC 0x0052ee40 _$E195
// FUNCTION: STBC 0x0052ee50 _$E200
// FUNCTION: STBC 0x0052ee60 _$E199
// FUNCTION: STBC 0x0052ee70 _$E205
// FUNCTION: STBC 0x0052ee80 _$E204
// FUNCTION: STBC 0x0052ee90 _$E210
// FUNCTION: STBC 0x0052eea0 _$E209
// FUNCTION: STBC 0x0052eeb0 _$E219
// FUNCTION: STBC 0x0052eec0 _$E218
// FUNCTION: STBC 0x0052eed0 _$E223
// FUNCTION: STBC 0x0052eee0 _$E222
// FUNCTION: STBC 0x0052eef0 _$E230
// FUNCTION: STBC 0x0052ef00 _$E229
// FUNCTION: STBC 0x0052ef10 _$E234
// FUNCTION: STBC 0x0052ef20 _$E233
// FUNCTION: STBC 0x0052ef30 _$E240
// FUNCTION: STBC 0x0052ef40 _$E239
// FUNCTION: STBC 0x0052ef50 _$E244
// FUNCTION: STBC 0x0052ef60 _$E243
// FUNCTION: STBC 0x0052ef70 _$E248
// FUNCTION: STBC 0x0052ef80 _$E247
// FUNCTION: STBC 0x0052ef90 _$E252
// FUNCTION: STBC 0x0052efa0 _$E251
// FUNCTION: STBC 0x0052efb0 _$E256
// FUNCTION: STBC 0x0052efc0 _$E255
// FUNCTION: STBC 0x0052efd0 _$E260
// FUNCTION: STBC 0x0052efe0 _$E259
// FUNCTION: STBC 0x0052eff0 _$E264
// FUNCTION: STBC 0x0052f000 _$E263
// FUNCTION: STBC 0x0052f010 _$E268
// FUNCTION: STBC 0x0052f020 _$E267
// FUNCTION: STBC 0x0052f030 _$E272
// FUNCTION: STBC 0x0052f040 _$E271
// FUNCTION: STBC 0x0052f050 _$E276
// FUNCTION: STBC 0x0052f060 _$E275
// FUNCTION: STBC 0x0052f070 _$E281
// FUNCTION: STBC 0x0052f080 _$E280
// FUNCTION: STBC 0x0052f090 _$E286
// FUNCTION: STBC 0x0052f0a0 _$E285
// FUNCTION: STBC 0x0052f0b0 _$E290
// FUNCTION: STBC 0x0052f0c0 _$E289
// FUNCTION: STBC 0x0052f0d0 _$E295
// FUNCTION: STBC 0x0052f0e0 _$E294
// FUNCTION: STBC 0x0052f0f0 _$E299
// FUNCTION: STBC 0x0052f100 _$E298
// FUNCTION: STBC 0x0052f110 _$E303
// FUNCTION: STBC 0x0052f120 _$E302
// FUNCTION: STBC 0x0052f130 _$E307
// FUNCTION: STBC 0x0052f140 _$E306
// FUNCTION: STBC 0x0052f150 _$E311
// FUNCTION: STBC 0x0052f160 _$E310
// FUNCTION: STBC 0x0052f170 _$E316
// FUNCTION: STBC 0x0052f180 _$E315
// FUNCTION: STBC 0x0052f190 _$E320
// FUNCTION: STBC 0x0052f1a0 _$E319
// FUNCTION: STBC 0x0052f1b0 _$E324
// FUNCTION: STBC 0x0052f1c0 _$E323
// FUNCTION: STBC 0x0052f1d0 _$E328
// FUNCTION: STBC 0x0052f1e0 _$E327
// FUNCTION: STBC 0x0052f1f0 _$E334
// FUNCTION: STBC 0x0052f200 _$E333
// FUNCTION: STBC 0x0052f210 _$E339
// FUNCTION: STBC 0x0052f220 _$E338
// FUNCTION: STBC 0x0052f230 _$E344
// FUNCTION: STBC 0x0052f240 _$E343
// FUNCTION: STBC 0x0052f280 _$E348
// FUNCTION: STBC 0x0052f290 _$E347
// FUNCTION: STBC 0x0052f2a0 _$E353
// FUNCTION: STBC 0x0052f2b0 _$E352
// FUNCTION: STBC 0x0052f2c0 _$E357
// FUNCTION: STBC 0x0052f2d0 _$E356
// FUNCTION: STBC 0x0052f2e0 _$E361
// FUNCTION: STBC 0x0052f2f0 _$E360
// FUNCTION: STBC 0x0052f300 _$E366
// FUNCTION: STBC 0x0052f310 _$E365
// FUNCTION: STBC 0x0052f320 _$E370
// FUNCTION: STBC 0x0052f330 _$E369
// FUNCTION: STBC 0x0052f340 _$E375
// FUNCTION: STBC 0x0052f350 _$E374
// FUNCTION: STBC 0x0052f360 _$E379
// FUNCTION: STBC 0x0052f370 _$E378
// FUNCTION: STBC 0x0052f380 _$E383
// FUNCTION: STBC 0x0052f390 _$E382
// FUNCTION: STBC 0x0052f3a0 _$E388
// FUNCTION: STBC 0x0052f3b0 _$E387
// FUNCTION: STBC 0x0052f3c0 _$E393
// FUNCTION: STBC 0x0052f3d0 _$E392
// FUNCTION: STBC 0x0052f3e0 _$E397
// FUNCTION: STBC 0x0052f3f0 _$E396
// FUNCTION: STBC 0x0052f400 _$E401
// FUNCTION: STBC 0x0052f410 _$E400
// FUNCTION: STBC 0x0052f420 _$E406
// FUNCTION: STBC 0x0052f430 _$E405
// FUNCTION: STBC 0x0052f440 _$E410
// FUNCTION: STBC 0x0052f450 _$E409
// FUNCTION: STBC 0x0052f460 _$E414
// FUNCTION: STBC 0x0052f470 _$E413
// FUNCTION: STBC 0x0052f480 _$E418
// FUNCTION: STBC 0x0052f490 _$E417
// FUNCTION: STBC 0x0052f4a0 _$E422
// FUNCTION: STBC 0x0052f4b0 _$E421
// FUNCTION: STBC 0x0052f4c0 _$E431
// FUNCTION: STBC 0x0052f4d0 _$E430
// FUNCTION: STBC 0x0052f4e0 _$E436
// FUNCTION: STBC 0x0052f4f0 _$E435
// FUNCTION: STBC 0x0052f500 _$E440
// FUNCTION: STBC 0x0052f510 _$E439
// FUNCTION: STBC 0x0052f520 _$E445
// FUNCTION: STBC 0x0052f530 _$E444
// FUNCTION: STBC 0x0052f540 _$E450
// FUNCTION: STBC 0x0052f550 _$E449
// FUNCTION: STBC 0x0052f560 _$E520
// FUNCTION: STBC 0x0052f570 _$E519
// FUNCTION: STBC 0x0052f580 _$E525
// FUNCTION: STBC 0x0052f590 _$E524
// FUNCTION: STBC 0x0052f5a0 _$E529
// FUNCTION: STBC 0x0052f5b0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0052ebf0 _$E36
// FUNCTION: STBC 0x0052ec00 _$E33
// FUNCTION: STBC 0x0052ec10 _$E35
// FUNCTION: STBC 0x0052ec20 _$E34
// FUNCTION: STBC 0x0052ec30 _$E42
// FUNCTION: STBC 0x0052ec40 _$E39
// FUNCTION: STBC 0x0052ec50 _$E41
// FUNCTION: STBC 0x0052ec60 _$E40

// The guard of std::ctype<unsigned short>::id and its exit-time thunk (<iostream>).
// FUNCTION: STBC 0x0052f250 _$E583
// FUNCTION: STBC 0x0052f270 _$E582

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0052dbb0 _$E572
// FUNCTION: STBC 0x0052dbc0 _$E568
// FUNCTION: STBC 0x0052dbd0 _$E571
// FUNCTION: STBC 0x0052dbe0 _$E569
// DATA: STBC 0x00989780
TGEventHandlerTable STRoundedButton::classHandlers;

/*
================
STRoundedButton::Cast

The object as a rounded button; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0052dc00
STRoundedButton *STRoundedButton::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ST_ROUNDED_BUTTON ) ) {
		return (STRoundedButton *)object;
	}
	return NULL;
}

/*
================
STRoundedButton::STRoundedButton
================
*/
// FUNCTION: STBC 0x0052dc30 ??0STRoundedButton@@QAE@PADPAVTGEvent@@MM_N@Z
STRoundedButton::STRoundedButton( char *name, TGEvent *event, float width, float height, bool rightRounded ) : TGButtonBase( width, height ) {
	this->rightRounded = rightRounded;
	TGString string( name );
	Init( &string, event, width, height );
}

/*
================
STRoundedButton::STRoundedButton
================
*/
// FUNCTION: STBC 0x0052de80 ??0STRoundedButton@@QAE@PAVTGString@@PAVTGEvent@@MM_N@Z
STRoundedButton::STRoundedButton( TGString *name, TGEvent *event, float width, float height, bool rightRounded ) : TGButtonBase( width, height ) {
	this->rightRounded = rightRounded;
	Init( name, event, width, height );
}

/*
================
STRoundedButton::Init

Takes the first depth's colours of STButton and builds the name paragraph;
the pane is built by the first Resize.
================
*/
// FUNCTION: STBC 0x0052df90
void STRoundedButton::Init( TGString *name, TGEvent *event, float width, float height ) {
	SetBatchChildPolys( false );

	normalColor = g_kSTButtonColors[0][0];
	selectedColor = g_kSTButtonColors[0][1];
	highlightedColor = g_kSTButtonColors[0][2];
	disabledColor = g_kSTButtonColors[0][3];
	textColor = g_kSTMenuTextColor;
	disabledTextColor = g_kSTMenuTextColor;
	selectedTextColor = g_kSTMenuTextHighlightColor;
	highlightedTextColor = g_kTextHighlightColor;
	unknownD8 = 0;

	TGParagraph *text = new TGParagraph( name, 1.0f, &textColor, "", 0.0f, TGPF_READ_ONLY );
	AddChild( text, 0.0f, 0.0f, false );

	SetActivationEvent( event );
	Resize( width, height, false );
	TGUIObject::SetHighlighted( false );
	TGUIObject::SetEnabled( false );
	SetNotHighlighted( false );
	Layout();
}

/*
================
STRoundedButton::SetName
================
*/
// FUNCTION: STBC 0x0052e1b0 ?SetName@STRoundedButton@@QAEXPAVTGString@@_N@Z
void STRoundedButton::SetName( TGString *name, bool layout ) {
	TGParagraph *text = TGParagraph::Cast( GetNthChild( STROUNDEDBUTTON_TEXT ) );
	if ( text != NULL ) {
		text->SetString( name, true );
	}
	if ( layout ) {
		Layout();
	}
}

/*
================
STRoundedButton::GetName
================
*/
// FUNCTION: STBC 0x0052e200 ?GetName@STRoundedButton@@QAEXPAVTGString@@@Z
void STRoundedButton::GetName( TGString *name ) {
	TGParagraph *text = TGParagraph::Cast( GetNthChild( STROUNDEDBUTTON_TEXT ) );
	if ( text != NULL ) {
		text->GetString( name );
	}
}

/*
================
STRoundedButton::GetDesiredSize
================
*/
// FUNCTION: STBC 0x0052e230 ?GetDesiredSize@STRoundedButton@@UAEXPAVNiPoint2@@@Z
void STRoundedButton::GetDesiredSize( NiPoint2 *size ) {
	size->x = GetWidth();
	size->y = GetHeight();
}

/*
================
STRoundedButton::GetUIHeight

The depth STButton takes its colours by; the rounded button never asks.
================
*/
// FUNCTION: STBC 0x0052e250
int STRoundedButton::GetUIHeight( void ) {
	int height = 0;
	TGPane *pane = GetParent();
	while ( pane != NULL && pane->IsTypeOf( CT_ST_SUB_PANE ) ) {
		pane = pane->GetParent();
		height++;
		if ( pane == NULL ) {
			break;
		}
		pane = pane->GetParent();
	}
	return height;
}

/*
================
STRoundedButton::Layout

Puts the pane at the button's corner, the name in its middle, and colours
the button for its state.
================
*/
// FUNCTION: STBC 0x0052e280
void STRoundedButton::Layout( void ) {
	TGParagraph *text = TGParagraph::Cast( GetNthChild( STROUNDEDBUTTON_TEXT ) );
	TGPane *pane = TGPane::Cast( GetNthChild( STROUNDEDBUTTON_PANE ) );
	if ( pane != NULL && text != NULL ) {
		float textWidth = text->GetWidth();
		float textHeight = text->GetHeight();
		pane->SetPosition( 0.0f, 0.0f, false );
		text->SetPosition( ( pane->GetWidth() - textWidth ) * 0.5f, ( pane->GetHeight() - textHeight ) * 0.5f, false );
	}
	SetColorBasedOnFlags();
	TGPane::Layout();
}

/*
================
STRoundedButton::Resize

Has the scripts build the pane again at the new size, in the button's
colour, and puts the name in its middle.
================
*/
// FUNCTION: STBC 0x0052e320
void STRoundedButton::Resize( float width, float height, bool layout ) {
	// BUG: the name is looked up and never used.
	TGParagraph *text = TGParagraph::Cast( GetNthChild( STROUNDEDBUTTON_TEXT ) );
	TGPane *oldPane = TGPane::Cast( GetNthChild( STROUNDEDBUTTON_PANE ) );
	if ( oldPane != NULL ) {
		DeleteChild( oldPane, false );
	}

	PyObject *color = PyEmbed::NewShadowInstance( &g_kSTMenu1HighlightedBase, "NiColorA" );
	PyObject *shadow;
	if ( rightRounded ) {
		PyEmbed::CallFunction( "UIHelpers", "CreateRightRoundedButton", "O", &shadow, "ffO", width, height, color );
	} else {
		PyEmbed::CallFunction( "UIHelpers", "CreateRoundedButton", "O", &shadow, "ffO", width, height, color );
	}
	TGPane *pane = (TGPane *)PyEmbed::GetObjectPointer( shadow );
	Py_DECREF( shadow );
	Py_DECREF( color );

	AddChild( pane, 0.0f, 0.0f, false );
	TGButtonBase::Resize( width, height, false );
	CenterText( false );
	if ( layout ) {
		Layout();
	}
}

/*
================
STRoundedButton::CenterText

Puts the name in the middle of the pane.
================
*/
// FUNCTION: STBC 0x0052e460
void STRoundedButton::CenterText( bool layout ) {
	TGParagraph *text = TGParagraph::Cast( GetNthChild( STROUNDEDBUTTON_TEXT ) );
	float textWidth = text->GetWidth();
	float textHeight = text->GetHeight();
	TGPane *pane = TGPane::Cast( GetNthChild( STROUNDEDBUTTON_PANE ) );
	text->SetPosition( ( pane->GetWidth() - textWidth ) * 0.5f, ( pane->GetHeight() - textHeight ) * 0.5f, true );
	if ( layout == true ) {
		text->Layout();
	}
}

/*
================
STRoundedButton::SetColor

Colours the icons of the pane; the name is coloured by the button's state.
================
*/
// FUNCTION: STBC 0x0052e4f0 ?SetColor@STRoundedButton@@QAEXPAVNiColorA@@@Z
void STRoundedButton::SetColor( NiColorA *color ) {
	TGParagraph *text = TGParagraph::Cast( GetNthChild( STROUNDEDBUTTON_TEXT ) );
	if ( text != NULL ) {
		text->SetColor( &textColor );
	}
	TGPane *pane = TGPane::Cast( GetNthChild( STROUNDEDBUTTON_PANE ) );
	if ( pane != NULL ) {
		for ( TGUIObject *child = pane->GetFirstChild(); child != NULL; child = pane->GetNextChild( child ) ) {
			if ( child->IsTypeOf( TGICON_TYPE ) ) {
				( (TGIcon *)child )->SetColor( color );
			}
		}
	}
}

/*
================
STRoundedButton::SetColorBasedOnFlags

Colours the button for its state.
================
*/
// FUNCTION: STBC 0x0052e580 ?SetColorBasedOnFlags@STRoundedButton@@QAEXXZ
void STRoundedButton::SetColorBasedOnFlags( void ) {
	NiColorA *color = &normalColor;
	NiColorA nameColor = textColor;
	if ( !( GetFlags() & TGUIO_ENABLED ) ) {
		color = &disabledColor;
		nameColor = disabledTextColor;
	} else if ( GetFlags() & TGUIO_SELECTED ) {
		color = &selectedColor;
		nameColor = selectedTextColor;
	} else if ( GetFlags() & TGUIO_HIGHLIGHTED ) {
		color = &highlightedColor;
		nameColor = highlightedTextColor;
	}
	SetColor( color );
	TGParagraph *text = TGParagraph::Cast( GetNthChild( STROUNDEDBUTTON_TEXT ) );
	if ( text != NULL ) {
		text->SetColor( &nameColor );
	}
}

/*
================
STRoundedButton::SetSelected
================
*/
// FUNCTION: STBC 0x0052e680
void STRoundedButton::SetSelected( bool layout ) {
	if ( !( GetFlags() & TGUIO_SELECTED ) ) {
		TGUIObject::SetSelected( layout );
		SetColorBasedOnFlags();
	}
}

/*
================
STRoundedButton::SetNotSelected
================
*/
// FUNCTION: STBC 0x0052e6a0
void STRoundedButton::SetNotSelected( bool layout ) {
	if ( GetFlags() & TGUIO_SELECTED ) {
		TGUIObject::SetNotSelected( layout );
		SetColorBasedOnFlags();
	}
}

/*
================
STRoundedButton::SetHighlighted
================
*/
// FUNCTION: STBC 0x0052e6c0
void STRoundedButton::SetHighlighted( bool layout ) {
	if ( !( GetFlags() & TGUIO_HIGHLIGHTED ) ) {
		TGUIObject::SetHighlighted( layout );
		SetColorBasedOnFlags();
		g_kInterfaceModule.playClickSound = true;
	}
}

/*
================
STRoundedButton::SetNotHighlighted
================
*/
// FUNCTION: STBC 0x0052e6f0
void STRoundedButton::SetNotHighlighted( bool layout ) {
	if ( GetFlags() & TGUIO_HIGHLIGHTED ) {
		TGUIObject::SetNotHighlighted( layout );
		SetColorBasedOnFlags();
	}
}

/*
================
STRoundedButton::SetEnabled
================
*/
// FUNCTION: STBC 0x0052e710
void STRoundedButton::SetEnabled( bool layout ) {
	if ( !( GetFlags() & TGUIO_ENABLED ) ) {
		TGUIObject::SetEnabled( layout );
		SetColorBasedOnFlags();
	}
}

/*
================
STRoundedButton::SetDisabled
================
*/
// FUNCTION: STBC 0x0052e730
void STRoundedButton::SetDisabled( bool layout ) {
	if ( GetFlags() & TGUIO_ENABLED ) {
		TGButtonBase::SetDisabled( layout );
		SetColorBasedOnFlags();
	}
}

/*
================
STRoundedButton::GotTrueFocus

Highlighted while it has the focus; the base's focus without a layout,
then the button's own.
================
*/
// FUNCTION: STBC 0x0052e750
void STRoundedButton::GotTrueFocus( bool layout ) {
	TGUIObject::GotTrueFocus( false );
	SetHighlighted( false );
	if ( layout == true ) {
		Layout();
	}
}

/*
================
STRoundedButton::LostTrueFocus

No longer highlighted.
================
*/
// FUNCTION: STBC 0x0052e780
void STRoundedButton::LostTrueFocus( bool layout ) {
	TGUIObject::LostTrueFocus( layout );
	SetNotHighlighted( false );
}

/*
================
STRoundedButton::SendActivationEvent

Sends the activation event, plays the click, and offers
ET_ST_BUTTON_CLICKED to each parent below the top window until one handles
it.
================
*/
// FUNCTION: STBC 0x0052e7a0
void STRoundedButton::SendActivationEvent( void ) {
	TGButtonBase::SendActivationEvent();
	TGSound *sound = g_kSoundManager.GetSound( "UIButtonClicked" );
	if ( sound != NULL ) {
		sound->Play( true );
	}

	TGBoolEvent *event = new TGBoolEvent;
	event->SetBool( false );
	event->SetEventType( ET_ST_BUTTON_CLICKED );
	for ( TGPane *pane = GetParent(); !event->GetBool() && pane != NULL && pane != TopWindow::GetTopWindow(); pane = pane->GetParent() ) {
		event->SetDestination( pane );
		pane->ProcessEvent( event );
	}
	event->DecRefCount();
}

/*
================
STRoundedButton::Serialize

Saves the base, then the eight colours, unknownD8 and the rounded side.
================
*/
// FUNCTION: STBC 0x0052e850
bool STRoundedButton::Serialize( TGStream *stream ) {
	if ( !TGButtonBase::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( normalColor.r );
	stream->WriteFloat( normalColor.g );
	stream->WriteFloat( normalColor.b );
	stream->WriteFloat( normalColor.a );
	stream->WriteFloat( selectedColor.r );
	stream->WriteFloat( selectedColor.g );
	stream->WriteFloat( selectedColor.b );
	stream->WriteFloat( selectedColor.a );
	stream->WriteFloat( highlightedColor.r );
	stream->WriteFloat( highlightedColor.g );
	stream->WriteFloat( highlightedColor.b );
	stream->WriteFloat( highlightedColor.a );
	stream->WriteFloat( disabledColor.r );
	stream->WriteFloat( disabledColor.g );
	stream->WriteFloat( disabledColor.b );
	stream->WriteFloat( disabledColor.a );
	stream->WriteFloat( textColor.r );
	stream->WriteFloat( textColor.g );
	stream->WriteFloat( textColor.b );
	stream->WriteFloat( textColor.a );
	stream->WriteFloat( highlightedTextColor.r );
	stream->WriteFloat( highlightedTextColor.g );
	stream->WriteFloat( highlightedTextColor.b );
	stream->WriteFloat( highlightedTextColor.a );
	stream->WriteFloat( selectedTextColor.r );
	stream->WriteFloat( selectedTextColor.g );
	stream->WriteFloat( selectedTextColor.b );
	stream->WriteFloat( selectedTextColor.a );
	stream->WriteFloat( disabledTextColor.r );
	stream->WriteFloat( disabledTextColor.g );
	stream->WriteFloat( disabledTextColor.b );
	stream->WriteFloat( disabledTextColor.a );
	stream->WriteInt( unknownD8 );
	stream->WriteBool( rightRounded );
	return true;
}

/*
================
STRoundedButton::UnSerialize

Loads what Serialize saved.
================
*/
// FUNCTION: STBC 0x0052ea30
bool STRoundedButton::UnSerialize( TGStream *stream ) {
	if ( !TGButtonBase::UnSerialize( stream ) ) {
		return false;
	}
	normalColor.r = stream->ReadFloat();
	normalColor.g = stream->ReadFloat();
	normalColor.b = stream->ReadFloat();
	normalColor.a = stream->ReadFloat();
	selectedColor.r = stream->ReadFloat();
	selectedColor.g = stream->ReadFloat();
	selectedColor.b = stream->ReadFloat();
	selectedColor.a = stream->ReadFloat();
	highlightedColor.r = stream->ReadFloat();
	highlightedColor.g = stream->ReadFloat();
	highlightedColor.b = stream->ReadFloat();
	highlightedColor.a = stream->ReadFloat();
	disabledColor.r = stream->ReadFloat();
	disabledColor.g = stream->ReadFloat();
	disabledColor.b = stream->ReadFloat();
	disabledColor.a = stream->ReadFloat();
	textColor.r = stream->ReadFloat();
	textColor.g = stream->ReadFloat();
	textColor.b = stream->ReadFloat();
	textColor.a = stream->ReadFloat();
	highlightedTextColor.r = stream->ReadFloat();
	highlightedTextColor.g = stream->ReadFloat();
	highlightedTextColor.b = stream->ReadFloat();
	highlightedTextColor.a = stream->ReadFloat();
	selectedTextColor.r = stream->ReadFloat();
	selectedTextColor.g = stream->ReadFloat();
	selectedTextColor.b = stream->ReadFloat();
	selectedTextColor.a = stream->ReadFloat();
	disabledTextColor.r = stream->ReadFloat();
	disabledTextColor.g = stream->ReadFloat();
	disabledTextColor.b = stream->ReadFloat();
	disabledTextColor.a = stream->ReadFloat();
	unknownD8 = stream->ReadInt();
	rightRounded = stream->ReadBool();
	return true;
}
