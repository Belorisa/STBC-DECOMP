/*
===============================================================================

	STRepairButton.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "STRepairButton.h"
#include "TGEventManager.h"
#include "GraphicsModeInfo.h"
#include "PyEmbed.h"
#include "NiMath.h"
#include "TGEventHandlerTable.h"
#include "STCheckbox.h"
#include "STColors.h"
#include "DamageDisplay.h"
#include "InterfaceModule.h"
#include "ShipSubsystem.h"
#include "ShipClass.h"
#include "TGIcon.h"
#include "TGParagraph.h"
#include "TGFontManager.h"
#include "TGFontGroup.h"
#include "TGStream.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0052d9e0 _$E524
// FUNCTION: STBC 0x0052da00 _$E523

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0052d0a0 _$E68
// FUNCTION: STBC 0x0052d0b0 _$E67
// FUNCTION: STBC 0x0052d0c0 _$E72
// FUNCTION: STBC 0x0052d0d0 _$E71
// FUNCTION: STBC 0x0052d2a0 _$E76
// FUNCTION: STBC 0x0052d2b0 _$E75
// FUNCTION: STBC 0x0052d2c0 _$E80
// FUNCTION: STBC 0x0052d2d0 _$E79
// FUNCTION: STBC 0x0052d2e0 _$E84
// FUNCTION: STBC 0x0052d2f0 _$E83
// FUNCTION: STBC 0x0052d300 _$E88
// FUNCTION: STBC 0x0052d310 _$E87
// FUNCTION: STBC 0x0052d320 _$E110
// FUNCTION: STBC 0x0052d330 _$E109
// FUNCTION: STBC 0x0052d340 _$E117
// FUNCTION: STBC 0x0052d350 _$E116
// FUNCTION: STBC 0x0052d360 _$E130
// FUNCTION: STBC 0x0052d370 _$E129
// FUNCTION: STBC 0x0052d380 _$E135
// FUNCTION: STBC 0x0052d390 _$E134
// FUNCTION: STBC 0x0052d3a0 _$E142
// FUNCTION: STBC 0x0052d3b0 _$E141
// FUNCTION: STBC 0x0052d3c0 _$E146
// FUNCTION: STBC 0x0052d3d0 _$E145
// FUNCTION: STBC 0x0052d3e0 _$E150
// FUNCTION: STBC 0x0052d3f0 _$E149
// FUNCTION: STBC 0x0052d400 _$E157
// FUNCTION: STBC 0x0052d410 _$E156
// FUNCTION: STBC 0x0052d420 _$E167
// FUNCTION: STBC 0x0052d430 _$E166
// FUNCTION: STBC 0x0052d440 _$E171
// FUNCTION: STBC 0x0052d450 _$E170
// FUNCTION: STBC 0x0052d460 _$E176
// FUNCTION: STBC 0x0052d470 _$E175
// FUNCTION: STBC 0x0052d480 _$E188
// FUNCTION: STBC 0x0052d490 _$E187
// FUNCTION: STBC 0x0052d4a0 _$E192
// FUNCTION: STBC 0x0052d4b0 _$E191
// FUNCTION: STBC 0x0052d4c0 _$E196
// FUNCTION: STBC 0x0052d4d0 _$E195
// FUNCTION: STBC 0x0052d4e0 _$E203
// FUNCTION: STBC 0x0052d4f0 _$E202
// FUNCTION: STBC 0x0052d500 _$E207
// FUNCTION: STBC 0x0052d510 _$E206
// FUNCTION: STBC 0x0052d520 _$E213
// FUNCTION: STBC 0x0052d530 _$E212
// FUNCTION: STBC 0x0052d540 _$E217
// FUNCTION: STBC 0x0052d550 _$E216
// FUNCTION: STBC 0x0052d560 _$E221
// FUNCTION: STBC 0x0052d570 _$E220
// FUNCTION: STBC 0x0052d580 _$E225
// FUNCTION: STBC 0x0052d590 _$E224
// FUNCTION: STBC 0x0052d5a0 _$E229
// FUNCTION: STBC 0x0052d5b0 _$E228
// FUNCTION: STBC 0x0052d5c0 _$E233
// FUNCTION: STBC 0x0052d5d0 _$E232
// FUNCTION: STBC 0x0052d5e0 _$E237
// FUNCTION: STBC 0x0052d5f0 _$E236
// FUNCTION: STBC 0x0052d600 _$E241
// FUNCTION: STBC 0x0052d610 _$E240
// FUNCTION: STBC 0x0052d620 _$E245
// FUNCTION: STBC 0x0052d630 _$E244
// FUNCTION: STBC 0x0052d640 _$E249
// FUNCTION: STBC 0x0052d650 _$E248
// FUNCTION: STBC 0x0052d660 _$E253
// FUNCTION: STBC 0x0052d670 _$E252
// FUNCTION: STBC 0x0052d680 _$E258
// FUNCTION: STBC 0x0052d690 _$E257
// FUNCTION: STBC 0x0052d6a0 _$E262
// FUNCTION: STBC 0x0052d6b0 _$E261
// FUNCTION: STBC 0x0052d6c0 _$E267
// FUNCTION: STBC 0x0052d6d0 _$E266
// FUNCTION: STBC 0x0052d6e0 _$E271
// FUNCTION: STBC 0x0052d6f0 _$E270
// FUNCTION: STBC 0x0052d700 _$E275
// FUNCTION: STBC 0x0052d710 _$E274
// FUNCTION: STBC 0x0052d720 _$E279
// FUNCTION: STBC 0x0052d730 _$E278
// FUNCTION: STBC 0x0052d740 _$E283
// FUNCTION: STBC 0x0052d750 _$E282
// FUNCTION: STBC 0x0052d760 _$E288
// FUNCTION: STBC 0x0052d770 _$E287
// FUNCTION: STBC 0x0052d780 _$E292
// FUNCTION: STBC 0x0052d790 _$E291
// FUNCTION: STBC 0x0052d7a0 _$E296
// FUNCTION: STBC 0x0052d7b0 _$E295
// FUNCTION: STBC 0x0052d7c0 _$E300
// FUNCTION: STBC 0x0052d7d0 _$E299
// FUNCTION: STBC 0x0052d7e0 _$E306
// FUNCTION: STBC 0x0052d7f0 _$E305
// FUNCTION: STBC 0x0052d800 _$E311
// FUNCTION: STBC 0x0052d810 _$E310
// FUNCTION: STBC 0x0052d820 _$E316
// FUNCTION: STBC 0x0052d830 _$E315
// FUNCTION: STBC 0x0052d840 _$E320
// FUNCTION: STBC 0x0052d850 _$E319
// FUNCTION: STBC 0x0052d860 _$E325
// FUNCTION: STBC 0x0052d870 _$E324
// FUNCTION: STBC 0x0052d880 _$E329
// FUNCTION: STBC 0x0052d890 _$E328
// FUNCTION: STBC 0x0052d8a0 _$E333
// FUNCTION: STBC 0x0052d8b0 _$E332
// FUNCTION: STBC 0x0052d8c0 _$E338
// FUNCTION: STBC 0x0052d8d0 _$E337
// FUNCTION: STBC 0x0052d8e0 _$E342
// FUNCTION: STBC 0x0052d8f0 _$E341
// FUNCTION: STBC 0x0052d900 _$E347
// FUNCTION: STBC 0x0052d910 _$E346
// FUNCTION: STBC 0x0052d920 _$E351
// FUNCTION: STBC 0x0052d930 _$E350
// FUNCTION: STBC 0x0052d940 _$E355
// FUNCTION: STBC 0x0052d950 _$E354
// FUNCTION: STBC 0x0052d960 _$E360
// FUNCTION: STBC 0x0052d970 _$E359
// FUNCTION: STBC 0x0052d980 _$E365
// FUNCTION: STBC 0x0052d990 _$E364
// FUNCTION: STBC 0x0052d9a0 _$E369
// FUNCTION: STBC 0x0052d9b0 _$E368
// FUNCTION: STBC 0x0052d9c0 _$E373
// FUNCTION: STBC 0x0052d9d0 _$E372
// FUNCTION: STBC 0x0052da10 _$E377
// FUNCTION: STBC 0x0052da20 _$E376
// FUNCTION: STBC 0x0052da30 _$E381
// FUNCTION: STBC 0x0052da40 _$E380
// FUNCTION: STBC 0x0052da50 _$E385
// FUNCTION: STBC 0x0052da60 _$E384
// FUNCTION: STBC 0x0052da70 _$E389
// FUNCTION: STBC 0x0052da80 _$E388
// FUNCTION: STBC 0x0052da90 _$E393
// FUNCTION: STBC 0x0052daa0 _$E392
// FUNCTION: STBC 0x0052dab0 _$E397
// FUNCTION: STBC 0x0052dac0 _$E396
// FUNCTION: STBC 0x0052dad0 _$E402
// FUNCTION: STBC 0x0052dae0 _$E401
// FUNCTION: STBC 0x0052daf0 _$E406
// FUNCTION: STBC 0x0052db00 _$E405
// FUNCTION: STBC 0x0052db10 _$E411
// FUNCTION: STBC 0x0052db20 _$E410
// FUNCTION: STBC 0x0052db30 _$E416
// FUNCTION: STBC 0x0052db40 _$E415
// FUNCTION: STBC 0x0052db50 _$E495
// FUNCTION: STBC 0x0052db60 _$E494
// FUNCTION: STBC 0x0052db70 _$E500
// FUNCTION: STBC 0x0052db80 _$E499
// FUNCTION: STBC 0x0052db90 _$E504
// FUNCTION: STBC 0x0052dba0 _$E503

// The unit's static initialisers and exit-time registrations (<iostream>).
// FUNCTION: STBC 0x0052c6a0 _$E32
// FUNCTION: STBC 0x0052c6b0 _$E29
// FUNCTION: STBC 0x0052c6c0 _$E31
// FUNCTION: STBC 0x0052c6d0 _$E30
// FUNCTION: STBC 0x0052c6e0 _$E38
// FUNCTION: STBC 0x0052c6f0 _$E35
// FUNCTION: STBC 0x0052c700 _$E37
// FUNCTION: STBC 0x0052c710 _$E36

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0052c720 _$E510
// FUNCTION: STBC 0x0052c730 _$E506
// FUNCTION: STBC 0x0052c740 _$E509
// FUNCTION: STBC 0x0052c750 _$E507
// DATA: STBC 0x009895b8
TGEventHandlerTable STRepairButton::classHandlers;

// The font size's dynamic initialiser.
// FUNCTION: STBC 0x0052c7a0 _$E513
// FUNCTION: STBC 0x0052c7b0 _$E512

// DATA: STBC 0x00989608
float STRepairButton::fontSize = NI_INFINITY;

/*
================
STRepairButton::Cast

The object as an STRepairButton; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0052c770
STRepairButton *STRepairButton::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ST_REPAIR_BUTTON ) ) {
		return (STRepairButton *)object;
	}
	return NULL;
}

/*
================
STRepairButton::STRepairButton

A button named for the subsystem, with its damage icon.
================
*/
// FUNCTION: STBC 0x0052c7c0 ??0STRepairButton@@QAE@PAVShipSubsystem@@PADPAVTGEvent@@IMM1H@Z
STRepairButton::STRepairButton( ShipSubsystem *subsystem, char *name, TGEvent *event, unsigned int buttonFlags, float width, float height, char *iconGroupName, int bodyIconNum ) : STButton( name, event, buttonFlags, width, height, iconGroupName, bodyIconNum ) {
	SetSubsystem( subsystem );
}

