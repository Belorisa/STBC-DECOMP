/*
===============================================================================

	PulseWeaponProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>
#include <string.h>

#include "PulseWeaponProperty.h"
#include "NiNode.h"
#include "DisplayModelExtraData.h"
#include "ModelPropertyViewer.h"
#include "NiVertexColorProperty.h"
#include "NiAlphaProperty.h"
#include "NiLines.h"
#include "NiLinesData.h"
#include "NiMatrix3.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0068dc00 _$E36
// FUNCTION: STBC 0x0068dc10 _$E33
// FUNCTION: STBC 0x0068dc20 _$E35
// FUNCTION: STBC 0x0068dc30 _$E34
// FUNCTION: STBC 0x0068dc40 _$E42
// FUNCTION: STBC 0x0068dc50 _$E39
// FUNCTION: STBC 0x0068dc60 _$E41
// FUNCTION: STBC 0x0068dc70 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0068dc80 _$E87
// FUNCTION: STBC 0x0068dc90 _$E86
// FUNCTION: STBC 0x0068dca0 _$E91
// FUNCTION: STBC 0x0068dcb0 _$E90
// FUNCTION: STBC 0x0068dcc0 _$E111
// FUNCTION: STBC 0x0068dcd0 _$E110
// FUNCTION: STBC 0x0068dce0 _$E115
// FUNCTION: STBC 0x0068dcf0 _$E114
// FUNCTION: STBC 0x0068dd00 _$E119
// FUNCTION: STBC 0x0068dd10 _$E118
// FUNCTION: STBC 0x0068dd20 _$E123
// FUNCTION: STBC 0x0068dd30 _$E122
// FUNCTION: STBC 0x0068dd40 _$E129
// FUNCTION: STBC 0x0068dd50 _$E128
// FUNCTION: STBC 0x0068dd60 _$E140
// FUNCTION: STBC 0x0068dd70 _$E139
// FUNCTION: STBC 0x0068dd80 _$E154
// FUNCTION: STBC 0x0068dd90 _$E153
// FUNCTION: STBC 0x0068dda0 _$E159
// FUNCTION: STBC 0x0068ddb0 _$E158
// FUNCTION: STBC 0x0068ddc0 _$E168
// FUNCTION: STBC 0x0068ddd0 _$E167
// FUNCTION: STBC 0x0068dde0 _$E172
// FUNCTION: STBC 0x0068ddf0 _$E171
// FUNCTION: STBC 0x0068de00 _$E179
// FUNCTION: STBC 0x0068de10 _$E178
// FUNCTION: STBC 0x0068de20 _$E186
// FUNCTION: STBC 0x0068de30 _$E185
// FUNCTION: STBC 0x0068de40 _$E196
// FUNCTION: STBC 0x0068de50 _$E195
// FUNCTION: STBC 0x0068de60 _$E200
// FUNCTION: STBC 0x0068de70 _$E199
// FUNCTION: STBC 0x0068de80 _$E205
// FUNCTION: STBC 0x0068de90 _$E204
// FUNCTION: STBC 0x0068dea0 _$E210
// FUNCTION: STBC 0x0068deb0 _$E209
// FUNCTION: STBC 0x0068dec0 _$E219
// FUNCTION: STBC 0x0068ded0 _$E218
// FUNCTION: STBC 0x0068dee0 _$E223
// FUNCTION: STBC 0x0068def0 _$E222
// FUNCTION: STBC 0x0068df00 _$E230
// FUNCTION: STBC 0x0068df10 _$E229
// FUNCTION: STBC 0x0068df20 _$E234
// FUNCTION: STBC 0x0068df30 _$E233
// FUNCTION: STBC 0x0068df40 _$E240
// FUNCTION: STBC 0x0068df50 _$E239
// FUNCTION: STBC 0x0068df60 _$E244
// FUNCTION: STBC 0x0068df70 _$E243
// FUNCTION: STBC 0x0068df80 _$E248
// FUNCTION: STBC 0x0068df90 _$E247
// FUNCTION: STBC 0x0068dfa0 _$E252
// FUNCTION: STBC 0x0068dfb0 _$E251
// FUNCTION: STBC 0x0068dfc0 _$E256
// FUNCTION: STBC 0x0068dfd0 _$E255
// FUNCTION: STBC 0x0068dfe0 _$E260
// FUNCTION: STBC 0x0068dff0 _$E259
// FUNCTION: STBC 0x0068e000 _$E264
// FUNCTION: STBC 0x0068e010 _$E263
// FUNCTION: STBC 0x0068e020 _$E268
// FUNCTION: STBC 0x0068e030 _$E267
// FUNCTION: STBC 0x0068e040 _$E272
// FUNCTION: STBC 0x0068e050 _$E271
// FUNCTION: STBC 0x0068e060 _$E276
// FUNCTION: STBC 0x0068e070 _$E275
// FUNCTION: STBC 0x0068e080 _$E281
// FUNCTION: STBC 0x0068e090 _$E280
// FUNCTION: STBC 0x0068e0a0 _$E286
// FUNCTION: STBC 0x0068e0b0 _$E285
// FUNCTION: STBC 0x0068e0c0 _$E290
// FUNCTION: STBC 0x0068e0d0 _$E289
// FUNCTION: STBC 0x0068e0e0 _$E295
// FUNCTION: STBC 0x0068e0f0 _$E294
// FUNCTION: STBC 0x0068e100 _$E299
// FUNCTION: STBC 0x0068e110 _$E298
// FUNCTION: STBC 0x0068e120 _$E303
// FUNCTION: STBC 0x0068e130 _$E302
// FUNCTION: STBC 0x0068e140 _$E307
// FUNCTION: STBC 0x0068e150 _$E306
// FUNCTION: STBC 0x0068e160 _$E311
// FUNCTION: STBC 0x0068e170 _$E310
// FUNCTION: STBC 0x0068e180 _$E316
// FUNCTION: STBC 0x0068e190 _$E315
// FUNCTION: STBC 0x0068e1a0 _$E320
// FUNCTION: STBC 0x0068e1b0 _$E319
// FUNCTION: STBC 0x0068e1c0 _$E324
// FUNCTION: STBC 0x0068e1d0 _$E323
// FUNCTION: STBC 0x0068e1e0 _$E328
// FUNCTION: STBC 0x0068e1f0 _$E327
// FUNCTION: STBC 0x0068e200 _$E334
// FUNCTION: STBC 0x0068e210 _$E333
// FUNCTION: STBC 0x0068e250 _$E339
// FUNCTION: STBC 0x0068e260 _$E338
// FUNCTION: STBC 0x0068e270 _$E344
// FUNCTION: STBC 0x0068e280 _$E343
// FUNCTION: STBC 0x0068e290 _$E348
// FUNCTION: STBC 0x0068e2a0 _$E347
// FUNCTION: STBC 0x0068e2b0 _$E353
// FUNCTION: STBC 0x0068e2c0 _$E352
// FUNCTION: STBC 0x0068e2d0 _$E357
// FUNCTION: STBC 0x0068e2e0 _$E356
// FUNCTION: STBC 0x0068e2f0 _$E361
// FUNCTION: STBC 0x0068e300 _$E360
// FUNCTION: STBC 0x0068e310 _$E366
// FUNCTION: STBC 0x0068e320 _$E365
// FUNCTION: STBC 0x0068e330 _$E370
// FUNCTION: STBC 0x0068e340 _$E369
// FUNCTION: STBC 0x0068e350 _$E375
// FUNCTION: STBC 0x0068e360 _$E374
// FUNCTION: STBC 0x0068e370 _$E379
// FUNCTION: STBC 0x0068e380 _$E378
// FUNCTION: STBC 0x0068e390 _$E383
// FUNCTION: STBC 0x0068e3a0 _$E382
// FUNCTION: STBC 0x0068e3b0 _$E388
// FUNCTION: STBC 0x0068e3c0 _$E387
// FUNCTION: STBC 0x0068e3d0 _$E393
// FUNCTION: STBC 0x0068e3e0 _$E392
// FUNCTION: STBC 0x0068e3f0 _$E397
// FUNCTION: STBC 0x0068e400 _$E396
// FUNCTION: STBC 0x0068e410 _$E401
// FUNCTION: STBC 0x0068e420 _$E400
// FUNCTION: STBC 0x0068e430 _$E406
// FUNCTION: STBC 0x0068e440 _$E405
// FUNCTION: STBC 0x0068e450 _$E410
// FUNCTION: STBC 0x0068e460 _$E409
// FUNCTION: STBC 0x0068e470 _$E414
// FUNCTION: STBC 0x0068e480 _$E413
// FUNCTION: STBC 0x0068e490 _$E418
// FUNCTION: STBC 0x0068e4a0 _$E417
// FUNCTION: STBC 0x0068e4b0 _$E422
// FUNCTION: STBC 0x0068e4c0 _$E421
// FUNCTION: STBC 0x0068e4d0 _$E431
// FUNCTION: STBC 0x0068e4e0 _$E430
// FUNCTION: STBC 0x0068e4f0 _$E436
// FUNCTION: STBC 0x0068e500 _$E435
// FUNCTION: STBC 0x0068e510 _$E440
// FUNCTION: STBC 0x0068e520 _$E439
// FUNCTION: STBC 0x0068e530 _$E445
// FUNCTION: STBC 0x0068e540 _$E444
// FUNCTION: STBC 0x0068e550 _$E450
// FUNCTION: STBC 0x0068e560 _$E449
// FUNCTION: STBC 0x0068e570 _$E520
// FUNCTION: STBC 0x0068e580 _$E519
// FUNCTION: STBC 0x0068e590 _$E525
// FUNCTION: STBC 0x0068e5a0 _$E524
// FUNCTION: STBC 0x0068e5b0 _$E529
// FUNCTION: STBC 0x0068e5c0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0068e220 _$E553
// FUNCTION: STBC 0x0068e240 _$E552

// The default firing arcs are fractions of a half turn.
static const float PI = 3.1415927f;

/*
================
PulseWeaponProperty::Cast

The property as a PulseWeaponProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0068c0f0 ?Cast@PulseWeaponProperty@@SAPAV1@PAVTGModelProperty@@@Z
PulseWeaponProperty *PulseWeaponProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_PULSE_WEAPON_PROPERTY ) ) {
		return (PulseWeaponProperty *)property;
	}
	return NULL;
}

/*
================
PulseWeaponProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x0068c120
PulseWeaponProperty *PulseWeaponProperty::Create( char *name ) {
	PulseWeaponProperty *property = new PulseWeaponProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
PulseWeaponProperty::PulseWeaponProperty
================
*/
// FUNCTION: STBC 0x0068c180
PulseWeaponProperty::PulseWeaponProperty( long id ) : EnergyWeaponProperty( id ) {
	arcWidthAngleMin = PI * -0.625f;
	arcWidthAngleMax = PI * 0.625f;
	arcHeightAngleMin = PI * -0.03125f;
	arcHeightAngleMax = PI * 0.75f;
	cooldownTime = 0.3f;
	orientationForward = NiPoint3::UNIT_Y;
	orientationRight = NiPoint3::UNIT_X;
	orientationUp = NiPoint3::UNIT_Z;
	debugNode = NULL;
	moduleName = new char[1];
	strcpy( moduleName, "" );
	SetDumbfire( true );
	SetDamageRadiusFactor( 0.3f );
}

