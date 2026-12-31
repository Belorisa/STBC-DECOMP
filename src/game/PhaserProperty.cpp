/*
===============================================================================

	PhaserProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>
#include <string.h>

#include "PhaserProperty.h"
#include "NiNode.h"
#include "DisplayModelExtraData.h"
#include "ModelPropertyViewer.h"
#include "NiVertexColorProperty.h"
#include "NiAlphaProperty.h"
#include "NiLines.h"
#include "NiLinesData.h"
#include "NiMatrix3.h"
#include <math.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00688330 _$E36
// FUNCTION: STBC 0x00688340 _$E33
// FUNCTION: STBC 0x00688350 _$E35
// FUNCTION: STBC 0x00688360 _$E34
// FUNCTION: STBC 0x00688370 _$E42
// FUNCTION: STBC 0x00688380 _$E39
// FUNCTION: STBC 0x00688390 _$E41
// FUNCTION: STBC 0x006883a0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006883b0 _$E87
// FUNCTION: STBC 0x006883c0 _$E86
// FUNCTION: STBC 0x006883d0 _$E91
// FUNCTION: STBC 0x006883e0 _$E90
// FUNCTION: STBC 0x006883f0 _$E111
// FUNCTION: STBC 0x00688400 _$E110
// FUNCTION: STBC 0x00688410 _$E115
// FUNCTION: STBC 0x00688420 _$E114
// FUNCTION: STBC 0x00688430 _$E119
// FUNCTION: STBC 0x00688440 _$E118
// FUNCTION: STBC 0x00688450 _$E123
// FUNCTION: STBC 0x00688460 _$E122
// FUNCTION: STBC 0x00688470 _$E129
// FUNCTION: STBC 0x00688480 _$E128
// FUNCTION: STBC 0x00688490 _$E140
// FUNCTION: STBC 0x006884a0 _$E139
// FUNCTION: STBC 0x006884b0 _$E154
// FUNCTION: STBC 0x006884c0 _$E153
// FUNCTION: STBC 0x006884d0 _$E159
// FUNCTION: STBC 0x006884e0 _$E158
// FUNCTION: STBC 0x006884f0 _$E168
// FUNCTION: STBC 0x00688500 _$E167
// FUNCTION: STBC 0x00688510 _$E172
// FUNCTION: STBC 0x00688520 _$E171
// FUNCTION: STBC 0x00688530 _$E179
// FUNCTION: STBC 0x00688540 _$E178
// FUNCTION: STBC 0x00688550 _$E186
// FUNCTION: STBC 0x00688560 _$E185
// FUNCTION: STBC 0x00688570 _$E196
// FUNCTION: STBC 0x00688580 _$E195
// FUNCTION: STBC 0x00688590 _$E200
// FUNCTION: STBC 0x006885a0 _$E199
// FUNCTION: STBC 0x006885b0 _$E205
// FUNCTION: STBC 0x006885c0 _$E204
// FUNCTION: STBC 0x006885d0 _$E210
// FUNCTION: STBC 0x006885e0 _$E209
// FUNCTION: STBC 0x006885f0 _$E219
// FUNCTION: STBC 0x00688600 _$E218
// FUNCTION: STBC 0x00688610 _$E223
// FUNCTION: STBC 0x00688620 _$E222
// FUNCTION: STBC 0x00688630 _$E230
// FUNCTION: STBC 0x00688640 _$E229
// FUNCTION: STBC 0x00688650 _$E234
// FUNCTION: STBC 0x00688660 _$E233
// FUNCTION: STBC 0x00688670 _$E240
// FUNCTION: STBC 0x00688680 _$E239
// FUNCTION: STBC 0x00688690 _$E244
// FUNCTION: STBC 0x006886a0 _$E243
// FUNCTION: STBC 0x006886b0 _$E248
// FUNCTION: STBC 0x006886c0 _$E247
// FUNCTION: STBC 0x006886d0 _$E252
// FUNCTION: STBC 0x006886e0 _$E251
// FUNCTION: STBC 0x006886f0 _$E256
// FUNCTION: STBC 0x00688700 _$E255
// FUNCTION: STBC 0x00688710 _$E260
// FUNCTION: STBC 0x00688720 _$E259
// FUNCTION: STBC 0x00688730 _$E264
// FUNCTION: STBC 0x00688740 _$E263
// FUNCTION: STBC 0x00688750 _$E268
// FUNCTION: STBC 0x00688760 _$E267
// FUNCTION: STBC 0x00688770 _$E272
// FUNCTION: STBC 0x00688780 _$E271
// FUNCTION: STBC 0x00688790 _$E276
// FUNCTION: STBC 0x006887a0 _$E275
// FUNCTION: STBC 0x006887b0 _$E281
// FUNCTION: STBC 0x006887c0 _$E280
// FUNCTION: STBC 0x006887d0 _$E286
// FUNCTION: STBC 0x006887e0 _$E285
// FUNCTION: STBC 0x006887f0 _$E290
// FUNCTION: STBC 0x00688800 _$E289
// FUNCTION: STBC 0x00688810 _$E295
// FUNCTION: STBC 0x00688820 _$E294
// FUNCTION: STBC 0x00688830 _$E299
// FUNCTION: STBC 0x00688840 _$E298
// FUNCTION: STBC 0x00688850 _$E303
// FUNCTION: STBC 0x00688860 _$E302
// FUNCTION: STBC 0x00688870 _$E307
// FUNCTION: STBC 0x00688880 _$E306
// FUNCTION: STBC 0x00688890 _$E311
// FUNCTION: STBC 0x006888a0 _$E310
// FUNCTION: STBC 0x006888b0 _$E316
// FUNCTION: STBC 0x006888c0 _$E315
// FUNCTION: STBC 0x006888d0 _$E320
// FUNCTION: STBC 0x006888e0 _$E319
// FUNCTION: STBC 0x006888f0 _$E324
// FUNCTION: STBC 0x00688900 _$E323
// FUNCTION: STBC 0x00688910 _$E328
// FUNCTION: STBC 0x00688920 _$E327
// FUNCTION: STBC 0x00688930 _$E334
// FUNCTION: STBC 0x00688940 _$E333
// FUNCTION: STBC 0x00688950 _$E339
// FUNCTION: STBC 0x00688960 _$E338
// FUNCTION: STBC 0x00688970 _$E344
// FUNCTION: STBC 0x00688980 _$E343
// FUNCTION: STBC 0x006889c0 _$E348
// FUNCTION: STBC 0x006889d0 _$E347
// FUNCTION: STBC 0x006889e0 _$E353
// FUNCTION: STBC 0x006889f0 _$E352
// FUNCTION: STBC 0x00688a00 _$E357
// FUNCTION: STBC 0x00688a10 _$E356
// FUNCTION: STBC 0x00688a20 _$E361
// FUNCTION: STBC 0x00688a30 _$E360
// FUNCTION: STBC 0x00688a40 _$E366
// FUNCTION: STBC 0x00688a50 _$E365
// FUNCTION: STBC 0x00688a60 _$E370
// FUNCTION: STBC 0x00688a70 _$E369
// FUNCTION: STBC 0x00688a80 _$E375
// FUNCTION: STBC 0x00688a90 _$E374
// FUNCTION: STBC 0x00688aa0 _$E379
// FUNCTION: STBC 0x00688ab0 _$E378
// FUNCTION: STBC 0x00688ac0 _$E383
// FUNCTION: STBC 0x00688ad0 _$E382
// FUNCTION: STBC 0x00688ae0 _$E388
// FUNCTION: STBC 0x00688af0 _$E387
// FUNCTION: STBC 0x00688b00 _$E393
// FUNCTION: STBC 0x00688b10 _$E392
// FUNCTION: STBC 0x00688b20 _$E397
// FUNCTION: STBC 0x00688b30 _$E396
// FUNCTION: STBC 0x00688b40 _$E401
// FUNCTION: STBC 0x00688b50 _$E400
// FUNCTION: STBC 0x00688b60 _$E406
// FUNCTION: STBC 0x00688b70 _$E405
// FUNCTION: STBC 0x00688b80 _$E410
// FUNCTION: STBC 0x00688b90 _$E409
// FUNCTION: STBC 0x00688ba0 _$E414
// FUNCTION: STBC 0x00688bb0 _$E413
// FUNCTION: STBC 0x00688bc0 _$E418
// FUNCTION: STBC 0x00688bd0 _$E417
// FUNCTION: STBC 0x00688be0 _$E422
// FUNCTION: STBC 0x00688bf0 _$E421
// FUNCTION: STBC 0x00688c00 _$E431
// FUNCTION: STBC 0x00688c10 _$E430
// FUNCTION: STBC 0x00688c20 _$E436
// FUNCTION: STBC 0x00688c30 _$E435
// FUNCTION: STBC 0x00688c40 _$E440
// FUNCTION: STBC 0x00688c50 _$E439
// FUNCTION: STBC 0x00688c60 _$E445
// FUNCTION: STBC 0x00688c70 _$E444
// FUNCTION: STBC 0x00688c80 _$E450
// FUNCTION: STBC 0x00688c90 _$E449
// FUNCTION: STBC 0x00688ca0 _$E520
// FUNCTION: STBC 0x00688cb0 _$E519
// FUNCTION: STBC 0x00688cc0 _$E525
// FUNCTION: STBC 0x00688cd0 _$E524
// FUNCTION: STBC 0x00688ce0 _$E529
// FUNCTION: STBC 0x00688cf0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00688990 _$E554
// FUNCTION: STBC 0x006889b0 _$E553

// The default firing arcs are fractions of a half turn.
static const float PI = 3.1415927f;

// DATA: STBC 0x0089510c
const int PhaserProperty::STREAM_END = 45;

/*
================
PhaserProperty::Cast

The property as a PhaserProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00685800 ?Cast@PhaserProperty@@SAPAV1@PAVTGModelProperty@@@Z
PhaserProperty *PhaserProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_PHASER_PROPERTY ) ) {
		return (PhaserProperty *)property;
	}
	return NULL;
}

/*
================
PhaserProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00685830
PhaserProperty *PhaserProperty::Create( char *name ) {
	PhaserProperty *property = new PhaserProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
PhaserProperty::PhaserProperty
================
*/
// FUNCTION: STBC 0x00685890
PhaserProperty::PhaserProperty( long id ) : EnergyWeaponProperty( id ) {
	arcWidthAngleMin = PI * -0.625f;
	arcWidthAngleMax = PI * 0.625f;
	arcHeightAngleMin = PI * -0.03125f;
	arcHeightAngleMax = PI * 0.75f;
	width = 1.8f;
	length = 1.4f;
	phaserWidth = 0.3f;
	phaserTextureStart = 0;
	phaserTextureEnd = 0;
	orientationForward = NiPoint3::UNIT_Y;
	orientationRight = NiPoint3::UNIT_X;
	orientationUp = NiPoint3::UNIT_Z;
	debugNode = NULL;
	SetDamageRadiusFactor( 0.25f );
	outerShellColor = NiColorA( 1.0f, 44.0f / 255.0f, 2.0f / 255.0f, 1.0f );
	innerShellColor = NiColorA( 1.0f, 44.0f / 255.0f, 2.0f / 255.0f, 1.0f );
	outerCoreColor = NiColorA( 253.0f / 255.0f, 213.0f / 255.0f, 163.0f / 255.0f, 1.0f );
	innerCoreColor = NiColorA( 253.0f / 255.0f, 230.0f / 255.0f, 220.0f / 255.0f, 1.0f );
	numSides = 6;
	mainRadius = 0.15f;
	taperRadius = 0.01f;
	coreScale = 0.5f;
	taperRatio = 0.25f;
	taperMinLength = 5.0f;
	taperMaxLength = 30.0f;
	lengthTextureTilePerUnit = 0.5f;
	perimeterTile = 1.0f;
	textureSpeed = 2.5f;
	textureName = NULL;
	SetTextureName( "data/phaser.tga" );
}

