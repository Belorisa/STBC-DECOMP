/*
===============================================================================

	TriShapeParticles.cpp

	TriShapeParticles and TriShapeOrientedParticles. Retail keeps the two
	classes in one object: one .CRT$XCU list (entries 7924-7951, closed by
	the one locale-id pair at 0x4FB380) holds both NiRTTIs' initialisers and
	the <iostream> quad, and its .text runs from TriShapeParticles' NiRTTI
	at 0x4F93F0 through TriShapeOrientedParticles' code to the trailing run
	ending at 0x4FB6C0. The file's name is invented (unit name invented),
	after the first class it defines.

===============================================================================
*/

#include <iostream>
#include <string.h>
#include "TriShapeParticles.h"
#include "TriShapeOrientedParticles.h"
#include "NiCamera.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The class's NiRTTI: its dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x004f93f0 _$E281
// FUNCTION: STBC 0x004f9400 _$E277
// FUNCTION: STBC 0x004f9420 _$E280
// FUNCTION: STBC 0x004f9430 _$E278
// DATA: STBC 0x986B50 ?rtti@TriShapeParticlesData@@2VNiRTTI@@B
const NiRTTI TriShapeParticlesData::rtti( "TriShapeParticlesData", &NiTriShapeDynamicData::rtti );

// The class's NiRTTI: its dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x004f9450 _$E286
// FUNCTION: STBC 0x004f9460 _$E283
// FUNCTION: STBC 0x004f9480 _$E285
// FUNCTION: STBC 0x004f9490 _$E284
// DATA: STBC 0x986B30 ?rtti@TriShapeParticles@@2VNiRTTI@@B
const NiRTTI TriShapeParticles::rtti( "TriShapeParticles", &NiTriShape::rtti );

/*
================
TriShapeParticles::TriShapeParticles

Builds the data for the particle count, with the per-particle arrays the
flags ask for.
================
*/
// FUNCTION: STBC 0x004f94b0 ??0TriShapeParticles@@QAE@G_N000@Z
TriShapeParticles::TriShapeParticles( unsigned short particleCount, bool hasNormals, bool hasColors, bool hasSizes, bool hasTextures )
	: NiTriShape( new TriShapeParticlesData( particleCount,
		hasNormals ? new NiPoint3[particleCount] : NULL,
		hasColors ? new NiColorA[particleCount] : NULL,
		hasTextures ? new NiPoint2[particleCount * 4] : NULL,
		hasSizes ? new float[particleCount] : NULL ) ) {
	size = 1.0f;
	BuildTriangleList();
}

/*
================
TriShapeParticlesData::TriShapeParticlesData

Four vertices and two triangles per particle, none of them active yet.
Takes ownership of the arrays.
================
*/
// FUNCTION: STBC 0x004f9630
TriShapeParticlesData::TriShapeParticlesData( unsigned short particleCount, NiPoint3 *particleNormals_, NiColorA *particleColors_, NiPoint2 *textures_, float *sizes_ )
	: NiTriShapeDynamicData( particleCount * 4, new NiPoint3[particleCount * 4],
		particleNormals_ ? new NiPoint3[particleCount * 4] : NULL,
		particleColors_ ? new NiColorA[particleCount * 4] : NULL,
		textures_, particleCount * 2, new unsigned short[particleCount * 6], 0, 0 ),
	sizes( sizes_ ), positions( new NiPoint3[particleCount] ), particleColors( particleColors_ ), particleNormals( particleNormals_ ) {
}

/*
================
TriShapeParticles::GetParticleCount
================
*/
// FUNCTION: STBC 0x004f9810
unsigned int TriShapeParticles::GetParticleCount() {
	return modelData->GetVertexCount() / 4;
}

/*
================
TriShapeParticles::TriShapeParticles
================
*/
// FUNCTION: STBC 0x004f9830 ??0TriShapeParticles@@QAE@PAVTriShapeParticlesData@@@Z
TriShapeParticles::TriShapeParticles( TriShapeParticlesData *data ) : NiTriShape( data ) {
	if ( data ) {
		BuildTriangleList();
	}
	size = 1.0f;
}

/*
================
TriShapeParticles::CreateClone
================
*/
// FUNCTION: STBC 0x004f9890
NiObject *TriShapeParticles::CreateClone() {
	TriShapeParticles *clone = new TriShapeParticles( NULL );
	CopyMembers( clone );
	return clone;
}

