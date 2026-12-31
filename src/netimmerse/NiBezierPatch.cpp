// NiBezierPatch.cpp -- Bezier surface patches of an NiBezierMesh

#include "NiRTLib.h"
#include <assert.h>
#include "NiStream.h"
#include "NiCamera.h"
#include "renderer/NiRender.h"
#include "NiDynamicEffect.h"
#include "NiNode.h"
#include "NiPick.h"
#include "NiColor.h"
#include "NiPoint2.h"
#include "NiTriBasedGeom.h"
// behind NiCamera.h and NiTriBasedGeom.h: retail registers NiCamera (0x8322A0),
// the geometry classes (0x8322B0-0x8322E0) and then NiTriShapeData,
// NiTriShapeDynamicData and NiBezierPatch (0x8322F0, 0x832300, 0x832310)
#include "NiBezierPatch.h"
#include "NiTriShapeData.h"
#include "NiTriShapeDynamicData.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00834c00 _$E223
// FUNCTION: STBC 0x008321e0 _$E17
// FUNCTION: STBC 0x00832200 _$E15
// FUNCTION: STBC 0x00832210 _$E23
// FUNCTION: STBC 0x00832230 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00832320 _$E199
// FUNCTION: STBC 0x00832340 _$E196
// FUNCTION: STBC 0x008324b0 _$E204
// FUNCTION: STBC 0x008324d0 _$E202
// FUNCTION: STBC 0x00832170 _$E72
// FUNCTION: STBC 0x00832180 _$E76
// FUNCTION: STBC 0x00832190 _$E80
// FUNCTION: STBC 0x008321a0 _$E84
// FUNCTION: STBC 0x008321b0 _$E88
// FUNCTION: STBC 0x008321c0 _$E94
// FUNCTION: STBC 0x008321d0 _$E98
// FUNCTION: STBC 0x00832240 _$E109
// FUNCTION: STBC 0x00832250 _$E123
// FUNCTION: STBC 0x00832260 _$E128
// FUNCTION: STBC 0x00832270 _$E137
// FUNCTION: STBC 0x00832280 _$E141
// FUNCTION: STBC 0x00832290 _$E148
// FUNCTION: STBC 0x008322a0 _$E155
// FUNCTION: STBC 0x008322b0 _$E160
// FUNCTION: STBC 0x008322c0 _$E169
// FUNCTION: STBC 0x008322d0 _$E173
// FUNCTION: STBC 0x008322e0 _$E180
// FUNCTION: STBC 0x008322f0 _$E184
// FUNCTION: STBC 0x00832300 _$E188
// FUNCTION: STBC 0x00832310 _$E193

// The library's copyright and version, which nothing reads. The names are the ones
// DamageTool.exe's symbol table gives NiMain's, NiSystem's and NiDirect3D's pairs.
// Only the build order shows that NiSurface's stands in this file: retail has it right
// before evaluators, which then sits at its place in this file's data, and AnimOnly.exe
// before a table of that size and this file's assert strings.
// DATA: STBC 0x9798B8 _NDLCopyRight
static char NDLCopyRight[] = "Copyright 2000 Numerical Design, Ltd.";
// DATA: STBC 0x9798E0 _NetImmerseVersion
static char NetImmerseVersion[] = "NiSurface NetImmerse Version 3.1";

// DATA: STBC 0x9B2F98 ?rtti@NiBezierPatch@@2VNiRTTI@@B
const NiRTTI NiBezierPatch::rtti( "NiBezierPatch", &NiAVObject::rtti );

// the evaluator for each combination of SETS_ bits
// DATA: STBC 0x979904 ?evaluators@NiBezierPatch@@1PAP81@AEIMM@ZA
unsigned int ( NiBezierPatch::*NiBezierPatch::evaluators[16] )( float u, float v ) = {
	&NiBezierPatch::EvaluateP,
	&NiBezierPatch::EvaluatePT,
	&NiBezierPatch::EvaluatePC,
	&NiBezierPatch::EvaluatePTC,
	&NiBezierPatch::EvaluatePN,
	&NiBezierPatch::EvaluatePNT,
	&NiBezierPatch::EvaluatePNC,
	&NiBezierPatch::EvaluatePNTC,
	&NiBezierPatch::EvaluateIndexedP,
	&NiBezierPatch::EvaluateIndexedPT,
	&NiBezierPatch::EvaluateIndexedPC,
	&NiBezierPatch::EvaluateIndexedPTC,
	&NiBezierPatch::EvaluateIndexedPN,
	&NiBezierPatch::EvaluateIndexedPNT,
	&NiBezierPatch::EvaluateIndexedPNC,
	&NiBezierPatch::EvaluateIndexedPNTC,
};