/*
================
PhaserProperty::~PhaserProperty
================
*/
// FUNCTION: STBC 0x00685ce0
PhaserProperty::~PhaserProperty( void ) {
	if ( debugNode != NULL ) {
		debugNode->GetParent()->DetachChild( debugNode );
		debugNode = NULL;
	}
	delete textureName;
}

/*
================
PhaserProperty::SetTextureName

Keeps a copy of the name of the beam's texture.
================
*/
// FUNCTION: STBC 0x00685d90 ?SetTextureName@PhaserProperty@@QAEXPAD@Z
void PhaserProperty::SetTextureName( char *name ) {
	if ( textureName != NULL ) {
		delete [] textureName;
		textureName = NULL;
	}
	if ( name != NULL ) {
		textureName = new char[strlen( name ) + 1];
		strcpy( textureName, name );
	}
}

/*
================
PhaserProperty::WriteInit
================
*/
// FUNCTION: STBC 0x00685e00
void PhaserProperty::WriteInit( TGStream *stream, char *variableName ) {
	EnergyWeaponProperty::WriteInit( stream, variableName );

	char *line = new char[2048];
	sprintf( line, "%sForward = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sForward.SetXYZ(%f, %f, %f)\n", variableName, orientationForward.x, orientationForward.y, orientationForward.z );
	stream->WriteCLine( line );
	sprintf( line, "%sUp = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sUp.SetXYZ(%f, %f, %f)\n", variableName, orientationUp.x, orientationUp.y, orientationUp.z );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetOrientation(%sForward, %sUp)\n", variableName, variableName, variableName );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetWidth(%f)\n", variableName, GetWidth() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetLength(%f)\n", variableName, GetLength() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetArcWidthAngles(%f, %f)\n", variableName, GetArcWidthAngleMin(), GetArcWidthAngleMax() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetArcHeightAngles(%f, %f)\n", variableName, GetArcHeightAngleMin(), GetArcHeightAngleMax() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPhaserTextureStart(%d)\n", variableName, GetPhaserTextureStart() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPhaserTextureEnd(%d)\n", variableName, GetPhaserTextureEnd() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPhaserWidth(%f)\n", variableName, GetPhaserWidth() );
	stream->WriteCLine( line );
	sprintf( line, "kColor = App.TGColorA()\n" );
	stream->WriteCLine( line );
	sprintf( line, "kColor.SetRGBA(%f, %f, %f, %f)\n", outerShellColor.r, outerShellColor.g, outerShellColor.b, outerShellColor.a );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetOuterShellColor(kColor)\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "kColor.SetRGBA(%f, %f, %f, %f)\n", innerShellColor.r, innerShellColor.g, innerShellColor.b, innerShellColor.a );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetInnerShellColor(kColor)\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "kColor.SetRGBA(%f, %f, %f, %f)\n", outerCoreColor.r, outerCoreColor.g, outerCoreColor.b, outerCoreColor.a );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetOuterCoreColor(kColor)\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "kColor.SetRGBA(%f, %f, %f, %f)\n", innerCoreColor.r, innerCoreColor.g, innerCoreColor.b, innerCoreColor.a );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetInnerCoreColor(kColor)\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetNumSides(%d)\n", variableName, GetNumSides() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMainRadius(%f)\n", variableName, GetMainRadius() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTaperRadius(%f)\n", variableName, GetTaperRadius() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetCoreScale(%f)\n", variableName, GetCoreScale() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTaperRatio(%f)\n", variableName, GetTaperRatio() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTaperMinLength(%f)\n", variableName, GetTaperMinLength() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTaperMaxLength(%f)\n", variableName, GetTaperMaxLength() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetLengthTextureTilePerUnit(%f)\n", variableName, GetLengthTextureTilePerUnit() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPerimeterTile(%f)\n", variableName, GetPerimeterTile() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTextureSpeed(%f)\n", variableName, GetTextureSpeed() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTextureName(\"%s\")\n", variableName, GetTextureName() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
PhaserProperty::ShowDisplayModel

Shows the bank's display model under the viewer's root node, building it the
first time, or hides it.
================
*/
// FUNCTION: STBC 0x00686360
void PhaserProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	if ( !show ) {
		if ( debugNode != NULL ) {
			debugNode->SetAppCulled( true );
		}
		return;
	}
	if ( debugNode == NULL ) {
		debugNode = new NiNode;
		debugNode->PrependExtraData( new DisplayModelExtraData );
		viewer->GetRootNode()->AttachChild( debugNode, false );
	}
	debugNode->SetAppCulled( false );
	if ( debugNode->GetParent() != parent ) {
		debugNode->IncRefCount();
		debugNode->GetParent()->DetachChild( debugNode );
		viewer->GetRootNode()->AttachChild( debugNode, false );
		debugNode->DecRefCount();
	}
	UpdateDisplayModel( viewer->GetRootNode() );
}

