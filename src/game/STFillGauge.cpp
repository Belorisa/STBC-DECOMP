/*
===============================================================================

	STFillGauge.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "STFillGauge.h"
#include "ShipSubsystem.h"
#include "PowerSubsystem.h"
#include "GraphicsModeInfo.h"
#include "PyEmbed.h"
#include "NiTriShape.h"
#include <math.h>
#include <string.h>

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005233c0 _$E87
// FUNCTION: STBC 0x005233d0 _$E86
// FUNCTION: STBC 0x005233e0 _$E91
// FUNCTION: STBC 0x005233f0 _$E90
// FUNCTION: STBC 0x00523400 _$E111
// FUNCTION: STBC 0x00523410 _$E110
// FUNCTION: STBC 0x00523420 _$E115
// FUNCTION: STBC 0x00523430 _$E114
// FUNCTION: STBC 0x00523440 _$E119
// FUNCTION: STBC 0x00523450 _$E118
// FUNCTION: STBC 0x00523460 _$E123
// FUNCTION: STBC 0x00523470 _$E122
// FUNCTION: STBC 0x00523480 _$E129
// FUNCTION: STBC 0x00523490 _$E128
// FUNCTION: STBC 0x005234a0 _$E140
// FUNCTION: STBC 0x005234b0 _$E139
// FUNCTION: STBC 0x005234c0 _$E154
// FUNCTION: STBC 0x005234d0 _$E153
// FUNCTION: STBC 0x005234e0 _$E159
// FUNCTION: STBC 0x005234f0 _$E158
// FUNCTION: STBC 0x00523500 _$E168
// FUNCTION: STBC 0x00523510 _$E167
// FUNCTION: STBC 0x00523520 _$E172
// FUNCTION: STBC 0x00523530 _$E171
// FUNCTION: STBC 0x00523540 _$E179
// FUNCTION: STBC 0x00523550 _$E178
// FUNCTION: STBC 0x00523560 _$E186
// FUNCTION: STBC 0x00523570 _$E185
// FUNCTION: STBC 0x00523580 _$E196
// FUNCTION: STBC 0x00523590 _$E195
// FUNCTION: STBC 0x005235a0 _$E200
// FUNCTION: STBC 0x005235b0 _$E199
// FUNCTION: STBC 0x005235c0 _$E205
// FUNCTION: STBC 0x005235d0 _$E204
// FUNCTION: STBC 0x005235e0 _$E210
// FUNCTION: STBC 0x005235f0 _$E209
// FUNCTION: STBC 0x00523600 _$E219
// FUNCTION: STBC 0x00523610 _$E218
// FUNCTION: STBC 0x00523620 _$E223
// FUNCTION: STBC 0x00523630 _$E222
// FUNCTION: STBC 0x00523640 _$E230
// FUNCTION: STBC 0x00523650 _$E229
// FUNCTION: STBC 0x00523660 _$E234
// FUNCTION: STBC 0x00523670 _$E233
// FUNCTION: STBC 0x00523680 _$E240
// FUNCTION: STBC 0x00523690 _$E239
// FUNCTION: STBC 0x005236a0 _$E244
// FUNCTION: STBC 0x005236b0 _$E243
// FUNCTION: STBC 0x005236c0 _$E248
// FUNCTION: STBC 0x005236d0 _$E247
// FUNCTION: STBC 0x005236e0 _$E252
// FUNCTION: STBC 0x005236f0 _$E251
// FUNCTION: STBC 0x00523700 _$E256
// FUNCTION: STBC 0x00523710 _$E255
// FUNCTION: STBC 0x00523720 _$E260
// FUNCTION: STBC 0x00523730 _$E259
// FUNCTION: STBC 0x00523740 _$E264
// FUNCTION: STBC 0x00523750 _$E263
// FUNCTION: STBC 0x00523760 _$E268
// FUNCTION: STBC 0x00523770 _$E267
// FUNCTION: STBC 0x00523780 _$E272
// FUNCTION: STBC 0x00523790 _$E271
// FUNCTION: STBC 0x005237a0 _$E276
// FUNCTION: STBC 0x005237b0 _$E275
// FUNCTION: STBC 0x005237c0 _$E281
// FUNCTION: STBC 0x005237d0 _$E280
// FUNCTION: STBC 0x005237e0 _$E286
// FUNCTION: STBC 0x005237f0 _$E285
// FUNCTION: STBC 0x00523800 _$E290
// FUNCTION: STBC 0x00523810 _$E289
// FUNCTION: STBC 0x00523820 _$E295
// FUNCTION: STBC 0x00523830 _$E294
// FUNCTION: STBC 0x00523840 _$E299
// FUNCTION: STBC 0x00523850 _$E298
// FUNCTION: STBC 0x00523860 _$E303
// FUNCTION: STBC 0x00523870 _$E302
// FUNCTION: STBC 0x00523880 _$E307
// FUNCTION: STBC 0x00523890 _$E306
// FUNCTION: STBC 0x005238a0 _$E311
// FUNCTION: STBC 0x005238b0 _$E310
// FUNCTION: STBC 0x005238c0 _$E316
// FUNCTION: STBC 0x005238d0 _$E315
// FUNCTION: STBC 0x005238e0 _$E320
// FUNCTION: STBC 0x005238f0 _$E319
// FUNCTION: STBC 0x00523900 _$E324
// FUNCTION: STBC 0x00523910 _$E323
// FUNCTION: STBC 0x00523920 _$E328
// FUNCTION: STBC 0x00523930 _$E327
// FUNCTION: STBC 0x00523940 _$E334
// FUNCTION: STBC 0x00523950 _$E333
// FUNCTION: STBC 0x00523a20 _$E339
// FUNCTION: STBC 0x00523a30 _$E338
// FUNCTION: STBC 0x00523a70 _$E344
// FUNCTION: STBC 0x00523a80 _$E343
// FUNCTION: STBC 0x00523a90 _$E348
// FUNCTION: STBC 0x00523aa0 _$E347
// FUNCTION: STBC 0x00523ab0 _$E353
// FUNCTION: STBC 0x00523ac0 _$E352
// FUNCTION: STBC 0x00523ad0 _$E357
// FUNCTION: STBC 0x00523ae0 _$E356
// FUNCTION: STBC 0x00523af0 _$E361
// FUNCTION: STBC 0x00523b00 _$E360
// FUNCTION: STBC 0x00523b10 _$E366
// FUNCTION: STBC 0x00523b20 _$E365
// FUNCTION: STBC 0x00523b30 _$E370
// FUNCTION: STBC 0x00523b40 _$E369
// FUNCTION: STBC 0x00523b50 _$E375
// FUNCTION: STBC 0x00523b60 _$E374
// FUNCTION: STBC 0x00523b70 _$E379
// FUNCTION: STBC 0x00523b80 _$E378
// FUNCTION: STBC 0x00523b90 _$E383
// FUNCTION: STBC 0x00523ba0 _$E382
// FUNCTION: STBC 0x00523bb0 _$E388
// FUNCTION: STBC 0x00523bc0 _$E387
// FUNCTION: STBC 0x00523bd0 _$E393
// FUNCTION: STBC 0x00523be0 _$E392
// FUNCTION: STBC 0x00523bf0 _$E397
// FUNCTION: STBC 0x00523c00 _$E396
// FUNCTION: STBC 0x00523c10 _$E401
// FUNCTION: STBC 0x00523c20 _$E400
// FUNCTION: STBC 0x00523c30 _$E406
// FUNCTION: STBC 0x00523c40 _$E405
// FUNCTION: STBC 0x00523c50 _$E410
// FUNCTION: STBC 0x00523c60 _$E409
// FUNCTION: STBC 0x00523c70 _$E414
// FUNCTION: STBC 0x00523c80 _$E413
// FUNCTION: STBC 0x00523c90 _$E418
// FUNCTION: STBC 0x00523ca0 _$E417
// FUNCTION: STBC 0x00523cb0 _$E422
// FUNCTION: STBC 0x00523cc0 _$E421
// FUNCTION: STBC 0x00523cd0 _$E431
// FUNCTION: STBC 0x00523ce0 _$E430
// FUNCTION: STBC 0x00523cf0 _$E436
// FUNCTION: STBC 0x00523d00 _$E435
// FUNCTION: STBC 0x00523d10 _$E440
// FUNCTION: STBC 0x00523d20 _$E439
// FUNCTION: STBC 0x00523d30 _$E445
// FUNCTION: STBC 0x00523d40 _$E444
// FUNCTION: STBC 0x00523d50 _$E450
// FUNCTION: STBC 0x00523d60 _$E449
// FUNCTION: STBC 0x00523d70 _$E520
// FUNCTION: STBC 0x00523d80 _$E519
// FUNCTION: STBC 0x00523d90 _$E525
// FUNCTION: STBC 0x00523da0 _$E524
// FUNCTION: STBC 0x00523db0 _$E529
// FUNCTION: STBC 0x00523dc0 _$E528

// Further static initialisers of the unit.
// FUNCTION: STBC 0x00523a40 _$E598
// FUNCTION: STBC 0x00523a60 _$E597
// Further static initialisers of the unit.

// The functions a saved gauge names by their place; the first place is
// none.
// DATA: STBC 0x008e2e78
GaugeValueFunction STFillGauge::functions[STFILLGAUGE_NUM_FUNCTIONS] = {
	NULL,
	(GaugeValueFunction)&ShipSubsystem::GetCondition,
	(GaugeValueFunction)&ShipSubsystem::GetMaxCondition,
	(GaugeValueFunction)&ShipSubsystem::GetCombinedConditionPercentage,
	(GaugeValueFunction)&ShipSubsystem::GetConditionPercentage,
	(GaugeValueFunction)&ShipSubsystem::IsDisabled,
	(GaugeValueFunction)&PowerSubsystem::GetMainBatteryPower,
	(GaugeValueFunction)&PowerSubsystem::GetMainBatteryLimit,
	(GaugeValueFunction)&PowerSubsystem::GetBackupBatteryPower,
	(GaugeValueFunction)&PowerSubsystem::GetBackupBatteryLimit,
	(GaugeValueFunction)&PowerSubsystem::GetMainConduitCapacity,
	(GaugeValueFunction)&PowerSubsystem::GetMaxMainConduitCapacity
};

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00523340 _$E36
// FUNCTION: STBC 0x00523350 _$E33
// FUNCTION: STBC 0x00523360 _$E35
// FUNCTION: STBC 0x00523370 _$E34
// FUNCTION: STBC 0x00523380 _$E42
// FUNCTION: STBC 0x00523390 _$E39
// FUNCTION: STBC 0x005233a0 _$E41
// FUNCTION: STBC 0x005233b0 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00522020 _$E581
// FUNCTION: STBC 0x00522030 _$E577
// FUNCTION: STBC 0x00522040 _$E580
// FUNCTION: STBC 0x00522050 _$E578
// DATA: STBC 0x00989030
TGEventHandlerTable STFillGauge::classHandlers;

/*
================
STFillGauge::Cast

The object as a fill gauge; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00522070
STFillGauge *STFillGauge::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_ST_FILL_GAUGE ) ) {
		return (STFillGauge *)object;
	}
	return NULL;
}

// The gauge list's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x005220a0 _$E587
// FUNCTION: STBC 0x005220b0 _$E583
// FUNCTION: STBC 0x005220e0 _$E586
// FUNCTION: STBC 0x005220f0 _$E584

// DATA: STBC 0x00988fa0
NiTList<STFillGauge *> STFillGauge::gauges( 2 );

/*
================
STFillGauge::STFillGauge

Builds the fill and the empty icon, both the icon of the group (the LCARS
group of the current resolution without one).
================
*/
// FUNCTION: STBC 0x00522160 ??0STFillGauge@@QAE@HPAD_N@Z
STFillGauge::STFillGauge( int iconNum, char *iconGroupName, bool tileIcons ) {
	Init();
	this->tileIcons = tileIcons;
	char *lcarsGroupName = GraphicsModeInfo::GetCurrentMode()->GetLcarsString();
	if ( iconGroupName == NULL ) {
		iconGroupName = lcarsGroupName;
	}
	AddChild( new TGIcon( iconGroupName, iconNum, &fillColor ), 0.0f, 0.0f, false );
	AddChild( new TGIcon( iconGroupName, iconNum, &emptyColor ), 0.0f, 0.0f, false );
}

