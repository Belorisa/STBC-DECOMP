/*
===============================================================================

	STCharacterMenu.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "STCharacterMenu.h"
#include "STButton.h"
#include "TopWindow.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0051bb90 _$E565
// FUNCTION: STBC 0x0051bbb0 _$E564

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0051b710 _$E87
// FUNCTION: STBC 0x0051b720 _$E86
// FUNCTION: STBC 0x0051b730 _$E91
// FUNCTION: STBC 0x0051b740 _$E90
// FUNCTION: STBC 0x0051b750 _$E111
// FUNCTION: STBC 0x0051b760 _$E110
// FUNCTION: STBC 0x0051b770 _$E115
// FUNCTION: STBC 0x0051b780 _$E114
// FUNCTION: STBC 0x0051b790 _$E119
// FUNCTION: STBC 0x0051b7a0 _$E118
// FUNCTION: STBC 0x0051b7b0 _$E123
// FUNCTION: STBC 0x0051b7c0 _$E122
// FUNCTION: STBC 0x0051b7d0 _$E129
// FUNCTION: STBC 0x0051b7e0 _$E128
// FUNCTION: STBC 0x0051b7f0 _$E140
// FUNCTION: STBC 0x0051b800 _$E139
// FUNCTION: STBC 0x0051b810 _$E154
// FUNCTION: STBC 0x0051b820 _$E153
// FUNCTION: STBC 0x0051b830 _$E159
// FUNCTION: STBC 0x0051b840 _$E158
// FUNCTION: STBC 0x0051b850 _$E168
// FUNCTION: STBC 0x0051b860 _$E167
// FUNCTION: STBC 0x0051b870 _$E172
// FUNCTION: STBC 0x0051b880 _$E171
// FUNCTION: STBC 0x0051b890 _$E179
// FUNCTION: STBC 0x0051b8a0 _$E178
// FUNCTION: STBC 0x0051b8b0 _$E186
// FUNCTION: STBC 0x0051b8c0 _$E185
// FUNCTION: STBC 0x0051b8d0 _$E196
// FUNCTION: STBC 0x0051b8e0 _$E195
// FUNCTION: STBC 0x0051b8f0 _$E200
// FUNCTION: STBC 0x0051b900 _$E199
// FUNCTION: STBC 0x0051b910 _$E205
// FUNCTION: STBC 0x0051b920 _$E204
// FUNCTION: STBC 0x0051b930 _$E210
// FUNCTION: STBC 0x0051b940 _$E209
// FUNCTION: STBC 0x0051b950 _$E219
// FUNCTION: STBC 0x0051b960 _$E218
// FUNCTION: STBC 0x0051b970 _$E223
// FUNCTION: STBC 0x0051b980 _$E222
// FUNCTION: STBC 0x0051b990 _$E230
// FUNCTION: STBC 0x0051b9a0 _$E229
// FUNCTION: STBC 0x0051b9b0 _$E234
// FUNCTION: STBC 0x0051b9c0 _$E233
// FUNCTION: STBC 0x0051b9d0 _$E240
// FUNCTION: STBC 0x0051b9e0 _$E239
// FUNCTION: STBC 0x0051b9f0 _$E244
// FUNCTION: STBC 0x0051ba00 _$E243
// FUNCTION: STBC 0x0051ba10 _$E248
// FUNCTION: STBC 0x0051ba20 _$E247
// FUNCTION: STBC 0x0051ba30 _$E252
// FUNCTION: STBC 0x0051ba40 _$E251
// FUNCTION: STBC 0x0051ba50 _$E256
// FUNCTION: STBC 0x0051ba60 _$E255
// FUNCTION: STBC 0x0051ba70 _$E260
// FUNCTION: STBC 0x0051ba80 _$E259
// FUNCTION: STBC 0x0051ba90 _$E264
// FUNCTION: STBC 0x0051baa0 _$E263
// FUNCTION: STBC 0x0051bab0 _$E268
// FUNCTION: STBC 0x0051bac0 _$E267
// FUNCTION: STBC 0x0051bad0 _$E272
// FUNCTION: STBC 0x0051bae0 _$E271
// FUNCTION: STBC 0x0051baf0 _$E276
// FUNCTION: STBC 0x0051bb00 _$E275
// FUNCTION: STBC 0x0051bb10 _$E281
// FUNCTION: STBC 0x0051bb20 _$E280
// FUNCTION: STBC 0x0051bb30 _$E286
// FUNCTION: STBC 0x0051bb40 _$E285
// FUNCTION: STBC 0x0051bb50 _$E290
// FUNCTION: STBC 0x0051bb60 _$E289
// FUNCTION: STBC 0x0051bb70 _$E295
// FUNCTION: STBC 0x0051bb80 _$E294
// FUNCTION: STBC 0x0051bbc0 _$E299
// FUNCTION: STBC 0x0051bbd0 _$E298
// FUNCTION: STBC 0x0051bbe0 _$E303
// FUNCTION: STBC 0x0051bbf0 _$E302
// FUNCTION: STBC 0x0051bc00 _$E307
// FUNCTION: STBC 0x0051bc10 _$E306
// FUNCTION: STBC 0x0051bc20 _$E311
// FUNCTION: STBC 0x0051bc30 _$E310
// FUNCTION: STBC 0x0051bc40 _$E316
// FUNCTION: STBC 0x0051bc50 _$E315
// FUNCTION: STBC 0x0051bc60 _$E320
// FUNCTION: STBC 0x0051bc70 _$E319
// FUNCTION: STBC 0x0051bc80 _$E324
// FUNCTION: STBC 0x0051bc90 _$E323
// FUNCTION: STBC 0x0051bca0 _$E328
// FUNCTION: STBC 0x0051bcb0 _$E327
// FUNCTION: STBC 0x0051bcc0 _$E334
// FUNCTION: STBC 0x0051bcd0 _$E333
// FUNCTION: STBC 0x0051bce0 _$E339
// FUNCTION: STBC 0x0051bcf0 _$E338
// FUNCTION: STBC 0x0051bd00 _$E344
// FUNCTION: STBC 0x0051bd10 _$E343
// FUNCTION: STBC 0x0051bd20 _$E348
// FUNCTION: STBC 0x0051bd30 _$E347
// FUNCTION: STBC 0x0051bd40 _$E353
// FUNCTION: STBC 0x0051bd50 _$E352
// FUNCTION: STBC 0x0051bd60 _$E357
// FUNCTION: STBC 0x0051bd70 _$E356
// FUNCTION: STBC 0x0051bd80 _$E361
// FUNCTION: STBC 0x0051bd90 _$E360
// FUNCTION: STBC 0x0051bda0 _$E366
// FUNCTION: STBC 0x0051bdb0 _$E365
// FUNCTION: STBC 0x0051bdc0 _$E370
// FUNCTION: STBC 0x0051bdd0 _$E369
// FUNCTION: STBC 0x0051bde0 _$E375
// FUNCTION: STBC 0x0051bdf0 _$E374
// FUNCTION: STBC 0x0051be00 _$E379
// FUNCTION: STBC 0x0051be10 _$E378
// FUNCTION: STBC 0x0051be20 _$E383
// FUNCTION: STBC 0x0051be30 _$E382
// FUNCTION: STBC 0x0051be40 _$E388
// FUNCTION: STBC 0x0051be50 _$E387
// FUNCTION: STBC 0x0051be60 _$E393
// FUNCTION: STBC 0x0051be70 _$E392
// FUNCTION: STBC 0x0051be80 _$E397
// FUNCTION: STBC 0x0051be90 _$E396
// FUNCTION: STBC 0x0051bea0 _$E401
// FUNCTION: STBC 0x0051beb0 _$E400
// FUNCTION: STBC 0x0051bec0 _$E406
// FUNCTION: STBC 0x0051bed0 _$E405
// FUNCTION: STBC 0x0051bee0 _$E410
// FUNCTION: STBC 0x0051bef0 _$E409
// FUNCTION: STBC 0x0051bf00 _$E414
// FUNCTION: STBC 0x0051bf10 _$E413
// FUNCTION: STBC 0x0051bf20 _$E418
// FUNCTION: STBC 0x0051bf30 _$E417
// FUNCTION: STBC 0x0051bf40 _$E422
// FUNCTION: STBC 0x0051bf50 _$E421
// FUNCTION: STBC 0x0051bf60 _$E431
// FUNCTION: STBC 0x0051bf70 _$E430
// FUNCTION: STBC 0x0051bf80 _$E436
// FUNCTION: STBC 0x0051bf90 _$E435
// FUNCTION: STBC 0x0051bfa0 _$E440
// FUNCTION: STBC 0x0051bfb0 _$E439
// FUNCTION: STBC 0x0051bfc0 _$E445
// FUNCTION: STBC 0x0051bfd0 _$E444
// FUNCTION: STBC 0x0051bfe0 _$E450
// FUNCTION: STBC 0x0051bff0 _$E449
// FUNCTION: STBC 0x0051c000 _$E520
// FUNCTION: STBC 0x0051c010 _$E519
// FUNCTION: STBC 0x0051c020 _$E525
// FUNCTION: STBC 0x0051c030 _$E524
// FUNCTION: STBC 0x0051c040 _$E529
// FUNCTION: STBC 0x0051c050 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0051b690 _$E36
// FUNCTION: STBC 0x0051b6a0 _$E33
// FUNCTION: STBC 0x0051b6b0 _$E35
// FUNCTION: STBC 0x0051b6c0 _$E34
// FUNCTION: STBC 0x0051b6d0 _$E42
// FUNCTION: STBC 0x0051b6e0 _$E39
// FUNCTION: STBC 0x0051b6f0 _$E41
// FUNCTION: STBC 0x0051b700 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0051b450 _$E554
// FUNCTION: STBC 0x0051b460 _$E550
// FUNCTION: STBC 0x0051b470 _$E553
// FUNCTION: STBC 0x0051b480 _$E551
// DATA: STBC 0x00988198
TGEventHandlerTable STCharacterMenu::classHandlers;

/*
================
STCharacterMenu::STCharacterMenu

A menu with the default flags. The colours are not used.
================
*/
// FUNCTION: STBC 0x0051b4a0 ??0STCharacterMenu@@QAE@PADPAVNiColorA@@1@Z
STCharacterMenu::STCharacterMenu( char *name, NiColorA *color1, NiColorA *color2 )
	: STMenu( name, STMF_DEFAULTS, NULL, NULL ) {
}