/*
================
PhaserProperty::Copy
================
*/
// FUNCTION: STBC 0x00686500
bool PhaserProperty::Copy( TGModelProperty *property ) {
	PhaserProperty *phaser = Cast( property );
	bool copied = EnergyWeaponProperty::Copy( property );
	if ( copied == true ) {
		SetLength( phaser->GetLength() );
		SetWidth( phaser->GetWidth() );
		NiPoint3 forward;
		NiPoint3 up;
		// An inline level is proven around the two axis copies: retail calls operator= (cost 57, 0x68654F and 0x68655F)
		// and then expands SetOrientation (76); the top-level budget never rises (GetOrientation, name and extent invented).
		phaser->GetOrientation( forward, up );
		SetOrientation( forward, up );
		float min;
		float max;
		phaser->GetArcHeightAngles( &min, &max );
		SetArcHeightAngles( min, max );
		phaser->GetArcWidthAngles( &min, &max );
		SetArcWidthAngles( min, max );
		SetPhaserTextureStart( phaser->GetPhaserTextureStart() );
		SetPhaserTextureEnd( phaser->GetPhaserTextureEnd() );
		SetPhaserWidth( phaser->GetPhaserWidth() );
		SetOuterShellColor( phaser->GetOuterShellColor() );
		SetInnerShellColor( phaser->GetInnerShellColor() );
		SetOuterCoreColor( phaser->GetOuterCoreColor() );
		SetInnerCoreColor( phaser->GetInnerCoreColor() );
		SetNumSides( phaser->GetNumSides() );
		SetMainRadius( phaser->GetMainRadius() );
		SetTaperRadius( phaser->GetTaperRadius() );
		SetCoreScale( phaser->GetCoreScale() );
		SetTaperRatio( phaser->GetTaperRatio() );
		SetTaperMinLength( phaser->GetTaperMinLength() );
		SetTaperMaxLength( phaser->GetTaperMaxLength() );
		SetLengthTextureTilePerUnit( phaser->GetLengthTextureTilePerUnit() );
		SetPerimeterTile( phaser->GetPerimeterTile() );
		SetTextureSpeed( phaser->GetTextureSpeed() );
		SetTextureName( phaser->GetTextureName() );
	}
	return copied;
}