/*
================
NiBezierPatch::RegisterLoader
================
*/
// FUNCTION: STBC 0x832360 ?RegisterLoader@NiBezierPatch@@SAHXZ
NiImplementRegister( NiBezierPatch )

// DATA: STBC 0x9B2F80 ?vertexCache@@3PAVNiBezierHash@@A
NiBezierHash *vertexCache;

// frees vertexCache at exit (name invented)
NiBezierHashOwner vertexCacheOwner;

/*
================
NiBezierPatch::NiBezierPatch

A patch on the mesh's arrays, which it does not own.
================
*/
// FUNCTION: STBC 0x8324F0 ??0NiBezierPatch@@QAE@GGPAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_N@Z
NiBezierPatch::NiBezierPatch( unsigned short degree_, unsigned short controlPointCount_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals ) {
	assert( degree_ >= 2 && controlPointCount_ >= 3 && vertices_ );
	degree = degree_;
	controlPointCount = controlPointCount_;
	ctrlArraySize = controlPointCount_;
	ctrlIndex = 0;
	ctrlPoint = vertices_;
	ctrlTexture = textures_;
	if ( textures_ ) {
		textureSets = 1;
	} else {
		textureSets = 0;
	}
	ctrlColor = colors_;
	SetComputeNormals( computeNormals );
	SetAdaptive( 0 );
	level = 0;
	flatnessTolerance = 0.1f;
	screenTolerance = 4.0f;
	weights = new float[controlPointCount];
	duWeight = new float[controlPointCount];
	dvWeight = new float[controlPointCount];
	lodCamera = 0;
	positions = 0;
	normals = 0;
	textureCoordinates = 0;
	vertexColors = 0;
	triangles = 0;
	setFlags = 0;
	worldPositions = 0;
	worldNormals = 0;
	worldSetsStale = false;
}

/*
================
NiBezierPatch::GetMaxLevel

Defined here, between the constructors, as retail has it: an inline copy
comes ahead of the deleting destructor (0x8326A0) or at the unit's end.
================
*/
// FUNCTION: STBC 0x8326C0
unsigned char NiBezierPatch::GetMaxLevel() {
	return 0;
}

/*
================
NiBezierPatch::NiBezierPatch

A patch that owns ctrlIndex (AnimOnly.exe 0x4D1914, NiBezierPatch.cpp).
================
*/
// FUNCTION: STBC 0x8326D0 ??0NiBezierPatch@@QAE@GGPAGPAVNiPoint3@@PAVNiPoint2@@PAVNiColorA@@_NG@Z
NiBezierPatch::NiBezierPatch( unsigned short degree_, unsigned short controlPointCount_, unsigned short *ctrlIndex_, NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_, bool computeNormals, unsigned short ctrlArraySize_ ) {
	assert( degree_ >= 2 && controlPointCount_ >= 3 && vertices_ && ctrlIndex_ );
	degree = degree_;
	controlPointCount = controlPointCount_;
	ctrlArraySize = ctrlArraySize_;
	ctrlIndex = ctrlIndex_;
	ctrlPoint = vertices_;
	ctrlTexture = textures_;
	if ( textures_ ) {
		textureSets = 1;
	} else {
		textureSets = 0;
	}
	ctrlColor = colors_;
	SetComputeNormals( computeNormals );
	SetAdaptive( 0 );
	level = 0;
	flatnessTolerance = 0.1f;
	screenTolerance = 4.0f;
	weights = new float[controlPointCount];
	duWeight = new float[controlPointCount];
	dvWeight = new float[controlPointCount];
	lodCamera = 0;
	positions = 0;
	normals = 0;
	textureCoordinates = 0;
	vertexColors = 0;
	triangles = 0;
	setFlags = 0;
	worldPositions = 0;
	worldNormals = 0;
	worldSetsStale = false;
}