/*
================
STRepairButton::IsTypeOf
================
*/
// FUNCTION: STBC 0x0052c850
bool STRepairButton::IsTypeOf( int type ) {
	if ( type == CT_ST_REPAIR_BUTTON ) {
		return true;
	}
	return STButton::IsTypeOf( type );
}

/*
================
STRepairButton::STRepairButton
================
*/
// FUNCTION: STBC 0x0052c940 ??0STRepairButton@@QAE@PAVShipSubsystem@@PAVTGString@@PAVTGEvent@@IMMPADH@Z
STRepairButton::STRepairButton( ShipSubsystem *subsystem, TGString *name, TGEvent *event, unsigned int buttonFlags, float width, float height, char *iconGroupName, int bodyIconNum ) : STButton( name, event, buttonFlags, width, height, iconGroupName, bodyIconNum ) {
	SetSubsystem( subsystem );
}

/*
================
STRepairButton::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0052c9c0
void STRepairButton::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&STRepairButton::HandleSubsystemStateChanged, "STRepairButton::HandleSubsystemStateChanged" );
}

/*
================
STRepairButton::RegisterHandlers

The handler is added for each button, not to the class's table.
================
*/
// FUNCTION: STBC 0x0052c9e0
void STRepairButton::RegisterHandlers( void ) {
}

