/*
===============================================================================

	PositionOrientationProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "PositionOrientationProperty.h"

#include <stdio.h>
#include "NiNode.h"
#include "NiLines.h"
#include "NiColor.h"
#include "DisplayModelExtraData.h"
#include "ModelPropertyViewer.h"
#include "NiVertexColorProperty.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00689bb0 _$E36
// FUNCTION: STBC 0x00689bc0 _$E33
// FUNCTION: STBC 0x00689bd0 _$E35
// FUNCTION: STBC 0x00689be0 _$E34
// FUNCTION: STBC 0x00689bf0 _$E42
// FUNCTION: STBC 0x00689c00 _$E39
// FUNCTION: STBC 0x00689c10 _$E41
// FUNCTION: STBC 0x00689c20 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00689c30 _$E87
// FUNCTION: STBC 0x00689c40 _$E86
// FUNCTION: STBC 0x00689c50 _$E91
// FUNCTION: STBC 0x00689c60 _$E90
// FUNCTION: STBC 0x00689c70 _$E111
// FUNCTION: STBC 0x00689c80 _$E110
// FUNCTION: STBC 0x00689c90 _$E115
// FUNCTION: STBC 0x00689ca0 _$E114
// FUNCTION: STBC 0x00689cb0 _$E119
// FUNCTION: STBC 0x00689cc0 _$E118
// FUNCTION: STBC 0x00689cd0 _$E123
// FUNCTION: STBC 0x00689ce0 _$E122
// FUNCTION: STBC 0x00689cf0 _$E129
// FUNCTION: STBC 0x00689d00 _$E128
// FUNCTION: STBC 0x00689d10 _$E140
// FUNCTION: STBC 0x00689d20 _$E139
// FUNCTION: STBC 0x00689d30 _$E154
// FUNCTION: STBC 0x00689d40 _$E153
// FUNCTION: STBC 0x00689d50 _$E159
// FUNCTION: STBC 0x00689d60 _$E158
// FUNCTION: STBC 0x00689d70 _$E168
// FUNCTION: STBC 0x00689d80 _$E167
// FUNCTION: STBC 0x00689d90 _$E172
// FUNCTION: STBC 0x00689da0 _$E171
// FUNCTION: STBC 0x00689db0 _$E179
// FUNCTION: STBC 0x00689dc0 _$E178
// FUNCTION: STBC 0x00689dd0 _$E186
// FUNCTION: STBC 0x00689de0 _$E185
// FUNCTION: STBC 0x00689df0 _$E196
// FUNCTION: STBC 0x00689e00 _$E195
// FUNCTION: STBC 0x00689e10 _$E200
// FUNCTION: STBC 0x00689e20 _$E199
// FUNCTION: STBC 0x00689e30 _$E205
// FUNCTION: STBC 0x00689e40 _$E204
// FUNCTION: STBC 0x00689e50 _$E210
// FUNCTION: STBC 0x00689e60 _$E209
// FUNCTION: STBC 0x00689e70 _$E219
// FUNCTION: STBC 0x00689e80 _$E218
// FUNCTION: STBC 0x00689e90 _$E223
// FUNCTION: STBC 0x00689ea0 _$E222
// FUNCTION: STBC 0x00689eb0 _$E230
// FUNCTION: STBC 0x00689ec0 _$E229
// FUNCTION: STBC 0x00689ed0 _$E234
// FUNCTION: STBC 0x00689ee0 _$E233
// FUNCTION: STBC 0x00689ef0 _$E240
// FUNCTION: STBC 0x00689f00 _$E239
// FUNCTION: STBC 0x00689f10 _$E244
// FUNCTION: STBC 0x00689f20 _$E243
// FUNCTION: STBC 0x00689f30 _$E248
// FUNCTION: STBC 0x00689f40 _$E247
// FUNCTION: STBC 0x00689f50 _$E252
// FUNCTION: STBC 0x00689f60 _$E251
// FUNCTION: STBC 0x00689f70 _$E256
// FUNCTION: STBC 0x00689f80 _$E255
// FUNCTION: STBC 0x00689f90 _$E260
// FUNCTION: STBC 0x00689fa0 _$E259
// FUNCTION: STBC 0x00689fb0 _$E264
// FUNCTION: STBC 0x00689fc0 _$E263
// FUNCTION: STBC 0x00689fd0 _$E268
// FUNCTION: STBC 0x00689fe0 _$E267
// FUNCTION: STBC 0x00689ff0 _$E272
// FUNCTION: STBC 0x0068a000 _$E271
// FUNCTION: STBC 0x0068a010 _$E276
// FUNCTION: STBC 0x0068a020 _$E275
// FUNCTION: STBC 0x0068a030 _$E281
// FUNCTION: STBC 0x0068a040 _$E280
// FUNCTION: STBC 0x0068a080 _$E286
// FUNCTION: STBC 0x0068a090 _$E285
// FUNCTION: STBC 0x0068a0a0 _$E290
// FUNCTION: STBC 0x0068a0b0 _$E289
// FUNCTION: STBC 0x0068a0c0 _$E295
// FUNCTION: STBC 0x0068a0d0 _$E294
// FUNCTION: STBC 0x0068a0e0 _$E299
// FUNCTION: STBC 0x0068a0f0 _$E298
// FUNCTION: STBC 0x0068a100 _$E303
// FUNCTION: STBC 0x0068a110 _$E302
// FUNCTION: STBC 0x0068a120 _$E307
// FUNCTION: STBC 0x0068a130 _$E306
// FUNCTION: STBC 0x0068a140 _$E311
// FUNCTION: STBC 0x0068a150 _$E310
// FUNCTION: STBC 0x0068a160 _$E316
// FUNCTION: STBC 0x0068a170 _$E315
// FUNCTION: STBC 0x0068a180 _$E320
// FUNCTION: STBC 0x0068a190 _$E319
// FUNCTION: STBC 0x0068a1a0 _$E324
// FUNCTION: STBC 0x0068a1b0 _$E323
// FUNCTION: STBC 0x0068a1c0 _$E328
// FUNCTION: STBC 0x0068a1d0 _$E327
// FUNCTION: STBC 0x0068a1e0 _$E334
// FUNCTION: STBC 0x0068a1f0 _$E333
// FUNCTION: STBC 0x0068a200 _$E339
// FUNCTION: STBC 0x0068a210 _$E338
// FUNCTION: STBC 0x0068a220 _$E344
// FUNCTION: STBC 0x0068a230 _$E343
// FUNCTION: STBC 0x0068a240 _$E348
// FUNCTION: STBC 0x0068a250 _$E347
// FUNCTION: STBC 0x0068a260 _$E353
// FUNCTION: STBC 0x0068a270 _$E352
// FUNCTION: STBC 0x0068a280 _$E357
// FUNCTION: STBC 0x0068a290 _$E356
// FUNCTION: STBC 0x0068a2a0 _$E361
// FUNCTION: STBC 0x0068a2b0 _$E360
// FUNCTION: STBC 0x0068a2c0 _$E366
// FUNCTION: STBC 0x0068a2d0 _$E365
// FUNCTION: STBC 0x0068a2e0 _$E370
// FUNCTION: STBC 0x0068a2f0 _$E369
// FUNCTION: STBC 0x0068a300 _$E375
// FUNCTION: STBC 0x0068a310 _$E374
// FUNCTION: STBC 0x0068a320 _$E379
// FUNCTION: STBC 0x0068a330 _$E378
// FUNCTION: STBC 0x0068a340 _$E383
// FUNCTION: STBC 0x0068a350 _$E382
// FUNCTION: STBC 0x0068a360 _$E388
// FUNCTION: STBC 0x0068a370 _$E387
// FUNCTION: STBC 0x0068a380 _$E393
// FUNCTION: STBC 0x0068a390 _$E392
// FUNCTION: STBC 0x0068a3a0 _$E397
// FUNCTION: STBC 0x0068a3b0 _$E396
// FUNCTION: STBC 0x0068a3c0 _$E401
// FUNCTION: STBC 0x0068a3d0 _$E400
// FUNCTION: STBC 0x0068a3e0 _$E406
// FUNCTION: STBC 0x0068a3f0 _$E405
// FUNCTION: STBC 0x0068a400 _$E410
// FUNCTION: STBC 0x0068a410 _$E409
// FUNCTION: STBC 0x0068a420 _$E414
// FUNCTION: STBC 0x0068a430 _$E413
// FUNCTION: STBC 0x0068a440 _$E418
// FUNCTION: STBC 0x0068a450 _$E417
// FUNCTION: STBC 0x0068a460 _$E422
// FUNCTION: STBC 0x0068a470 _$E421
// FUNCTION: STBC 0x0068a480 _$E431
// FUNCTION: STBC 0x0068a490 _$E430
// FUNCTION: STBC 0x0068a4a0 _$E436
// FUNCTION: STBC 0x0068a4b0 _$E435
// FUNCTION: STBC 0x0068a4c0 _$E440
// FUNCTION: STBC 0x0068a4d0 _$E439
// FUNCTION: STBC 0x0068a4e0 _$E445
// FUNCTION: STBC 0x0068a4f0 _$E444
// FUNCTION: STBC 0x0068a500 _$E450
// FUNCTION: STBC 0x0068a510 _$E449
// FUNCTION: STBC 0x0068a520 _$E520
// FUNCTION: STBC 0x0068a530 _$E519
// FUNCTION: STBC 0x0068a540 _$E525
// FUNCTION: STBC 0x0068a550 _$E524
// FUNCTION: STBC 0x0068a560 _$E529
// FUNCTION: STBC 0x0068a570 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0068a050 _$E553
// FUNCTION: STBC 0x0068a070 _$E552

/*
================
PositionOrientationProperty::Cast

The property as a PositionOrientationProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00688d00 ?Cast@PositionOrientationProperty@@SAPAV1@PAVTGModelProperty@@@Z
PositionOrientationProperty *PositionOrientationProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_POSITION_ORIENTATION_PROPERTY ) ) {
		return (PositionOrientationProperty *)property;
	}
	return NULL;
}

/*
================
PositionOrientationProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00688d30
PositionOrientationProperty *PositionOrientationProperty::Create( char *name ) {
	PositionOrientationProperty *property = new PositionOrientationProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
PositionOrientationProperty::PositionOrientationProperty
================
*/
// FUNCTION: STBC 0x00688d80
PositionOrientationProperty::PositionOrientationProperty( long id ) : TGModelProperty( id ) {
	forward = NiPoint3::UNIT_Y;
	right = NiPoint3::UNIT_X;
	up = NiPoint3::UNIT_Z;
	position = NiPoint3::ZERO;
	debugNode = NULL;
}