/*
================
STFillGauge::STFillGauge

The gauge a stream loads; its icons come from the stream.
================
*/
// FUNCTION: STBC 0x00522380 ??0STFillGauge@@QAE@J@Z
STFillGauge::STFillGauge( long id ) : TGPane( id ) {
	Init();
}

/*
================
STFillGauge::ClearSource

Forgets the object and the functions the value comes from, and takes the
default colours.
================
*/
inline void STFillGauge::ClearSource( void ) {
	pythonModule = NULL;
	pythonValueFunction = NULL;
	pythonMaxFunction = NULL;
	pythonAlternateFunction = NULL;
	valueFunction = NULL;
	maxFunction = NULL;
	alternateFunction = NULL;
	objectID = 0;
	fillColor = NiColorA::WHITE;
	emptyColor = NiColorA::BLACK;
}

/*
================
STFillGauge::Init

The members both constructors set up; the gauge joins the list of gauges.
================
*/
// FUNCTION: STBC 0x00522410
void STFillGauge::Init( void ) {
	ClearSource();
	fillDirection = LEFT_TO_RIGHT;
	tileIcons = false;
	gauges.AddTail( this );
	SetBatchChildPolys( false );
	SetNoFocus();
}

/*
================
STFillGauge::~STFillGauge
================
*/
// FUNCTION: STBC 0x00522510
STFillGauge::~STFillGauge( void ) {
	if ( pythonModule != NULL ) {
		delete[] pythonModule;
		pythonModule = NULL;
	}
	if ( pythonValueFunction != NULL ) {
		delete[] pythonValueFunction;
		pythonValueFunction = NULL;
	}
	if ( pythonMaxFunction != NULL ) {
		delete[] pythonMaxFunction;
		pythonMaxFunction = NULL;
	}
	// BUG: the alternate function's name is never freed.
	gauges.Remove( this );
}