/*
================
TriShapeParticles::CopyMembers

The copy gets new data of the same shape; only the texture coordinates are
copied over.
================
*/
// FUNCTION: STBC 0x004f9900
void TriShapeParticles::CopyMembers( TriShapeParticles *dest ) {
	NiTriShape::CopyMembers( dest );
	unsigned int count = GetParticleCount();
	dest->SetModelData( CreateData() );
	dest->size = size;
	// BUG: builds this shape's triangle list, not the copy's, which keeps the new data's uninitialised list
	BuildTriangleList();
	if ( modelData->GetTextures() && dest->modelData->GetTextures() ) {
		// BUG: copies one coordinate per particle where each has four
		memcpy( dest->modelData->GetTextures(), modelData->GetTextures(), count * sizeof( NiPoint2 ) );
	}
	BuildTriangleList();
}

/*
================
TriShapeParticles::CreateData
================
*/
// FUNCTION: STBC 0x004f9980
TriShapeParticlesData *TriShapeParticles::CreateData() {
	unsigned int count = GetParticleCount();
	return new TriShapeParticlesData( count,
		GetParticleNormals() ? new NiPoint3[count] : NULL,
		GetParticleColors() ? new NiColorA[count] : NULL,
		modelData->GetTextures() ? new NiPoint2[count * 4] : NULL,
		GetSizes() ? new float[count] : NULL );
}

/*
================
TriShapeParticles::BuildTriangleList
================
*/
// FUNCTION: STBC 0x004f9ad0
void TriShapeParticles::BuildTriangleList() {
	TriShapeParticlesData *data = GetParticleData();
	unsigned short *triList = data->GetTriList();
	int length = data->GetTriListLength();
	unsigned short vertex = 0;
	for ( int i = 0; i < length; i += 6 ) {
		triList[i] = vertex;
		triList[i + 1] = vertex + 1;
		triList[i + 2] = vertex + 2;
		triList[i + 3] = vertex;
		triList[i + 4] = vertex + 2;
		triList[i + 5] = vertex + 3;
		vertex += 4;
	}
}

/*
================
TriShapeParticles::SetTextureCoordinates

Gives each particle's quad the whole texture: its four corners take (0, 1),
(1, 1), (1, 0) and (0, 0) in turn.
================
*/
// FUNCTION: STBC 0x004f9b30
void TriShapeParticles::SetTextureCoordinates() {
	NiPoint2 *textures = modelData->GetTextures();
	if ( textures ) {
		int i = 0;
		int count = modelData->GetVertexCount();
		while ( i < count ) {
			textures[i++] = NiPoint2::UNIT_Y;
			textures[i++] = NiPoint2::UNIT_Y + NiPoint2::UNIT_X;
			textures[i++] = NiPoint2::UNIT_X;
			textures[i++] = NiPoint2::ZERO;
		}
	}
}

/*
================
TriShapeParticles::SetActiveParticleCount
================
*/
// FUNCTION: STBC 0x004f9be0
void TriShapeParticles::SetActiveParticleCount( unsigned short count ) {
	GetParticleData()->SetActiveTriangleCount( count * 2 );
	GetParticleData()->SetActiveVertexCount( count * 4 );
	modelData->GetBound().unknown10 = true;
}

/*
================
TriShapeParticles::GetActiveParticleCount
================
*/
// FUNCTION: STBC 0x004f9c20
unsigned short TriShapeParticles::GetActiveParticleCount() {
	return ( (TriShapeParticlesData *)GetPackedModelData() )->GetActiveTriangleCount() / 2;
}

/*
================
TriShapeParticles::GetPositions
================
*/
// FUNCTION: STBC 0x004f9c40
NiPoint3 *TriShapeParticles::GetPositions() {
	return GetParticleData()->positions;
}

/*
================
TriShapeParticles::GetSizes
================
*/
// FUNCTION: STBC 0x004f9c50
float *TriShapeParticles::GetSizes() {
	return GetParticleData()->sizes;
}

/*
================
TriShapeParticles::GetParticleColors
================
*/
// FUNCTION: STBC 0x004f9c60
NiColorA *TriShapeParticles::GetParticleColors() {
	return GetParticleData()->particleColors;
}

/*
================
TriShapeParticles::GetParticleNormals
================
*/
// FUNCTION: STBC 0x004f9c70
NiPoint3 *TriShapeParticles::GetParticleNormals() {
	return GetParticleData()->particleNormals;
}