/*
================
PositionOrientationProperty::~PositionOrientationProperty
================
*/
// FUNCTION: STBC 0x00688fb0
PositionOrientationProperty::~PositionOrientationProperty( void ) {
	if ( debugNode != NULL ) {
		debugNode->GetParent()->DetachChild( debugNode );
		debugNode = NULL;
	}
}

/*
================
PositionOrientationProperty::WriteInit

The orientation and position go through script TGPoint3s named after the
variable.
================
*/
// FUNCTION: STBC 0x00689040
void PositionOrientationProperty::WriteInit( TGStream *stream, char *variableName ) {
	char *line = new char[2048];

	sprintf( line, "%sForward = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sForward.SetXYZ(%f, %f, %f)\n", variableName, forward.x, forward.y, forward.z );
	stream->WriteCLine( line );
	sprintf( line, "%sUp = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sUp.SetXYZ(%f, %f, %f)\n", variableName, up.x, up.y, up.z );
	stream->WriteCLine( line );
	sprintf( line, "%sRight = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sRight.SetXYZ(%f, %f, %f)\n", variableName, right.x, right.y, right.z );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetOrientation(%sForward, %sUp, %sRight)\n", variableName, variableName, variableName, variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sPosition = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sPosition.SetXYZ(%f, %f, %f)\n", variableName, position.x, position.y, position.z );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPosition(%sPosition)\n", variableName, variableName );
	stream->WriteCLine( line );

	delete line;
}