/*
================
NiBezierPatch::NiBezierPatch
================
*/
// FUNCTION: STBC 0x832880 ??0NiBezierPatch@@QAE@XZ
NiBezierPatch::NiBezierPatch() {
	degree = 0;
	controlPointCount = 0;
	ctrlArraySize = 0;
	textureSets = 0;
	ctrlIndex = 0;
	ctrlPoint = 0;
	ctrlTexture = 0;
	ctrlColor = 0;
	SetComputeNormals( false );
	weights = 0;
	duWeight = 0;
	dvWeight = 0;
	SetAdaptive( 0 );
	level = 0;
	flatnessTolerance = 0.1f;
	screenTolerance = 4.0f;
	vertexCount = 0;
	lodCamera = 0;
	positions = 0;
	normals = 0;
	textureCoordinates = 0;
	vertexColors = 0;
	triangleCount = 0;
	triangles = 0;
	setFlags = 0;
	worldSetsStale = false;
	worldPositions = 0;
	worldNormals = 0;
}

/*
================
NiBezierPatch::~NiBezierPatch

The patch owns ctrlIndex when it has one, else the control arrays; the
triangle data gives up the tessellated sets before it is released.
================
*/
// FUNCTION: STBC 0x8329C0
NiBezierPatch::~NiBezierPatch() {
	if ( ctrlIndex ) {
		delete [] ctrlIndex;
	} else {
		delete [] ctrlPoint;
		delete [] ctrlTexture;
		delete [] ctrlColor;
	}

	delete positions;
	delete normals;
	delete textureCoordinates;
	delete vertexColors;
	delete triangles;
	delete worldPositions;
	delete worldNormals;

	delete [] weights;
	delete [] duWeight;
	delete [] dvWeight;

	if ( data ) {
		data->SetData( 0 );
		( (NiGeometryData *)data )->SetData( 0, 0, 0, 0, 0 );
	}
	data = 0;
}

/*
================
NiBezierPatch::SetArrays
================
*/
// FUNCTION: STBC 0x832BC0
void NiBezierPatch::SetArrays( NiPoint3 *vertices_, NiPoint2 *textures_, NiColorA *colors_ ) {
	assert( ctrlIndex );
	ctrlPoint = vertices_;
	ctrlTexture = textures_;
	ctrlColor = colors_;
}

/*
================
NiBezierPatch::SetAdaptive
================
*/
// FUNCTION: STBC 0x832BF0
void NiBezierPatch::SetAdaptive( int adaptive ) {
	if ( adaptive == GetAdaptive() ) {
		return;
	}

	SetField( adaptive, ADAPTIVE_BITS, ADAPTIVE_POS );
	Tessellate( level );
}

/*
================
NiBezierPatch::CreateSets
================
*/
// FUNCTION: STBC 0x832C30
// The debug NetImmerse 3.1's statements (AnimOnly 0x4D21BE): the texture flag is or'ed in like the
// others.
void NiBezierPatch::CreateSets() {
	delete positions;
	delete normals;
	delete textureCoordinates;
	delete vertexColors;
	delete triangles;
	delete worldPositions;
	delete worldNormals;

	positions = new NiTSimpleArray<NiPoint3>( vertexCount, 2 );
	worldPositions = new NiTSimpleArray<NiPoint3>( vertexCount, 2 );

	setFlags = 0;
	if ( ctrlTexture ) {
		setFlags |= SETS_TEXTURES;
		textureCoordinates = new NiTSimpleMultArray<NiPoint2>( textureSets, vertexCount, 2 );
	} else {
		textureCoordinates = 0;
	}
	if ( ctrlColor ) {
		setFlags |= SETS_COLORS;
		vertexColors = new NiTSimpleArray<NiColorA>( vertexCount, 2 );
	} else {
		vertexColors = 0;
	}
	if ( GetComputeNormals() ) {
		setFlags |= SETS_NORMALS;
		normals = new NiTSimpleArray<NiPoint3>( vertexCount, 2 );
		worldNormals = new NiTSimpleArray<NiPoint3>( vertexCount, 2 );
	} else {
		normals = 0;
		worldNormals = 0;
	}
	if ( ctrlIndex ) {
		setFlags |= SETS_INDEXED;
	}
	evaluator = evaluators[setFlags];

	unsigned short indexCount = triangleCount * 3;
	triangles = new NiTSimpleArray<unsigned short>( indexCount, 2 );
}

