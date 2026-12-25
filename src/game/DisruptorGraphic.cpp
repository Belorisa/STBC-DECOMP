/*
===============================================================================

	DisruptorGraphic.cpp

===============================================================================
*/

#include <iostream>
#include "DisruptorGraphic.h"
#include "TGColorA.h"
#include "NiMath.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"
#include "NiAlphaProperty.h"
#include "NiFogProperty.h"
#include <math.h>
#include "NiMain.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004ddc30 _$E418
// FUNCTION: STBC 0x004ddc50 _$E417

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004ddbb0 _$E32
// FUNCTION: STBC 0x004ddbc0 _$E29
// FUNCTION: STBC 0x004ddbd0 _$E31
// FUNCTION: STBC 0x004ddbe0 _$E30
// FUNCTION: STBC 0x004ddbf0 _$E38
// FUNCTION: STBC 0x004ddc00 _$E35
// FUNCTION: STBC 0x004ddc10 _$E37
// FUNCTION: STBC 0x004ddc20 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004ddc60 _$E52
// FUNCTION: STBC 0x004ddc70 _$E51
// FUNCTION: STBC 0x004ddc80 _$E56
// FUNCTION: STBC 0x004ddc90 _$E55
// FUNCTION: STBC 0x004ddca0 _$E60
// FUNCTION: STBC 0x004ddcb0 _$E59
// FUNCTION: STBC 0x004ddcc0 _$E64
// FUNCTION: STBC 0x004ddcd0 _$E63
// FUNCTION: STBC 0x004ddce0 _$E68
// FUNCTION: STBC 0x004ddcf0 _$E67
// FUNCTION: STBC 0x004ddd00 _$E90
// FUNCTION: STBC 0x004ddd10 _$E89
// FUNCTION: STBC 0x004ddd20 _$E103
// FUNCTION: STBC 0x004ddd30 _$E102
// FUNCTION: STBC 0x004ddd40 _$E107
// FUNCTION: STBC 0x004ddd50 _$E106
// FUNCTION: STBC 0x004ddd60 _$E111
// FUNCTION: STBC 0x004ddd70 _$E110
// FUNCTION: STBC 0x004ddd80 _$E118
// FUNCTION: STBC 0x004ddd90 _$E117
// FUNCTION: STBC 0x004ddda0 _$E122
// FUNCTION: STBC 0x004dddb0 _$E121
// FUNCTION: STBC 0x004dddc0 _$E128
// FUNCTION: STBC 0x004dddd0 _$E127
// FUNCTION: STBC 0x004dddf0 _$E161
// FUNCTION: STBC 0x004dde00 _$E160
// FUNCTION: STBC 0x004dde10 _$E174
// FUNCTION: STBC 0x004dde20 _$E173
// FUNCTION: STBC 0x004dde30 _$E225
// FUNCTION: STBC 0x004dde40 _$E224
// FUNCTION: STBC 0x004dde50 _$E200
// FUNCTION: STBC 0x004dde60 _$E199
// FUNCTION: STBC 0x004dde70 _$E135
// FUNCTION: STBC 0x004dde80 _$E134
// FUNCTION: STBC 0x004dde90 _$E140
// FUNCTION: STBC 0x004ddea0 _$E139
// FUNCTION: STBC 0x004ddeb0 _$E145
// FUNCTION: STBC 0x004ddec0 _$E144
// FUNCTION: STBC 0x004dded0 _$E195
// FUNCTION: STBC 0x004ddee0 _$E194
// FUNCTION: STBC 0x004ddef0 _$E150
// FUNCTION: STBC 0x004ddf00 _$E149

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004dd1f0 _$E408
// FUNCTION: STBC 0x004dd200 _$E404
// FUNCTION: STBC 0x004dd220 _$E407
// FUNCTION: STBC 0x004dd230 _$E405
// DATA: STBC 0x985F18 ?rtti@DisruptorGraphic@@2VNiRTTI@@B
const NiRTTI DisruptorGraphic::rtti( "DisruptorGraphic", &TGFuzzyTriShape::rtti );

// The bolt's profile: the tip, the rings' positions along the axis, in 55ths
// of the length from the tail, and their radii, in 13ths of the radius, and
// the tail (invented names).
const int		RING_COUNT = 4;
const int		PROFILE_COUNT = RING_COUNT + 2;