/*
================
PhaserProperty::UpdateDisplayModel

Builds the display model the first time, an unlit, opaque set of three
pieces: one from CreateAxisLines for the radius and two sized to a third of
the root node's bound (CreateArcLines, CreateSectionLines); later calls update
them. Recomputes the right axis first.
================
*/
// FUNCTION: STBC 0x006866f0
void PhaserProperty::UpdateDisplayModel( NiNode *root ) {
	float size = root->GetWorldBound().GetRadius() * 0.33f;
	orientationRight = orientationForward.Cross( orientationUp );
	if ( debugNode->GetChildCount() == 0 ) {
		NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
		debugNode->AttachProperty( vertexColor );

		NiAlphaProperty *alpha = new NiAlphaProperty;
		alpha->SetAlphaBlending( false );
		debugNode->AttachProperty( alpha );

		debugNode->AttachChild( CreateAxisLines( GetRadius() ), false );
		debugNode->AttachChild( CreateArcLines( size ), false );
		debugNode->AttachChild( CreateSectionLines( size ), false );
		debugNode->Update( 0.0f );
		debugNode->UpdateProperties();
	} else {
		UpdateAxisLines( GetRadius() );
		UpdateArcLines( size );
		UpdateSectionLines( size );
		debugNode->Update( 0.0f );
	}
}

