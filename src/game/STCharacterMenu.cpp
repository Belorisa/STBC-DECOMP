/*
===============================================================================

	STCharacterMenu.cpp

===============================================================================
*/

#include <iostream>
#include "STCharacterMenu.h"
#include "STButton.h"
#include "TopWindow.h"
#include "TGBoolEvent.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0051bb90 _$E472
// FUNCTION: STBC 0x0051bbb0 _$E471

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0051b710 _$E80
// FUNCTION: STBC 0x0051b720 _$E79
// FUNCTION: STBC 0x0051b730 _$E84
// FUNCTION: STBC 0x0051b740 _$E83
// FUNCTION: STBC 0x0051b750 _$E88
// FUNCTION: STBC 0x0051b760 _$E87
// FUNCTION: STBC 0x0051b770 _$E92
// FUNCTION: STBC 0x0051b780 _$E91
// FUNCTION: STBC 0x0051b790 _$E96
// FUNCTION: STBC 0x0051b7a0 _$E95
// FUNCTION: STBC 0x0051b7b0 _$E100
// FUNCTION: STBC 0x0051b7c0 _$E99
// FUNCTION: STBC 0x0051b7d0 _$E122
// FUNCTION: STBC 0x0051b7e0 _$E121
// FUNCTION: STBC 0x0051b7f0 _$E129
// FUNCTION: STBC 0x0051b800 _$E128
// FUNCTION: STBC 0x0051b810 _$E142
// FUNCTION: STBC 0x0051b820 _$E141
// FUNCTION: STBC 0x0051b830 _$E147
// FUNCTION: STBC 0x0051b840 _$E146
// FUNCTION: STBC 0x0051b850 _$E154
// FUNCTION: STBC 0x0051b860 _$E153
// FUNCTION: STBC 0x0051b870 _$E158
// FUNCTION: STBC 0x0051b880 _$E157
// FUNCTION: STBC 0x0051b890 _$E162
// FUNCTION: STBC 0x0051b8a0 _$E161
// FUNCTION: STBC 0x0051b8b0 _$E169
// FUNCTION: STBC 0x0051b8c0 _$E168
// FUNCTION: STBC 0x0051b8d0 _$E203
// FUNCTION: STBC 0x0051b8e0 _$E202
// FUNCTION: STBC 0x0051b8f0 _$E207
// FUNCTION: STBC 0x0051b900 _$E206
// FUNCTION: STBC 0x0051b910 _$E212
// FUNCTION: STBC 0x0051b920 _$E211
// FUNCTION: STBC 0x0051b930 _$E217
// FUNCTION: STBC 0x0051b940 _$E216
// FUNCTION: STBC 0x0051b950 _$E221
// FUNCTION: STBC 0x0051b960 _$E220
// FUNCTION: STBC 0x0051b970 _$E225
// FUNCTION: STBC 0x0051b980 _$E224
// FUNCTION: STBC 0x0051b990 _$E232
// FUNCTION: STBC 0x0051b9a0 _$E231
// FUNCTION: STBC 0x0051b9b0 _$E236
// FUNCTION: STBC 0x0051b9c0 _$E235
// FUNCTION: STBC 0x0051b9d0 _$E242
// FUNCTION: STBC 0x0051b9e0 _$E241
// FUNCTION: STBC 0x0051b9f0 _$E246
// FUNCTION: STBC 0x0051ba00 _$E245
// FUNCTION: STBC 0x0051ba10 _$E250
// FUNCTION: STBC 0x0051ba20 _$E249
// FUNCTION: STBC 0x0051ba30 _$E254
// FUNCTION: STBC 0x0051ba40 _$E253
// FUNCTION: STBC 0x0051ba50 _$E258
// FUNCTION: STBC 0x0051ba60 _$E257
// FUNCTION: STBC 0x0051ba70 _$E262
// FUNCTION: STBC 0x0051ba80 _$E261
// FUNCTION: STBC 0x0051ba90 _$E266
// FUNCTION: STBC 0x0051baa0 _$E265
// FUNCTION: STBC 0x0051bab0 _$E270
// FUNCTION: STBC 0x0051bac0 _$E269
// FUNCTION: STBC 0x0051bad0 _$E274
// FUNCTION: STBC 0x0051bae0 _$E273
// FUNCTION: STBC 0x0051baf0 _$E278
// FUNCTION: STBC 0x0051bb00 _$E277
// FUNCTION: STBC 0x0051bb10 _$E282
// FUNCTION: STBC 0x0051bb20 _$E281
// FUNCTION: STBC 0x0051bb30 _$E287
// FUNCTION: STBC 0x0051bb40 _$E286
// FUNCTION: STBC 0x0051bb50 _$E291
// FUNCTION: STBC 0x0051bb60 _$E290
// FUNCTION: STBC 0x0051bb70 _$E296
// FUNCTION: STBC 0x0051bb80 _$E295
// FUNCTION: STBC 0x0051bbc0 _$E300
// FUNCTION: STBC 0x0051bbd0 _$E299
// FUNCTION: STBC 0x0051bbe0 _$E304
// FUNCTION: STBC 0x0051bbf0 _$E303
// FUNCTION: STBC 0x0051bc00 _$E308
// FUNCTION: STBC 0x0051bc10 _$E307
// FUNCTION: STBC 0x0051bc20 _$E312
// FUNCTION: STBC 0x0051bc30 _$E311
// FUNCTION: STBC 0x0051bc40 _$E317
// FUNCTION: STBC 0x0051bc50 _$E316
// FUNCTION: STBC 0x0051bc60 _$E321
// FUNCTION: STBC 0x0051bc70 _$E320
// FUNCTION: STBC 0x0051bc80 _$E325
// FUNCTION: STBC 0x0051bc90 _$E324
// FUNCTION: STBC 0x0051bca0 _$E329
// FUNCTION: STBC 0x0051bcb0 _$E328
// FUNCTION: STBC 0x0051bcc0 _$E335
// FUNCTION: STBC 0x0051bcd0 _$E334
// FUNCTION: STBC 0x0051bce0 _$E340
// FUNCTION: STBC 0x0051bcf0 _$E339
// FUNCTION: STBC 0x0051bd00 _$E345
// FUNCTION: STBC 0x0051bd10 _$E344
// FUNCTION: STBC 0x0051bd20 _$E349
// FUNCTION: STBC 0x0051bd30 _$E348
// FUNCTION: STBC 0x0051bd40 _$E354
// FUNCTION: STBC 0x0051bd50 _$E353
// FUNCTION: STBC 0x0051bd60 _$E358
// FUNCTION: STBC 0x0051bd70 _$E357
// FUNCTION: STBC 0x0051bd80 _$E362
// FUNCTION: STBC 0x0051bd90 _$E361
// FUNCTION: STBC 0x0051bda0 _$E367
// FUNCTION: STBC 0x0051bdb0 _$E366
// FUNCTION: STBC 0x0051bdc0 _$E371
// FUNCTION: STBC 0x0051bdd0 _$E370
// FUNCTION: STBC 0x0051bde0 _$E376
// FUNCTION: STBC 0x0051bdf0 _$E375
// FUNCTION: STBC 0x0051be00 _$E380
// FUNCTION: STBC 0x0051be10 _$E379
// FUNCTION: STBC 0x0051be20 _$E384
// FUNCTION: STBC 0x0051be30 _$E383
// FUNCTION: STBC 0x0051be40 _$E389
// FUNCTION: STBC 0x0051be50 _$E388
// FUNCTION: STBC 0x0051be60 _$E394
// FUNCTION: STBC 0x0051be70 _$E393
// FUNCTION: STBC 0x0051be80 _$E398
// FUNCTION: STBC 0x0051be90 _$E397
// FUNCTION: STBC 0x0051bea0 _$E402
// FUNCTION: STBC 0x0051beb0 _$E401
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
// FUNCTION: STBC 0x0051bf60 _$E426
// FUNCTION: STBC 0x0051bf70 _$E425
// FUNCTION: STBC 0x0051bf80 _$E431
// FUNCTION: STBC 0x0051bf90 _$E430
// FUNCTION: STBC 0x0051bfa0 _$E435
// FUNCTION: STBC 0x0051bfb0 _$E434
// FUNCTION: STBC 0x0051bfc0 _$E440
// FUNCTION: STBC 0x0051bfd0 _$E439
// FUNCTION: STBC 0x0051bfe0 _$E445
// FUNCTION: STBC 0x0051bff0 _$E444
// FUNCTION: STBC 0x0051c000 _$E449
// FUNCTION: STBC 0x0051c010 _$E448
// FUNCTION: STBC 0x0051c020 _$E454
// FUNCTION: STBC 0x0051c030 _$E453
// FUNCTION: STBC 0x0051c040 _$E458
// FUNCTION: STBC 0x0051c050 _$E457

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0051b690 _$E32
// FUNCTION: STBC 0x0051b6a0 _$E29
// FUNCTION: STBC 0x0051b6b0 _$E31
// FUNCTION: STBC 0x0051b6c0 _$E30
// FUNCTION: STBC 0x0051b6d0 _$E38
// FUNCTION: STBC 0x0051b6e0 _$E35
// FUNCTION: STBC 0x0051b6f0 _$E37
// FUNCTION: STBC 0x0051b700 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0051b450 _$E464
// FUNCTION: STBC 0x0051b460 _$E460
// FUNCTION: STBC 0x0051b470 _$E463
// FUNCTION: STBC 0x0051b480 _$E461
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