/*
================
NiBezierPatch::SetLevel
================
*/
// FUNCTION: STBC 0x8330A0
void NiBezierPatch::SetLevel( unsigned char level_ ) {
	if ( level == level_ || level_ > GetMaxLevel() ) {
		return;
	}

	Tessellate( level_ );
	level = level_;
}

/*
================
NiBezierPatch::ComputeWeights
================
*/
// FUNCTION: STBC 0x8330D0
void NiBezierPatch::ComputeWeights( float, float ) {
}

/*
================
NiBezierPatch::Tessellate

Tessellates at the level by the tessellator the patch's flag picks, then
hands the sets to the triangle data: a new one on the first call, else the
arrays of the one the patch has.
================
*/
// FUNCTION: STBC 0x8330E0
void NiBezierPatch::Tessellate( unsigned char level_ ) {
	if ( !GetAdaptive() ) {
		TessellateUniform( level_ );
	} else {
		TessellateAdaptive( level_ );
	}

	if ( data == 0 ) {
		NiPoint3 *newVertices = 0;
		NiPoint3 *newNormals = 0;
		NiColorA *newColors = 0;
		NiPoint2 *newTextures = 0;
		unsigned short *newTriangles = 0;
		unsigned short maxVertices = positions->GetMaxSize();
		newVertices = positions->GetBase();
		if ( normals ) {
			newNormals = normals->GetBase();
		}
		if ( vertexColors ) {
			newColors = vertexColors->GetBase();
		}
		if ( textureCoordinates ) {
			newTextures = textureCoordinates->GetBase( 0 );
		}
		if ( triangles ) {
			newTriangles = triangles->GetBase();
		}
		data = new NiTriShapeDynamicData( maxVertices, newVertices, newNormals, newColors, newTextures, triangleCount, newTriangles, vertexCount, triangleCount );
		data->SetTextureSets( textureSets );
	} else {
		NiPoint3 *newVertices = 0;
		NiPoint3 *newNormals = 0;
		NiColorA *newColors = 0;
		NiPoint2 *newTextures = 0;
		unsigned short *newTriangles = 0;	// LINEAGE: AnimOnly.exe 0x4D288F (NiBezierPatch.cpp) sets it here too, unread
		unsigned short maxVertices = positions->GetMaxSize();
		newVertices = positions->GetBase();
		if ( normals ) {
			newNormals = normals->GetBase();
		}
		if ( vertexColors ) {
			newColors = vertexColors->GetBase();
		}
		if ( textureCoordinates ) {
			newTextures = textureCoordinates->GetBase( 0 );
		}
		if ( triangles ) {
			newTriangles = triangles->GetBase();
		}
		( (NiGeometryData *)data )->SetData( maxVertices, newVertices, newNormals, newColors, newTextures );
		( (NiTriBasedGeomData *)data )->SetTriangleCount( triangleCount );
		data->SetData( triangles ? triangles->GetBase() : 0 );
		data->SetActiveVertexCount( vertexCount );
		data->SetActiveTriangleCount( triangleCount );
		data->SetTextureSets( textureSets );
		data->IncRevisionID();
	}
}

/*
================
NiBezierPatch::TessellateUniform
================
*/
// FUNCTION: STBC 0x8332F0
void NiBezierPatch::TessellateUniform( unsigned char ) {
}

/*
================
NiBezierPatch::TessellateAdaptive
================
*/
// FUNCTION: STBC 0x833300
void NiBezierPatch::TessellateAdaptive( unsigned char ) {
}

/*
================
NiBezierPatch::ExceedsFlatnessTolerance
================
*/
// FUNCTION: STBC 0x833310
bool NiBezierPatch::ExceedsFlatnessTolerance( unsigned short, unsigned short, unsigned short, unsigned short ) {
	return false;
}

/*
================
NiBezierPatch::IsEdgeSplit
================
*/
// FUNCTION: STBC 0x833320
bool NiBezierPatch::IsEdgeSplit( unsigned short, unsigned short, unsigned char, unsigned char, unsigned char, short ) {
	return false;
}