/*
================
PhaserProperty::CreateAxisLines

The display geometry: three lines from the position along the forward, up and
right axes, in red, green and blue. The forward axis is as long as the length,
the up axis as the radius and the right axis as the width.
================
*/
// FUNCTION: STBC 0x00686960
// RULE-EXCEPTION: R35, the flag loop and the radius clamp are written without braces: each braced statement adds
// two tuples of inline cost, and with any of the four the budget (2 * own cost) leaves enough to expand the blue
// colour's NiColorA constructor, which retail calls (0x46C280); c2trace: own cost 629 flips it, 631 doesn't
NiAVObject *PhaserProperty::CreateAxisLines( float radius ) {
	NiPoint3 *vertices = new NiPoint3[6];
	NiPoint3 upAxis = radius * orientationUp;
	NiPoint3 rightAxis = width * orientationRight;
	NiPoint3 forwardAxis = length * orientationForward;
	vertices[0] = position;
	vertices[1] = position + forwardAxis;
	vertices[2] = position;
	vertices[3] = position + upAxis;
	vertices[4] = position;
	vertices[5] = position + rightAxis;

	NiColorA *colors = new NiColorA[6];
	colors[0] = NiColorA( 1.0f, 0.0f, 0.0f, 1.0f );
	colors[1] = colors[0];
	colors[2] = NiColorA( 0.0f, 1.0f, 0.0f, 1.0f );
	colors[3] = colors[2];
	colors[4] = NiColorA( 0.0f, 0.0f, 1.0f, 1.0f );
	colors[5] = colors[4];

	unsigned char *flags = new unsigned char[6];
	for ( int i = 0; i < 6; i++ )
		if ( i % 2 == 0 )
			flags[i] = true;
		else
			flags[i] = false;

	NiLines *lines = new NiLines( 6, vertices, colors, NULL, flags );
	NiBound &bound = lines->GetLinesData()->GetBound();
	float extent = ( GetLength() > GetWidth() ) ? GetLength() : GetWidth();
	if ( radius > extent )
		extent = radius;
	bound.radius = extent;
	bound.needUpdate = true;
	return lines;
}

/*
================
PhaserProperty::UpdateAxisLines

Moves the three lines of CreateAxisLines to the properties' present values.
================
*/
// FUNCTION: STBC 0x00686c80
void PhaserProperty::UpdateAxisLines( float radius ) {
	NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 0 );
	if ( lines == NULL ) {
		return;
	}
	NiPoint3 *vertices = lines->GetLinesData()->GetVertices();
	NiPoint3 upAxis = radius * orientationUp;
	NiPoint3 rightAxis = width * orientationRight;
	NiPoint3 forwardAxis = length * orientationForward;
	vertices[0] = position;
	vertices[1] = position + forwardAxis;
	vertices[2] = position;
	vertices[3] = position + upAxis;
	vertices[4] = position;
	vertices[5] = position + rightAxis;
	NiBound &bound = lines->GetLinesData()->GetBound();
	float extent = ( width < length ) ? length : width;
	if ( radius > extent ) {
		extent = radius;
	}
	bound.radius = extent;
	bound.needUpdate = true;
	lines->GetLinesData()->IncRevisionID();
}