/*
================
PulseWeaponProperty::~PulseWeaponProperty
================
*/
// FUNCTION: STBC 0x0068c490
PulseWeaponProperty::~PulseWeaponProperty( void ) {
	if ( debugNode != NULL ) {
		debugNode->GetParent()->DetachChild( debugNode );
		debugNode = NULL;
	}
	if ( moduleName != NULL ) {
		delete moduleName;
		moduleName = NULL;
	}
}

/*
================
PulseWeaponProperty::WriteInit
================
*/
// FUNCTION: STBC 0x0068c550
void PulseWeaponProperty::WriteInit( TGStream *stream, char *variableName ) {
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
	sprintf( line, "%s.SetArcWidthAngles(%f, %f)\n", variableName, arcWidthAngleMin, arcWidthAngleMax );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetArcHeightAngles(%f, %f)\n", variableName, arcHeightAngleMin, arcHeightAngleMax );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetCooldownTime(%f)\n", variableName, cooldownTime );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetModuleName(\"%s\")\n", variableName, moduleName );
	stream->WriteCLine( line );

	delete line;
}

/*
================
PulseWeaponProperty::ShowDisplayModel

Shows the weapon's display model under the viewer's root node, building it
the first time, or hides it.
================
*/
// FUNCTION: STBC 0x0068c710
void PulseWeaponProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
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
PulseWeaponProperty::Copy
================
*/
// FUNCTION: STBC 0x0068c8b0
bool PulseWeaponProperty::Copy( TGModelProperty *property ) {
	PulseWeaponProperty *pulse = Cast( property );
	bool copied = EnergyWeaponProperty::Copy( property );
	if ( copied == true ) {
		NiPoint3 forward;
		NiPoint3 up;
		forward = pulse->orientationForward;
		up = pulse->orientationUp;
		SetOrientation( forward, up );
		float min;
		float max;
		pulse->GetArcHeightAngles( &min, &max );
		SetArcHeightAngles( min, max );
		pulse->GetArcWidthAngles( &min, &max );
		SetArcWidthAngles( min, max );
		SetCooldownTime( pulse->GetCooldownTime() );
		SetModuleName( pulse->GetModuleName() );
	}
	return copied;
}