/*
================
PositionOrientationProperty::ShowDisplayModel

Shows the property's display model under the viewer's root node, building
it the first time, or hides it.
================
*/
// FUNCTION: STBC 0x006891e0
void PositionOrientationProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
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
PositionOrientationProperty::Copy
================
*/
// FUNCTION: STBC 0x00689350
bool PositionOrientationProperty::Copy( TGModelProperty *property ) {
	PositionOrientationProperty *positionOrientation = Cast( property );
	bool copied = TGModelProperty::Copy( property );
	if ( copied == true ) {
		SetOrientation( positionOrientation->GetForward(), positionOrientation->GetUp(), positionOrientation->GetRight() );
		SetPosition( positionOrientation->GetPosition() );
	}
	return copied;
}

/*
================
PositionOrientationProperty::UpdateDisplayModel

Builds the display model the first time: an unlit copy of the geometry
CreateAxisLines makes, sized to a third of the root node's bound; later calls
resize it with UpdateAxisLines.
================
*/
// FUNCTION: STBC 0x00689410
void PositionOrientationProperty::UpdateDisplayModel( NiNode *root ) {
	float size = root->GetWorldBound().GetRadius() * 0.33f;
	if ( debugNode->GetChildCount() == 0 ) {
		NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
		debugNode->AttachProperty( vertexColor );

		debugNode->AttachChild( CreateAxisLines( size ), false );
		debugNode->Update( 0.0f );
		debugNode->UpdateProperties();
	} else {
		UpdateAxisLines( size );
		debugNode->Update( 0.0f );
	}
}

