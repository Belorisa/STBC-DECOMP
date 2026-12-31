// NiBezierPatchEvaluate.cpp -- NiBezierPatch's evaluation at the parameters (invented file name)
//
// Retail keeps these in a unit of their own (0x8511E0-0x8540F0), after
// NiBezierCylinder's, with its <iostream> quads, locale pair, registrations
// and the inline copies UpdateWorldSets calls (NiTSimpleArray::GetAt, the
// NiAVObject world getters).

#include "NiRTLib.h"
#include "NiCamera.h"
#include "NiNode.h"
#include "NiDynamicEffect.h"
#include "NiTriBasedGeom.h"
// last, as in NiBezierPatch.cpp: retail's run is the same, class for class
#include "NiBezierPatch.h"
#include "NiTriShapeDynamicData.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00854150 _$E72
// FUNCTION: STBC 0x00854160 _$E76
// FUNCTION: STBC 0x00854170 _$E80
// FUNCTION: STBC 0x00854180 _$E84
// FUNCTION: STBC 0x00854190 _$E88
// FUNCTION: STBC 0x008541d0 _$E94
// FUNCTION: STBC 0x00854210 _$E98
// FUNCTION: STBC 0x00854240 _$E109
// FUNCTION: STBC 0x00854250 _$E123
// FUNCTION: STBC 0x00854260 _$E128
// FUNCTION: STBC 0x00854270 _$E137
// FUNCTION: STBC 0x00854280 _$E141
// FUNCTION: STBC 0x00854290 _$E148
// FUNCTION: STBC 0x008542a0 _$E155
// FUNCTION: STBC 0x008542b0 _$E160
// FUNCTION: STBC 0x008542c0 _$E169
// FUNCTION: STBC 0x008542d0 _$E173
// FUNCTION: STBC 0x008542e0 _$E180
// FUNCTION: STBC 0x008542f0 _$E184
// FUNCTION: STBC 0x00854300 _$E188
// FUNCTION: STBC 0x00854310 _$E193

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x008540f0 _$E17
// FUNCTION: STBC 0x00854110 _$E15
// FUNCTION: STBC 0x00854120 _$E23
// FUNCTION: STBC 0x00854140 _$E21
// FUNCTION: STBC 0x00854220 _$E214


/*
================
NiBezierPatch::AddVertex

Does slot 43, then the function chosen for the sets the patch has, and
returns the index of the vertex it added.
================
*/
// FUNCTION: STBC 0x8511E0
unsigned int NiBezierPatch::AddVertex( float u, float v ) {
	ComputeWeights( u, v );
	return ( this->*evaluator )( u, v );
}

/*
================
NiBezierPatch::UpdateWorldSets

Carries the tessellated positions, and the normals when the patch has
them, into world space, and marks the world sets current.
================
*/
// FUNCTION: STBC 0x851210
void NiBezierPatch::UpdateWorldSets() {
	unsigned short i;

	worldPositions->RemoveAll();
	for ( i = 0; i < vertexCount; i++ ) {
		worldPositions->Add( GetWorldScale() * ( GetWorldRotate() * positions->GetAt( i ) ) + GetWorldTranslate() );
	}
	if ( normals ) {
		worldNormals->RemoveAll();
		for ( i = 0; i < vertexCount; i++ ) {
			worldNormals->Add( GetWorldRotate() * normals->GetAt( i ) );
		}
	}
	worldSetsStale = false;
}

/*
================
NiBezierPatch::EvaluateP

The position at the parameters: the control points weighted by slot 43's
weights.
================
*/
// FUNCTION: STBC 0x851330
unsigned int NiBezierPatch::EvaluateP( float u, float v ) {
	int i;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	float weight = weights[0];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
	}
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluatePT

The position and the texture coordinates of each set at the parameters.
================
*/
// FUNCTION: STBC 0x851400
unsigned int NiBezierPatch::EvaluatePT( float u, float v ) {
	int i;
	unsigned short set;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	NiPoint2 texture;
	float weight = weights[0];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[i + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	delete [] coords;
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluatePC

The position and the colour at the parameters. The SDK's debug copy
(AnimOnly.exe 0x4F7CD9) has these statements and declarations in this order.
================
*/
// FUNCTION: STBC 0x851620
unsigned int NiBezierPatch::EvaluatePC( float u, float v ) {
	int i;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	float weight = weights[0];
	NiColorA color = weight * ctrlColor[0];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
		color += weight * ctrlColor[i];
	}
	vertexColors->Add( color );
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluatePTC

The position, the colour and the texture coordinates of each set at the
parameters.
================
*/
// FUNCTION: STBC 0x851840
unsigned int NiBezierPatch::EvaluatePTC( float u, float v ) {
	int i;
	unsigned short set;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	NiPoint2 texture;
	float weight = weights[0];
	NiColorA color = weight * ctrlColor[0];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
		color += weight * ctrlColor[i];
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[i + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	vertexColors->Add( color );
	delete [] coords;
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluatePN

The position and the normal at the parameters: the normal is the unit
cross product of the surface's tangents along the two parameters, summed
from the derivative weights.
================
*/
// FUNCTION: STBC 0x851B80
unsigned int NiBezierPatch::EvaluatePN( float u, float v ) {
	int i;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
	}
	normals->Add( uTangent.UnitCross( vTangent ) );
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluatePNT

The position, the normal and the texture coordinates of each set at the
parameters.
================
*/
// FUNCTION: STBC 0x851D90
unsigned int NiBezierPatch::EvaluatePNT( float u, float v ) {
	int i;
	unsigned short set;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	NiPoint2 texture;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[i + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	normals->Add( uTangent.UnitCross( vTangent ) );
	delete [] coords;
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluatePNC

The position, the colour and the normal at the parameters. The SDK's debug
copy (AnimOnly.exe 0x4F8862) has these statements in this order, each vertex
component read once into a float local.
================
*/
// FUNCTION: STBC 0x852130
unsigned int NiBezierPatch::EvaluatePNC( float u, float v ) {
	int i;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	NiColorA color = weight * ctrlColor[0];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
		color += weight * ctrlColor[i];
	}
	vertexColors->Add( color );
	normals->Add( uTangent.UnitCross( vTangent ) );
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluatePNTC

The position, the colour, the normal and the texture coordinates of each
set at the parameters. The SDK's debug copy (AnimOnly.exe 0x4F8ADC) has these
statements in this order.
================
*/
// FUNCTION: STBC 0x8524D0
unsigned int NiBezierPatch::EvaluatePNTC( float u, float v ) {
	int i;
	unsigned short set;

	NiPoint3 vertex = ctrlPoint[0];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	NiPoint2 texture;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	NiColorA color = weight * ctrlColor[0];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[i];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
		color += weight * ctrlColor[i];
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[i + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	vertexColors->Add( color );
	normals->Add( uTangent.UnitCross( vTangent ) );
	delete [] coords;
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedP

As EvaluateP, for a patch that reaches its control points through
the index table ctrlIndex.
================
*/
// FUNCTION: STBC 0x852980
unsigned int NiBezierPatch::EvaluateIndexedP( float u, float v ) {
	int i;

	NiPoint3 vertex = ctrlPoint[ctrlIndex[0]];
	NiPoint3 position;
	float weight = weights[0];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	for ( i = 1; i < controlPointCount; i++ ) {
		vertex = ctrlPoint[ctrlIndex[i]];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
	}
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedPT

As EvaluatePT, through the index table ctrlIndex.
================
*/
// FUNCTION: STBC 0x852A80
unsigned int NiBezierPatch::EvaluateIndexedPT( float u, float v ) {
	int i;
	unsigned short set;

	unsigned short index = ctrlIndex[0];
	NiPoint3 vertex = ctrlPoint[index];
	NiPoint3 position;
	NiPoint2 texture;
	float weight = weights[0];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[index + set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		index = ctrlIndex[i];
		vertex = ctrlPoint[index];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[index + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	delete [] coords;
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedPC

As EvaluatePC, through the index table ctrlIndex. The SDK's debug copy
(AnimOnly.exe 0x4F94B0) has these statements in this order.
================
*/
// FUNCTION: STBC 0x852CD0
unsigned int NiBezierPatch::EvaluateIndexedPC( float u, float v ) {
	int i;

	unsigned short index = ctrlIndex[0];
	NiPoint3 vertex = ctrlPoint[index];
	NiPoint3 position;
	float weight = weights[0];
	NiColorA color = weight * ctrlColor[index];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	for ( i = 1; i < controlPointCount; i++ ) {
		index = ctrlIndex[i];
		vertex = ctrlPoint[index];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
		color += weight * ctrlColor[index];
	}
	vertexColors->Add( color );
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedPTC

As EvaluatePTC, through the index table ctrlIndex.
================
*/
// FUNCTION: STBC 0x852F00
unsigned int NiBezierPatch::EvaluateIndexedPTC( float u, float v ) {
	int i;
	unsigned short set;

	unsigned short index = ctrlIndex[0];
	NiPoint3 vertex = ctrlPoint[index];
	NiPoint3 position;
	NiPoint2 texture;
	float weight = weights[0];
	NiColorA color = weight * ctrlColor[index];
	position.x = weight * vertex.x;
	position.y = weight * vertex.y;
	position.z = weight * vertex.z;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[index + set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		index = ctrlIndex[i];
		vertex = ctrlPoint[index];
		weight = weights[i];
		position.x += weight * vertex.x;
		position.y += weight * vertex.y;
		position.z += weight * vertex.z;
		color += weight * ctrlColor[index];
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[index + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	vertexColors->Add( color );
	delete [] coords;
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedPN

As EvaluatePN, through the index table ctrlIndex.
================
*/
// FUNCTION: STBC 0x853260
unsigned int NiBezierPatch::EvaluateIndexedPN( float u, float v ) {
	int i;

	unsigned short index = ctrlIndex[0];
	NiPoint3 vertex = ctrlPoint[index];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	for ( i = 1; i < controlPointCount; i++ ) {
		index = ctrlIndex[i];
		vertex = ctrlPoint[index];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
	}
	normals->Add( uTangent.UnitCross( vTangent ) );
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedPNT

As EvaluatePNT, through the index table ctrlIndex.
================
*/
// FUNCTION: STBC 0x8534B0
unsigned int NiBezierPatch::EvaluateIndexedPNT( float u, float v ) {
	int i;
	unsigned short set;

	unsigned short index = ctrlIndex[0];
	NiPoint3 vertex = ctrlPoint[index];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	NiPoint2 texture;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[index + set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		index = ctrlIndex[i];
		vertex = ctrlPoint[index];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[index + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	normals->Add( uTangent.UnitCross( vTangent ) );
	delete [] coords;
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedPNC

As EvaluatePNC, through the index table ctrlIndex. The SDK's debug copy
(AnimOnly.exe 0x4FA1B8) has these statements in this order, each vertex
component read once into a float local.
================
*/
// FUNCTION: STBC 0x853870
unsigned int NiBezierPatch::EvaluateIndexedPNC( float u, float v ) {
	int i;

	unsigned short index = ctrlIndex[0];
	NiPoint3 vertex = ctrlPoint[index];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	NiColorA color = weight * ctrlColor[index];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	for ( i = 1; i < controlPointCount; i++ ) {
		index = ctrlIndex[i];
		vertex = ctrlPoint[index];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
		color += weight * ctrlColor[index];
	}
	vertexColors->Add( color );
	normals->Add( uTangent.UnitCross( vTangent ) );
	return positions->Add( position );
}

/*
================
NiBezierPatch::EvaluateIndexedPNTC

As EvaluatePNTC, through the index table ctrlIndex. The SDK's debug copy
(AnimOnly.exe 0x4FA47A) has these statements in this order.
================
*/
// FUNCTION: STBC 0x853C20
unsigned int NiBezierPatch::EvaluateIndexedPNTC( float u, float v ) {
	int i;
	unsigned short set;

	unsigned short index = ctrlIndex[0];
	NiPoint3 vertex = ctrlPoint[index];
	NiPoint3 position;
	NiPoint3 uTangent;
	NiPoint3 vTangent;
	NiPoint2 texture;
	float weight = weights[0];
	float uWeight = duWeight[0];
	float vWeight = dvWeight[0];
	NiColorA color = weight * ctrlColor[index];
	float component;	// (name invented)
	component = vertex.x;
	position.x = weight * component;
	uTangent.x = uWeight * component;
	vTangent.x = vWeight * component;
	component = vertex.y;
	position.y = weight * component;
	uTangent.y = uWeight * component;
	vTangent.y = vWeight * component;
	component = vertex.z;
	position.z = weight * component;
	uTangent.z = uWeight * component;
	vTangent.z = vWeight * component;
	NiPoint2 *coords = new NiPoint2[textureSets];
	for ( set = 0; set < textureSets; set++ ) {
		texture = ctrlTexture[index + set * ctrlArraySize];
		coords[set].x = weight * texture.x;
		coords[set].y = weight * texture.y;
	}
	for ( i = 1; i < controlPointCount; i++ ) {
		index = ctrlIndex[i];
		vertex = ctrlPoint[index];
		weight = weights[i];
		uWeight = duWeight[i];
		vWeight = dvWeight[i];
		component = vertex.x;
		position.x += weight * component;
		uTangent.x += uWeight * component;
		vTangent.x += vWeight * component;
		component = vertex.y;
		position.y += weight * component;
		uTangent.y += uWeight * component;
		vTangent.y += vWeight * component;
		component = vertex.z;
		position.z += weight * component;
		uTangent.z += uWeight * component;
		vTangent.z += vWeight * component;
		color += weight * ctrlColor[index];
		for ( set = 0; set < textureSets; set++ ) {
			texture = ctrlTexture[index + set * ctrlArraySize];
			coords[set].x += weight * texture.x;
			coords[set].y += weight * texture.y;
		}
	}
	for ( set = 0; set < textureSets; set++ ) {
		textureCoordinates->Add( set, coords[set] );
	}
	vertexColors->Add( color );
	normals->Add( uTangent.UnitCross( vTangent ) );
	delete [] coords;
	return positions->Add( position );
}