/*
================
PhaserProperty::CreateArcLines

The display geometry of the firing arc: lines from the position to the four
corners of the arc, a size away along the forward axis, and the corners joined.
================
*/
// FUNCTION: STBC 0x00686f00
// RULE-EXCEPTION: R35, the parity loop is braceless, as in PhaserProperty::CreateAxisLines: braced, its three
// bodies add tuples of inline cost, and the budget (2 * own cost) then expands NiColorA's constructor in the
// vector new, which retail calls (0x46C280) in Pulse and Tractor; c2trace: share 56 inlines, 55 keeps it out.
// Flags 8-11 are a constant loop the compiler folds into one dword store of 0x01010101 at [flags + 8]; an
// inline memset takes the address into a register first.
NiAVObject *PhaserProperty::CreateArcLines( float size ) {
	NiPoint3 origin = position;
	NiMatrix3 widthMin;
	NiMatrix3 widthMax;
	NiMatrix3 heightMin;
	NiMatrix3 heightMax;
	widthMin.MakeRotation( arcWidthAngleMin, orientationUp );
	widthMax.MakeRotation( arcWidthAngleMax, orientationUp );
	heightMin.MakeRotation( arcHeightAngleMin, orientationRight );
	heightMax.MakeRotation( arcHeightAngleMax, orientationRight );
	NiPoint3 reach = size * orientationForward;
	NiPoint3 minMin = reach * widthMin * heightMin + origin;
	NiPoint3 minMax = reach * widthMin * heightMax + origin;
	NiPoint3 maxMax = reach * widthMax * heightMax + origin;
	NiPoint3 maxMin = reach * widthMax * heightMin + origin;

	NiPoint3 *vertices = new NiPoint3[13];
	vertices[0] = origin;
	vertices[1] = minMin;
	vertices[2] = origin;
	vertices[3] = minMax;
	vertices[4] = origin;
	vertices[5] = maxMin;
	vertices[6] = origin;
	vertices[7] = maxMax;
	vertices[8] = minMin;
	vertices[9] = maxMin;
	vertices[10] = maxMax;
	vertices[11] = minMax;
	vertices[12] = minMin;

	unsigned char *flags = new unsigned char[13];
	int i;
	for ( i = 0; i < 8; i++ )
		if ( i % 2 == 0 )
			flags[i] = true;
		else
			flags[i] = false;
	for ( i = 8; i < 12; i++ ) {
		flags[i] = true;
	}
	flags[12] = false;

	NiColorA *colors = new NiColorA[13];
	for ( i = 0; i < 13; i++ ) {
		colors[i] = NiColorA::WHITE;
	}

	NiLines *lines = new NiLines( 13, vertices, colors, NULL, flags );
	NiBound &bound = lines->GetLinesData()->GetBound();
	bound.radius = size;
	bound.needUpdate = true;
	return lines;
}

/*
================
PhaserProperty::UpdateArcLines

Moves the lines of CreateArcLines to the properties' present values.
================
*/
// FUNCTION: STBC 0x00687350
// RULE-EXCEPTION: R35, the early return is written without braces: a braced body adds two tuples of inline cost,
// and with them the budget (2 * own cost) leaves enough to expand IncRevisionID, which retail calls (0x4D9050);
// c2trace: own cost 589 keeps it out of line (budget 38 < 41)
void PhaserProperty::UpdateArcLines( float size ) {
	NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 1 );
	if ( !lines )
		return;
	NiPoint3 *vertices = lines->GetLinesData()->GetVertices();
	NiPoint3 origin = GetPosition();
	NiMatrix3 widthMin;
	NiMatrix3 widthMax;
	NiMatrix3 heightMin;
	NiMatrix3 heightMax;
	widthMin.MakeRotation( arcWidthAngleMin, orientationUp );
	widthMax.MakeRotation( arcWidthAngleMax, orientationUp );
	heightMin.MakeRotation( arcHeightAngleMin, orientationRight );
	heightMax.MakeRotation( arcHeightAngleMax, orientationRight );
	NiPoint3 reach = size * orientationForward;
	NiPoint3 minMin = reach * widthMin * heightMin + origin;
	NiPoint3 minMax = reach * widthMin * heightMax + origin;
	NiPoint3 maxMax = reach * widthMax * heightMax + origin;
	NiPoint3 maxMin = reach * widthMax * heightMin + origin;
	vertices[0] = origin;
	vertices[1] = minMin;
	vertices[2] = origin;
	vertices[3] = minMax;
	vertices[4] = origin;
	vertices[5] = maxMin;
	vertices[6] = origin;
	vertices[7] = maxMax;
	vertices[8] = minMin;
	vertices[9] = maxMin;
	vertices[10] = maxMax;
	vertices[11] = minMax;
	vertices[12] = minMin;
	NiBound &bound = lines->GetModelBound();
	bound.radius = size;
	bound.needUpdate = true;
	lines->GetLinesData()->IncRevisionID();
}