/*
================
TriShapeParticles::UpdateQuads

The camera's axes are brought into model space; each quad is centred half
its size behind its particle, towards the camera, and spans the size
along the camera's up and right axes.
================
*/
// FUNCTION: STBC 0x004f9c80
// PARKED: inline budget: retail expands one more NiPoint3 constructor (c2trace [8.1], direction * worldRotate: needs 1 fewer inline site from there on); spellings with one GetColors/GetNormals site lose the arrays' load order
void TriShapeParticles::UpdateQuads( NiCamera *camera ) {
	unsigned short count = GetActiveParticleCount();
	if ( count == 0 ) {
		return;
	}
	TriShapeParticlesData *data = GetParticleData();
	NiPoint3 *positions = data->positions;
	float *sizes = data->sizes;
	NiPoint3 *vertices = data->GetVertices();
	NiPoint3 up = camera->GetWorldUpVector() * worldRotate;
	NiPoint3 right = camera->GetWorldRightVector() * worldRotate;
	NiPoint3 direction = camera->GetWorldDirection() * worldRotate;
	unsigned short i;
	unsigned short vertex;
	if ( sizes ) {
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			float halfSize = sizes[i] * 0.5f;
			NiPoint3 upOffset = up * halfSize;
			NiPoint3 rightOffset = right * halfSize;
			NiPoint3 center = positions[i] - direction * halfSize;
			vertices[vertex] = center;
			vertices[vertex] -= upOffset;
			vertices[vertex] -= rightOffset;
			vertex++;
			vertices[vertex] = center;
			vertices[vertex] -= upOffset;
			vertices[vertex] += rightOffset;
			vertex++;
			vertices[vertex] = center;
			vertices[vertex] += upOffset;
			vertices[vertex] += rightOffset;
			vertex++;
			vertices[vertex] = center;
			vertices[vertex] += upOffset;
			vertices[vertex] -= rightOffset;
			vertex++;
		}
	} else {
		float halfSize = size * 0.5f;
		NiPoint3 upOffset = up * halfSize;
		NiPoint3 rightOffset = right * halfSize;
		NiPoint3 directionOffset = direction * halfSize;
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			NiPoint3 center = positions[i] - directionOffset;
			vertices[vertex] = center;
			vertices[vertex] -= upOffset;
			vertices[vertex] -= rightOffset;
			vertex++;
			vertices[vertex] = center;
			vertices[vertex] -= upOffset;
			vertices[vertex] += rightOffset;
			vertex++;
			vertices[vertex] = center;
			vertices[vertex] += upOffset;
			vertices[vertex] += rightOffset;
			vertex++;
			vertices[vertex] = center;
			vertices[vertex] += upOffset;
			vertices[vertex] -= rightOffset;
			vertex++;
		}
	}
	if ( data->particleColors && data->GetColors() ) {
		NiColorA *particleColors = data->particleColors;
		NiColorA *colors = data->GetColors();
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			colors[vertex++] = particleColors[i];
			colors[vertex++] = particleColors[i];
			colors[vertex++] = particleColors[i];
			colors[vertex++] = particleColors[i];
		}
	}
	if ( data->particleNormals && data->GetNormals() ) {
		NiPoint3 *particleNormals = data->particleNormals;
		NiPoint3 *normals = data->GetNormals();
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			normals[vertex++] = particleNormals[i];
			normals[vertex++] = particleNormals[i];
			normals[vertex++] = particleNormals[i];
			normals[vertex++] = particleNormals[i];
		}
	}
	modelData->IncRevisionID();
}

/*
================
TriShapeParticles::InvalidateBound
================
*/
// FUNCTION: STBC 0x004fa320
void TriShapeParticles::InvalidateBound() {
	modelData->GetBound().unknown10 = true;
}

/*
================
TriShapeParticles::OnPreDisplay
================
*/
// FUNCTION: STBC 0x004fa330
void TriShapeParticles::OnPreDisplay( NiCamera *camera ) {
	UpdateQuads( camera );
	NiGeometry::OnPreDisplay( camera );
}