/*
================
NiBezierPatch::GetWorldPositions

The tessellated positions in world space, brought up to date first.
================
*/
// FUNCTION: STBC 0x833330
NiPoint3 *NiBezierPatch::GetWorldPositions() {
	if ( worldSetsStale ) {
		UpdateWorldSets();
	}
	return worldPositions ? worldPositions->GetBase() : 0;
}

/*
================
NiBezierPatch::GetWorldNormals

The tessellated normals in world space, brought up to date first.
================
*/
// FUNCTION: STBC 0x833360
NiPoint3 *NiBezierPatch::GetWorldNormals() {
	if ( worldSetsStale ) {
		UpdateWorldSets();
	}
	return worldNormals ? worldNormals->GetBase() : 0;
}

/*
================
NiBezierPatch::UpdateWorldBound

The model bound carried into world space.
================
*/
// FUNCTION: STBC 0x833390
void NiBezierPatch::UpdateWorldBound() {
	assert( !modelBound.GetNeedUpdate() );
	worldBound.Update( modelBound, worldRotate, worldTranslate, worldScale );
}

/*
================
NiBezierPatch::UpdateWorldData
================
*/
// FUNCTION: STBC 0x8333C0
void NiBezierPatch::UpdateWorldData() {
	NiAVObject::UpdateWorldData();
	worldSetsStale = true;
}

/*
================
NiBezierPatch::OnPreDisplay

Passes the call on to the controllers, keeps the first camera, brings the
world sets up to date and hands the patch's properties and lights to the
camera's renderer.
================
*/
// FUNCTION: STBC 0x8333E0
void NiBezierPatch::OnPreDisplay( NiCamera *camera ) {
	NiAVObject::OnPreDisplay( camera );
	if ( !lodCamera ) {
		lodCamera = camera;
	}
	if ( worldSetsStale ) {
		UpdateWorldSets();
	}
	assert( propertyState );
	if ( propertyState ) {
		camera->GetRenderer()->SetPropertyState( propertyState );
	}
	camera->GetRenderer()->SetEffectState( effectState );
}

/*
================
NiBezierPatch::Display

Draws the tessellated triangle data unless the camera's sorter takes the
object it is given.
================
*/
// FUNCTION: STBC 0x833490
void NiBezierPatch::Display( NiCamera *camera ) {
	NiRender *renderer = camera->GetRenderer();
	assert( renderer );
	// BUG: registers the camera with the sorter, not the patch; it compiles
	// because RegisterObject takes any NiAVObject
	if ( !renderer->SortObject( camera ) ) {
		camera->UpdateRenderClipPlanes();
		renderer->SetModelTransform( GetWorldTranslate(), GetWorldRotate(), GetWorldScale() );
		renderer->RenderShape( data, GetWorldBound() );
	}
}

/*
================
NiBezierPatch::GetPropertyState
================
*/
// FUNCTION: STBC 0x833500
NiPointer<NiPropertyState> NiBezierPatch::GetPropertyState() {
	return propertyState;
}

/*
================
NiBezierPatch::UpdatePropertiesDownward

Takes the parent's state with this object's own properties applied.
================
*/
// FUNCTION: STBC 0x833520
void NiBezierPatch::UpdatePropertiesDownward( NiPropertyState *parentState ) {
	propertyState = PushLocalProperties( parentState, true );
}

/*
================
NiBezierPatch::GetEffectState
================
*/
// FUNCTION: STBC 0x8335E0
NiPointer<NiDynamicEffectState> NiBezierPatch::GetEffectState() {
	return effectState;
}

/*
================
NiBezierPatch::UpdateEffectsDownward

Takes the parent's state, or the last state shared when it is equal, as
NiGeometry does.
================
*/
// FUNCTION: STBC 0x833600
void NiBezierPatch::UpdateEffectsDownward( NiDynamicEffectState *parentState ) {
	if ( parentState ) {
		NiDynamicEffectState *lastState = NiDynamicEffectState::GetCachedState();
		if ( parentState->Equal( lastState ) ) {
			effectState = lastState;
		} else {
			effectState = parentState;
			NiDynamicEffectState::SetCachedState( parentState );
		}
	} else {
		effectState = 0;
	}
}

/*
================
NiBezierPatch::VirtualSlot32
================
*/
// FUNCTION: STBC 0x8336F0
bool NiBezierPatch::TestCollision( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 ) {
	assert( 0 );
	return false;
}