/*
================
STFillGauge::SetPythonMethods

Takes copies of the names; a NULL name is left unset.
================
*/
// FUNCTION: STBC 0x00522630
void STFillGauge::SetPythonMethods( char *module, char *valueFunction, char *maxFunction, char *alternateFunction ) {
	if ( pythonModule != NULL ) {
		delete[] pythonModule;
		pythonModule = NULL;
	}
	if ( pythonValueFunction != NULL ) {
		delete[] pythonValueFunction;
		pythonValueFunction = NULL;
	}
	if ( pythonMaxFunction != NULL ) {
		delete[] pythonMaxFunction;
		pythonMaxFunction = NULL;
	}
	if ( pythonAlternateFunction != NULL ) {
		delete[] pythonAlternateFunction;
		pythonAlternateFunction = NULL;
	}
	if ( module != NULL ) {
		pythonModule = new char[strlen( module ) + 1];
		strcpy( pythonModule, module );
	}
	if ( valueFunction != NULL ) {
		pythonValueFunction = new char[strlen( valueFunction ) + 1];
		strcpy( pythonValueFunction, valueFunction );
	}
	if ( maxFunction != NULL ) {
		pythonMaxFunction = new char[strlen( maxFunction ) + 1];
		strcpy( pythonMaxFunction, maxFunction );
	}
	if ( alternateFunction != NULL ) {
		pythonAlternateFunction = new char[strlen( alternateFunction ) + 1];
		strcpy( pythonAlternateFunction, alternateFunction );
	}
}