/*
================
STRepairButton::SetSubsystem

Adds the subsystem's icon from "DamageIcons" and, when the subsystem has
a ship, listens for the ship's subsystems being disabled, destroyed or
made operational, and gives the name the repair font size.
================
*/
// FUNCTION: STBC 0x0052c9f0
void STRepairButton::SetSubsystem( ShipSubsystem *subsystem ) {
	if ( fontSize == NI_INFINITY ) {
		LoadFontSize();
	}
	AddChild( new TGIcon( "DamageIcons", DamageDisplay::GetIconNumber( subsystem ) ), 0.0f, 0.0f, false );
	subsystemID = subsystem->GetObjID();
	UpdateIconColor( subsystem );
	if ( subsystem->GetParentShip() != NULL ) {
		g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_DISABLED, this, "STRepairButton::HandleSubsystemStateChanged", subsystem->GetParentShip() );
		g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_DESTROYED, this, "STRepairButton::HandleSubsystemStateChanged", subsystem->GetParentShip() );
		g_kEventManager.AddBroadcastMethodHandler( ET_SUBSYSTEM_OPERATIONAL, this, "STRepairButton::HandleSubsystemStateChanged", subsystem->GetParentShip() );
		TGParagraph *text = TGParagraph::Cast( TGPane::Cast( GetNthChild( STBUTTON_TEXT_PANE ) )->GetNthChild( 0 ) );
		text->SetFontGroup( g_kFontManager.GetFontGroup( g_kFontManager.GetDefaultFont()->GetFontName(), fontSize ), true );
	}
}