/*
================
PhaserProperty::CreateSectionLines

The display geometry of the beam's section: an ellipse around the position,
one degree of arc per two points, with the width along the right axis and the
length along the forward axis.
================
*/
// FUNCTION: STBC 0x00687730
NiAVObject *PhaserProperty::CreateSectionLines( float size ) {
	NiPoint3 *vertices = new NiPoint3[180];
	// BUG: redundant: the up axis is built and never used
	NiPoint3 upAxis = size * orientationUp;
	NiPoint3 rightAxis = GetWidth() * orientationRight;
	NiPoint3 forwardAxis = GetLength() * orientationForward;
	vertices[0] = position + rightAxis;
	int i;
	for ( i = 1; i < 180; i++ ) {
		float angle = ( ( i - 1 ) * ( 1.0f / 180.0f ) ) * PI;
		angle = angle + angle;
		float sine;
		float cosine;
		NiSinCos( angle, sine, cosine );
		vertices[i] = ( rightAxis * cosine + position ) + forwardAxis * sine;
	}

	NiColorA *colors = new NiColorA[180];
	for ( i = 0; i < 180; i++ ) {
		colors[i] = NiColorA::WHITE;
	}

	unsigned char *flags = new unsigned char[180];
	for ( i = 0; i < 180; i++ ) {
		flags[i] = true;
	}

	NiLines *lines = new NiLines( 180, vertices, colors, NULL, flags );
	NiBound &bound = lines->GetLinesData()->GetBound();
	float extent = ( GetLength() > GetWidth() ) ? GetLength() : GetWidth();
	if ( size > extent ) {
		extent = size;
	}
	bound.radius = extent;
	bound.needUpdate = true;
	return lines;
}

/*
================
PhaserProperty::UpdateSectionLines

Moves the points of CreateSectionLines to the properties' present values.
================
*/
// FUNCTION: STBC 0x00687a60
void PhaserProperty::UpdateSectionLines( float size ) {
	NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 2 );
	if ( lines == NULL ) {
		return;
	}
	NiPoint3 *vertices = lines->GetLinesData()->GetVertices();
	// BUG: redundant: the up axis is built and never used
	NiPoint3 upAxis = size * orientationUp;
	NiPoint3 rightAxis = width * orientationRight;
	NiPoint3 forwardAxis = length * orientationForward;
	vertices[0] = position + rightAxis;
	for ( int i = 1; i < 180; i++ ) {
		float angle = ( ( i - 1 ) * ( 1.0f / 180.0f ) ) * PI;
		angle = angle + angle;
		float sine;
		float cosine;
		NiSinCos( angle, sine, cosine );
		vertices[i] = ( rightAxis * cosine + position ) + forwardAxis * sine;
	}
	NiBound &bound = lines->GetLinesData()->GetBound();
	float extent = ( width < length ) ? length : width;
	if ( size > extent ) {
		extent = size;
	}
	bound.radius = extent;
	bound.needUpdate = true;
	lines->GetLinesData()->IncRevisionID();
}