/*
================
TriShapeParticles::UpdateWorldBound
================
*/
// FUNCTION: STBC 0x004fa350
void TriShapeParticles::UpdateWorldBound() {
	NiBound &modelBound = modelData->GetBound();
	if ( modelBound.unknown10 ) {
		modelBound.ComputeFromData( GetActiveParticleCount(), GetPositions() );
	}
	worldBound.Update( modelBound, worldRotate, worldTranslate, worldScale );
}

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004fb380 _$E323
// FUNCTION: STBC 0x004fb3a0 _$E322

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004fb2c0 _$E32
// FUNCTION: STBC 0x004fb2d0 _$E29
// FUNCTION: STBC 0x004fb2e0 _$E31
// FUNCTION: STBC 0x004fb2f0 _$E30
// FUNCTION: STBC 0x004fb300 _$E38
// FUNCTION: STBC 0x004fb310 _$E35
// FUNCTION: STBC 0x004fb320 _$E37
// FUNCTION: STBC 0x004fb330 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004fb340 _$E52
// FUNCTION: STBC 0x004fb350 _$E51
// FUNCTION: STBC 0x004fb360 _$E56
// FUNCTION: STBC 0x004fb370 _$E55
// FUNCTION: STBC 0x004fb3b0 _$E60
// FUNCTION: STBC 0x004fb3c0 _$E59
// FUNCTION: STBC 0x004fb3d0 _$E64
// FUNCTION: STBC 0x004fb3e0 _$E63
// FUNCTION: STBC 0x004fb3f0 _$E68
// FUNCTION: STBC 0x004fb400 _$E67
// FUNCTION: STBC 0x004fb410 _$E90
// FUNCTION: STBC 0x004fb420 _$E89
// FUNCTION: STBC 0x004fb430 _$E103
// FUNCTION: STBC 0x004fb440 _$E102
// FUNCTION: STBC 0x004fb460 _$E107
// FUNCTION: STBC 0x004fb470 _$E106
// FUNCTION: STBC 0x004fb480 _$E111
// FUNCTION: STBC 0x004fb490 _$E110
// FUNCTION: STBC 0x004fb4a0 _$E118
// FUNCTION: STBC 0x004fb4b0 _$E117
// FUNCTION: STBC 0x004fb4c0 _$E122
// FUNCTION: STBC 0x004fb4d0 _$E121
// FUNCTION: STBC 0x004fb4e0 _$E128
// FUNCTION: STBC 0x004fb4f0 _$E127
// FUNCTION: STBC 0x004fb590 _$E132
// FUNCTION: STBC 0x004fb5a0 _$E131
// FUNCTION: STBC 0x004fb5d0 _$E140
// FUNCTION: STBC 0x004fb5e0 _$E139
// FUNCTION: STBC 0x004fb5f0 _$E147
// FUNCTION: STBC 0x004fb600 _$E146
// FUNCTION: STBC 0x004fb610 _$E160
// FUNCTION: STBC 0x004fb620 _$E159
// FUNCTION: STBC 0x004fb650 _$E247
// FUNCTION: STBC 0x004fb660 _$E246
// FUNCTION: STBC 0x004fb690 _$E255
// FUNCTION: STBC 0x004fb6a0 _$E254
// FUNCTION: STBC 0x004fb6b0 _$E262
// FUNCTION: STBC 0x004fb6c0 _$E261

// The class's NiRTTI: its dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x004fa3a0 _$E302
// FUNCTION: STBC 0x004fa3b0 _$E298
// FUNCTION: STBC 0x004fa3d0 _$E301
// FUNCTION: STBC 0x004fa3e0 _$E299

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x004fb630 _$E165
// FUNCTION: STBC 0x004fb640 _$E164
// FUNCTION: STBC 0x004fb670 _$E251
// FUNCTION: STBC 0x004fb680 _$E250
// DATA: STBC 0x986B40 ?rtti@TriShapeOrientedParticlesData@@2VNiRTTI@@B
const NiRTTI TriShapeOrientedParticlesData::rtti( "TriShapeOrientedParticlesData", &TriShapeParticlesData::rtti );

// The class's NiRTTI: its dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x004fa400 _$E307
// FUNCTION: STBC 0x004fa410 _$E304
// FUNCTION: STBC 0x004fa430 _$E306
// FUNCTION: STBC 0x004fa440 _$E305
// DATA: STBC 0x986B08 ?rtti@TriShapeOrientedParticles@@2VNiRTTI@@B
const NiRTTI TriShapeOrientedParticles::rtti( "TriShapeOrientedParticles", &TriShapeParticles::rtti );