/*
================
STRepairButton::GetDesiredSize

The button's size with the damage icon beside it.
================
*/
// FUNCTION: STBC 0x0052cb40
void STRepairButton::GetDesiredSize( NiPoint2 *size ) {
	STButton::GetDesiredSize( size );
	TGIcon *icon = TGIcon::Cast( GetNthChild( STREPAIRBUTTON_ICON ) );
	if ( icon != NULL ) {
		size->x += icon->GetWidth() + DEFAULT_ST_INDENT_HORIZ * 2.0f;
		if ( icon->GetHeight() > size->y ) {
			size->y = icon->GetHeight();
		}
	}
}

/*
================
STRepairButton::Layout

STButton's layout with room for the damage icon at the right, the indent
taken from the LCARS module's REPAIR_ST_INDENT_HORIZ.
================
*/
// FUNCTION: STBC 0x0052cba0
void STRepairButton::Layout( void ) {
	// MATCH-PENDING: R17, the parentheses of the bounds accessors GetRight() and GetBottom() (TGRect.h, TGUIObject.h; invented) decide it: retail has no copy of their value, only the schedule shows them (measured: 97.3 without)
	TGPane *textPane = TGPane::Cast( GetNthChild( STBUTTON_TEXT_PANE ) );
	if ( textPane == NULL ) {
		return;
	}
	float indent = 2.0f / (unsigned int)GraphicsModeInfo::GetCurrentMode()->GetWidth();
	PyEmbed::GetValue( GraphicsModeInfo::GetCurrentMode()->GetLcarsString(), "REPAIR_ST_INDENT_HORIZ", "f", &indent );
	TGParagraph *text = TGParagraph::Cast( textPane->GetNthChild( 0 ) );
	TGUIObject *leftEndCap = GetNthChild( STBUTTON_LEFT_END_CAP );
	TGUIObject *marker = GetNthChild( STBUTTON_MARKER );
	TGUIObject *body = GetNthChild( STBUTTON_BODY );
	TGUIObject *rightEndCap = GetNthChild( STBUTTON_RIGHT_END_CAP );
	STCheckbox *checkbox = STCheckbox::Cast( GetNthChild( STBUTTON_CHECKBOX ) );
	TGUIObject *icon = GetNthChild( STREPAIRBUTTON_ICON );

	marker->Resize( leftEndCap->GetWidth() * 0.25f, marker->GetHeight(), false );
	if ( useUIHeight == true ) {
		UpdateUIHeightColors();
	}
	if ( ( flags & STBF_FILL_PARENT_WIDTH ) && parent != NULL ) {
		Resize( parent->GetWidth() - indent - icon->GetWidth(), text->GetHeight() + DEFAULT_ST_INDENT_VERT * 4.0f, false );
	}
	if ( flags & STBSF_SIZE_TO_TEXT ) {
		Resize( GetWidth(), GetHeight(), false );
	}

	leftEndCap->SetPosition( 0.0f, 0.0f, false );
	checkbox->SetPosition( leftEndCap->GetLeft(), leftEndCap->GetTop(), false );
	marker->SetPosition( leftEndCap->GetRight() + indent, 0.0f, false );
	body->SetPosition( marker->GetRight() + indent, 0.0f, false );
	rightEndCap->SetPosition( body->GetRight(), 0.0f, false );
	textPane->SetPosition( body->GetLeft(), ( body->GetHeight() - text->GetHeight() ) * 0.5f + body->GetTop(), false );
	text->SetPosition( indent, 0.0f, false );
	TGPane::Layout();
	icon->SetPosition( rightEndCap->GetRight() + indent, body->GetHeight() * 0.5f - icon->GetHeight() * 0.5f, true );
}

