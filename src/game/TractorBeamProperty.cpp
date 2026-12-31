/*
===============================================================================

	TractorBeamProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>
#include <string.h>

#include "TractorBeamProperty.h"
#include "NiNode.h"
#include "DisplayModelExtraData.h"
#include "ModelPropertyViewer.h"
#include "NiVertexColorProperty.h"
#include "NiAlphaProperty.h"
#include "NiLines.h"
#include "NiLinesData.h"
#include "NiMatrix3.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00698a10 _$E36
// FUNCTION: STBC 0x00698a20 _$E33
// FUNCTION: STBC 0x00698a30 _$E35
// FUNCTION: STBC 0x00698a40 _$E34
// FUNCTION: STBC 0x00698a50 _$E42
// FUNCTION: STBC 0x00698a60 _$E39
// FUNCTION: STBC 0x00698a70 _$E41
// FUNCTION: STBC 0x00698a80 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00698a90 _$E87
// FUNCTION: STBC 0x00698aa0 _$E86
// FUNCTION: STBC 0x00698ab0 _$E91
// FUNCTION: STBC 0x00698ac0 _$E90
// FUNCTION: STBC 0x00698ad0 _$E111
// FUNCTION: STBC 0x00698ae0 _$E110
// FUNCTION: STBC 0x00698af0 _$E115
// FUNCTION: STBC 0x00698b00 _$E114
// FUNCTION: STBC 0x00698b10 _$E119
// FUNCTION: STBC 0x00698b20 _$E118
// FUNCTION: STBC 0x00698b30 _$E123
// FUNCTION: STBC 0x00698b40 _$E122
// FUNCTION: STBC 0x00698b50 _$E129
// FUNCTION: STBC 0x00698b60 _$E128
// FUNCTION: STBC 0x00698b70 _$E140
// FUNCTION: STBC 0x00698b80 _$E139
// FUNCTION: STBC 0x00698b90 _$E154
// FUNCTION: STBC 0x00698ba0 _$E153
// FUNCTION: STBC 0x00698bb0 _$E159
// FUNCTION: STBC 0x00698bc0 _$E158
// FUNCTION: STBC 0x00698bd0 _$E168
// FUNCTION: STBC 0x00698be0 _$E167
// FUNCTION: STBC 0x00698bf0 _$E172
// FUNCTION: STBC 0x00698c00 _$E171
// FUNCTION: STBC 0x00698c10 _$E179
// FUNCTION: STBC 0x00698c20 _$E178
// FUNCTION: STBC 0x00698c30 _$E186
// FUNCTION: STBC 0x00698c40 _$E185
// FUNCTION: STBC 0x00698c50 _$E196
// FUNCTION: STBC 0x00698c60 _$E195
// FUNCTION: STBC 0x00698c70 _$E200
// FUNCTION: STBC 0x00698c80 _$E199
// FUNCTION: STBC 0x00698c90 _$E205
// FUNCTION: STBC 0x00698ca0 _$E204
// FUNCTION: STBC 0x00698cb0 _$E210
// FUNCTION: STBC 0x00698cc0 _$E209
// FUNCTION: STBC 0x00698cd0 _$E219
// FUNCTION: STBC 0x00698ce0 _$E218
// FUNCTION: STBC 0x00698cf0 _$E223
// FUNCTION: STBC 0x00698d00 _$E222
// FUNCTION: STBC 0x00698d10 _$E230
// FUNCTION: STBC 0x00698d20 _$E229
// FUNCTION: STBC 0x00698d30 _$E234
// FUNCTION: STBC 0x00698d40 _$E233
// FUNCTION: STBC 0x00698d50 _$E240
// FUNCTION: STBC 0x00698d60 _$E239
// FUNCTION: STBC 0x00698d70 _$E244
// FUNCTION: STBC 0x00698d80 _$E243
// FUNCTION: STBC 0x00698d90 _$E248
// FUNCTION: STBC 0x00698da0 _$E247
// FUNCTION: STBC 0x00698db0 _$E252
// FUNCTION: STBC 0x00698dc0 _$E251
// FUNCTION: STBC 0x00698dd0 _$E256
// FUNCTION: STBC 0x00698de0 _$E255
// FUNCTION: STBC 0x00698df0 _$E260
// FUNCTION: STBC 0x00698e00 _$E259
// FUNCTION: STBC 0x00698e10 _$E264
// FUNCTION: STBC 0x00698e20 _$E263
// FUNCTION: STBC 0x00698e30 _$E268
// FUNCTION: STBC 0x00698e40 _$E267
// FUNCTION: STBC 0x00698e50 _$E272
// FUNCTION: STBC 0x00698e60 _$E271
// FUNCTION: STBC 0x00698e70 _$E276
// FUNCTION: STBC 0x00698e80 _$E275
// FUNCTION: STBC 0x00698e90 _$E281
// FUNCTION: STBC 0x00698ea0 _$E280
// FUNCTION: STBC 0x00698eb0 _$E286
// FUNCTION: STBC 0x00698ec0 _$E285
// FUNCTION: STBC 0x00698ed0 _$E290
// FUNCTION: STBC 0x00698ee0 _$E289
// FUNCTION: STBC 0x00698ef0 _$E295
// FUNCTION: STBC 0x00698f00 _$E294
// FUNCTION: STBC 0x00698f10 _$E299
// FUNCTION: STBC 0x00698f20 _$E298
// FUNCTION: STBC 0x00698f30 _$E303
// FUNCTION: STBC 0x00698f40 _$E302
// FUNCTION: STBC 0x00698f50 _$E307
// FUNCTION: STBC 0x00698f60 _$E306
// FUNCTION: STBC 0x00698f70 _$E311
// FUNCTION: STBC 0x00698f80 _$E310
// FUNCTION: STBC 0x00698f90 _$E316
// FUNCTION: STBC 0x00698fa0 _$E315
// FUNCTION: STBC 0x00698fb0 _$E320
// FUNCTION: STBC 0x00698fc0 _$E319
// FUNCTION: STBC 0x00698fd0 _$E324
// FUNCTION: STBC 0x00698fe0 _$E323
// FUNCTION: STBC 0x00698ff0 _$E328
// FUNCTION: STBC 0x00699000 _$E327
// FUNCTION: STBC 0x00699010 _$E334
// FUNCTION: STBC 0x00699020 _$E333
// FUNCTION: STBC 0x00699030 _$E339
// FUNCTION: STBC 0x00699040 _$E338
// FUNCTION: STBC 0x00699050 _$E344
// FUNCTION: STBC 0x00699060 _$E343
// FUNCTION: STBC 0x006990a0 _$E348
// FUNCTION: STBC 0x006990b0 _$E347
// FUNCTION: STBC 0x006990c0 _$E353
// FUNCTION: STBC 0x006990d0 _$E352
// FUNCTION: STBC 0x006990e0 _$E357
// FUNCTION: STBC 0x006990f0 _$E356
// FUNCTION: STBC 0x00699100 _$E361
// FUNCTION: STBC 0x00699110 _$E360
// FUNCTION: STBC 0x00699120 _$E366
// FUNCTION: STBC 0x00699130 _$E365
// FUNCTION: STBC 0x00699140 _$E370
// FUNCTION: STBC 0x00699150 _$E369
// FUNCTION: STBC 0x00699160 _$E375
// FUNCTION: STBC 0x00699170 _$E374
// FUNCTION: STBC 0x00699180 _$E379
// FUNCTION: STBC 0x00699190 _$E378
// FUNCTION: STBC 0x006991a0 _$E383
// FUNCTION: STBC 0x006991b0 _$E382
// FUNCTION: STBC 0x006991c0 _$E388
// FUNCTION: STBC 0x006991d0 _$E387
// FUNCTION: STBC 0x006991e0 _$E393
// FUNCTION: STBC 0x006991f0 _$E392
// FUNCTION: STBC 0x00699200 _$E397
// FUNCTION: STBC 0x00699210 _$E396
// FUNCTION: STBC 0x00699220 _$E401
// FUNCTION: STBC 0x00699230 _$E400
// FUNCTION: STBC 0x00699240 _$E406
// FUNCTION: STBC 0x00699250 _$E405
// FUNCTION: STBC 0x00699260 _$E410
// FUNCTION: STBC 0x00699270 _$E409
// FUNCTION: STBC 0x00699280 _$E414
// FUNCTION: STBC 0x00699290 _$E413
// FUNCTION: STBC 0x006992a0 _$E418
// FUNCTION: STBC 0x006992b0 _$E417
// FUNCTION: STBC 0x006992c0 _$E422
// FUNCTION: STBC 0x006992d0 _$E421
// FUNCTION: STBC 0x006992e0 _$E431
// FUNCTION: STBC 0x006992f0 _$E430
// FUNCTION: STBC 0x00699300 _$E436
// FUNCTION: STBC 0x00699310 _$E435
// FUNCTION: STBC 0x00699320 _$E440
// FUNCTION: STBC 0x00699330 _$E439
// FUNCTION: STBC 0x00699340 _$E445
// FUNCTION: STBC 0x00699350 _$E444
// FUNCTION: STBC 0x00699360 _$E450
// FUNCTION: STBC 0x00699370 _$E449
// FUNCTION: STBC 0x00699380 _$E520
// FUNCTION: STBC 0x00699390 _$E519
// FUNCTION: STBC 0x006993a0 _$E525
// FUNCTION: STBC 0x006993b0 _$E524
// FUNCTION: STBC 0x006993c0 _$E529
// FUNCTION: STBC 0x006993d0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00699070 _$E553
// FUNCTION: STBC 0x00699090 _$E552

// The default firing arcs are fractions of a half turn.
static const float PI = 3.1415927f;

/*
================
TractorBeamProperty::Cast

The property as a TractorBeamProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006966b0 ?Cast@TractorBeamProperty@@SAPAV1@PAVTGModelProperty@@@Z
TractorBeamProperty *TractorBeamProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_TRACTOR_BEAM_PROPERTY ) ) {
		return (TractorBeamProperty *)property;
	}
	return NULL;
}

/*
================
TractorBeamProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x006966e0
TractorBeamProperty *TractorBeamProperty::Create( char *name ) {
	TractorBeamProperty *property = new TractorBeamProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
TractorBeamProperty::TractorBeamProperty
================
*/
// FUNCTION: STBC 0x00696740
TractorBeamProperty::TractorBeamProperty( long id ) : EnergyWeaponProperty( id ) {
	arcWidthAngleMin = PI * -0.625f;
	arcWidthAngleMax = PI * 0.625f;
	arcHeightAngleMin = PI * -0.03125f;
	arcHeightAngleMax = PI * 0.75f;
	orientationForward = NiPoint3::UNIT_Y;
	orientationRight = NiPoint3::UNIT_X;
	orientationUp = NiPoint3::UNIT_Z;
	debugNode = NULL;
	textureStart = 0;
	textureEnd = 0;
	tractorBeamWidth = 0.3f;
	outerShellColor = NiColorA( 0.4f, 0.4f, 1.0f, 1.0f );
	innerShellColor = NiColorA( 0.4f, 0.4f, 1.0f, 1.0f );
	outerCoreColor = NiColorA( 0.4f, 0.4f, 1.0f, 1.0f );
	innerCoreColor = NiColorA( 0.4f, 0.4f, 1.0f, 1.0f );
	numSides = 12;
	mainRadius = tractorBeamWidth * 0.25f;
	taperRadius = 0.0f;
	coreScale = 0.45f;
	taperRatio = 0.2f;
	taperMinLength = 1.0f;
	taperMaxLength = 5.0f;
	lengthTextureTilePerUnit = 0.25f;
	perimeterTile = 1.0f;
	textureSpeed = 0.2f;
	textureName = NULL;
	SetTextureName( "data/Textures/Tactical/TractorBeam.tga" );
}