/*
================
PhaserProperty::Serialize

The display model is saved as its address. The record ends with the marker
45, which UnSerialize reads back and drops.
================
*/
// FUNCTION: STBC 0x00687d40
bool PhaserProperty::Serialize( TGStream *stream ) {
	if ( !EnergyWeaponProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WritePointer( (long)debugNode );
	stream->WriteFloat( arcWidthAngleMin );
	stream->WriteFloat( arcWidthAngleMax );
	stream->WriteFloat( arcHeightAngleMin );
	stream->WriteFloat( arcHeightAngleMax );
	stream->WriteFloat( orientationForward.x );
	stream->WriteFloat( orientationForward.y );
	stream->WriteFloat( orientationForward.z );
	stream->WriteFloat( orientationUp.x );
	stream->WriteFloat( orientationUp.y );
	stream->WriteFloat( orientationUp.z );
	stream->WriteFloat( orientationRight.x );
	stream->WriteFloat( orientationRight.y );
	stream->WriteFloat( orientationRight.z );
	stream->WriteLong( phaserTextureStart );
	stream->WriteLong( phaserTextureEnd );
	stream->WriteFloat( phaserWidth );
	stream->WriteFloat( width );
	stream->WriteFloat( length );
	stream->WriteFloat( outerShellColor.r );
	stream->WriteFloat( outerShellColor.g );
	stream->WriteFloat( outerShellColor.b );
	stream->WriteFloat( outerShellColor.a );
	stream->WriteFloat( innerShellColor.r );
	stream->WriteFloat( innerShellColor.g );
	stream->WriteFloat( innerShellColor.b );
	stream->WriteFloat( innerShellColor.a );
	stream->WriteFloat( outerCoreColor.r );
	stream->WriteFloat( outerCoreColor.g );
	stream->WriteFloat( outerCoreColor.b );
	stream->WriteFloat( outerCoreColor.a );
	stream->WriteFloat( innerCoreColor.r );
	stream->WriteFloat( innerCoreColor.g );
	stream->WriteFloat( innerCoreColor.b );
	stream->WriteFloat( innerCoreColor.a );
	stream->WriteInt( numSides );
	stream->WriteFloat( mainRadius );
	stream->WriteFloat( taperRadius );
	stream->WriteFloat( coreScale );
	stream->WriteFloat( taperRatio );
	stream->WriteFloat( taperMinLength );
	stream->WriteFloat( taperMaxLength );
	stream->WriteFloat( lengthTextureTilePerUnit );
	stream->WriteFloat( perimeterTile );
	stream->WriteFloat( textureSpeed );
	stream->WriteAllocatedString( textureName );
	stream->WriteInt( STREAM_END );
	return true;
}

/*
================
PhaserProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00687ff0
bool PhaserProperty::UnSerialize( TGStream *stream ) {
	if ( !EnergyWeaponProperty::UnSerialize( stream ) ) {
		return false;
	}
	debugNode = (NiNode *)stream->ReadPointer();
	arcWidthAngleMin = stream->ReadFloat();
	arcWidthAngleMax = stream->ReadFloat();
	arcHeightAngleMin = stream->ReadFloat();
	arcHeightAngleMax = stream->ReadFloat();
	orientationForward.x = stream->ReadFloat();
	orientationForward.y = stream->ReadFloat();
	orientationForward.z = stream->ReadFloat();
	orientationUp.x = stream->ReadFloat();
	orientationUp.y = stream->ReadFloat();
	orientationUp.z = stream->ReadFloat();
	orientationRight.x = stream->ReadFloat();
	orientationRight.y = stream->ReadFloat();
	orientationRight.z = stream->ReadFloat();
	phaserTextureStart = stream->ReadLong();
	phaserTextureEnd = stream->ReadLong();
	phaserWidth = stream->ReadFloat();
	width = stream->ReadFloat();
	length = stream->ReadFloat();
	outerShellColor.r = stream->ReadFloat();
	outerShellColor.g = stream->ReadFloat();
	outerShellColor.b = stream->ReadFloat();
	outerShellColor.a = stream->ReadFloat();
	innerShellColor.r = stream->ReadFloat();
	innerShellColor.g = stream->ReadFloat();
	innerShellColor.b = stream->ReadFloat();
	innerShellColor.a = stream->ReadFloat();
	outerCoreColor.r = stream->ReadFloat();
	outerCoreColor.g = stream->ReadFloat();
	outerCoreColor.b = stream->ReadFloat();
	outerCoreColor.a = stream->ReadFloat();
	innerCoreColor.r = stream->ReadFloat();
	innerCoreColor.g = stream->ReadFloat();
	innerCoreColor.b = stream->ReadFloat();
	innerCoreColor.a = stream->ReadFloat();
	numSides = stream->ReadInt();
	mainRadius = stream->ReadFloat();
	taperRadius = stream->ReadFloat();
	coreScale = stream->ReadFloat();
	taperRatio = stream->ReadFloat();
	taperMinLength = stream->ReadFloat();
	taperMaxLength = stream->ReadFloat();
	lengthTextureTilePerUnit = stream->ReadFloat();
	perimeterTile = stream->ReadFloat();
	textureSpeed = stream->ReadFloat();
	textureName = stream->ReadAllocatedString( -1 );
	// The end marker; its value is not checked.
	stream->ReadInt();
	return true;
}

/*
================
PhaserProperty::FixUpPointers

False while the saved display model has not been loaded.
================
*/
// FUNCTION: STBC 0x00688270
bool PhaserProperty::FixUpPointers( void ) {
	if ( debugNode != NULL && g_kTGPointerMap.Find( (long)debugNode ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
PhaserProperty::PostFixUp
================
*/
// FUNCTION: STBC 0x006882d0
void PhaserProperty::PostFixUp( void ) {
	debugNode = (NiNode *)g_kTGPointerMap.Find( (long)debugNode );
}