/*
================
STCharacterMenu::STCharacterMenu
================
*/
// FUNCTION: STBC 0x0051b5c0 ??0STCharacterMenu@@QAE@PAVTGString@@PAVNiColorA@@1@Z
STCharacterMenu::STCharacterMenu( TGString *name, NiColorA *color1, NiColorA *color2 )
	: STMenu( name, STMF_DEFAULTS, NULL, NULL ) {
}

/*
================
STCharacterMenu::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0051b5f0
void STCharacterMenu::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STCharacterMenu::ButtonClickedHandler, "STCharacterMenu::ButtonClickedHandler" );
}

/*
================
STCharacterMenu::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0051b610
void STCharacterMenu::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_ST_BUTTON_CLICKED, "STCharacterMenu::ButtonClickedHandler" );
}

/*
================
STCharacterMenu::ButtonClickedHandler

Unselects the menu and passes a button's click up its parents, below
the top window, until one handles it; the menu lays itself out when
none did. The click counts as handled.
================
*/
// FUNCTION: STBC 0x0051b630
void STCharacterMenu::ButtonClickedHandler( TGBoolEvent *event ) {
	SetNotSelected( false );
	for ( TGPane *pane = GetParent(); pane != NULL && pane != TopWindow::GetTopWindow(); pane = pane->GetParent() ) {
		event->SetDestination( pane );
		pane->ProcessEvent( event );
		if ( event->GetBool() ) {
			break;
		}
	}
	if ( !event->GetBool() ) {
		Layout();
	}
	event->SetBool( true );
}