/*
================
TriShapeOrientedParticles::TriShapeOrientedParticles

Builds the data for the particle count, with the per-particle arrays the
flags ask for.
================
*/
// FUNCTION: STBC 0x004fa460 ??0TriShapeOrientedParticles@@QAE@G_N000@Z
// PARKED: schedule: retail stores the vptr before the two size stores, this build after them (body, init list, setter and order tried)
TriShapeOrientedParticles::TriShapeOrientedParticles( unsigned short particleCount, bool hasNormals, bool hasColors, bool hasDimensions, bool hasTextures )
	: TriShapeParticles( new TriShapeOrientedParticlesData( particleCount,
		hasNormals ? new NiPoint3[particleCount] : NULL,
		hasColors ? new NiColorA[particleCount] : NULL,
		hasTextures ? new NiPoint2[particleCount * 4] : NULL,
		hasDimensions ? new NiPoint2[particleCount] : NULL ) ) {
	width = 1.0f;
	length = 1.0f;
}

/*
================
TriShapeOrientedParticlesData::TriShapeOrientedParticlesData

TriShapeParticlesData's without sizes, and a direction per particle.
Takes ownership of the arrays.
================
*/
// FUNCTION: STBC 0x004fa5f0
TriShapeOrientedParticlesData::TriShapeOrientedParticlesData( unsigned short particleCount, NiPoint3 *particleNormals_, NiColorA *particleColors_, NiPoint2 *textures_, NiPoint2 *dimensions_ )
	: TriShapeParticlesData( particleCount, particleNormals_, particleColors_, textures_, NULL ),
	dimensions( dimensions_ ), directions( new NiPoint3[particleCount] ) {
}

/*
================
TriShapeOrientedParticles::TriShapeOrientedParticles
================
*/
// FUNCTION: STBC 0x004fa710 ??0TriShapeOrientedParticles@@QAE@PAVTriShapeOrientedParticlesData@@@Z
TriShapeOrientedParticles::TriShapeOrientedParticles( TriShapeOrientedParticlesData *data ) : TriShapeParticles( data ) {
	width = 1.0f;
	length = 1.0f;
}

/*
================
TriShapeOrientedParticles::CreateClone
================
*/
// FUNCTION: STBC 0x004fa740
NiObject *TriShapeOrientedParticles::CreateClone() {
	TriShapeOrientedParticles *clone = new TriShapeOrientedParticles( NULL );
	CopyMembers( clone );
	return clone;
}

/*
================
TriShapeOrientedParticles::CopyMembers
================
*/
// FUNCTION: STBC 0x004fa7b0
void TriShapeOrientedParticles::CopyMembers( TriShapeOrientedParticles *dest ) {
	TriShapeParticles::CopyMembers( dest );
	dest->width = width;
	dest->length = length;
}

/*
================
TriShapeOrientedParticles::CreateData
================
*/
// FUNCTION: STBC 0x004fa7e0
TriShapeParticlesData *TriShapeOrientedParticles::CreateData() {
	unsigned int count = GetParticleCount();
	return new TriShapeOrientedParticlesData( count,
		GetParticleNormals() ? new NiPoint3[count] : NULL,
		GetParticleColors() ? new NiColorA[count] : NULL,
		modelData->GetTextures() ? new NiPoint2[count * 4] : NULL,
		GetDimensions() ? new NiPoint2[count] : NULL );
}

/*
================
TriShapeOrientedParticles::GetDirections
================
*/
// FUNCTION: STBC 0x004fa940
NiPoint3 *TriShapeOrientedParticles::GetDirections() {
	return GetOrientedData()->directions;
}

/*
================
TriShapeOrientedParticles::GetDimensions
================
*/
// FUNCTION: STBC 0x004fa950
NiPoint2 *TriShapeOrientedParticles::GetDimensions() {
	return GetOrientedData()->dimensions;
}

