// NiEnvMappedTriShape.cpp -- environment-mapped triangle list geometry objects

#include "NiRTLib.h"
#include "NiStream.h"
#include "NiCamera.h"
#include "NiEnvMappedTriShape.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007fb900 _$E72
// FUNCTION: STBC 0x007fb910 _$E76
// FUNCTION: STBC 0x007fb920 _$E80
// FUNCTION: STBC 0x007fb930 _$E84
// FUNCTION: STBC 0x007fb940 _$E88
// FUNCTION: STBC 0x007fb950 _$E94
// FUNCTION: STBC 0x007fb960 _$E98
// FUNCTION: STBC 0x007fb970 _$E109
// FUNCTION: STBC 0x007fb980 _$E123
// FUNCTION: STBC 0x007fb990 _$E128
// FUNCTION: STBC 0x007fb9a0 _$E137
// FUNCTION: STBC 0x007fb9b0 _$E141
// FUNCTION: STBC 0x007fb9c0 _$E148
// FUNCTION: STBC 0x007fb9d0 _$E155
// FUNCTION: STBC 0x007fb9e0 _$E160
// FUNCTION: STBC 0x007fb9f0 _$E169
// FUNCTION: STBC 0x007fba00 _$E173
// FUNCTION: STBC 0x007fba10 _$E180
// FUNCTION: STBC 0x007fba20 _$E184
// FUNCTION: STBC 0x007fba30 _$E190
// FUNCTION: STBC 0x007fba40 _$E194
// FUNCTION: STBC 0x007fba90 _$E198

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007fb8e0 _$E213
// FUNCTION: STBC 0x007fb880 _$E17
// FUNCTION: STBC 0x007fb8a0 _$E15
// FUNCTION: STBC 0x007fb8b0 _$E23
// FUNCTION: STBC 0x007fb8d0 _$E21

// FUNCTION: STBC 0x007fb090 _$E204
// FUNCTION: STBC 0x007fb0b0 _$E201
// DATA: STBC 0x9A1FD8 ?rtti@NiEnvMappedTriShape@@2VNiRTTI@@B
const NiRTTI NiEnvMappedTriShape::rtti( "NiEnvMappedTriShape", &NiTriShape::rtti );

/*
================
NiEnvMappedTriShape::RegisterLoader
================
*/
// FUNCTION: STBC 0x7FB0D0 ?RegisterLoader@NiEnvMappedTriShape@@SAHXZ
NiImplementRegister( NiEnvMappedTriShape )

/*
================
NiEnvMappedTriShape::NiEnvMappedTriShape

Creates the data, which takes ownership of the arrays, and the world
normals the texture coordinates are generated from.
================
*/
// FUNCTION: STBC 0x7FB220 ??0NiEnvMappedTriShape@@QAE@GPAVNiPoint3@@0PAVNiColorA@@GPAG@Z
NiEnvMappedTriShape::NiEnvMappedTriShape( unsigned short vertexCount_, NiPoint3 *vertices_, NiPoint3 *normals_, NiColorA *colors_, unsigned short triangleCount_, unsigned short *triList_ )
	: NiTriShape( new NiEnvMappedTriShapeData( vertexCount_, vertices_, normals_, colors_, triangleCount_, triList_ ) ) {
	CreateWorldNormals();
}

/*
================
NiEnvMappedTriShape::NiEnvMappedTriShape
================
*/
// FUNCTION: STBC 0x7FB2C0 ??0NiEnvMappedTriShape@@QAE@PAVNiEnvMappedTriShapeData@@@Z
NiEnvMappedTriShape::NiEnvMappedTriShape( NiEnvMappedTriShapeData *data ) : NiTriShape( data ) {
	CreateWorldNormals();
}

/*
================
NiEnvMappedTriShape::NiEnvMappedTriShape
================
*/
// FUNCTION: STBC 0x7FB310 ??0NiEnvMappedTriShape@@IAE@XZ
NiEnvMappedTriShape::NiEnvMappedTriShape() {
}

/*
================
NiEnvMappedTriShape::Display

Regenerates the texture coordinates for the camera, then draws the shape
and counts it.
================
*/
// FUNCTION: STBC 0x7FB330
void NiEnvMappedTriShape::Display( NiCamera *camera ) {
	NiRender *renderer = camera->GetRenderer();
	assert( renderer );
	if ( !renderer->SortObject( this ) ) {
		UpdateReflection( camera->GetWorldLocation() );
		camera->UpdateRenderClipPlanes();
		renderer->SetModelTransform( worldTranslate, worldRotate, worldScale );
		renderer->RenderShape( NiSmartPointerCast( NiTriShapeData, modelData ), GetWorldBound() );
		objectsDrawn++;
		trianglesDrawn += GetTriangleCount();
		verticesDrawn += GetVertexCount();
	}
}