/*
================
TractorBeamProperty::~TractorBeamProperty
================
*/
// FUNCTION: STBC 0x00696b50
TractorBeamProperty::~TractorBeamProperty( void ) {
	if ( debugNode != NULL ) {
		debugNode->GetParent()->DetachChild( debugNode );
		debugNode = NULL;
	}
	if ( textureName != NULL ) {
		delete textureName;
		textureName = NULL;
	}
}

/*
================
TractorBeamProperty::SetTextureName

Keeps a copy of the name of the beam's texture.
================
*/
// FUNCTION: STBC 0x00696c10 ?SetTextureName@TractorBeamProperty@@QAEXPAD@Z
void TractorBeamProperty::SetTextureName( char *name ) {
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
TractorBeamProperty::WriteInit

The texture name is written twice, once after the texture range and again
at the end.
================
*/
// FUNCTION: STBC 0x00696c80
void TractorBeamProperty::WriteInit( TGStream *stream, char *variableName ) {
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
	sprintf( line, "%s.SetArcWidthAngles(%f, %f)\n", variableName, GetArcWidthAngleMin(), GetArcWidthAngleMax() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetArcHeightAngles(%f, %f)\n", variableName, GetArcHeightAngleMin(), GetArcHeightAngleMax() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTractorBeamWidth(%f)\n", variableName, GetTractorBeamWidth() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTextureStart(%d)\n", variableName, GetTextureStart() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTextureEnd(%d)\n", variableName, GetTextureEnd() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTextureName(\"%s\")\n", variableName, GetTextureName() );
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
TractorBeamProperty::ShowDisplayModel

Shows the projector's display model under the viewer's root node, building
it the first time, or hides it.
================
*/
// FUNCTION: STBC 0x006971c0
void TractorBeamProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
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
TractorBeamProperty::Copy
================
*/
// FUNCTION: STBC 0x00697360
bool TractorBeamProperty::Copy( TGModelProperty *property ) {
	TractorBeamProperty *tractorBeam = Cast( property );
	bool copied = EnergyWeaponProperty::Copy( property );
	if ( copied == true ) {
		NiPoint3 forward;
		NiPoint3 up;
		// MATCH-PENDING: R17, GetOrientation is an invented helper (an idiom of other classes, user's ruling
		// 2026-12-03); with it and the SWIG pair accessors the call set and schedule are retail's
		tractorBeam->GetOrientation( forward, up );
		SetOrientation( forward, up );
		float min;
		float max;
		tractorBeam->GetArcHeightAngles( &min, &max );
		SetArcHeightAngles( min, max );
		tractorBeam->GetArcWidthAngles( &min, &max );
		SetArcWidthAngles( min, max );
		SetTextureStart( tractorBeam->GetTextureStart() );
		SetTextureEnd( tractorBeam->GetTextureEnd() );
		SetOuterShellColor( tractorBeam->GetOuterShellColor() );
		SetInnerShellColor( tractorBeam->GetInnerShellColor() );
		SetOuterCoreColor( tractorBeam->GetOuterCoreColor() );
		SetInnerCoreColor( tractorBeam->GetInnerCoreColor() );
		SetNumSides( tractorBeam->GetNumSides() );
		SetMainRadius( tractorBeam->GetMainRadius() );
		SetTaperRadius( tractorBeam->GetTaperRadius() );
		SetCoreScale( tractorBeam->GetCoreScale() );
		SetTaperRatio( tractorBeam->GetTaperRatio() );
		SetTaperMinLength( tractorBeam->GetTaperMinLength() );
		SetTaperMaxLength( tractorBeam->GetTaperMaxLength() );
		SetLengthTextureTilePerUnit( tractorBeam->GetLengthTextureTilePerUnit() );
		SetPerimeterTile( tractorBeam->GetPerimeterTile() );
		SetTextureSpeed( tractorBeam->GetTextureSpeed() );
		SetTextureName( tractorBeam->GetTextureName() );
		SetTractorBeamWidth( tractorBeam->GetTractorBeamWidth() );
	}
	return copied;
}

/*
================
TractorBeamProperty::UpdateDisplayModel

Builds the display model the first time, an unlit, opaque pair of pieces
from CreateAxisLines (for the radius) and CreateArcLines (sized to a third of
the root node's bound); later calls update them. Recomputes the right axis
first.
================
*/
// FUNCTION: STBC 0x00697500
void TractorBeamProperty::UpdateDisplayModel( NiNode *root ) {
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
		debugNode->Update( 0.0f );
		debugNode->UpdateProperties();
	} else {
		UpdateAxisLines( GetRadius() );
		UpdateArcLines( size );
		debugNode->Update( 0.0f );
	}
}

/*
================
TractorBeamProperty::CreateAxisLines

The display geometry: three lines of the given length from the position along
the forward, up and right axes, in red, green and blue.
================
*/
// FUNCTION: STBC 0x00697760
NiAVObject *TractorBeamProperty::CreateAxisLines( float radius ) {
	NiPoint3 *vertices = new NiPoint3[6];
	vertices[0] = NiPoint3( position.x, position.y, position.z );
	vertices[1] = NiPoint3( radius * orientationForward.x + position.x, radius * orientationForward.y + position.y, radius * orientationForward.z + position.z );
	vertices[2] = NiPoint3( position.x, position.y, position.z );
	vertices[3] = NiPoint3( radius * orientationUp.x + position.x, radius * orientationUp.y + position.y, radius * orientationUp.z + position.z );
	vertices[4] = NiPoint3( position.x, position.y, position.z );
	vertices[5] = NiPoint3( radius * orientationRight.x + position.x, radius * orientationRight.y + position.y, radius * orientationRight.z + position.z );

	NiColorA *colors = new NiColorA[6];
	colors[0] = NiColorA( 1.0f, 0.0f, 0.0f, 1.0f );
	colors[1] = colors[0];
	colors[2] = NiColorA( 0.0f, 1.0f, 0.0f, 1.0f );
	colors[3] = colors[2];
	colors[4] = NiColorA( 0.0f, 0.0f, 1.0f, 1.0f );
	colors[5] = colors[4];

	unsigned char *flags = new unsigned char[6];
	for ( int i = 0; i < 6; i++ ) {
		if ( i % 2 == 0 ) {
			flags[i] = true;
		} else {
			flags[i] = false;
		}
	}

	NiLines *lines = new NiLines( 6, vertices, colors, NULL, flags );
	NiBound &bound = lines->GetLinesData()->GetBound();
	bound.radius = radius;
	bound.needUpdate = true;
	return lines;
}

/*
================
TractorBeamProperty::UpdateAxisLines

Moves the three lines of CreateAxisLines to the properties' present values.
================
*/
// FUNCTION: STBC 0x00697970
void TractorBeamProperty::UpdateAxisLines( float radius ) {
	NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 0 );
	NiPoint3 *vertices = lines->GetLinesData()->GetVertices();
	vertices[0] = position;
	vertices[1] = radius * orientationForward + position;
	vertices[2] = position;
	vertices[3] = radius * orientationUp + position;
	vertices[4] = position;
	vertices[5] = radius * orientationRight + position;
	NiBound &bound = lines->GetModelBound();
	bound.radius = radius;
	bound.needUpdate = true;
	lines->GetLinesData()->IncRevisionID();
}

/*
================
TractorBeamProperty::CreateArcLines

The display geometry of the firing arc: lines from the position to the four
corners of the arc, a size away along the forward axis, and the corners joined.
================
*/
// FUNCTION: STBC 0x00697bc0
// RULE-EXCEPTION: R35, the parity loop is braceless, as in PhaserProperty::CreateAxisLines: braced, its three
// bodies add tuples of inline cost, and the budget (2 * own cost) then expands NiColorA's constructor in the
// vector new, which retail calls (0x46C280) in Pulse and Tractor; c2trace: share 56 inlines, 55 keeps it out.
// Flags 8-11 are a constant loop the compiler folds into one dword store of 0x01010101 at [flags + 8]; an
// inline memset takes the address into a register first.
NiAVObject *TractorBeamProperty::CreateArcLines( float size ) {
	NiMatrix3 widthMin;
	NiMatrix3 widthMax;
	NiMatrix3 heightMin;
	NiMatrix3 heightMax;
	widthMin.MakeRotation( arcWidthAngleMin, orientationUp );
	widthMax.MakeRotation( arcWidthAngleMax, orientationUp );
	heightMin.MakeRotation( arcHeightAngleMin, orientationRight );
	heightMax.MakeRotation( arcHeightAngleMax, orientationRight );
	NiPoint3 reach = size * orientationForward;
	NiPoint3 minMin = reach * widthMin * heightMin + position;
	NiPoint3 minMax = reach * widthMin * heightMax + position;
	NiPoint3 maxMax = reach * widthMax * heightMax + position;
	NiPoint3 maxMin = reach * widthMax * heightMin + position;

	NiPoint3 *vertices = new NiPoint3[13];
	vertices[0] = position;
	vertices[1] = minMin;
	vertices[2] = position;
	vertices[3] = minMax;
	vertices[4] = position;
	vertices[5] = maxMin;
	vertices[6] = position;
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
TractorBeamProperty::UpdateArcLines

Moves the lines of CreateArcLines to the properties' present values.
================
*/
// FUNCTION: STBC 0x00697fe0
void TractorBeamProperty::UpdateArcLines( float size ) {
	NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 1 );
	NiLinesData *data = lines->GetLinesData();
	NiPoint3 *vertices = data->GetVertices();
	NiMatrix3 widthMin;
	NiMatrix3 widthMax;
	NiMatrix3 heightMin;
	NiMatrix3 heightMax;
	widthMin.MakeRotation( arcWidthAngleMin, orientationUp );
	widthMax.MakeRotation( arcWidthAngleMax, orientationUp );
	heightMin.MakeRotation( arcHeightAngleMin, orientationRight );
	heightMax.MakeRotation( arcHeightAngleMax, orientationRight );
	NiPoint3 reach = size * orientationForward;
	NiPoint3 minMin = reach * widthMin * heightMin + position;
	NiPoint3 minMax = reach * widthMin * heightMax + position;
	NiPoint3 maxMax = reach * widthMax * heightMax + position;
	NiPoint3 maxMin = reach * widthMax * heightMin + position;
	vertices[0] = position;
	vertices[1] = minMin;
	vertices[2] = position;
	vertices[3] = minMax;
	vertices[4] = position;
	vertices[5] = maxMin;
	vertices[6] = position;
	vertices[7] = maxMax;
	vertices[8] = minMin;
	vertices[9] = maxMin;
	vertices[10] = maxMax;
	vertices[11] = minMax;
	vertices[12] = minMin;
	NiBound &bound = lines->GetLinesData()->GetBound();
	bound.radius = size;
	bound.needUpdate = true;
	lines->GetLinesData()->IncRevisionID();
}

/*
================
TractorBeamProperty::SetOrientation
================
*/
// FUNCTION: STBC 0x006983a0
void TractorBeamProperty::SetOrientation( const NiPoint3 &forward, const NiPoint3 &up ) {
	orientationForward = forward;
	orientationUp = up;
	orientationRight = orientationForward.Cross( orientationUp );
}

/*
================
TractorBeamProperty::Serialize

The display model is saved as its address.
================
*/
// FUNCTION: STBC 0x00698460
bool TractorBeamProperty::Serialize( TGStream *stream ) {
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
	stream->WriteLong( textureStart );
	stream->WriteLong( textureEnd );
	stream->WriteFloat( tractorBeamWidth );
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
	return true;
}

/*
================
TractorBeamProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x006986f0
bool TractorBeamProperty::UnSerialize( TGStream *stream ) {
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
	textureStart = stream->ReadLong();
	textureEnd = stream->ReadLong();
	tractorBeamWidth = stream->ReadFloat();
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
	return true;
}

/*
================
TractorBeamProperty::FixUpPointers

False while the saved display model has not been loaded.
================
*/
// FUNCTION: STBC 0x00698950
bool TractorBeamProperty::FixUpPointers( void ) {
	if ( debugNode != NULL && g_kTGPointerMap.Find( (long)debugNode ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
TractorBeamProperty::PostFixUp
================
*/
// FUNCTION: STBC 0x006989b0
void TractorBeamProperty::PostFixUp( void ) {
	debugNode = (NiNode *)g_kTGPointerMap.Find( (long)debugNode );
}