/*
================
STFillGauge::SetFillColor
================
*/
// FUNCTION: STBC 0x00522790
void STFillGauge::SetFillColor( NiColorA color ) {
	fillColor = color;
	TGIcon *fill = (TGIcon *)GetNthChild( 0 );
	fill->SetColor( &fillColor );
}

/*
================
STFillGauge::SetEmptyColor
================
*/
// FUNCTION: STBC 0x005227d0
void STFillGauge::SetEmptyColor( NiColorA color ) {
	emptyColor = color;
	TGIcon *empty = (TGIcon *)GetNthChild( 1 );
	empty->SetColor( &emptyColor );
}

/*
================
STFillGauge::SetAlternateColor
================
*/
// FUNCTION: STBC 0x00522810
void STFillGauge::SetAlternateColor( NiColorA color ) {
	alternateColor = color;
}

/*
================
STFillGauge::Layout

When the icons tile, sets their texture coordinates so that the art repeats
along the gauge rather than stretching: the empty icon shows whole copies of
the art, and the fill the part of them its share covers.
================
*/
// FUNCTION: STBC 0x00522840
void STFillGauge::Layout( void ) {
	TGPane::Layout();
	if ( tileIcons == true ) {
		TGIcon *fill = TGIcon::Cast( GetNthChild( 0 ) );
		TGIcon *empty = TGIcon::Cast( GetNthChild( 1 ) );
		if ( fill != NULL && empty != NULL ) {
			TGIconGroup *iconGroup = g_kIconManager.GetIconGroup( fill->GetIconGroupName() );
			if ( iconGroup != NULL ) {
				TGIconPoly *fillPoly = fill->GetIconPoly();
				TGIconPoly *emptyPoly = empty->GetIconPoly();
				NiPoint2 *fillCoords = NULL;
				NiPoint2 *emptyCoords = NULL;
				if ( fillPoly != NULL ) {
					fillCoords = fillPoly->GetTextureCoords();
				}
				if ( emptyPoly != NULL ) {
					emptyCoords = emptyPoly->GetTextureCoords();
				}
				float emptyWidth = empty->GetWidth();
				float repeatU = (float)floor( emptyWidth / iconGroup->GetIconScreenWidth( empty->GetIconNum() ) );
				float emptyHeight = empty->GetHeight();
				float repeatV = (float)floor( emptyHeight / iconGroup->GetIconScreenHeight( empty->GetIconNum() ) );

				switch ( fillDirection ) {
					case LEFT_TO_RIGHT: {
						float share = fill->GetWidth() / empty->GetWidth();
						if ( emptyCoords != NULL ) {
							emptyCoords[3].x = emptyCoords[2].x = repeatU;
						}
						if ( fillCoords != NULL ) {
							float u = share * repeatU;
							fillCoords[2].x = RoundToPixels( u, 0 );
							fillCoords[3].x = RoundToPixels( u, 0 );
						}
						break;
					}
					case RIGHT_TO_LEFT: {
						float share = fill->GetWidth() / empty->GetWidth();
						if ( emptyCoords != NULL ) {
							emptyCoords[1].x = emptyCoords[0].x = -repeatU;
							emptyCoords[3].x = emptyCoords[2].x = 0.0f;
						}
						if ( fillCoords != NULL ) {
							float u = -( share * repeatU );
							fillCoords[0].x = RoundToPixels( u, 0 );
							fillCoords[1].x = RoundToPixels( u, 0 );
							fillCoords[2].x = RoundToPixels( 0.0f, 0 );
							fillCoords[3].x = RoundToPixels( 0.0f, 0 );
						}
						break;
					}
					case BOTTOM_TO_TOP: {
						float share = fill->GetHeight() / empty->GetHeight();
						if ( emptyCoords != NULL ) {
							emptyCoords[0].y = 0.0f;
							emptyCoords[1].y = repeatV;
							emptyCoords[2].y = repeatV;
							emptyCoords[3].y = 0.0f;
						}
						if ( fillCoords != NULL ) {
							float v = 1.0f - share * repeatV;
							fillCoords[0].y = RoundToPixels( v, 1 );
							fillCoords[1].y = RoundToPixels( 1.0f, 1 );
							fillCoords[2].y = RoundToPixels( 1.0f, 1 );
							fillCoords[3].y = RoundToPixels( v, 1 );
						}
						break;
					}
					case TOP_TO_BOTTOM: {
						float share = fill->GetHeight() / empty->GetHeight();
						if ( emptyCoords != NULL ) {
							emptyCoords[2].y = emptyCoords[1].y = repeatV;
						}
						if ( fillCoords != NULL ) {
							float v = share * repeatV;
							fillCoords[1].y = RoundToPixels( v, 1 );
							fillCoords[2].y = RoundToPixels( v, 1 );
						}
						break;
					}
				}

				if ( fillPoly != NULL ) {
					fillPoly->batch->shape->GetShapeData()->IncRevisionID();
				}
				if ( emptyPoly != NULL ) {
					emptyPoly->batch->shape->GetShapeData()->IncRevisionID();
				}
			}
		}
	}
}