/*
================
STRepairButton::Resize

STButton's sizing of the parts, leaving room for the damage icon when
the button fills its parent's width.
================
*/
// FUNCTION: STBC 0x0052ce10
void STRepairButton::Resize( float width, float height, bool layout ) {
	float newWidth = width;
	float newHeight = height;
	TGPane *textPane = TGPane::Cast( GetNthChild( STBUTTON_TEXT_PANE ) );
	if ( textPane == NULL ) {
		return;
	}
	TGParagraph *text = TGParagraph::Cast( textPane->GetNthChild( 0 ) );
	TGIcon *leftEndCap = (TGIcon *)GetNthChild( STBUTTON_LEFT_END_CAP );
	STCheckbox *checkbox = STCheckbox::Cast( GetNthChild( STBUTTON_CHECKBOX ) );
	TGUIObject *marker = GetNthChild( STBUTTON_MARKER );
	TGUIObject *body = GetNthChild( STBUTTON_BODY );
	TGIcon *rightEndCap = (TGIcon *)GetNthChild( STBUTTON_RIGHT_END_CAP );
	TGIcon *icon = TGIcon::Cast( GetNthChild( STREPAIRBUTTON_ICON ) );

	leftEndCap->SizeToArtwork( false );
	rightEndCap->SizeToArtwork( false );
	float leftWidth = leftEndCap->GetWidth();
	float rightWidth = rightEndCap->GetWidth();
	float bodyWidth;

	if ( GetFlags() & STBSF_SIZE_TO_TEXT ) {
		newHeight = text->GetHeight() + DEFAULT_ST_INDENT_VERT * 2.0f;
		leftWidth *= newHeight / leftEndCap->GetHeight();
		rightWidth *= newHeight / rightEndCap->GetHeight();
		bodyWidth = text->GetWidth() + DEFAULT_ST_INDENT_HORIZ * 2.0f;
		newWidth = marker->GetWidth() + DEFAULT_ST_INDENT_HORIZ * 2.0f + bodyWidth + rightWidth + leftWidth;
	} else {
		bodyWidth = width - leftWidth - DEFAULT_ST_INDENT_HORIZ * 2.0f - marker->GetWidth() - rightWidth;
	}
	if ( GetFlags() & STBF_FILL_PARENT_WIDTH ) {
		newHeight = text->GetHeight() + DEFAULT_ST_INDENT_VERT * 2.0f;
		leftWidth = newHeight / leftEndCap->GetHeight() * leftEndCap->GetWidth();
		rightWidth = newHeight / rightEndCap->GetHeight() * rightEndCap->GetWidth();
		if ( GetParent() != NULL ) {
			float available = GetParent()->GetWidth() - DEFAULT_ST_INDENT_HORIZ - icon->GetWidth();
			bodyWidth = available - leftWidth - DEFAULT_ST_INDENT_HORIZ * 2.0f - marker->GetWidth() - rightWidth;
			newWidth = icon->GetWidth() + DEFAULT_ST_INDENT_HORIZ + available;
		}
	}

	TGButtonBase::Resize( newWidth, newHeight, false );
	textPane->Resize( bodyWidth, newHeight, false );
	leftEndCap->Resize( leftWidth, newHeight, false );
	checkbox->Resize( leftEndCap->GetWidth(), leftEndCap->GetHeight(), false );
	marker->Resize( marker->GetWidth(), newHeight, false );
	body->Resize( bodyWidth, newHeight, false );
	rightEndCap->Resize( rightWidth, newHeight, false );
	JustifyText( false );
	if ( icon != NULL ) {
		icon->SizeToArtwork( false );
	}
	if ( layout == true ) {
		Layout();
	}
}