/*
================
TriShapeOrientedParticles::UpdateQuads

The camera's axes are brought into model space. Each quad starts at its
particle and runs its length along the particle's direction; its width
lies across the direction, turned to face the camera (the cross product of
the direction with the way to the camera). A direction pointing at the
camera leaves the quad collapsed on its particle.
================
*/
// FUNCTION: STBC 0x004fa960
// PARKED: inline budget: retail inlines IncRevisionID (needs 22 more units at [69]); retail copies the direction column through integer registers in both loops (SetCol( 0, directions[i] )), but the second loop keeps the component form, which holds the colour loop's budget near retail's [317,333) (the vector form in both: 83.1); the side's x87 products are scheduled elsewhere
void TriShapeOrientedParticles::UpdateQuads( NiCamera *camera ) {
	unsigned short count = GetActiveParticleCount();
	if ( count == 0 ) {
		return;
	}
	TriShapeOrientedParticlesData *data = GetOrientedData();
	NiPoint3 *directions = data->directions;
	NiPoint2 *dimensions = data->dimensions;
	NiPoint3 *positions = data->positions;
	NiPoint3 *vertices = data->GetVertices();
	NiPoint3 direction = camera->GetWorldDirection() * worldRotate;
	// BUG: redundant: the camera's up and right axes are computed as in TriShapeParticles::UpdateQuads and never used
	NiPoint3 up = camera->GetWorldUpVector() * worldRotate;
	NiPoint3 right = camera->GetWorldRightVector() * worldRotate;
	unsigned short i;
	unsigned short vertex;
	if ( dimensions ) {
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			NiPoint3 side = directions[i].Cross( -direction );
			float sideLength = side.Length();
			if ( sideLength > 1e-06f ) {
				side *= 1.0f / sideLength;
				NiPoint3 normal = side.Cross( directions[i] );
				NiMatrix3 rotation;
				rotation.SetCol( 0, directions[i] );
				rotation.SetCol( 1, side );
				rotation.SetCol( 2, normal );
				NiPoint3 lengthOffset = rotation * NiPoint3( dimensions[i].y, 0.0f, 0.0f );
				NiPoint3 widthOffset = rotation * NiPoint3( 0.0f, dimensions[i].x * 0.5f, 0.0f );
				vertices[vertex] = positions[i];
				vertices[vertex] -= widthOffset;
				vertex++;
				vertices[vertex] = positions[i];
				vertices[vertex] += widthOffset;
				vertex++;
				vertices[vertex] = positions[i];
				vertices[vertex] += lengthOffset;
				vertices[vertex] += widthOffset;
				vertex++;
				vertices[vertex] = positions[i];
				vertices[vertex] += lengthOffset;
				vertices[vertex] -= widthOffset;
				vertex++;
			} else {
				vertices[vertex++] = positions[i];
				vertices[vertex++] = positions[i];
				vertices[vertex++] = positions[i];
				vertices[vertex++] = positions[i];
			}
		}
	} else {
		NiPoint3 lengthAxis( length, 0.0f, 0.0f );
		NiPoint3 widthAxis( 0.0f, width * 0.5f, 0.0f );
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			NiPoint3 side = directions[i].Cross( -direction );
			float sideLength = side.Length();
			if ( sideLength > 1e-06f ) {
				side *= 1.0f / sideLength;
				NiPoint3 normal = side.Cross( directions[i] );
				NiMatrix3 rotation;
				rotation.SetCol( 0, directions[i].x, directions[i].y, directions[i].z );
				rotation.SetCol( 1, side );
				rotation.SetCol( 2, normal );
				NiPoint3 lengthOffset = rotation * lengthAxis;
				NiPoint3 widthOffset = rotation * widthAxis;
				vertices[vertex] = positions[i];
				vertices[vertex] -= widthOffset;
				vertex++;
				vertices[vertex] = positions[i];
				vertices[vertex] += widthOffset;
				vertex++;
				vertices[vertex] = positions[i];
				vertices[vertex] += lengthOffset;
				vertices[vertex] += widthOffset;
				vertex++;
				vertices[vertex] = positions[i];
				vertices[vertex] += lengthOffset;
				vertices[vertex] -= widthOffset;
				vertex++;
			} else {
				vertices[vertex++] = positions[i];
				vertices[vertex++] = positions[i];
				vertices[vertex++] = positions[i];
				vertices[vertex++] = positions[i];
			}
		}
	}
	if ( data->particleColors && data->GetColors() ) {
		NiColorA *particleColors = data->particleColors;
		NiColorA *colors = data->GetColors();
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			colors[vertex++] = particleColors[i];
			colors[vertex++] = particleColors[i];
			colors[vertex++] = particleColors[i];
			colors[vertex++] = particleColors[i];
		}
	}
	if ( data->particleNormals && data->GetNormals() ) {
		NiPoint3 *particleNormals = data->particleNormals;
		NiPoint3 *normals = data->GetNormals();
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			normals[vertex++] = particleNormals[i];
			normals[vertex++] = particleNormals[i];
			normals[vertex++] = particleNormals[i];
			normals[vertex++] = particleNormals[i];
		}
	}
	modelData->IncRevisionID();
}