/*
================
STFillGauge::RoundToPixels
================
*/
// FUNCTION: STBC 0x00522b30
float STFillGauge::RoundToPixels( float coord, int axis ) {
	float screenWidth = g_kIconManager.GetScreenWidth();
	float screenHeight = g_kIconManager.GetScreenHeight();
	switch ( axis ) {
		case 0: {
			float pixels = (float)(int)( screenWidth * coord + 0.5f );
			return pixels / screenWidth;
		}
		case 1: {
			float pixels = (float)(int)( screenHeight * coord + 0.5f );
			return pixels / screenHeight;
		}
	}
	return 0.0f;
}

/*
================
STFillGauge::UpdateGauge

Reads the value, its maximum and the alternate flag from the Python
functions when there are any, else from the object's functions, then sizes
the fill and the empty icon and colours the fill.
================
*/
// FUNCTION: STBC 0x00522ba0
void STFillGauge::UpdateGauge( void ) {
	if ( IsCompletelyVisible() ) {
		float value = 0.0f;
		float maxValue = 1.0f;
		int alternate = 0;
		TGObject *object = TGObject::GetTGObjectPtr( objectID );
		if ( pythonModule != NULL && pythonValueFunction != NULL ) {
			PyObject *pyObject = Py_None;
			if ( object != NULL ) {
				pyObject = object->GetPythonInstance();
			} else {
				Py_INCREF( Py_None );
			}
			PyEmbed::CallFunction( pythonModule, pythonValueFunction, "f", &value, "(O)", pyObject );
			PyEmbed::CallFunction( pythonModule, pythonMaxFunction, "f", &maxValue, "(O)", pyObject );
			if ( pythonAlternateFunction != NULL ) {
				PyEmbed::CallFunction( pythonModule, pythonAlternateFunction, "i", &alternate, "(O)", pyObject );
			}
			Py_DECREF( pyObject );
		} else if ( object != NULL ) {
			value = ( object->*valueFunction )();
			if ( maxFunction != NULL ) {
				maxValue = ( object->*maxFunction )();
			} else {
				maxValue = 1.0f;
			}
			if ( alternateFunction != NULL ) {
				alternate = ( object->*alternateFunction )() == true;
			}
		}

		TGIcon *fill = (TGIcon *)GetNthChild( 0 );
		TGIcon *empty = (TGIcon *)GetNthChild( 1 );
		float width = GetWidth();
		float height = GetHeight();
		empty->Resize( width, height, false );
		float share = value / ( maxValue != 0.0f ? maxValue : 1.0f );
		float fillWidth = share * width;
		if ( fillDirection == LEFT_TO_RIGHT || fillDirection == RIGHT_TO_LEFT ) {
			fill->Resize( fillWidth, height, false );
			empty->Resize( width - fill->GetWidth(), height, false );
		} else {
			float fillHeight = share * height;
			fill->Resize( width, fillHeight, false );
			empty->Resize( width, height - fill->GetHeight(), false );
		}

		alignment_t fillAlign = ALIGN_UL;
		alignment_t emptyAlign = ALIGN_UR;
		switch ( fillDirection ) {
			case RIGHT_TO_LEFT:
				fillAlign = ALIGN_UR;
				emptyAlign = ALIGN_UL;
				break;
			case BOTTOM_TO_TOP:
				emptyAlign = ALIGN_UR;
				// BUG: falls through, so a top-to-bottom gauge also keeps its fill at the bottom (Layout tiles it from the top)
			case TOP_TO_BOTTOM:
				fillAlign = ALIGN_BR;
				break;
		}
		fill->AlignTo( NULL, fillAlign, ALIGN_UL, false );
		empty->AlignTo( NULL, emptyAlign, ALIGN_UL, false );

		if ( alternate == 1 ) {
			fill->SetColor( &alternateColor );
		} else {
			fill->SetColor( &fillColor );
		}
		Layout();
	}
}