/*
================
PulseWeaponProperty::UpdateDisplayModel

Builds the display model the first time, an unlit, opaque pair of pieces
from CreateAxisLines (for the radius) and CreateArcLines (sized to a third of
the root node's bound); later calls update them. Recomputes the right axis
first.
================
*/
// FUNCTION: STBC 0x0068c980
void PulseWeaponProperty::UpdateDisplayModel( NiNode *root ) {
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
PulseWeaponProperty::CreateAxisLines

The display geometry: three lines of the given length from the position along
the forward, up and right axes, in red, green and blue.
================
*/
// FUNCTION: STBC 0x0068cbe0
NiAVObject *PulseWeaponProperty::CreateAxisLines( float radius ) {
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
PulseWeaponProperty::UpdateAxisLines

Moves the three lines of CreateAxisLines to the properties' present values.
================
*/
// FUNCTION: STBC 0x0068cdf0
void PulseWeaponProperty::UpdateAxisLines( float radius ) {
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
PulseWeaponProperty::CreateArcLines

The display geometry of the firing arc: lines from the position to the four
corners of the arc, a size away along the forward axis, and the corners joined.
================
*/
// FUNCTION: STBC 0x0068d040
// RULE-EXCEPTION: R35, the parity loop is braceless, as in PhaserProperty::CreateAxisLines: braced, its three
// bodies add tuples of inline cost, and the budget (2 * own cost) then expands NiColorA's constructor in the
// vector new, which retail calls (0x46C280) in Pulse and Tractor; c2trace: share 56 inlines, 55 keeps it out.
// Flags 8-11 are a constant loop the compiler folds into one dword store of 0x01010101 at [flags + 8]; an
// inline memset takes the address into a register first.
NiAVObject *PulseWeaponProperty::CreateArcLines( float size ) {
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
PulseWeaponProperty::UpdateArcLines

Moves the lines of CreateArcLines to the properties' present values.
================
*/
// FUNCTION: STBC 0x0068d460
void PulseWeaponProperty::UpdateArcLines( float size ) {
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
PulseWeaponProperty::SetOrientation
================
*/
// FUNCTION: STBC 0x0068d820
void PulseWeaponProperty::SetOrientation( const NiPoint3 &forward, const NiPoint3 &up ) {
	orientationForward = forward;
	orientationUp = up;
	orientationRight = orientationForward.Cross( orientationUp );
}

/*
================
PulseWeaponProperty::SetModuleName

Keeps a copy of the name of the pulse's script module.
================
*/
// FUNCTION: STBC 0x0068d8e0 ?SetModuleName@PulseWeaponProperty@@QAEXPAD@Z
void PulseWeaponProperty::SetModuleName( char *name ) {
	if ( moduleName != NULL ) {
		delete [] moduleName;
		moduleName = NULL;
	}
	if ( name != NULL ) {
		moduleName = new char[strlen( name ) + 1];
		strcpy( moduleName, name );
	}
}

/*
================
PulseWeaponProperty::Serialize

The display model is saved as its address.
================
*/
// FUNCTION: STBC 0x0068d950
bool PulseWeaponProperty::Serialize( TGStream *stream ) {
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
	stream->WriteFloat( cooldownTime );
	stream->WriteAllocatedString( moduleName );
	return true;
}

/*
================
PulseWeaponProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x0068da50
bool PulseWeaponProperty::UnSerialize( TGStream *stream ) {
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
	cooldownTime = stream->ReadFloat();
	moduleName = stream->ReadAllocatedString( -1 );
	return true;
}

/*
================
PulseWeaponProperty::FixUpPointers

False while the saved display model has not been loaded.
================
*/
// FUNCTION: STBC 0x0068db40
bool PulseWeaponProperty::FixUpPointers( void ) {
	if ( debugNode != NULL && g_kTGPointerMap.Find( (long)debugNode ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
PulseWeaponProperty::PostFixUp
================
*/
// FUNCTION: STBC 0x0068dba0
void PulseWeaponProperty::PostFixUp( void ) {
	debugNode = (NiNode *)g_kTGPointerMap.Find( (long)debugNode );
}