/*
================
NiEnvMappedTriShape::UpdateReflection

Reflects the direction from the shape's world bound to the camera about
each world normal and sphere-maps the reflection into the vertex's texture
coordinates, then marks the data changed. Without world normals nothing
is generated.
================
*/
// FUNCTION: STBC 0x7FB3F0
void NiEnvMappedTriShape::UpdateReflection( const NiPoint3 &cameraLocation ) {
	NiPoint3 view = cameraLocation - GetWorldBound().GetCenter();
	view.Unitize();

	UpdateWorldNormals();

	// AnimOnly.exe 0x43E263 (NiEnvMappedTriShape.cpp) reads these through NiGeometry's accessors
	unsigned short vertexCount = GetVertexCount();
	NiPoint2 *textures = GetTextures();
	NiPoint3 *normal = GetWorldNormals();
	if ( !normal ) {
		return;
	}

	for ( unsigned short i = 0; i < vertexCount; i++ ) {
		NiPoint3 reflect = view - *normal * ( 2.0f * ( view * *normal ) );
		textures->y = ( reflect.y + 1.0f ) * 0.5f;
		if ( reflect.x < 0.0f ) {
			textures->x = ( 3.0f + reflect.z ) * 0.25f;
		} else {
			textures->x = ( 1.0f - reflect.z ) * 0.25f;
		}
		textures++;
		normal++;
	}
	modelData->IncRevisionID();
}

/*
================
NiEnvMappedTriShape::CreateClone
================
*/
// FUNCTION: STBC 0x7FB570
NiObject *NiEnvMappedTriShape::CreateClone() {
	NiEnvMappedTriShape *clone = new NiEnvMappedTriShape;
	CopyMembers( clone );
	return clone;
}

/*
================
NiEnvMappedTriShape::CopyMembers

The copy gets world normals of its own.
================
*/
// FUNCTION: STBC 0x7FB5F0
void NiEnvMappedTriShape::CopyMembers( NiEnvMappedTriShape *dest ) {
	NiTriShape::CopyMembers( dest );
	dest->CreateWorldNormals();
}

/*
================
NiEnvMappedTriShape::CreateFromStream

Creates the shape and loads it.
================
*/
// FUNCTION: STBC 0x7FB610
void NiEnvMappedTriShape::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiEnvMappedTriShape *shape = new NiEnvMappedTriShape;
	stream.SetLoadRecord( new NiEnvMappedTriShape::LinkRecord );
	shape->LoadBinary( stream );
	object = shape;
}

/*
================
NiEnvMappedTriShape::LoadBinary
================
*/
// FUNCTION: STBC 0x7FB720
void NiEnvMappedTriShape::LoadBinary( NiStream &stream ) {
	NiTriShape::LoadBinary( stream );
}

/*
================
NiEnvMappedTriShape::LinkObject

Creates the world normals once the model data is linked.
================
*/
// FUNCTION: STBC 0x7FB730
void NiEnvMappedTriShape::LinkObject( NiStream &stream ) {
	NiTriShape::LinkObject( stream );
	CreateWorldNormals();
}

/*
================
NiEnvMappedTriShape::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7FB750
bool NiEnvMappedTriShape::RegisterStreamables( NiStream &stream ) {
	return NiTriShape::RegisterStreamables( stream );
}

/*
================
NiEnvMappedTriShape::SaveBinary
================
*/
// FUNCTION: STBC 0x7FB760
void NiEnvMappedTriShape::SaveBinary( NiStream &stream ) {
	NiTriShape::SaveBinary( stream );
}

/*
================
NiEnvMappedTriShape::IsEqual
================
*/
// FUNCTION: STBC 0x7FB770
bool NiEnvMappedTriShape::IsEqual( NiObject *object ) {
	return NiTriShape::IsEqual( object );
}

/*
================
NiEnvMappedTriShape::GetViewerStrings
================
*/
// FUNCTION: STBC 0x7FB780
void NiEnvMappedTriShape::GetViewerStrings( NiTArray<char *> *strings ) {
	NiTriShape::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
}