/*
================
DisruptorGraphic::DisruptorGraphic

The shell is a tip, four rings of segments vertices and a tail along the
bolt's axis (y), in the shell colour; the core is the same shape, scaled
around the axis by coreRadiusScale and along it by coreLengthScale about
the shell's tip, in the core colour. Each is closed by a fan at the tip, the
quads between the rings, and a fan at the tail. The shape draws its vertex
colours unlit and blended additively, without writing depth or fog.
================
*/
// FUNCTION: STBC 0x004dd250
// PARKED: complete; left: one one-instruction schedule shift (an 81-tuple region cut: retail has one more tuple without code before the tip vertex; parentheses around the half length give it) and the operand order of ring * segments in the shell loop (the ring temporary needs a hash number about 22 higher)
DisruptorGraphic::DisruptorGraphic( TGColorA *shellColor, TGColorA *coreColor, int segments, float length, float radius,
									float coreRadiusScale, float coreLengthScale ) :
	TGFuzzyTriShape( segments * 8 + 4, new NiPoint3[segments * 8 + 4], NULL, new NiColorA[segments * 8 + 4], NULL, segments * 16,
					 new unsigned short[segments * 48] ) {
	NiTriShapeData *data = GetShapeData();
	NiPoint3 *vertices = data->GetVertices();
	NiColorA *colors = data->GetColors();
	unsigned short *triangles = data->GetTriList();

	float halfLength = length * 0.5f;
	// tip, rings, tail: the rings 0.4, 1.5, 4 and 15 back from the tip of a
	// 55-long beam, and radii 0.5, 1 and 0.85 of 1.3 (retail's folded
	// constants are these quotients, not 54.6 / 55 or 8.5 / 13, one ulp away)
	float profileY[PROFILE_COUNT];
	profileY[0] = length - halfLength;
	profileY[1] = length * ( 1.0f - 0.4f / 55.0f ) - halfLength;
	profileY[2] = length * ( 1.0f - 1.5f / 55.0f ) - halfLength;
	profileY[3] = length * ( 1.0f - 4.0f / 55.0f ) - halfLength;
	profileY[4] = length * ( 1.0f - 15.0f / 55.0f ) - halfLength;
	profileY[5] = -halfLength;
	float profileRadius[PROFILE_COUNT];
	profileRadius[0] = 0.0f;
	profileRadius[1] = radius * ( 0.5f / 1.3f );
	profileRadius[2] = radius * ( 1.0f / 1.3f );
	profileRadius[3] = radius;
	profileRadius[4] = radius * ( 0.85f / 1.3f );
	profileRadius[5] = 0.0f;
	float coreOffset = ( 1.0f - coreLengthScale ) * halfLength;

	int k = 0;
	int coreTip = segments * 4 + 2;

	vertices[0] = NiPoint3( 0.0f, profileY[0], 0.0f );
	colors[0] = *shellColor;
	vertices[coreTip] = NiPoint3( 0.0f, profileY[0] * coreLengthScale + coreOffset, 0.0f );
	colors[coreTip] = *coreColor;
	int shellTail = segments * 4 + 1;
	vertices[shellTail] = NiPoint3( 0.0f, profileY[PROFILE_COUNT - 1], 0.0f );
	colors[shellTail] = *shellColor;
	vertices[coreTip + shellTail] = NiPoint3( 0.0f, profileY[PROFILE_COUNT - 1] * coreLengthScale + coreOffset, 0.0f );
	colors[coreTip + shellTail] = *coreColor;

	int i;
	int next;
	float step = NI_TWO_PI / segments;
	for ( i = 0; i < segments; i++ ) {
		float angle = i * step;
		float c = cos( angle );
		float s = sin( angle );
		for ( int ring = 0; ring < RING_COUNT; ring++ ) {
			int shellIndex = 1 + ring * segments + i;
			int coreIndex = coreTip + 1 + ring * segments + i;
			vertices[shellIndex] = NiPoint3( c * profileRadius[ring + 1], profileY[ring + 1], s * profileRadius[ring + 1] );
			colors[shellIndex] = *shellColor;
			vertices[coreIndex] = NiPoint3( c * profileRadius[ring + 1] * coreRadiusScale, coreLengthScale * profileY[ring + 1] + coreOffset,
										   s * profileRadius[ring + 1] * coreRadiusScale );
			colors[coreIndex] = *coreColor;
		}
	}

	for ( i = 0; i < segments; i++ ) {
		triangles[k++] = 0;
		next = ( i + 1 ) % segments;
		triangles[k++] = next + 1;
		triangles[k++] = i + 1;
		for ( int ring = 1; ring < RING_COUNT; ring++ ) {
			triangles[k++] = i + 1 + ( ring - 1 ) * segments;
			triangles[k++] = next + 1 + ( ring - 1 ) * segments;
			triangles[k++] = next + 1 + ring * segments;
			triangles[k++] = i + 1 + ring * segments;
			triangles[k++] = i + 1 + ( ring - 1 ) * segments;
			triangles[k++] = next + 1 + ring * segments;
		}
		triangles[k++] = shellTail;
		triangles[k++] = shellTail - next - 1;
		triangles[k++] = shellTail - i - 1;
	}
	for ( i = 0; i < segments; i++ ) {
		triangles[k++] = coreTip;
		next = ( i + 1 ) % segments;
		triangles[k++] = next + 1 + coreTip;
		triangles[k++] = i + 1 + coreTip;
		for ( int ring = 1; ring < RING_COUNT; ring++ ) {
			triangles[k++] = i + 1 + ( ring - 1 ) * segments + coreTip;
			triangles[k++] = next + 1 + ( ring - 1 ) * segments + coreTip;
			triangles[k++] = next + 1 + ring * segments + coreTip;
			triangles[k++] = i + 1 + ring * segments + coreTip;
			triangles[k++] = i + 1 + ( ring - 1 ) * segments + coreTip;
			triangles[k++] = next + 1 + ring * segments + coreTip;
		}
		triangles[k++] = coreTip + shellTail;
		triangles[k++] = coreTip + shellTail - next - 1;
		triangles[k++] = coreTip + shellTail - i - 1;
	}

	GetShapeData()->CalculateNormals();
	GetShapeData()->bound.needUpdate = true;

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	AttachProperty( vertexColor );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	AttachProperty( zBuffer );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );
	AttachProperty( alpha );

	NiFogProperty *fog = new NiFogProperty;
	fog->SetFog( false );
	AttachProperty( fog );

	UpdateProperties();
}

/*
================
DisruptorGraphic::~DisruptorGraphic
================
*/
// FUNCTION: STBC 0x004ddb80
DisruptorGraphic::~DisruptorGraphic() {
}