/*
================
NiBezierPatch::VirtualSlot33
================
*/
// FUNCTION: STBC 0x833700
int NiBezierPatch::FindCollisions( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 ) {
	assert( 0 );
	return 0;
}

/*
================
NiBezierPatch::FindIntersections

Records each tessellated triangle the ray hits, in model space, with the
interpolated texture coordinates, normal and color the pick asks for; a
bound pick records the patch itself.
================
*/
// FUNCTION: STBC 0x833710 ?FindIntersections@NiBezierPatch@@UAE_NABVNiPoint3@@0AAVNiPick@@@Z
// Gamebryo 1.2.2: FindIntersectionsTriBasedGeom; the statements are the
// debug copy's (AnimOnly.exe 0x4D321C)
bool NiBezierPatch::FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick ) {
	if ( pick.GetObserveAppCullFlag() && GetAppCulled() ) {
		return false;
	}
	if ( !FindBoundIntersect( origin, dir ) ) {
		return false;
	}

	if ( pick.GetIntersectType() == NiPick::BOUND_INTERSECT ) {
		NiPick::Record *record = new NiPick::Record( this );
		assert( record );
		pick.Add( record );
		return true;
	}

	float invScale = 1.0f / GetWorldScale();
	NiPoint3 offset = origin - GetWorldTranslate();	// (name invented)
	NiPoint3 modelOrigin = ( offset * GetWorldRotate() ) * invScale;
	NiPoint3 modelDir = ( dir * GetWorldRotate() ) * invScale;

	bool found = false;
	unsigned short index = 0;
	for ( unsigned short i = 0; i < triangleCount; i++ ) {
		unsigned short i0 = triangles->GetAt( index++ );
		unsigned short i1 = triangles->GetAt( index++ );
		unsigned short i2 = triangles->GetAt( index++ );

		NiPoint3 intersect;
		float distance;
		float u;
		float v;
		bool hit = NiTriBasedGeom::IntersectTriangle( modelOrigin, modelDir, positions->GetAt( i0 ), positions->GetAt( i1 ),
													  positions->GetAt( i2 ), pick.GetFrontOnly(), intersect, distance, u,
													  v );	// (name invented)
		if ( hit ) {
			found = true;
			NiPick::Record *record = new NiPick::Record( this );
			if ( pick.GetCoordinateType() == NiPick::WORLD_COORDINATES ) {
				intersect = GetWorldScale() * ( GetWorldRotate() * intersect ) + GetWorldTranslate();
			}
			record->SetIntersection( intersect );
			record->SetDistance( distance );
			record->SetTriangleIndex( i );
			record->SetVertexIndices( i0, i1, i2 );

			float w = 1.0f - ( u + v );
			if ( pick.GetReturnTexture() && textureCoordinates ) {
				NiPoint2 texture = w * textureCoordinates->GetAt( 0, i0 ) + u * textureCoordinates->GetAt( 0, i1 ) +
								   v * textureCoordinates->GetAt( 0, i2 );
				record->SetTexture( texture );
			} else {
				record->SetTexture( NiPoint2::ZERO );
			}

			if ( pick.GetReturnNormal() ) {
				NiPoint3 normal;
				if ( pick.GetReturnSmoothNormal() && normals ) {
					normal = w * normals->GetAt( i0 ) + u * normals->GetAt( i1 ) + v * normals->GetAt( i2 );
				} else {
					NiPoint3 edge0;
					NiPoint3 edge1;
					edge0 = positions->GetAt( i1 ) - positions->GetAt( i0 );
					edge1 = positions->GetAt( i2 ) - positions->GetAt( i1 );
					normal = edge0.Cross( edge1 );
				}
				normal.Unitize();
				if ( pick.GetCoordinateType() == NiPick::WORLD_COORDINATES ) {
					normal = GetWorldRotate() * normal;
				}
				record->SetNormal( normal );
			}

			if ( pick.GetReturnColor() && vertexColors ) {
				NiColorA color = w * vertexColors->GetAt( i0 ) + u * vertexColors->GetAt( i1 ) + v * vertexColors->GetAt( i2 );
				record->SetColor( color );
			} else {
				record->SetColor( NiColorA::WHITE );
			}
			pick.Add( record );
		}
	}
	return found;
}