/*
================
STFillGauge::Serialize

The object functions are saved by their place in the table; the Python
names only when there are no object functions.
================
*/
// FUNCTION: STBC 0x00522e20
bool STFillGauge::Serialize( TGStream *stream ) {
	if ( !TGPane::Serialize( stream ) ) {
		return false;
	}
	stream->WriteID( objectID );
	stream->WriteFloat( fillColor.r );
	stream->WriteFloat( fillColor.g );
	stream->WriteFloat( fillColor.b );
	stream->WriteFloat( fillColor.a );
	stream->WriteFloat( emptyColor.r );
	stream->WriteFloat( emptyColor.g );
	stream->WriteFloat( emptyColor.b );
	stream->WriteFloat( emptyColor.a );
	stream->WriteFloat( alternateColor.r );
	stream->WriteFloat( alternateColor.g );
	stream->WriteFloat( alternateColor.b );
	stream->WriteFloat( alternateColor.a );
	if ( valueFunction == NULL && maxFunction == NULL && alternateFunction == NULL ) {
		stream->WriteBool( true );
		if ( pythonModule != NULL ) {
			stream->WriteBool( true );
			stream->WriteAllocatedString( pythonModule );
		} else {
			stream->WriteBool( false );
		}
		if ( pythonValueFunction != NULL ) {
			stream->WriteBool( true );
			stream->WriteAllocatedString( pythonValueFunction );
		} else {
			stream->WriteBool( false );
		}
		if ( pythonMaxFunction != NULL ) {
			stream->WriteBool( true );
			stream->WriteAllocatedString( pythonMaxFunction );
		} else {
			stream->WriteBool( false );
		}
		if ( pythonAlternateFunction != NULL ) {
			stream->WriteBool( true );
			stream->WriteAllocatedString( pythonAlternateFunction );
		} else {
			stream->WriteBool( false );
		}
	} else {
		stream->WriteBool( false );
		if ( valueFunction != NULL ) {
			stream->WriteBool( true );
			stream->WriteID( GetFunctionIndex( valueFunction ) );
		} else {
			stream->WriteBool( false );
		}
		if ( maxFunction != NULL ) {
			stream->WriteBool( true );
			stream->WriteID( GetFunctionIndex( maxFunction ) );
		} else {
			stream->WriteBool( false );
		}
		if ( alternateFunction != NULL ) {
			stream->WriteBool( true );
			stream->WriteID( GetFunctionIndex( alternateFunction ) );
		} else {
			stream->WriteBool( false );
		}
	}
	stream->WriteInt( fillDirection );
	stream->WriteBool( tileIcons );
	return true;
}