/*
================
STRepairButton::UpdateIconColor
================
*/
// FUNCTION: STBC 0x0052d0e0
void STRepairButton::UpdateIconColor( ShipSubsystem *subsystem ) {
	TGIcon *icon = TGIcon::Cast( GetNthChild( STREPAIRBUTTON_ICON ) );
	if ( subsystem->GetCondition() <= 0.0f ) {
		icon->SetColor( &g_kDamageDisplayDestroyedColor );
	} else if ( subsystem->IsDisabled() == true ) {
		icon->SetColor( &g_kDamageDisplayDisabledColor );
	} else {
		icon->SetColor( &g_kDamageDisplayDamagedColor );
	}
}

/*
================
STRepairButton::HandleSubsystemStateChanged

Recolours the icon when the event is about the button's subsystem.
================
*/
// FUNCTION: STBC 0x0052d150
void STRepairButton::HandleSubsystemStateChanged( TGEvent *event ) {
	ShipSubsystem *subsystem = ShipSubsystem::Cast( event->GetSource() );
	if ( subsystem != NULL && subsystem->GetObjID() == subsystemID ) {
		UpdateIconColor( subsystem );
	}
	CallNextHandler( event );
}

/*
================
STRepairButton::LoadFontSize
================
*/
// FUNCTION: STBC 0x0052d190
void STRepairButton::LoadFontSize( void ) {
	if ( PyEmbed::GetValue( GraphicsModeInfo::GetCurrentMode()->GetLcarsModule(), "g_fRepairButtonFontSize", "f", &fontSize ) == -1 ) {
		PyErr_Print();
	}
}

/*
================
STRepairButton::UpdateFontSize
================
*/
// FUNCTION: STBC 0x0052d1d0
void STRepairButton::UpdateFontSize( void ) {
	TGPane *textPane = TGPane::Cast( GetNthChild( STBUTTON_TEXT_PANE ) );
	if ( textPane == NULL ) {
		return;
	}
	TGParagraph *text = TGParagraph::Cast( textPane->GetNthChild( 0 ) );
	if ( text == NULL ) {
		return;
	}
	text->SetFontGroup( g_kFontManager.GetFontGroup( g_kFontManager.GetDefaultFont()->GetFontName(), fontSize ), true );
}

/*
================
STRepairButton::Serialize
================
*/
// FUNCTION: STBC 0x0052d240
bool STRepairButton::Serialize( TGStream *stream ) {
	if ( !STButton::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( subsystemID );
	return true;
}

/*
================
STRepairButton::UnSerialize
================
*/
// FUNCTION: STBC 0x0052d270
bool STRepairButton::UnSerialize( TGStream *stream ) {
	if ( !STButton::UnSerialize( stream ) ) {
		return false;
	}
	subsystemID = stream->ReadID();
	return true;
}