/*
================
NiBezierPatch::CreateClone

The base patch has no clone of its own; the derived classes create theirs
and call CopyMembers.
================
*/
// FUNCTION: STBC 0x834300
NiObject *NiBezierPatch::CreateClone() {
	assert( false );
	return 0;
}

/*
================
NiBezierPatch::CopyMembers

The clone gets its own copies of the control arrays: of ctrlIndex alone
when the patch owns it, else of the vertex, texture coordinate and color
arrays, and always of the three word arrays.
================
*/
// FUNCTION: STBC 0x834310
void NiBezierPatch::CopyMembers( NiBezierPatch *dest ) {
	NiAVObject::CopyMembers( dest );

	dest->degree = degree;
	dest->controlPointCount = controlPointCount;
	dest->textureSets = textureSets;
	dest->ctrlArraySize = ctrlArraySize;
	dest->level = level;

	if ( ctrlIndex ) {
		dest->ctrlIndex = new unsigned short[controlPointCount];
		assert( dest->ctrlIndex );
		memcpy( dest->ctrlIndex, ctrlIndex, controlPointCount * sizeof( unsigned short ) );
	} else {
		dest->ctrlPoint = new NiPoint3[controlPointCount];
		assert( dest->ctrlPoint );
		memcpy( dest->ctrlPoint, ctrlPoint, controlPointCount * sizeof( NiPoint3 ) );
		if ( ctrlTexture ) {
			dest->ctrlTexture = new NiPoint2[controlPointCount];
			assert( dest->ctrlTexture );
			memcpy( dest->ctrlTexture, ctrlTexture, controlPointCount * sizeof( NiPoint2 ) );
		}
		if ( ctrlColor ) {
			dest->ctrlColor = new NiColorA[controlPointCount];
			assert( dest->ctrlColor );
			memcpy( dest->ctrlColor, ctrlColor, controlPointCount * sizeof( NiColorA ) );
		}
	}

	dest->weights = new float[controlPointCount];
	assert( dest->weights );
	memcpy( dest->weights, weights, controlPointCount * sizeof( float ) );
	dest->duWeight = new float[controlPointCount];
	assert( dest->duWeight );
	memcpy( dest->duWeight, duWeight, controlPointCount * sizeof( float ) );
	dest->dvWeight = new float[controlPointCount];
	assert( dest->dvWeight );
	memcpy( dest->dvWeight, dvWeight, controlPointCount * sizeof( float ) );
}

/*
================
NiBezierPatch::CreateFromStream

A patch is created only through its derived classes; the stream gets
nothing from this one.
================
*/
// FUNCTION: STBC 0x834570
void NiBezierPatch::CreateFromStream( NiStream &stream, NiObject *&object ) {
}

/*
================
NiBezierPatch::LoadBinary

The texture coordinates and colors are read as arrays of floats. The
pointers are read as presence flags: ctrlIndex alone when it was
saved, else the vertex array and the optional texture coordinates and
colors. The three word arrays are allocated, not read.
================
*/
// FUNCTION: STBC 0x834580
void NiBezierPatch::LoadBinary( NiStream &stream ) {
	NiAVObject::LoadBinary( stream );

	NiStreamLoadBinary( stream, degree );
	NiStreamLoadBinary( stream, controlPointCount );
	NiStreamLoadBinary( stream, textureSets );
	NiStreamLoadBinary( stream, ctrlArraySize );
	NiStreamLoadBinary( stream, level );

	NiStreamLoadBinary( stream, ctrlIndex );
	if ( ctrlIndex ) {
		ctrlIndex = new unsigned short[controlPointCount];
		NiStreamLoadBinary( stream, ctrlIndex, controlPointCount );
	} else {
		ctrlPoint = new NiPoint3[controlPointCount];
		NiStreamLoadBinary( stream, &ctrlPoint->x, controlPointCount * 3 );

		NiStreamLoadBinary( stream, ctrlTexture );
		if ( ctrlTexture ) {
			textureSets = 1;
			ctrlTexture = new NiPoint2[controlPointCount];
			NiStreamLoadBinary( stream, &ctrlTexture->x, controlPointCount * 2 );
		}

		NiStreamLoadBinary( stream, ctrlColor );
		if ( ctrlColor ) {
			ctrlColor = new NiColorA[controlPointCount];
			NiStreamLoadBinary( stream, &ctrlColor->r, controlPointCount * 4 );
		}
	}

	weights = new float[controlPointCount];
	duWeight = new float[controlPointCount];
	dvWeight = new float[controlPointCount];
}