/*
================
STFillGauge::UnSerialize

The object functions come back as their places; PostFixUp turns them into
functions.
================
*/
// FUNCTION: STBC 0x00523070
bool STFillGauge::UnSerialize( TGStream *stream ) {
	ClearSource();
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	savedValueFunction = 0;
	savedMaxFunction = 0;
	savedAlternateFunction = 0;
	objectID = stream->ReadID();
	fillColor.r = stream->ReadFloat();
	fillColor.g = stream->ReadFloat();
	fillColor.b = stream->ReadFloat();
	fillColor.a = stream->ReadFloat();
	emptyColor.r = stream->ReadFloat();
	emptyColor.g = stream->ReadFloat();
	emptyColor.b = stream->ReadFloat();
	emptyColor.a = stream->ReadFloat();
	alternateColor.r = stream->ReadFloat();
	alternateColor.g = stream->ReadFloat();
	alternateColor.b = stream->ReadFloat();
	alternateColor.a = stream->ReadFloat();
	if ( !stream->ReadBool() ) {
		if ( stream->ReadBool() == true ) {
			savedValueFunction = stream->ReadID();
		} else {
			valueFunction = NULL;
		}
		if ( stream->ReadBool() == true ) {
			savedMaxFunction = stream->ReadID();
		} else {
			maxFunction = NULL;
		}
		if ( stream->ReadBool() == true ) {
			savedAlternateFunction = stream->ReadID();
		} else {
			alternateFunction = NULL;
		}
	} else {
		if ( stream->ReadBool() == true ) {
			pythonModule = stream->ReadAllocatedString( -1 );
		} else {
			pythonModule = NULL;
		}
		if ( stream->ReadBool() == true ) {
			pythonValueFunction = stream->ReadAllocatedString( -1 );
		} else {
			pythonValueFunction = NULL;
		}
		if ( stream->ReadBool() == true ) {
			pythonMaxFunction = stream->ReadAllocatedString( -1 );
		} else {
			pythonMaxFunction = NULL;
		}
		if ( stream->ReadBool() == true ) {
			pythonAlternateFunction = stream->ReadAllocatedString( -1 );
		} else {
			pythonAlternateFunction = NULL;
		}
	}
	fillDirection = stream->ReadInt();
	tileIcons = stream->ReadBool();
	return true;
}

