/*
===============================================================================

	STTargetMenuSubPane.cpp

	The target list's sub pane. Retail keeps it in a unit of its own after
	STTargetMenu's: its handler table's initialiser (0x539A70) and code
	(0x539AC0-0x539CF0), then its <iostream> quad and the NetImmerse
	headers' class registrations (0x539D00-0x53A6C0), their statics in
	.bss 0x989E58-0x989F98. The file name is invented.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "STTargetMenuSubPane.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0053a100 _$E560
// FUNCTION: STBC 0x0053a120 _$E559

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00539d80 _$E87
// FUNCTION: STBC 0x00539d90 _$E86
// FUNCTION: STBC 0x00539da0 _$E91
// FUNCTION: STBC 0x00539db0 _$E90
// FUNCTION: STBC 0x00539dc0 _$E111
// FUNCTION: STBC 0x00539dd0 _$E110
// FUNCTION: STBC 0x00539de0 _$E115
// FUNCTION: STBC 0x00539df0 _$E114
// FUNCTION: STBC 0x00539e00 _$E119
// FUNCTION: STBC 0x00539e10 _$E118
// FUNCTION: STBC 0x00539e20 _$E123
// FUNCTION: STBC 0x00539e30 _$E122
// FUNCTION: STBC 0x00539e40 _$E129
// FUNCTION: STBC 0x00539e50 _$E128
// FUNCTION: STBC 0x00539e60 _$E140
// FUNCTION: STBC 0x00539e70 _$E139
// FUNCTION: STBC 0x00539e80 _$E154
// FUNCTION: STBC 0x00539e90 _$E153
// FUNCTION: STBC 0x00539ea0 _$E159
// FUNCTION: STBC 0x00539eb0 _$E158
// FUNCTION: STBC 0x00539ec0 _$E168
// FUNCTION: STBC 0x00539ed0 _$E167
// FUNCTION: STBC 0x00539ee0 _$E172
// FUNCTION: STBC 0x00539ef0 _$E171
// FUNCTION: STBC 0x00539f00 _$E179
// FUNCTION: STBC 0x00539f10 _$E178
// FUNCTION: STBC 0x00539f20 _$E186
// FUNCTION: STBC 0x00539f30 _$E185
// FUNCTION: STBC 0x00539f40 _$E196
// FUNCTION: STBC 0x00539f50 _$E195
// FUNCTION: STBC 0x00539f60 _$E200
// FUNCTION: STBC 0x00539f70 _$E199
// FUNCTION: STBC 0x00539f80 _$E205
// FUNCTION: STBC 0x00539f90 _$E204
// FUNCTION: STBC 0x00539fa0 _$E210
// FUNCTION: STBC 0x00539fb0 _$E209
// FUNCTION: STBC 0x00539fc0 _$E219
// FUNCTION: STBC 0x00539fd0 _$E218
// FUNCTION: STBC 0x00539fe0 _$E223
// FUNCTION: STBC 0x00539ff0 _$E222
// FUNCTION: STBC 0x0053a000 _$E230
// FUNCTION: STBC 0x0053a010 _$E229
// FUNCTION: STBC 0x0053a020 _$E234
// FUNCTION: STBC 0x0053a030 _$E233
// FUNCTION: STBC 0x0053a040 _$E240
// FUNCTION: STBC 0x0053a050 _$E239
// FUNCTION: STBC 0x0053a060 _$E244
// FUNCTION: STBC 0x0053a070 _$E243
// FUNCTION: STBC 0x0053a080 _$E248
// FUNCTION: STBC 0x0053a090 _$E247
// FUNCTION: STBC 0x0053a0a0 _$E252
// FUNCTION: STBC 0x0053a0b0 _$E251
// FUNCTION: STBC 0x0053a0c0 _$E256
// FUNCTION: STBC 0x0053a0d0 _$E255
// FUNCTION: STBC 0x0053a0e0 _$E260
// FUNCTION: STBC 0x0053a0f0 _$E259
// FUNCTION: STBC 0x0053a130 _$E264
// FUNCTION: STBC 0x0053a140 _$E263
// FUNCTION: STBC 0x0053a150 _$E268
// FUNCTION: STBC 0x0053a160 _$E267
// FUNCTION: STBC 0x0053a170 _$E272
// FUNCTION: STBC 0x0053a180 _$E271
// FUNCTION: STBC 0x0053a190 _$E276
// FUNCTION: STBC 0x0053a1a0 _$E275
// FUNCTION: STBC 0x0053a1b0 _$E281
// FUNCTION: STBC 0x0053a1c0 _$E280
// FUNCTION: STBC 0x0053a1d0 _$E286
// FUNCTION: STBC 0x0053a1e0 _$E285
// FUNCTION: STBC 0x0053a1f0 _$E290
// FUNCTION: STBC 0x0053a200 _$E289
// FUNCTION: STBC 0x0053a210 _$E295
// FUNCTION: STBC 0x0053a220 _$E294
// FUNCTION: STBC 0x0053a230 _$E299
// FUNCTION: STBC 0x0053a240 _$E298
// FUNCTION: STBC 0x0053a250 _$E303
// FUNCTION: STBC 0x0053a260 _$E302
// FUNCTION: STBC 0x0053a270 _$E307
// FUNCTION: STBC 0x0053a280 _$E306
// FUNCTION: STBC 0x0053a290 _$E311
// FUNCTION: STBC 0x0053a2a0 _$E310
// FUNCTION: STBC 0x0053a2b0 _$E316
// FUNCTION: STBC 0x0053a2c0 _$E315
// FUNCTION: STBC 0x0053a2d0 _$E320
// FUNCTION: STBC 0x0053a2e0 _$E319
// FUNCTION: STBC 0x0053a2f0 _$E324
// FUNCTION: STBC 0x0053a300 _$E323
// FUNCTION: STBC 0x0053a310 _$E328
// FUNCTION: STBC 0x0053a320 _$E327
// FUNCTION: STBC 0x0053a330 _$E334
// FUNCTION: STBC 0x0053a340 _$E333
// FUNCTION: STBC 0x0053a350 _$E339
// FUNCTION: STBC 0x0053a360 _$E338
// FUNCTION: STBC 0x0053a370 _$E344
// FUNCTION: STBC 0x0053a380 _$E343
// FUNCTION: STBC 0x0053a390 _$E348
// FUNCTION: STBC 0x0053a3a0 _$E347
// FUNCTION: STBC 0x0053a3b0 _$E353
// FUNCTION: STBC 0x0053a3c0 _$E352
// FUNCTION: STBC 0x0053a3d0 _$E357
// FUNCTION: STBC 0x0053a3e0 _$E356
// FUNCTION: STBC 0x0053a3f0 _$E361
// FUNCTION: STBC 0x0053a400 _$E360
// FUNCTION: STBC 0x0053a410 _$E366
// FUNCTION: STBC 0x0053a420 _$E365
// FUNCTION: STBC 0x0053a430 _$E370
// FUNCTION: STBC 0x0053a440 _$E369
// FUNCTION: STBC 0x0053a450 _$E375
// FUNCTION: STBC 0x0053a460 _$E374
// FUNCTION: STBC 0x0053a470 _$E379
// FUNCTION: STBC 0x0053a480 _$E378
// FUNCTION: STBC 0x0053a490 _$E383
// FUNCTION: STBC 0x0053a4a0 _$E382
// FUNCTION: STBC 0x0053a4b0 _$E388
// FUNCTION: STBC 0x0053a4c0 _$E387
// FUNCTION: STBC 0x0053a4d0 _$E393
// FUNCTION: STBC 0x0053a4e0 _$E392
// FUNCTION: STBC 0x0053a4f0 _$E397
// FUNCTION: STBC 0x0053a500 _$E396
// FUNCTION: STBC 0x0053a510 _$E401
// FUNCTION: STBC 0x0053a520 _$E400
// FUNCTION: STBC 0x0053a530 _$E406
// FUNCTION: STBC 0x0053a540 _$E405
// FUNCTION: STBC 0x0053a550 _$E410
// FUNCTION: STBC 0x0053a560 _$E409
// FUNCTION: STBC 0x0053a570 _$E414
// FUNCTION: STBC 0x0053a580 _$E413
// FUNCTION: STBC 0x0053a590 _$E418
// FUNCTION: STBC 0x0053a5a0 _$E417
// FUNCTION: STBC 0x0053a5b0 _$E422
// FUNCTION: STBC 0x0053a5c0 _$E421
// FUNCTION: STBC 0x0053a5d0 _$E431
// FUNCTION: STBC 0x0053a5e0 _$E430
// FUNCTION: STBC 0x0053a5f0 _$E436
// FUNCTION: STBC 0x0053a600 _$E435
// FUNCTION: STBC 0x0053a610 _$E440
// FUNCTION: STBC 0x0053a620 _$E439
// FUNCTION: STBC 0x0053a630 _$E445
// FUNCTION: STBC 0x0053a640 _$E444
// FUNCTION: STBC 0x0053a650 _$E450
// FUNCTION: STBC 0x0053a660 _$E449
// FUNCTION: STBC 0x0053a670 _$E520
// FUNCTION: STBC 0x0053a680 _$E519
// FUNCTION: STBC 0x0053a690 _$E525
// FUNCTION: STBC 0x0053a6a0 _$E524
// FUNCTION: STBC 0x0053a6b0 _$E529
// FUNCTION: STBC 0x0053a6c0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00539d00 _$E36
// FUNCTION: STBC 0x00539d10 _$E33
// FUNCTION: STBC 0x00539d20 _$E35
// FUNCTION: STBC 0x00539d30 _$E34
// FUNCTION: STBC 0x00539d40 _$E42
// FUNCTION: STBC 0x00539d50 _$E39
// FUNCTION: STBC 0x00539d60 _$E41
// FUNCTION: STBC 0x00539d70 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00539a70 _$E549
// FUNCTION: STBC 0x00539a80 _$E545
// FUNCTION: STBC 0x00539a90 _$E548
// FUNCTION: STBC 0x00539aa0 _$E546

// DATA: STBC 0x00989e98
TGEventHandlerTable STTargetMenuSubPane::classHandlers;

/*
================
STTargetMenuSubPane::Cast
================
*/
// FUNCTION: STBC 0x00539ac0
STTargetMenuSubPane *STTargetMenuSubPane::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ST_TARGET_MENU_SUB_PANE ) ) {
		return (STTargetMenuSubPane *)object;
	}
	return NULL;
}