/*
================
NiBezierPatch::LinkObject
================
*/
// FUNCTION: STBC 0x834780
void NiBezierPatch::LinkObject( NiStream &stream ) {
	NiAVObject::LinkObject( stream );
}

/*
================
NiBezierPatch::RegisterStreamables
================
*/
// FUNCTION: STBC 0x834790
bool NiBezierPatch::RegisterStreamables( NiStream &stream ) {
	return NiAVObject::RegisterStreamables( stream );
}

/*
================
NiBezierPatch::SaveBinary

The pointers follow as presence flags, each array after its own.
================
*/
// FUNCTION: STBC 0x8347A0
void NiBezierPatch::SaveBinary( NiStream &stream ) {
	NiAVObject::SaveBinary( stream );

	NiStreamSaveBinary( stream, degree );
	NiStreamSaveBinary( stream, controlPointCount );
	NiStreamSaveBinary( stream, textureSets );
	NiStreamSaveBinary( stream, ctrlArraySize );
	NiStreamSaveBinary( stream, level );

	NiStreamSaveBinary( stream, ctrlIndex );
	if ( ctrlIndex ) {
		NiStreamSaveBinary( stream, ctrlIndex, controlPointCount );
		return;
	}

	NiStreamSaveBinary( stream, (float *)ctrlPoint, controlPointCount * 3 );

	NiStreamSaveBinary( stream, ctrlTexture );
	if ( ctrlTexture ) {
		NiStreamSaveBinary( stream, (float *)ctrlTexture, controlPointCount * 2 );
	}

	NiStreamSaveBinary( stream, ctrlColor );
	if ( ctrlColor ) {
		NiStreamSaveBinary( stream, (float *)ctrlColor, controlPointCount * 4 );
	}
}

/*
================
NiBezierPatch::IsEqual

When the patches own ctrlIndex, only it is compared; otherwise the control
vertices and the optional texture coordinates and colors.
================
*/
// FUNCTION: STBC 0x8348B0
bool NiBezierPatch::IsEqual( NiObject *object ) {
	if ( !NiAVObject::IsEqual( object ) ) {
		return false;
	}

	NiBezierPatch *patch = (NiBezierPatch *)object;
	if ( degree != patch->degree
		|| GetAdaptive() != patch->GetAdaptive()
		|| controlPointCount != patch->controlPointCount
		|| GetComputeNormals() != patch->GetComputeNormals()
		|| textureSets != patch->textureSets
		|| ctrlArraySize != patch->ctrlArraySize
		|| level != patch->level ) {
		return false;
	}

	if ( ( ctrlIndex && !patch->ctrlIndex ) || ( !ctrlIndex && patch->ctrlIndex ) ) {
		return false;
	}

	unsigned short i;
	if ( ctrlIndex ) {
		for ( i = 0; i < controlPointCount; i++ ) {
			if ( ctrlIndex[i] != patch->ctrlIndex[i] ) {
				return false;
			}
		}
		return true;
	}

	if ( ( ctrlTexture && !patch->ctrlTexture ) || ( !ctrlTexture && patch->ctrlTexture ) ) {
		return false;
	}
	if ( ( ctrlColor && !patch->ctrlColor ) || ( !ctrlColor && patch->ctrlColor ) ) {
		return false;
	}

	for ( i = 0; i < controlPointCount; i++ ) {
		if ( ctrlPoint[i] != patch->ctrlPoint[i] ) {
			return false;
		}
	}
	if ( ctrlTexture ) {
		for ( i = 0; i < controlPointCount; i++ ) {
			if ( ctrlTexture[i] != patch->ctrlTexture[i] ) {
				return false;
			}
		}
	}
	if ( ctrlColor ) {
		for ( i = 0; i < controlPointCount; i++ ) {
			if ( ctrlColor[i] != patch->ctrlColor[i] ) {
				return false;
			}
		}
	}
	return true;
}