/*
================
STFillGauge::PostFixUp
================
*/
// FUNCTION: STBC 0x005232a0
void STFillGauge::PostFixUp( void ) {
	TGUIObject::PostFixUp();
	valueFunction = GetValueFunction( savedValueFunction );
	maxFunction = GetValueFunction( savedMaxFunction );
	alternateFunction = GetFlagFunction( savedAlternateFunction );
}

/*
================
STFillGauge::GetFunctionIndex

The function's place in the table; 0 when it is not there.
================
*/
// FUNCTION: STBC 0x005232e0 ?GetFunctionIndex@STFillGauge@@IAEHP8TGObject@@AEMXZ@Z
int STFillGauge::GetFunctionIndex( GaugeValueFunction function ) {
	for ( int i = 0; i < STFILLGAUGE_NUM_FUNCTIONS; i++ ) {
		if ( functions[i] == function ) {
			return i;
		}
	}
	return 0;
}

/*
================
STFillGauge::GetFunctionIndex
================
*/
// FUNCTION: STBC 0x00523300 ?GetFunctionIndex@STFillGauge@@IAEHP8TGObject@@AE_NXZ@Z
int STFillGauge::GetFunctionIndex( GaugeFlagFunction function ) {
	for ( int i = 0; i < STFILLGAUGE_NUM_FUNCTIONS; i++ ) {
		if ( functions[i] == (GaugeValueFunction)function ) {
			return i;
		}
	}
	return 0;
}

/*
================
STFillGauge::GetValueFunction
================
*/
// FUNCTION: STBC 0x00523320
GaugeValueFunction STFillGauge::GetValueFunction( int index ) {
	return functions[index];
}

/*
================
STFillGauge::GetFlagFunction
================
*/
// FUNCTION: STBC 0x00523330
GaugeFlagFunction STFillGauge::GetFlagFunction( int index ) {
	return (GaugeFlagFunction)functions[index];
}