/*
================
STTargetMenuSubPane::STTargetMenuSubPane
================
*/
// FUNCTION: STBC 0x00539af0 ??0STTargetMenuSubPane@@QAE@M_N@Z
STTargetMenuSubPane::STTargetMenuSubPane( float vertSpacing, bool expandToFillParent ) : STSubPane( vertSpacing, expandToFillParent ) {
}

/*
================
STTargetMenuSubPane::STTargetMenuSubPane

An empty pane for the load to fill.
================
*/
// FUNCTION: STBC 0x00539bf0 ??0STTargetMenuSubPane@@QAE@J_N@Z
STTargetMenuSubPane::STTargetMenuSubPane( long id, bool expandToFillParent ) : STSubPane( id, expandToFillParent ) {
}

/*
================
STTargetMenuSubPane::~STTargetMenuSubPane
================
*/
// FUNCTION: STBC 0x00539c10
STTargetMenuSubPane::~STTargetMenuSubPane( void ) {
}

/*
================
STTargetMenuSubPane::RegisterHandlerNames

The pane has no handlers of its own.
================
*/
// FUNCTION: STBC 0x00539c20
void STTargetMenuSubPane::RegisterHandlerNames( void ) {
}

/*
================
STTargetMenuSubPane::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00539c30
void STTargetMenuSubPane::RegisterHandlers( void ) {
}

/*
================
STTargetMenuSubPane::GotFocus

With no focus and no chosen menu, the first menu takes the focus and is
highlighted.
================
*/
// FUNCTION: STBC 0x00539c40 ?GotFocus@STTargetMenuSubPane@@UAEX_N@Z
void STTargetMenuSubPane::GotFocus( bool layout ) {
	if ( GetFocus() == NULL ) {
		TGUIObject *child;
		for ( child = GetFirstChild(); child != NULL; child = GetNextChild( child ) ) {
			if ( child->IsSelected() ) {
				break;
			}
		}
		if ( child == NULL ) {
			TGUIObject *first = GetFirstChild();
			SetFocus( first, layout );
			if ( first != NULL ) {
				GetFirstChild()->SetHighlighted( true );
			}
		}
	}
	TGUIObject::GotFocus( layout );
}

/*
================
STTargetMenuSubPane::Serialize
================
*/
// FUNCTION: STBC 0x00539cc0 ?Serialize@STTargetMenuSubPane@@UAE_NPAVTGStream@@@Z
bool STTargetMenuSubPane::Serialize( TGStream *stream ) {
	if ( !STSubPane::Serialize( stream ) ) {
		return false;
	}
	return true;
}

/*
================
STTargetMenuSubPane::UnSerialize
================
*/
// FUNCTION: STBC 0x00539ce0 ?UnSerialize@STTargetMenuSubPane@@UAE_NPAVTGStream@@@Z
bool STTargetMenuSubPane::UnSerialize( TGStream *stream ) {
	if ( !STSubPane::UnSerialize( stream ) ) {
		return false;
	}
	return true;
}