/*
================
PositionOrientationProperty::CreateAxisLines

The display geometry: three lines of the given length from the position along
the forward, up and right axes, in red, green and blue.
================
*/
// FUNCTION: STBC 0x00689530
// RULE-EXCEPTION: R35, the flag loop is braceless: braced, the inline cost passes the one retail's NiColorA call set needs
NiAVObject *PositionOrientationProperty::CreateAxisLines( float size ) {
	NiPoint3 *vertices = new NiPoint3[6];
	vertices[0] = position;
	vertices[1] = position + size * forward;
	vertices[2] = position;
	vertices[3] = position + size * up;
	vertices[4] = position;
	vertices[5] = position + size * right;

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
	NiBound &bound = lines->GetModelBound();
	bound.radius = size;
	bound.needUpdate = true;
	return lines;
}

/*
================
PositionOrientationProperty::UpdateAxisLines

Moves the display geometry's three lines to the current position and axes at
the given length, and marks the geometry changed.
================
*/
// FUNCTION: STBC 0x00689830
void PositionOrientationProperty::UpdateAxisLines( float size ) {
	NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 0 );

	NiPoint3 *vertices = lines->GetLinesData()->GetVertices();
	vertices[0] = position;
	vertices[1] = size * forward + position;
	vertices[2] = position;
	vertices[3] = size * up + position;
	vertices[4] = position;
	vertices[5] = size * right + position;

	NiBound &bound = lines->GetLinesData()->GetBound();
	bound.radius = size;
	bound.needUpdate = true;
	lines->GetLinesData()->IncRevisionID();
}

/*
================
PositionOrientationProperty::Serialize
================
*/
// FUNCTION: STBC 0x00689a60
bool PositionOrientationProperty::Serialize( TGStream *stream ) {
	if ( !TGModelProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( forward.x );
	stream->WriteFloat( forward.y );
	stream->WriteFloat( forward.z );
	stream->WriteFloat( up.x );
	stream->WriteFloat( up.y );
	stream->WriteFloat( up.z );
	stream->WriteFloat( right.x );
	stream->WriteFloat( right.y );
	stream->WriteFloat( right.z );
	stream->WriteFloat( position.x );
	stream->WriteFloat( position.y );
	stream->WriteFloat( position.z );
	return true;
}

/*
================
PositionOrientationProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00689b10
bool PositionOrientationProperty::UnSerialize( TGStream *stream ) {
	if ( !TGModelProperty::UnSerialize( stream ) ) {
		return false;
	}
	forward.x = stream->ReadFloat();
	forward.y = stream->ReadFloat();
	forward.z = stream->ReadFloat();
	up.x = stream->ReadFloat();
	up.y = stream->ReadFloat();
	up.z = stream->ReadFloat();
	right.x = stream->ReadFloat();
	right.y = stream->ReadFloat();
	right.z = stream->ReadFloat();
	position.x = stream->ReadFloat();
	position.y = stream->ReadFloat();
	position.z = stream->ReadFloat();
	return true;
}
