/*
===============================================================================

	DamagePolygonizer.cpp

	Turns a Damage's volumes into triangles.

===============================================================================
*/

#include <iostream>
#include "DamagePolygonizer.h"
#include "NiMaterialProperty.h"
#include "NiTextureModeProperty.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"
#include "NiLines.h"
#include "NiLinesData.h"
#include "NiMain.h"
// retail's run registers NiFlipController (0x4C50F0)
#include "NiFlipController.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004c4bb0 _$E451
// FUNCTION: STBC 0x004c4bd0 _$E450

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c50f0 _$E434
// FUNCTION: STBC 0x004c5100 _$E433

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004c2510 _$E32
// FUNCTION: STBC 0x004c2520 _$E29
// FUNCTION: STBC 0x004c2530 _$E31
// FUNCTION: STBC 0x004c2540 _$E30
// FUNCTION: STBC 0x004c2900 _$E38
// FUNCTION: STBC 0x004c2910 _$E35
// FUNCTION: STBC 0x004c2920 _$E37
// FUNCTION: STBC 0x004c2930 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c3b00 _$E52
// FUNCTION: STBC 0x004c3b10 _$E51
// FUNCTION: STBC 0x004c3b20 _$E70
// FUNCTION: STBC 0x004c3b30 _$E69
// FUNCTION: STBC 0x004c3b40 _$E82
// FUNCTION: STBC 0x004c3b50 _$E81
// FUNCTION: STBC 0x004c3b60 _$E86
// FUNCTION: STBC 0x004c3b70 _$E85
// FUNCTION: STBC 0x004c3b80 _$E90
// FUNCTION: STBC 0x004c3b90 _$E89
// FUNCTION: STBC 0x004c3ba0 _$E107
// FUNCTION: STBC 0x004c3bb0 _$E106
// FUNCTION: STBC 0x004c3c90 _$E122
// FUNCTION: STBC 0x004c3ca0 _$E121
// FUNCTION: STBC 0x004c3f90 _$E126
// FUNCTION: STBC 0x004c3fa0 _$E125
// FUNCTION: STBC 0x004c4150 _$E130
// FUNCTION: STBC 0x004c4160 _$E129
// FUNCTION: STBC 0x004c4170 _$E137
// FUNCTION: STBC 0x004c4180 _$E136
// FUNCTION: STBC 0x004c41d0 _$E141
// FUNCTION: STBC 0x004c41e0 _$E140
// FUNCTION: STBC 0x004c42a0 _$E147
// FUNCTION: STBC 0x004c42b0 _$E146
// FUNCTION: STBC 0x004c42c0 _$E112
// FUNCTION: STBC 0x004c42d0 _$E111
// FUNCTION: STBC 0x004c42e0 _$E116
// FUNCTION: STBC 0x004c42f0 _$E115
// FUNCTION: STBC 0x004c43c0 _$E207
// FUNCTION: STBC 0x004c43d0 _$E206
// FUNCTION: STBC 0x004c43e0 _$E220
// FUNCTION: STBC 0x004c43f0 _$E219
// FUNCTION: STBC 0x004c45d0 _$E265
// FUNCTION: STBC 0x004c45e0 _$E264
// FUNCTION: STBC 0x004c4890 _$E74
// FUNCTION: STBC 0x004c48a0 _$E73
// FUNCTION: STBC 0x004c4b90 _$E78
// FUNCTION: STBC 0x004c4ba0 _$E77
// FUNCTION: STBC 0x004c5110 _$E178
// FUNCTION: STBC 0x004c5120 _$E177
// FUNCTION: STBC 0x004c5130 _$E250
// FUNCTION: STBC 0x004c5140 _$E249
// FUNCTION: STBC 0x004c5150 _$E173
// FUNCTION: STBC 0x004c5160 _$E172
// FUNCTION: STBC 0x004c5170 _$E183
// FUNCTION: STBC 0x004c5180 _$E182
// FUNCTION: STBC 0x004c5190 _$E225
// FUNCTION: STBC 0x004c51a0 _$E224
// FUNCTION: STBC 0x004c51b0 _$E188
// FUNCTION: STBC 0x004c51c0 _$E187
// FUNCTION: STBC 0x004c51d0 _$E192
// FUNCTION: STBC 0x004c51e0 _$E191
// FUNCTION: STBC 0x004c51f0 _$E196
// FUNCTION: STBC 0x004c5200 _$E195

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x004bcbc0 _$E437

// DATA: STBC 0x00983c60
// FUNCTION: STBC 0x004bcbd0 _$E436
FeatureCollector *MetaVolumePolygonizer::mesh = new FeatureCollector( false, false, false );
// DATA: STBC 0x00984478
// FUNCTION: STBC 0x004bcc40 _$E440
// FUNCTION: STBC 0x004bcc50 _$E439
NiColor MetaVolumePolygonizer::gridColors[5];
// DATA: STBC 0x0098454c
int MetaVolumePolygonizer::gridColorIndex;
// DATA: STBC 0x00984514
unsigned char *MetaVolumePolygonizer::cellBuffers[2];
// DATA: STBC 0x0098451c
unsigned int MetaVolumePolygonizer::cellBufferSize;
// DATA: STBC 0x0098406c
unsigned int MetaVolumePolygonizer::cubeEdges[256];
// DATA: STBC 0x00983c68
unsigned int MetaVolumePolygonizer::cubeNeighbours[256];
// DATA: STBC 0x00984504
DamageBitArray *MetaVolumePolygonizer::unknown984504;
// DATA: STBC 0x00984508
unsigned int *MetaVolumePolygonizer::runMasks;
// DATA: STBC 0x0098450c
unsigned short MetaVolumePolygonizer::runMaskCount;
// DATA: STBC 0x00984510
unsigned char *MetaVolumePolygonizer::unknown984510;
// DATA: STBC 0x00984520
unsigned char *MetaVolumePolygonizer::pointBuffer;
// DATA: STBC 0x00984524
unsigned int MetaVolumePolygonizer::pointBufferSize;
// DATA: STBC 0x00984528
float *MetaVolumePolygonizer::layerWeightBlocks[2];
// DATA: STBC 0x00984530
unsigned char *MetaVolumePolygonizer::layerWeighedBlocks[2];
// DATA: STBC 0x00984538
int MetaVolumePolygonizer::layerBlockSize;
// DATA: STBC 0x0098453c
unsigned short *MetaVolumePolygonizer::remapBuffer;
// DATA: STBC 0x00984540
int MetaVolumePolygonizer::remapBufferSize;
// DATA: STBC 0x00984544
unsigned char *MetaVolumePolygonizer::usedBuffer;
// DATA: STBC 0x00984548
int MetaVolumePolygonizer::usedBufferSize;

/*
================
MetaVolumePolygonizer::Initialize
================
*/
// FUNCTION: STBC 0x004bcc70
void MetaVolumePolygonizer::Initialize() {
	if ( mesh == NULL ) {
		mesh = new FeatureCollector( false, false, false );
	}
	gridColors[0] = NiColor( 1.0f, 0.0f, 0.0f );
	gridColors[1] = NiColor( 0.0f, 1.0f, 0.0f );
	gridColors[2] = NiColor( 1.0f, 1.0f, 0.0f );
	gridColors[3] = NiColor( 1.0f, 0.5f, 0.5f );
	gridColors[4] = NiColor( 0.5f, 0.5f, 0.5f );
	BuildTables();
}

/*
================
MetaVolumePolygonizer::Terminate
================
*/
// FUNCTION: STBC 0x004bcd80
// PARKED: register choice: retail loads the bit array pointer into EAX and copies it to EDI for its delete, this build loads EDI directly; the rest is exact
void MetaVolumePolygonizer::Terminate() {
	delete mesh;
	mesh = NULL;
	delete [] runMasks;
	runMasks = NULL;
	runMaskCount = 0;
	delete [] unknown984510;
	unknown984510 = NULL;
	delete unknown984504;
	unknown984504 = NULL;
	delete [] cellBuffers[0];
	cellBuffers[0] = NULL;
	delete [] cellBuffers[1];
	cellBuffers[1] = NULL;
	cellBufferSize = 0;
	delete [] layerWeightBlocks[0];
	layerWeightBlocks[0] = NULL;
	delete [] layerWeightBlocks[1];
	layerWeightBlocks[1] = NULL;
	delete [] layerWeighedBlocks[0];
	layerWeighedBlocks[0] = NULL;
	delete [] layerWeighedBlocks[1];
	layerWeighedBlocks[1] = NULL;
	layerBlockSize = 0;
	delete [] pointBuffer;
	pointBufferSize = 0;
}

/*
================
MetaVolumePolygonizer::BuildTables

For each pattern of a cell's eight corners (bit n is corner n, x fastest),
one bit per part of the cell's 3x3x3 lattice other than its centre: the
corners, the edges' midpoints and the faces' centres, in lattice order.
cubeEdges has a part's bit when every corner it touches is set,
cubeNeighbours when any is.
================
*/
// FUNCTION: STBC 0x004bce80
void MetaVolumePolygonizer::BuildTables() {
	for ( int i = 0; i < 256; i++ ) {
		cubeEdges[i] = 0;
		cubeNeighbours[i] = 0;
		bool c0 = ( i & 0x1 ) != 0;
		bool c1 = ( i & 0x2 ) != 0;
		bool c2 = ( i & 0x4 ) != 0;
		bool c3 = ( i & 0x8 ) != 0;
		bool c4 = ( i & 0x10 ) != 0;
		bool c5 = ( i & 0x20 ) != 0;
		bool c6 = ( i & 0x40 ) != 0;
		bool c7 = ( i & 0x80 ) != 0;

		if ( c0 ) { cubeEdges[i] |= 0x1; cubeNeighbours[i] |= 0x1; }
		if ( c0 && c1 ) { cubeEdges[i] |= 0x2; }
		if ( c0 || c1 ) { cubeNeighbours[i] |= 0x2; }
		if ( c1 ) { cubeEdges[i] |= 0x4; cubeNeighbours[i] |= 0x4; }
		if ( c0 && c2 ) { cubeEdges[i] |= 0x8; }
		if ( c0 || c2 ) { cubeNeighbours[i] |= 0x8; }
		if ( c0 && c1 && c2 && c3 ) { cubeEdges[i] |= 0x10; }
		if ( c0 || c1 || c2 || c3 ) { cubeNeighbours[i] |= 0x10; }
		if ( c1 && c3 ) { cubeEdges[i] |= 0x20; }
		if ( c1 || c3 ) { cubeNeighbours[i] |= 0x20; }
		if ( c2 ) { cubeEdges[i] |= 0x40; cubeNeighbours[i] |= 0x40; }
		if ( c2 && c3 ) { cubeEdges[i] |= 0x80; }
		if ( c2 || c3 ) { cubeNeighbours[i] |= 0x80; }
		if ( c3 ) { cubeEdges[i] |= 0x100; cubeNeighbours[i] |= 0x100; }

		if ( c0 && c4 ) { cubeEdges[i] |= 0x200; }
		if ( c0 || c4 ) { cubeNeighbours[i] |= 0x200; }
		if ( c0 && c1 && c4 && c5 ) { cubeEdges[i] |= 0x400; }
		if ( c0 || c1 || c4 || c5 ) { cubeNeighbours[i] |= 0x400; }
		if ( c1 && c5 ) { cubeEdges[i] |= 0x800; }
		if ( c1 || c5 ) { cubeNeighbours[i] |= 0x800; }
		if ( c0 && c2 && c4 && c6 ) { cubeEdges[i] |= 0x1000; }
		if ( c0 || c2 || c4 || c6 ) { cubeNeighbours[i] |= 0x1000; }
		if ( c1 && c3 && c5 && c7 ) { cubeEdges[i] |= 0x2000; }
		if ( c1 || c3 || c5 || c7 ) { cubeNeighbours[i] |= 0x2000; }
		if ( c2 && c6 ) { cubeEdges[i] |= 0x4000; }
		if ( c2 || c6 ) { cubeNeighbours[i] |= 0x4000; }
		if ( c2 && c3 && c6 && c7 ) { cubeEdges[i] |= 0x8000; }
		if ( c2 || c3 || c6 || c7 ) { cubeNeighbours[i] |= 0x8000; }
		if ( c3 && c7 ) { cubeEdges[i] |= 0x10000; }
		if ( c3 || c7 ) { cubeNeighbours[i] |= 0x10000; }

		if ( c4 ) { cubeEdges[i] |= 0x20000; cubeNeighbours[i] |= 0x20000; }
		if ( c4 && c5 ) { cubeEdges[i] |= 0x40000; }
		if ( c4 || c5 ) { cubeNeighbours[i] |= 0x40000; }
		if ( c5 ) { cubeEdges[i] |= 0x80000; cubeNeighbours[i] |= 0x80000; }
		if ( c4 && c6 ) { cubeEdges[i] |= 0x100000; }
		if ( c4 || c6 ) { cubeNeighbours[i] |= 0x100000; }
		if ( c4 && c5 && c6 && c7 ) { cubeEdges[i] |= 0x200000; }
		if ( c4 || c5 || c6 || c7 ) { cubeNeighbours[i] |= 0x200000; }
		if ( c5 && c7 ) { cubeEdges[i] |= 0x400000; }
		if ( c5 || c7 ) { cubeNeighbours[i] |= 0x400000; }
		if ( c6 ) { cubeEdges[i] |= 0x800000; cubeNeighbours[i] |= 0x800000; }
		if ( c6 && c7 ) { cubeEdges[i] |= 0x1000000; }
		if ( c6 || c7 ) { cubeNeighbours[i] |= 0x1000000; }
		if ( c7 ) { cubeEdges[i] |= 0x2000000; cubeNeighbours[i] |= 0x2000000; }
	}
}

/*
================
MetaVolumePolygonizer::MetaVolumePolygonizer
================
*/
// FUNCTION: STBC 0x004bd2d0
MetaVolumePolygonizer::MetaVolumePolygonizer() : volumes( 2 ), floodQueue( 50 ), grids( 2 ) {
	intactPoints = NULL;
	grid = NULL;
	breakableComponentsEnabled = false;
	volumeDamageGeometryEnabled = false;
	cellCount = 0;
	seedCount = 0;
}

/*
================
MetaVolumePolygonizer::~MetaVolumePolygonizer
================
*/
// FUNCTION: STBC 0x004bd4d0
MetaVolumePolygonizer::~MetaVolumePolygonizer() {
	NiTMapIterator pos = clippedVoxelTris.GetFirstPos();
	delete intactPoints;
	while ( pos ) {
		__int64 key;
		IndexChunk *block;
		clippedVoxelTris.GetNext( pos, key, block );
		delete block;
	}
	delete grid;
	DeleteGrids();
}

/*
================
MetaVolumePolygonizer::DeleteGrids
================
*/
// FUNCTION: STBC 0x004bd710
void MetaVolumePolygonizer::DeleteGrids() {
	NiTListIterator pos = grids.GetHeadPos();
	while ( pos ) {
		DamageVoxelGrid *grid_ = grids.GetNext( pos );
		delete grid_;
	}
	grids.RemoveAll();
}

// a cube's lower corners, as offsets in x and y; the upper ones are the
// same at z + 1
// DATA: STBC 0x0088c6f4
static const int cubeCornerOffsets[4][2] = {
	{ 0, 0 },
	{ 0, 1 },
	{ 1, 1 },
	{ 1, 0 }
};
// the order the corners' bits are tested in
// DATA: STBC 0x0088c714
static const int cubeCornerOrder[4] = { 0, 1, 3, 2 };

/*
================
MetaVolumePolygonizer::SetUpSceneGraph

The name is DamageTool.exe's (?SetUpSceneGraph@MetaVolumePolygonizer@@QAEXPAVNiNode@@PAVNiTextureProperty@@@Z,
0x413FA0: the same node, its properties and its attachment, in an
earlier revision without the material and the grid), and so is the
NiTextureProperty * (the same code as an NiProperty * here).
================
*/
// FUNCTION: STBC 0x004bd7a0
void MetaVolumePolygonizer::SetUpSceneGraph( NiNode *parent, NiTextureProperty *property ) {
	// MATCH-PENDING: R17, exact only through the invented DamageVoxelGrid::SetDebugNode (DamageVoxelGrid.h), the one more inline site after the AttachChild that keeps SetClampMode's SetField out of line as retail's; no evidence shows it (user's ruling, 2026-11-18)
	debugNode = new NiNode;
	debugNode->AttachProperty( property );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	textureMode->SetClampMode( NiTextureModeProperty::WRAP_S_WRAP_T );
	textureMode->SetFilterMode( NiTextureModeProperty::FILTER_TRILERP );
	debugNode->AttachProperty( textureMode );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	debugNode->AttachProperty( vertexColor );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( NiColor::WHITE );
	debugNode->AttachProperty( material );

	parent->AttachChild( debugNode, false );
	if ( grid != NULL ) {
		grid->SetDebugNode( debugNode );
	}
}

/*
================
MetaVolumePolygonizer::AddVolume
================
*/
// FUNCTION: STBC 0x004bd9f0
void MetaVolumePolygonizer::AddVolume( MetaVolume *volume ) {
	if ( boundMin.x <= volume->GetBoxMax().x && boundMax.x >= volume->GetBoxMin().x
	  && boundMin.y <= volume->GetBoxMax().y && boundMax.y >= volume->GetBoxMin().y
	  && boundMin.z <= volume->GetBoxMax().z && boundMax.z >= volume->GetBoxMin().z ) {
		volumes.AddTail( volume );
	}
}

/*
================
MetaVolumePolygonizer::GatherLiveVolumes

The cells around the volume run from its box less one cell up to its box
plus two, clamped to the grid. The name is DamageTool.exe's
(GatherLiveVolumes, 0x414230, which takes the box as parameters).
================
*/
// FUNCTION: STBC 0x004bdab0
bool MetaVolumePolygonizer::GatherLiveVolumes( void ) {
	nearVolumes.RemoveAll();
	if ( volumes.GetSize() == 0 ) {
		return false;
	}
	MetaVolume *volume = volumes.RemoveHead();
	for ( int i = 0; i < 3; i++ ) {
		int lower = (int)( ( volume->GetBoxMin()[i] - boundMin[i] ) / cellSize );
		boxLower[i] = lower >= 0 ? lower : 0;
		int upper = (int)( ( volume->GetBoxMax()[i] - boundMin[i] ) / cellSize ) + 2;
		if ( upper > size[i] ) {
			upper = size[i];
		}
		boxUpper[i] = upper;
	}
	NiPoint3 low( boxLower[0] * cellSize + boundMin.x, boxLower[1] * cellSize + boundMin.y, boxLower[2] * cellSize + boundMin.z );
	NiPoint3 high( boxUpper[0] * cellSize + boundMin.x, boxUpper[1] * cellSize + boundMin.y, boxUpper[2] * cellSize + boundMin.z );
	volumeList->GetInfluencing( low, high, nearVolumes );
	return true;
}

/*
================
MetaVolumePolygonizer::UpdateVoxel

The corners' weights are kept per layer of the box, so each grid point is
weighed once; a point weighed here for the first time loses its bit in
intactPoints when its weight passes breakLevel.
================
*/
// FUNCTION: STBC 0x004bdc30
void MetaVolumePolygonizer::UpdateVoxel( Voxel &cube, unsigned short x, unsigned short y, unsigned short z ) {
	cube.x = x;
	cube.y = y;
	cube.z = z;
	float cornerX = x * cellSize + boundMin.x;
	float cornerY = y * cellSize + boundMin.y;
	float cornerZ = z * cellSize + boundMin.z;
	NiPoint3 *cubeCorners = cube.corners;
	int i;
	for ( i = 0; i < 8; i++ ) {
		cubeCorners[i].x = cornerX;
		cubeCorners[i].y = cornerY;
		cubeCorners[i].z = cornerZ;
	}
	cubeCorners[1].y += cellSize;
	cubeCorners[2].x += cellSize;
	cubeCorners[2].y += cellSize;
	cubeCorners[3].x += cellSize;
	cubeCorners[4].z += cellSize;
	cubeCorners[5].y += cellSize;
	cubeCorners[5].z += cellSize;
	cubeCorners[6].x += cellSize;
	cubeCorners[6].y += cellSize;
	cubeCorners[6].z += cellSize;
	cubeCorners[7].x += cellSize;
	cubeCorners[7].z += cellSize;
	if ( volumeDamageGeometryEnabled ) {
		cube.key = ( (__int64)x << 32 ) | ( (__int64)y << 16 ) | z;
	}

	bool weighed[8] = { false, false, false, false, false, false, false, false };
	for ( i = 0; i < 4; i++ ) {
		int index = ( y + cubeCornerOffsets[i][1] - boxLower[1] ) * layerSize[0] - boxLower[0] + x + cubeCornerOffsets[i][0];
		if ( !layerWeighed[0][index] ) {
			weighed[i] = true;
			layerWeights[0][index] = MetaVolumePool::GetSampleAtPoint( cube.corners[i], nearVolumes );
			layerWeighed[0][index] = true;
		}
		cube.weights[i] = layerWeights[0][index];
		if ( !layerWeighed[1][index] ) {
			weighed[i] = true;
			layerWeights[1][index] = MetaVolumePool::GetSampleAtPoint( cube.corners[i + 4], nearVolumes );
			layerWeighed[1][index] = true;
		}
		cube.weights[i + 4] = layerWeights[1][index];
	}
	if ( !breakableComponentsEnabled ) {
		return;
	}

	unsigned int corners = 0;
	for ( i = 0; i < 4; i++ ) {
		int corner = cubeCornerOrder[i];
		if ( cube.weights[corner] > breakLevel ) {
			if ( weighed[corner] ) {
				ClearPoint( x + cubeCornerOffsets[corner][0], y + cubeCornerOffsets[corner][1], z );
			}
			corners |= 1 << corner;
		}
		if ( cube.weights[corner + 4] > breakLevel ) {
			if ( weighed[corner] ) {
				ClearPoint( x + cubeCornerOffsets[corner][0], y + cubeCornerOffsets[corner][1], z + 1 );
			}
			corners |= 1 << ( corner + 4 );
		}
	}
	if ( corners == 0 ) {
		return;
	}
	if ( corners == 0xFF ) {
		if ( !volumeDamageGeometryEnabled ) {
			grid->Clear( x, y, z );
		}
		return;
	}
	unsigned int edges = voxelData->GetVoxelData()->GetSurfaceCrossings( x, y, z );
	if ( ( cubeEdges[~corners & 0xFF] & edges ) && ( cubeNeighbours[corners] & edges ) ) {
		GetCornerBits( x, y, z );
		seedCells.Set( ( size[1] * z + y ) * size[0] + x );
		if ( ++seedCount == 1 ) {
			searchLower[0] = x;
			searchLower[1] = y;
			searchLower[2] = z;
			searchUpper[0] = x + 1;
			searchUpper[1] = y + 1;
			searchUpper[2] = z + 1;
			return;
		}
		if ( searchLower[0] > x ) {
			searchLower[0] = x;
		} else if ( searchUpper[0] < x + 1 ) {
			searchUpper[0] = x + 1;
		}
		if ( searchLower[1] > y ) {
			searchLower[1] = y;
		} else if ( searchUpper[1] < y + 1 ) {
			searchUpper[1] = y + 1;
		}
		if ( searchLower[2] > z ) {
			searchLower[2] = z;
		} else if ( searchUpper[2] < z + 1 ) {
			searchUpper[2] = z + 1;
		}
	}
}

/*
================
MetaVolumePolygonizer::WalkVoxels

Builds the volume damage geometry around the volume being worked on: each
cell of the box that the current grid has set and that no earlier volume
reached (visitedCells) is weighed and turned into triangles, from the surface
cell's tree when the voxel data has one and the volume damage geometry is on.
The weights are kept per layer of z and handed on to the next. The name is
DamageTool.exe's: its WalkVoxels (0x414650) is the same walk (the layer
buffers, UpdateVoxel and both Polygonize forms), with the box passed in.
================
*/
// FUNCTION: STBC 0x004be1b0
// DRAFT: reload order at the x loop's exit: retail reloads y before z, this build z before y (one instruction apart); the rest is exact
void MetaVolumePolygonizer::WalkVoxels( void ) {
	layerSize[0] = boxUpper[0] - boxLower[0] + 1;
	layerSize[1] = boxUpper[1] - boxLower[1] + 1;
	int count = layerSize[1] * layerSize[0];
	if ( layerBlockSize < count ) {
		delete [] layerWeightBlocks[0];
		layerWeightBlocks[0] = new float[count];
		delete [] layerWeightBlocks[1];
		layerWeightBlocks[1] = new float[count];
		delete [] layerWeighedBlocks[0];
		layerWeighedBlocks[0] = new unsigned char[count];
		delete [] layerWeighedBlocks[1];
		layerWeighedBlocks[1] = new unsigned char[count];
		layerBlockSize = count;
	}
	layerWeights[0] = layerWeightBlocks[0];
	layerWeights[1] = layerWeightBlocks[1];
	layerWeighed[0] = layerWeighedBlocks[0];
	layerWeighed[1] = layerWeighedBlocks[1];
	memset( layerWeighed[0], 0, count );
	memset( layerWeighed[1], 0, count );

	Voxel cube;
	float *weights;
	unsigned char *weighed;
	if ( volumeDamageGeometryEnabled ) {
		for ( unsigned short z = boxLower[2]; z < boxUpper[2]; z++ ) {
			for ( unsigned short y = boxLower[1]; y < boxUpper[1]; y++ ) {
				for ( unsigned short x = boxLower[0]; x < boxUpper[0]; x++ ) {
					if ( grid->IsSet( x, y, z ) && !visitedCells.TestAndSet( ( size[1] * z + y ) * size[0] + x ) ) {
						UpdateVoxel( cube, x, y, z );
						const NiBinaryVoxelData::VoxelPackedBsp *cell;
						if ( voxelData->GetVoxelData()->VoxelIsBoundary( x, y, z, cell ) ) {
							Polygonize( cube, voxelData->GetVoxelData()->Unpack( cell ) );
						} else {
							Polygonize( cube );
						}
					}
				}
			}
			weights = layerWeights[0];
			layerWeights[0] = layerWeights[1];
			layerWeights[1] = weights;
			weighed = layerWeighed[0];
			layerWeighed[0] = layerWeighed[1];
			layerWeighed[1] = weighed;
			memset( weighed, 0, count );
		}
	} else {
		for ( unsigned short z = boxLower[2]; z < boxUpper[2]; z++ ) {
			for ( unsigned short y = boxLower[1]; y < boxUpper[1]; y++ ) {
				for ( unsigned short x = boxLower[0]; x < boxUpper[0]; x++ ) {
					if ( grid->IsSet( x, y, z ) && !visitedCells.TestAndSet( ( size[1] * z + y ) * size[0] + x ) ) {
						UpdateVoxel( cube, x, y, z );
					}
				}
			}
			weights = layerWeights[0];
			layerWeights[0] = layerWeights[1];
			layerWeights[1] = weights;
			weighed = layerWeighed[0];
			layerWeighed[0] = layerWeighed[1];
			layerWeighed[1] = weighed;
			memset( weighed, 0, layerSize[1] * layerSize[0] );
		}
	}
}

/*
================
MetaVolumePolygonizer::CollectFeatures

Packs what the volumes built: the triangles the maps still name move down
to the front and the vertices only they use likewise, the maps' indices
follow, and the packed arrays become the shape's new data.
================
*/
// FUNCTION: STBC 0x004be640
// DRAFT: structure matches (both packs, the map walks with inline SetAt/RemoveAt, the do-while block walk, the corner cursors, the shape rebuild); retail keeps this in EBX (ours ESI), the triangle list in EBP and the vertex/new-vertex counts in frame slots, 4 bytes more frame (one more 4-byte local, framemap)
void MetaVolumePolygonizer::CollectFeatures( void ) {
	int meshTriangles = mesh->GetTriangleCount();
	if ( meshTriangles == 0 ) {
		return;
	}
	unsigned short *remap;
	if ( remapBufferSize < meshTriangles * 2 ) {
		delete [] remapBuffer;
		remap = new unsigned short[meshTriangles];
		remapBuffer = remap;
		remapBufferSize = meshTriangles * 2;
	} else {
		remap = remapBuffer;
	}
	memset( remap, 0xFF, meshTriangles * 2 );
	NiTMapIterator pos = voxelTris.GetFirstPos();
	int triangleCount = 0;
	while ( pos ) {
		__int64 key;
		TriIndex triangles;
		voxelTris.GetNext( pos, key, triangles );
		for ( int i = 0; triangles.indices[i] != 0xFFFF; i++ ) {
			remap[triangles.indices[i]] = triangleCount;
			triangles.indices[i] = triangleCount++;
		}
		voxelTris.SetAt( key, triangles );
	}
	pos = clippedVoxelTris.GetFirstPos();
	while ( pos ) {
		__int64 key;
		IndexChunk *block;
		clippedVoxelTris.GetNext( pos, key, block );
		do {
			for ( int i = 0; i < 12 && block->indices[i] != 0xFFFF; i++ ) {
				remap[block->indices[i]] = triangleCount;
				block->indices[i] = triangleCount++;
			}
			block = block->next;
		} while ( block != NULL );
	}
	unsigned short *triList = new unsigned short[triangleCount * 3];
	mesh->PackTris( triList, remap );

	int vertexCount = mesh->GetVertexCount();
	unsigned char *used;
	if ( usedBufferSize < vertexCount ) {
		delete [] usedBuffer;
		used = new unsigned char[vertexCount];
		usedBuffer = used;
		usedBufferSize = vertexCount;
	} else {
		used = usedBuffer;
	}
	memset( used, 0, vertexCount );
	unsigned short *corner = triList;
	int t;
	for ( t = 0; t < triangleCount; t++ ) {
		used[*corner++] = 1;
		used[*corner++] = 1;
		used[*corner++] = 1;
	}
	if ( remapBufferSize < vertexCount * 2 ) {
		delete [] remapBuffer;
		remap = new unsigned short[vertexCount];
		remapBuffer = remap;
		remapBufferSize = vertexCount * 2;
	} else {
		remap = remapBuffer;
	}
	memset( remap, 0xFF, vertexCount * 2 );
	int newVertexCount = 0;
	int v;
	for ( v = 0; v < vertexCount; v++ ) {
		if ( used[v] ) {
			remap[v] = newVertexCount++;
		}
	}
	pos = sharedVertices.GetFirstPos();
	while ( pos ) {
		__int64 key;
		VertexInfo vertex;
		sharedVertices.GetNext( pos, key, vertex );
		unsigned short moved = remap[vertex.index];
		if ( moved == 0xFFFF ) {
			sharedVertices.RemoveAt( key );
		} else {
			vertex.index = moved;
			vertex.placed = 0;
			sharedVertices.SetAt( key, vertex );
		}
	}
	NiPoint3 *vertices = new NiPoint3[newVertexCount];
	mesh->PackVerts( remap, vertices, NULL, NULL, NULL );
	corner = triList;
	for ( t = 0; t < triangleCount; t++ ) {
		*corner = remap[*corner];
		corner++;
		*corner = remap[*corner];
		corner++;
		*corner = remap[*corner];
		corner++;
	}
	if ( damageShape != NULL && damageShape->GetParent() != NULL ) {
		damageShape->GetParent()->DetachChild( damageShape );
	}
	NiPoint2 *textures = new NiPoint2[newVertexCount];
	for ( v = 0; v < newVertexCount; v++ ) {
		textures[v].x = ( vertices[v].z - boundMin.z ) / 20.0f;
		textures[v].y = ( vertices[v].y - boundMin.y ) / 20.0f;
	}
	damageShape = new NiTriShape( newVertexCount, vertices, NULL, NULL, textures, triangleCount, triList );
	debugNode->AttachChild( damageShape, false );
	damageShape->Update( 0.0f );
	damageShape->UpdateProperties();
	damageShape->UpdateEffects();
}

/*
================
MetaVolumePolygonizer::SetVolumeDamageGeometryEnabled

(named after DamageableObject's setting that SetupModel hands it through
Damage)
================
*/
// FUNCTION: STBC 0x004bee40
void MetaVolumePolygonizer::SetVolumeDamageGeometryEnabled( bool enable ) {
	if ( enable == true && voxelData != NULL && debugNode != NULL ) {
		volumeDamageGeometryEnabled = true;
	} else {
		volumeDamageGeometryEnabled = false;
	}
}

/*
================
MetaVolumePolygonizer::SetBreakableComponentsEnabled

Starts with every grid point's bit set and every cell's bit clear. Named
after DamageableObject's setting that SetupModel hands it through Damage.
================
*/
// FUNCTION: STBC 0x004bee70
void MetaVolumePolygonizer::SetBreakableComponentsEnabled( bool enable ) {
	if ( enable == true && voxelData != NULL ) {
		delete [] intactPoints;
		unsigned int points = ( size[0] + 1 ) * ( size[1] + 1 ) * ( size[2] + 1 );
		unsigned int bytes = ( points >> 3 ) + 1;
		intactPoints = new unsigned char[bytes];
		memset( intactPoints, 0xFF, bytes );
		seedCells.SetSize( size[0] * size[1] * size[2] );
		if ( seedCells.bits != NULL ) {
			memset( seedCells.bits, 0, seedCells.GetByteCount() );
		}
		breakableComponentsEnabled = true;
	} else {
		breakableComponentsEnabled = false;
	}
}

/*
================
MetaVolumePolygonizer::Refresh
================
*/
// FUNCTION: STBC 0x004befa0
// PARKED: inline budget: in the children's RemoveAll retail keeps the null smart pointer temporary in memory and destroys it out of line (0x401EA0), so it has no register free for zero; this build folds the temporary and caches zero in EBP; the rest follows
void MetaVolumePolygonizer::Refresh( void ) {
	if ( !volumeDamageGeometryEnabled && !breakableComponentsEnabled ) {
		return;
	}
	if ( breakableComponentsEnabled ) {
		if ( seedCells.bits != NULL ) {
			memset( seedCells.bits, 0, seedCells.GetByteCount() );
		}
		seedCount = 0;
		DeleteGrids();
	}
	if ( volumes.GetSize() == 0 ) {
		return;
	}
	if ( volumeDamageGeometryEnabled ) {
		if ( damageShape != NULL ) {
			mesh->SetBaseVertBuffer( damageShape->GetShapeData()->GetVertexCount(), damageShape->GetShapeData()->GetVertices(), NULL, NULL, NULL );
			mesh->SetBaseTriBuffer( damageShape->GetShapeData()->GetTriangleCount(), damageShape->GetTriList() );
		} else {
			mesh->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
			mesh->SetBaseTriBuffer( 0, NULL );
		}
	}
	if ( visitedCells.bits != NULL ) {
		memset( visitedCells.bits, 0, visitedCells.GetByteCount() );
	}
	while ( GatherLiveVolumes() ) {
		WalkVoxels();
	}
	if ( volumeDamageGeometryEnabled ) {
		CollectFeatures();
	}
	if ( !breakableComponentsEnabled ) {
		return;
	}
	if ( gridLinesNode != NULL ) {
		gridLinesNode->RemoveAllChildren();
	}
	if ( seedCount == 0 ) {
		return;
	}
	int cells = size[2] * size[1] * size[0];
	unsigned int bytes = cells / 8 + 1;
	if ( cellBufferSize < bytes ) {
		delete [] cellBuffers[0];
		cellBuffers[0] = new unsigned char[bytes];
		delete [] cellBuffers[1];
		cellBuffers[1] = new unsigned char[bytes];
		cellBufferSize = bytes;
	}
	groupCells = cellBuffers[0];
	neighbourCells = cellBuffers[1];
	do {
		unsigned short cell[3];
		FindSetCell( &cell[0], &cell[1], &cell[2] );
		memset( groupCells, 0, bytes );
		memset( neighbourCells, 0, bytes );
		groupLower[1] = cell[1];
		groupUpper[1] = cell[1];
		groupCellCount = 0;
		groupLower[0] = cell[0];
		groupLower[2] = cell[2];
		groupUpper[0] = cell[0];
		groupUpper[2] = cell[2];
		FloodGroup( cell[0], cell[1], cell[2] );
		DamageVoxelGrid *grid_ = new DamageVoxelGrid( groupCells, size, groupCellCount, groupLower, groupUpper, boundMin, cellSize, debugNode );
		grids.AddTail( grid_ );
		if ( gridLinesNode != NULL ) {
			gridLinesNode->AttachChild( grid_->CreateLines( &gridColors[gridColorIndex++ % 5] ), false );
		}
	} while ( seedCount > 0 );
}

/*
================
MetaVolumePolygonizer::SetVoxelData
================
*/
// FUNCTION: STBC 0x004bf440
// PARKED: inline budget: the corners go through SetExtents (DamageTool.exe 0x415380) as retail's nested level shows, each argument read through a fresh GetVoxelData as retail reads the sizes after the copies; retail calls both copies out of line (share < 57 at SetExtents, here 99) yet expands DecRefCount in the first assignment (share >= 68, here 51): about 200 units charged between them that this build doesn't have
void MetaVolumePolygonizer::SetVoxelData( NiBinaryVoxelExtraData *data, bool clear ) {
	voxelData = data;
	SetExtents( voxelData->GetVoxelData()->boundMin, voxelData->GetVoxelData()->boundMax, voxelData->GetVoxelData()->sizeX,
				voxelData->GetVoxelData()->sizeY, voxelData->GetVoxelData()->sizeZ );
	cellSize = voxelData->GetVoxelData()->cellSize;
	cellCount = size[0] * size[1] * size[2];
	visitedCells.SetSize( cellCount );

	unsigned short lower[3];
	unsigned short upper[3];
	lower[0] = 0;
	lower[1] = 0;
	lower[2] = 0;
	upper[0] = size[0] - 1;
	upper[1] = size[1] - 1;
	upper[2] = size[2] - 1;
	grid = new DamageVoxelGrid( NULL, size, size[0] * size[1] * size[2], lower, upper, boundMin, cellSize, debugNode );

	if ( clear ) {
		for ( unsigned short z = 0; z < size[2]; z++ ) {
			for ( unsigned short y = 0; y < size[1]; y++ ) {
				for ( unsigned short x = 0; x < size[0]; x++ ) {
					const NiBinaryVoxelData::VoxelPackedBsp *cell;
					if ( !voxelData->GetVoxelData()->VoxelIsInside( x, y, z ) && !voxelData->GetVoxelData()->VoxelIsBoundary( x, y, z, cell ) ) {
						grid->Clear( x, y, z );
					}
				}
			}
		}
	}
	cellCount = grid->setCount;
}

// The marching-cube tables (invented names). Retail holds them, with neighbourOffsets, as one run
// of .data in this order (0x8DD350-0x8E0CDC), so none of them is const. The edges a pattern of set
// corners makes the surface cross, one bit per edge
// DATA: STBC 0x008dd350
static unsigned int cubeEdgeFlags[256] = {
	0x000, 0x109, 0x203, 0x30A, 0x406, 0x50F, 0x605, 0x70C,
	0x80C, 0x905, 0xA0F, 0xB06, 0xC0A, 0xD03, 0xE09, 0xF00,
	0x190, 0x099, 0x393, 0x29A, 0x596, 0x49F, 0x795, 0x69C,
	0x99C, 0x895, 0xB9F, 0xA96, 0xD9A, 0xC93, 0xF99, 0xE90,
	0x230, 0x339, 0x033, 0x13A, 0x636, 0x73F, 0x435, 0x53C,
	0xA3C, 0xB35, 0x83F, 0x936, 0xE3A, 0xF33, 0xC39, 0xD30,
	0x3A0, 0x2A9, 0x1A3, 0x0AA, 0x7A6, 0x6AF, 0x5A5, 0x4AC,
	0xBAC, 0xAA5, 0x9AF, 0x8A6, 0xFAA, 0xEA3, 0xDA9, 0xCA0,
	0x460, 0x569, 0x663, 0x76A, 0x066, 0x16F, 0x265, 0x36C,
	0xC6C, 0xD65, 0xE6F, 0xF66, 0x86A, 0x963, 0xA69, 0xB60,
	0x5F0, 0x4F9, 0x7F3, 0x6FA, 0x1F6, 0x0FF, 0x3F5, 0x2FC,
	0xDFC, 0xCF5, 0xFFF, 0xEF6, 0x9FA, 0x8F3, 0xBF9, 0xAF0,
	0x650, 0x759, 0x453, 0x55A, 0x256, 0x35F, 0x055, 0x15C,
	0xE5C, 0xF55, 0xC5F, 0xD56, 0xA5A, 0xB53, 0x859, 0x950,
	0x7C0, 0x6C9, 0x5C3, 0x4CA, 0x3C6, 0x2CF, 0x1C5, 0x0CC,
	0xFCC, 0xEC5, 0xDCF, 0xCC6, 0xBCA, 0xAC3, 0x9C9, 0x8C0,
	0x8C0, 0x9C9, 0xAC3, 0xBCA, 0xCC6, 0xDCF, 0xEC5, 0xFCC,
	0x0CC, 0x1C5, 0x2CF, 0x3C6, 0x4CA, 0x5C3, 0x6C9, 0x7C0,
	0x950, 0x859, 0xB53, 0xA5A, 0xD56, 0xC5F, 0xF55, 0xE5C,
	0x15C, 0x055, 0x35F, 0x256, 0x55A, 0x453, 0x759, 0x650,
	0xAF0, 0xBF9, 0x8F3, 0x9FA, 0xEF6, 0xFFF, 0xCF5, 0xDFC,
	0x2FC, 0x3F5, 0x0FF, 0x1F6, 0x6FA, 0x7F3, 0x4F9, 0x5F0,
	0xB60, 0xA69, 0x963, 0x86A, 0xF66, 0xE6F, 0xD65, 0xC6C,
	0x36C, 0x265, 0x16F, 0x066, 0x76A, 0x663, 0x569, 0x460,
	0xCA0, 0xDA9, 0xEA3, 0xFAA, 0x8A6, 0x9AF, 0xAA5, 0xBAC,
	0x4AC, 0x5A5, 0x6AF, 0x7A6, 0x0AA, 0x1A3, 0x2A9, 0x3A0,
	0xD30, 0xC39, 0xF33, 0xE3A, 0x936, 0x83F, 0xB35, 0xA3C,
	0x53C, 0x435, 0x73F, 0x636, 0x13A, 0x033, 0x339, 0x230,
	0xE90, 0xF99, 0xC93, 0xD9A, 0xA96, 0xB9F, 0x895, 0x99C,
	0x69C, 0x795, 0x49F, 0x596, 0x29A, 0x393, 0x099, 0x190,
	0xF00, 0xE09, 0xD03, 0xC0A, 0xB06, 0xA0F, 0x905, 0x80C,
	0x70C, 0x605, 0x50F, 0x406, 0x30A, 0x203, 0x109, 0x000,
};

// per pattern the triangles of the surface as triples of edges, -1 past the last
// DATA: STBC 0x008dd750
static int cubeTriangleTable[256][13] = {
	{ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 3, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 0, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 3, 1, 8, 1, 9, -1, -1, -1, -1, -1, -1, -1 },
	{ 10, 1, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 3, 0, 1, 2, 10, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 0, 2, 9, 2, 10, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 2, 8, 2, 10, 8, 8, 10, 9, -1, -1, -1, -1 },
	{ 11, 2, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 2, 0, 11, 0, 8, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 2, 3, 0, 1, 9, -1, -1, -1, -1, -1, -1, -1 },
	{ 2, 1, 11, 1, 9, 11, 11, 9, 8, -1, -1, -1, -1 },
	{ 10, 1, 3, 10, 3, 11, -1, -1, -1, -1, -1, -1, -1 },
	{ 1, 0, 10, 0, 8, 10, 10, 8, 11, -1, -1, -1, -1 },
	{ 0, 3, 9, 3, 11, 9, 9, 11, 10, -1, -1, -1, -1 },
	{ 8, 10, 9, 8, 11, 10, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 4, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 0, 4, 3, 4, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 1, 9, 0, 8, 4, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 4, 1, 4, 7, 1, 1, 7, 3, -1, -1, -1, -1 },
	{ 10, 1, 2, 8, 4, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 2, 10, 1, 0, 4, 7, 0, 7, 3, -1, -1, -1, -1 },
	{ 4, 7, 8, 0, 2, 10, 0, 10, 9, -1, -1, -1, -1 },
	{ 2, 7, 3, 2, 9, 7, 7, 9, 4, 2, 10, 9, -1 },
	{ 2, 3, 11, 7, 8, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 7, 11, 4, 11, 2, 4, 4, 2, 0, -1, -1, -1, -1 },
	{ 3, 11, 2, 4, 7, 8, 9, 0, 1, -1, -1, -1, -1 },
	{ 2, 7, 11, 2, 1, 7, 1, 4, 7, 1, 9, 4, -1 },
	{ 8, 4, 7, 11, 10, 1, 11, 1, 3, -1, -1, -1, -1 },
	{ 11, 4, 7, 1, 4, 11, 1, 11, 10, 1, 0, 4, -1 },
	{ 3, 8, 0, 7, 11, 4, 11, 9, 4, 11, 10, 9, -1 },
	{ 7, 11, 4, 4, 11, 9, 11, 10, 9, -1, -1, -1, -1 },
	{ 9, 5, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 0, 8, 4, 9, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 5, 4, 0, 5, 0, 1, -1, -1, -1, -1, -1, -1, -1 },
	{ 4, 8, 5, 8, 3, 5, 5, 3, 1, -1, -1, -1, -1 },
	{ 2, 10, 1, 9, 5, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 0, 8, 3, 5, 4, 9, 10, 1, 2, -1, -1, -1, -1 },
	{ 10, 5, 2, 5, 4, 2, 2, 4, 0, -1, -1, -1, -1 },
	{ 3, 4, 8, 3, 2, 4, 2, 5, 4, 2, 10, 5, -1 },
	{ 11, 2, 3, 9, 5, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 5, 4, 8, 11, 2, 8, 2, 0, -1, -1, -1, -1 },
	{ 3, 11, 2, 1, 5, 4, 1, 4, 0, -1, -1, -1, -1 },
	{ 8, 5, 4, 2, 5, 8, 2, 8, 11, 2, 1, 5, -1 },
	{ 5, 4, 9, 1, 3, 11, 1, 11, 10, -1, -1, -1, -1 },
	{ 0, 9, 1, 4, 8, 5, 8, 10, 5, 8, 11, 10, -1 },
	{ 3, 4, 0, 3, 10, 4, 4, 10, 5, 3, 11, 10, -1 },
	{ 4, 8, 5, 5, 8, 10, 8, 11, 10, -1, -1, -1, -1 },
	{ 9, 5, 7, 9, 7, 8, -1, -1, -1, -1, -1, -1, -1 },
	{ 0, 9, 3, 9, 5, 3, 3, 5, 7, -1, -1, -1, -1 },
	{ 8, 0, 7, 0, 1, 7, 7, 1, 5, -1, -1, -1, -1 },
	{ 1, 7, 3, 1, 5, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 1, 2, 10, 5, 7, 8, 5, 8, 9, -1, -1, -1, -1 },
	{ 9, 1, 0, 10, 5, 2, 5, 3, 2, 5, 7, 3, -1 },
	{ 5, 2, 10, 8, 2, 5, 8, 5, 7, 8, 0, 2, -1 },
	{ 10, 5, 2, 2, 5, 3, 5, 7, 3, -1, -1, -1, -1 },
	{ 11, 2, 3, 8, 9, 5, 8, 5, 7, -1, -1, -1, -1 },
	{ 9, 2, 0, 9, 7, 2, 2, 7, 11, 9, 5, 7, -1 },
	{ 0, 3, 8, 2, 1, 11, 1, 7, 11, 1, 5, 7, -1 },
	{ 2, 1, 11, 11, 1, 7, 1, 5, 7, -1, -1, -1, -1 },
	{ 3, 9, 1, 3, 8, 9, 7, 11, 10, 7, 10, 5, -1 },
	{ 9, 1, 0, 10, 7, 11, 10, 5, 7, -1, -1, -1, -1 },
	{ 3, 8, 0, 7, 10, 5, 7, 11, 10, -1, -1, -1, -1 },
	{ 11, 5, 7, 11, 10, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 10, 6, 5, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 3, 0, 10, 6, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 0, 1, 9, 5, 10, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 10, 6, 5, 9, 8, 3, 9, 3, 1, -1, -1, -1, -1 },
	{ 1, 2, 6, 1, 6, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 0, 8, 3, 2, 6, 5, 2, 5, 1, -1, -1, -1, -1 },
	{ 5, 9, 6, 9, 0, 6, 6, 0, 2, -1, -1, -1, -1 },
	{ 9, 6, 5, 3, 6, 9, 3, 9, 8, 3, 2, 6, -1 },
	{ 3, 11, 2, 10, 6, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 6, 5, 10, 2, 0, 8, 2, 8, 11, -1, -1, -1, -1 },
	{ 1, 9, 0, 6, 5, 10, 11, 2, 3, -1, -1, -1, -1 },
	{ 1, 10, 2, 5, 9, 6, 9, 11, 6, 9, 8, 11, -1 },
	{ 11, 6, 3, 6, 5, 3, 3, 5, 1, -1, -1, -1, -1 },
	{ 0, 5, 1, 0, 11, 5, 5, 11, 6, 0, 8, 11, -1 },
	{ 0, 5, 9, 0, 3, 5, 3, 6, 5, 3, 11, 6, -1 },
	{ 5, 9, 6, 6, 9, 11, 9, 8, 11, -1, -1, -1, -1 },
	{ 10, 6, 5, 4, 7, 8, -1, -1, -1, -1, -1, -1, -1 },
	{ 5, 10, 6, 7, 3, 0, 7, 0, 4, -1, -1, -1, -1 },
	{ 5, 10, 6, 0, 1, 9, 8, 4, 7, -1, -1, -1, -1 },
	{ 4, 5, 9, 6, 7, 10, 7, 1, 10, 7, 3, 1, -1 },
	{ 7, 8, 4, 5, 1, 2, 5, 2, 6, -1, -1, -1, -1 },
	{ 4, 1, 0, 4, 5, 1, 6, 7, 3, 6, 3, 2, -1 },
	{ 9, 4, 5, 8, 0, 7, 0, 6, 7, 0, 2, 6, -1 },
	{ 4, 5, 9, 6, 3, 2, 6, 7, 3, -1, -1, -1, -1 },
	{ 7, 8, 4, 2, 3, 11, 10, 6, 5, -1, -1, -1, -1 },
	{ 11, 6, 7, 10, 2, 5, 2, 4, 5, 2, 0, 4, -1 },
	{ 11, 6, 7, 8, 0, 3, 1, 10, 2, 9, 4, 5, -1 },
	{ 6, 7, 11, 1, 10, 2, 9, 4, 5, -1, -1, -1, -1 },
	{ 6, 7, 11, 4, 5, 8, 5, 3, 8, 5, 1, 3, -1 },
	{ 6, 7, 11, 4, 1, 0, 4, 5, 1, -1, -1, -1, -1 },
	{ 4, 5, 9, 3, 8, 0, 11, 6, 7, -1, -1, -1, -1 },
	{ 9, 4, 5, 7, 11, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 10, 6, 4, 10, 4, 9, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 3, 0, 9, 10, 6, 9, 6, 4, -1, -1, -1, -1 },
	{ 1, 10, 0, 10, 6, 0, 0, 6, 4, -1, -1, -1, -1 },
	{ 8, 6, 4, 8, 1, 6, 6, 1, 10, 8, 3, 1, -1 },
	{ 9, 1, 4, 1, 2, 4, 4, 2, 6, -1, -1, -1, -1 },
	{ 1, 0, 9, 3, 2, 8, 2, 4, 8, 2, 6, 4, -1 },
	{ 2, 4, 0, 2, 6, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 2, 8, 8, 2, 4, 2, 6, 4, -1, -1, -1, -1 },
	{ 2, 3, 11, 6, 4, 9, 6, 9, 10, -1, -1, -1, -1 },
	{ 0, 10, 2, 0, 9, 10, 4, 8, 11, 4, 11, 6, -1 },
	{ 10, 2, 1, 11, 6, 3, 6, 0, 3, 6, 4, 0, -1 },
	{ 10, 2, 1, 11, 4, 8, 11, 6, 4, -1, -1, -1, -1 },
	{ 1, 4, 9, 11, 4, 1, 11, 1, 3, 11, 6, 4, -1 },
	{ 0, 9, 1, 4, 11, 6, 4, 8, 11, -1, -1, -1, -1 },
	{ 11, 6, 3, 3, 6, 0, 6, 4, 0, -1, -1, -1, -1 },
	{ 8, 6, 4, 8, 11, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 6, 7, 10, 7, 8, 10, 10, 8, 9, -1, -1, -1, -1 },
	{ 9, 3, 0, 6, 3, 9, 6, 9, 10, 6, 7, 3, -1 },
	{ 6, 1, 10, 6, 7, 1, 7, 0, 1, 7, 8, 0, -1 },
	{ 6, 7, 10, 10, 7, 1, 7, 3, 1, -1, -1, -1, -1 },
	{ 7, 2, 6, 7, 9, 2, 2, 9, 1, 7, 8, 9, -1 },
	{ 1, 0, 9, 3, 6, 7, 3, 2, 6, -1, -1, -1, -1 },
	{ 8, 0, 7, 7, 0, 6, 0, 2, 6, -1, -1, -1, -1 },
	{ 2, 7, 3, 2, 6, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 7, 11, 6, 3, 8, 2, 8, 10, 2, 8, 9, 10, -1 },
	{ 11, 6, 7, 10, 0, 9, 10, 2, 0, -1, -1, -1, -1 },
	{ 2, 1, 10, 7, 11, 6, 8, 0, 3, -1, -1, -1, -1 },
	{ 1, 10, 2, 6, 7, 11, -1, -1, -1, -1, -1, -1, -1 },
	{ 7, 11, 6, 3, 9, 1, 3, 8, 9, -1, -1, -1, -1 },
	{ 9, 1, 0, 11, 6, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 0, 3, 8, 11, 6, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 6, 7, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 7, 6, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 0, 8, 3, 11, 7, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 0, 1, 11, 7, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 7, 6, 11, 3, 1, 9, 3, 9, 8, -1, -1, -1, -1 },
	{ 1, 2, 10, 6, 11, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 2, 10, 1, 7, 6, 11, 8, 3, 0, -1, -1, -1, -1 },
	{ 11, 7, 6, 10, 9, 0, 10, 0, 2, -1, -1, -1, -1 },
	{ 7, 6, 11, 3, 2, 8, 8, 2, 10, 8, 10, 9, -1 },
	{ 2, 3, 7, 2, 7, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 7, 0, 7, 6, 0, 0, 6, 2, -1, -1, -1, -1 },
	{ 1, 9, 0, 3, 7, 6, 3, 6, 2, -1, -1, -1, -1 },
	{ 7, 6, 2, 7, 2, 9, 2, 1, 9, 7, 9, 8, -1 },
	{ 6, 10, 7, 10, 1, 7, 7, 1, 3, -1, -1, -1, -1 },
	{ 6, 10, 1, 6, 1, 7, 7, 1, 0, 7, 0, 8, -1 },
	{ 9, 0, 3, 6, 9, 3, 6, 10, 9, 6, 3, 7, -1 },
	{ 6, 10, 7, 7, 10, 8, 10, 9, 8, -1, -1, -1, -1 },
	{ 8, 4, 6, 8, 6, 11, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 3, 6, 3, 0, 6, 6, 0, 4, -1, -1, -1, -1 },
	{ 0, 1, 9, 4, 6, 11, 4, 11, 8, -1, -1, -1, -1 },
	{ 1, 9, 4, 11, 1, 4, 11, 3, 1, 11, 4, 6, -1 },
	{ 10, 1, 2, 11, 8, 4, 11, 4, 6, -1, -1, -1, -1 },
	{ 10, 1, 2, 11, 3, 6, 6, 3, 0, 6, 0, 4, -1 },
	{ 0, 2, 10, 0, 10, 9, 4, 11, 8, 4, 6, 11, -1 },
	{ 2, 11, 3, 6, 9, 4, 6, 10, 9, -1, -1, -1, -1 },
	{ 3, 8, 2, 8, 4, 2, 2, 4, 6, -1, -1, -1, -1 },
	{ 2, 0, 4, 2, 4, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 1, 9, 0, 3, 8, 2, 2, 8, 4, 2, 4, 6, -1 },
	{ 9, 4, 1, 1, 4, 2, 4, 6, 2, -1, -1, -1, -1 },
	{ 8, 4, 6, 8, 6, 1, 6, 10, 1, 8, 1, 3, -1 },
	{ 1, 0, 10, 10, 0, 6, 0, 4, 6, -1, -1, -1, -1 },
	{ 8, 0, 3, 9, 6, 10, 9, 4, 6, -1, -1, -1, -1 },
	{ 10, 4, 6, 10, 9, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 5, 4, 7, 6, 11, -1, -1, -1, -1, -1, -1, -1 },
	{ 4, 9, 5, 3, 0, 8, 11, 7, 6, -1, -1, -1, -1 },
	{ 6, 11, 7, 4, 0, 1, 4, 1, 5, -1, -1, -1, -1 },
	{ 6, 11, 7, 4, 8, 5, 5, 8, 3, 5, 3, 1, -1 },
	{ 6, 11, 7, 1, 2, 10, 9, 5, 4, -1, -1, -1, -1 },
	{ 11, 7, 6, 8, 3, 0, 1, 2, 10, 9, 5, 4, -1 },
	{ 11, 7, 6, 10, 5, 2, 2, 5, 4, 2, 4, 0, -1 },
	{ 7, 4, 8, 2, 11, 3, 10, 5, 6, -1, -1, -1, -1 },
	{ 4, 9, 5, 6, 2, 3, 6, 3, 7, -1, -1, -1, -1 },
	{ 9, 5, 4, 8, 7, 0, 0, 7, 6, 0, 6, 2, -1 },
	{ 4, 0, 1, 4, 1, 5, 6, 3, 7, 6, 2, 3, -1 },
	{ 7, 4, 8, 5, 2, 1, 5, 6, 2, -1, -1, -1, -1 },
	{ 4, 9, 5, 6, 10, 7, 7, 10, 1, 7, 1, 3, -1 },
	{ 5, 6, 10, 0, 9, 1, 8, 7, 4, -1, -1, -1, -1 },
	{ 5, 6, 10, 7, 0, 3, 7, 4, 0, -1, -1, -1, -1 },
	{ 10, 5, 6, 4, 8, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 5, 6, 9, 6, 11, 9, 9, 11, 8, -1, -1, -1, -1 },
	{ 0, 9, 5, 0, 5, 3, 3, 5, 6, 3, 6, 11, -1 },
	{ 0, 1, 5, 0, 5, 11, 5, 6, 11, 0, 11, 8, -1 },
	{ 11, 3, 6, 6, 3, 5, 3, 1, 5, -1, -1, -1, -1 },
	{ 1, 2, 10, 5, 6, 9, 9, 6, 11, 9, 11, 8, -1 },
	{ 1, 0, 9, 6, 10, 5, 11, 3, 2, -1, -1, -1, -1 },
	{ 6, 10, 5, 2, 8, 0, 2, 11, 8, -1, -1, -1, -1 },
	{ 3, 2, 11, 10, 5, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 5, 6, 3, 9, 6, 3, 8, 9, 3, 6, 2, -1 },
	{ 5, 6, 9, 9, 6, 0, 6, 2, 0, -1, -1, -1, -1 },
	{ 0, 3, 8, 2, 5, 6, 2, 1, 5, -1, -1, -1, -1 },
	{ 1, 6, 2, 1, 5, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 10, 5, 6, 9, 3, 8, 9, 1, 3, -1, -1, -1, -1 },
	{ 0, 9, 1, 5, 6, 10, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 0, 3, 10, 5, 6, -1, -1, -1, -1, -1, -1, -1 },
	{ 10, 5, 6, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 7, 5, 11, 5, 10, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 0, 8, 7, 5, 10, 7, 10, 11, -1, -1, -1, -1 },
	{ 9, 0, 1, 10, 11, 7, 10, 7, 5, -1, -1, -1, -1 },
	{ 3, 1, 9, 3, 9, 8, 7, 10, 11, 7, 5, 10, -1 },
	{ 2, 11, 1, 11, 7, 1, 1, 7, 5, -1, -1, -1, -1 },
	{ 0, 8, 3, 2, 11, 1, 1, 11, 7, 1, 7, 5, -1 },
	{ 9, 0, 2, 9, 2, 7, 2, 11, 7, 9, 7, 5, -1 },
	{ 11, 3, 2, 8, 5, 9, 8, 7, 5, -1, -1, -1, -1 },
	{ 10, 2, 5, 2, 3, 5, 5, 3, 7, -1, -1, -1, -1 },
	{ 5, 10, 2, 8, 5, 2, 8, 7, 5, 8, 2, 0, -1 },
	{ 9, 0, 1, 10, 2, 5, 5, 2, 3, 5, 3, 7, -1 },
	{ 1, 10, 2, 5, 8, 7, 5, 9, 8, -1, -1, -1, -1 },
	{ 1, 3, 7, 1, 7, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 7, 0, 0, 7, 1, 7, 5, 1, -1, -1, -1, -1 },
	{ 0, 3, 9, 9, 3, 5, 3, 7, 5, -1, -1, -1, -1 },
	{ 9, 7, 5, 9, 8, 7, -1, -1, -1, -1, -1, -1, -1 },
	{ 4, 5, 8, 5, 10, 8, 8, 10, 11, -1, -1, -1, -1 },
	{ 3, 0, 4, 3, 4, 10, 4, 5, 10, 3, 10, 11, -1 },
	{ 0, 1, 9, 4, 5, 8, 8, 5, 10, 8, 10, 11, -1 },
	{ 5, 9, 4, 1, 11, 3, 1, 10, 11, -1, -1, -1, -1 },
	{ 8, 4, 5, 2, 8, 5, 2, 11, 8, 2, 5, 1, -1 },
	{ 3, 2, 11, 1, 4, 5, 1, 0, 4, -1, -1, -1, -1 },
	{ 9, 4, 5, 8, 2, 11, 8, 0, 2, -1, -1, -1, -1 },
	{ 11, 3, 2, 9, 4, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 8, 4, 3, 4, 2, 2, 4, 5, 2, 5, 10, -1 },
	{ 10, 2, 5, 5, 2, 4, 2, 0, 4, -1, -1, -1, -1 },
	{ 0, 3, 8, 5, 9, 4, 10, 2, 1, -1, -1, -1, -1 },
	{ 2, 1, 10, 9, 4, 5, -1, -1, -1, -1, -1, -1, -1 },
	{ 4, 5, 8, 8, 5, 3, 5, 1, 3, -1, -1, -1, -1 },
	{ 5, 0, 4, 5, 1, 0, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 8, 0, 4, 5, 9, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 4, 5, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 7, 4, 11, 4, 9, 11, 11, 9, 10, -1, -1, -1, -1 },
	{ 3, 0, 8, 7, 4, 11, 11, 4, 9, 11, 9, 10, -1 },
	{ 11, 7, 4, 1, 11, 4, 1, 10, 11, 1, 4, 0, -1 },
	{ 8, 7, 4, 11, 1, 10, 11, 3, 1, -1, -1, -1, -1 },
	{ 2, 11, 7, 2, 7, 1, 1, 7, 4, 1, 4, 9, -1 },
	{ 3, 2, 11, 4, 8, 7, 9, 1, 0, -1, -1, -1, -1 },
	{ 7, 4, 11, 11, 4, 2, 4, 0, 2, -1, -1, -1, -1 },
	{ 2, 11, 3, 7, 4, 8, -1, -1, -1, -1, -1, -1, -1 },
	{ 2, 3, 7, 2, 7, 9, 7, 4, 9, 2, 9, 10, -1 },
	{ 4, 8, 7, 0, 10, 2, 0, 9, 10, -1, -1, -1, -1 },
	{ 2, 1, 10, 0, 7, 4, 0, 3, 7, -1, -1, -1, -1 },
	{ 10, 2, 1, 8, 7, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 1, 4, 4, 1, 7, 1, 3, 7, -1, -1, -1, -1 },
	{ 1, 0, 9, 8, 7, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 4, 0, 3, 7, 4, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 7, 4, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 9, 10, 8, 10, 11, -1, -1, -1, -1, -1, -1, -1 },
	{ 0, 9, 3, 3, 9, 11, 9, 10, 11, -1, -1, -1, -1 },
	{ 1, 10, 0, 0, 10, 8, 10, 11, 8, -1, -1, -1, -1 },
	{ 10, 3, 1, 10, 11, 3, -1, -1, -1, -1, -1, -1, -1 },
	{ 2, 11, 1, 1, 11, 9, 11, 8, 9, -1, -1, -1, -1 },
	{ 11, 3, 2, 0, 9, 1, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 0, 2, 11, 8, 0, -1, -1, -1, -1, -1, -1, -1 },
	{ 11, 3, 2, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 3, 8, 2, 2, 8, 10, 8, 9, 10, -1, -1, -1, -1 },
	{ 9, 2, 0, 9, 10, 2, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 0, 3, 1, 10, 2, -1, -1, -1, -1, -1, -1, -1 },
	{ 10, 2, 1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 1, 3, 8, 9, 1, -1, -1, -1, -1, -1, -1, -1 },
	{ 9, 1, 0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ 8, 0, 3, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
	{ -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 },
};

// the offsets of a cell's 26 neighbours, x fastest and z slowest; a bit of the cell masks
// is a neighbour in this order
// DATA: STBC 0x008e0b50
static unsigned short neighbourOffsets[26][3] = {
	{ 0xFFFF, 0xFFFF, 0xFFFF },
	{ 0, 0xFFFF, 0xFFFF },
	{ 1, 0xFFFF, 0xFFFF },
	{ 0xFFFF, 0, 0xFFFF },
	{ 0, 0, 0xFFFF },
	{ 1, 0, 0xFFFF },
	{ 0xFFFF, 1, 0xFFFF },
	{ 0, 1, 0xFFFF },
	{ 1, 1, 0xFFFF },
	{ 0xFFFF, 0xFFFF, 0 },
	{ 0, 0xFFFF, 0 },
	{ 1, 0xFFFF, 0 },
	{ 0xFFFF, 0, 0 },
	{ 1, 0, 0 },
	{ 0xFFFF, 1, 0 },
	{ 0, 1, 0 },
	{ 1, 1, 0 },
	{ 0xFFFF, 0xFFFF, 1 },
	{ 0, 0xFFFF, 1 },
	{ 1, 0xFFFF, 1 },
	{ 0xFFFF, 0, 1 },
	{ 0, 0, 1 },
	{ 1, 0, 1 },
	{ 0xFFFF, 1, 1 },
	{ 0, 1, 1 },
	{ 1, 1, 1 }
};

// each edge's two corners
// DATA: STBC 0x008e0bec
static int cubeEdgeCorners[12][2] = {
	{ 0, 1 },
	{ 1, 2 },
	{ 3, 2 },
	{ 3, 0 },
	{ 4, 5 },
	{ 5, 6 },
	{ 6, 7 },
	{ 7, 4 },
	{ 0, 4 },
	{ 1, 5 },
	{ 2, 6 },
	{ 3, 7 },
};

// each edge's midpoint in half cells from the cell's lower corner
// DATA: STBC 0x008e0c4c
static int cubeEdgeMidpoints[12][3] = {
	{ 0, 1, 0 },
	{ 1, 2, 0 },
	{ 2, 1, 0 },
	{ 1, 0, 0 },
	{ 0, 1, 2 },
	{ 1, 2, 2 },
	{ 2, 1, 2 },
	{ 1, 0, 2 },
	{ 0, 0, 1 },
	{ 0, 2, 1 },
	{ 2, 2, 1 },
	{ 2, 0, 1 },
};

// the weight difference below which an edge's crossing is taken at a corner
// (invented name): a literal, as retail reads the shared 1e-5f constant
#define EDGE_EPSILON	1.0e-5f

/*
================
MetaVolumePolygonizer::GetEdgePoint
================
*/
inline NiPoint3 MetaVolumePolygonizer::GetEdgePoint( const NiPoint3 &a, const NiPoint3 &b, float weightA, float weightB, float iso ) {
	float below = iso - weightA;
	if ( (float)fabs( below ) < EDGE_EPSILON ) {
		return a;
	}
	return (float)fabs( iso - weightB ) < EDGE_EPSILON ? b
		: (float)fabs( weightA - weightB ) < EDGE_EPSILON ? a : a + below / ( weightB - weightA ) * ( b - a );
}

/*
================
MetaVolumePolygonizer::Polygonize

Builds the triangles of a cell the model's surface crosses: the surface
cell's tree cuts what the corner pattern gives, and the parts inside the
model are added to the mesh as fans; the cell's key then lists the
triangles added, in blocks of twelve. A cell with every corner set, with
the breakable components off, is cleared from the grid.

The single statements go without braces and the flags are truth-tested:
with them the own cost (971) lies where retail's inline decisions do
(966 to 974: the clipped list's GetAt out of line, a share under 104,
and the closing SetAt expanded, 192 units left).
================
*/
// FUNCTION: STBC 0x004bf700 ?Polygonize@MetaVolumePolygonizer@@IAEXAAVVoxel@@PAVVoxelBsp@@@Z
// PARKED: register: calls and branches are retail's; the frame is 4 bytes larger (pos and a temporary in two slots where retail shares one) and the registers differ from the edge loop on
void MetaVolumePolygonizer::Polygonize( Voxel &cube, VoxelBsp *tree ) {
	unsigned int pattern = 0;
	for ( int i = 0; i < 8; i++ )
		if ( cube.weights[i] > isoLevel )
			pattern |= 1 << i;
	PopVoxelClipedTris( cube.key );
	if ( !cubeEdgeFlags[pattern] ) {
		if ( pattern == 0xFF && !breakableComponentsEnabled )
			grid->Clear( cube.x, cube.y, cube.z );
		return;
	}
	unsigned int inverse = ~pattern & 0xFF;
	for ( int edge = 0; edge < 12; edge++ )
		if ( cubeEdgeFlags[inverse] & ( 1 << edge ) ) {
			int from = cubeEdgeCorners[edge][0];
			int to = cubeEdgeCorners[edge][1];
			cube.edgePoints[edge] = GetEdgePoint( cube.corners[from], cube.corners[to], cube.weights[from], cube.weights[to], isoLevel );
			cube.edgeVertices[edge] = -1;
		} else
			cube.edgeVertices[edge] = -2;
	NiTList<VoxelBsp::ClipedPoly *> clipped( 2 );
	if ( cubeTriangleTable[inverse][0] != -1 ) {
		int entry = 0;
		do {
			VoxelBsp::ClipedPoly *polygon = new VoxelBsp::ClipedPoly( 12 );
			polygon->vertices[0] = cube.edgePoints[cubeTriangleTable[inverse][entry]];
			polygon->vertices[1] = cube.edgePoints[cubeTriangleTable[inverse][entry + 1]];
			polygon->vertices[2] = cube.edgePoints[cubeTriangleTable[inverse][entry + 2]];
			polygon->count = 3;
			tree->Clip( polygon, &clipped );
			entry += 3;
		} while ( cubeTriangleTable[inverse][entry] != -1 );
		if ( clipped.GetSize() > 0 ) {
			int slot = 0;
			NiTListIterator pos = clipped.GetHeadPos();
			IndexChunk *list = new IndexChunk;
			IndexChunk *block = list;
			while ( pos ) {
				VoxelBsp::ClipedPoly *polygon = clipped.GetNext( pos );
				unsigned short *indices = new unsigned short[polygon->count];
				int i;
				for ( i = 0; i < polygon->count; i++ )
					indices[i] = mesh->PushVert( &polygon->vertices[i], NULL, NULL, NULL );
				unsigned short first = indices[0];
				for ( i = 2; i < polygon->count; i++ ) {
					if ( slot == 12 ) {
						slot = 0;
						block->next = new IndexChunk;
						block = block->next;
					}
					block->indices[slot++] = mesh->PushTri( first, indices[i - 1], indices[i] );
				}
				delete [] indices;
				delete polygon;
			}
			if ( slot < 12 )
				block->indices[slot] = 0xFFFF;
			clippedVoxelTris.SetAt( cube.key, list );
		}
	}
}

/*
================
MetaVolumePolygonizer::Polygonize

Builds the triangles of a cell from its corner pattern alone: the edges
the surface crosses get a vertex in the mesh (one the neighbouring cells
share, found by the edge's key), and the cell's key then lists the
triangles added. A cell with every corner set, with the breakable
components off, is cleared from the grid.
================
*/
// FUNCTION: STBC 0x004bfe80 ?Polygonize@MetaVolumePolygonizer@@IAEXAAVVoxel@@@Z
// PARKED: inline budget: SetAt<VertexInfo> out at both sites (VertexInfo's constructor), PushTri out and the closing SetAt expanded are retail's, but only because DamageBitArray::Clear and both edge points' operator- expand here (shares 151, 167, 128; retail's are under 125, 113, 126): with those out, retail's set needs own cost 547..581 (ours 717) and a share under 113 at the first edge point, which this site list can't give at any own cost (PushTri out and SetAt in pin the left after the first edge point to 466..535, over 4 sites a share of 116 or more): retail had at least one more top-level site after the first edge point, as had DamageTool (0x415D80: retail's code without the Clear branch, the same call set)
void MetaVolumePolygonizer::Polygonize( Voxel &cube ) {
	unsigned int pattern = 0;
	for ( int i = 0; i < 8; i++ )
		if ( cube.weights[i] > isoLevel )
			pattern |= 1 << i;
	voxelTris.RemoveAt( cube.key );
	if ( !cubeEdgeFlags[pattern] ) {
		if ( pattern == 0xFF && !breakableComponentsEnabled )
			grid->Clear( cube.x, cube.y, cube.z );
		return;
	}
	unsigned int inverse = ~pattern & 0xFF;
	for ( int edge = 0; edge < 12; edge++ )
		if ( cubeEdgeFlags[inverse] & ( 1 << edge ) ) {
			int from = cubeEdgeCorners[edge][0];
			int to = cubeEdgeCorners[edge][1];
			__int64 key = ( ( ( (__int64)(unsigned short)( cube.x * 2 + cubeEdgeMidpoints[edge][0] ) << 16 )
				| (unsigned short)( cube.y * 2 + cubeEdgeMidpoints[edge][1] ) ) << 16 ) | (unsigned short)( cube.z * 2 + cubeEdgeMidpoints[edge][2] );
			VertexInfo vertex;
			if ( !sharedVertices.GetAt( key, vertex ) ) {
				NiPoint3 point = GetEdgePoint( cube.corners[from], cube.corners[to], cube.weights[from], cube.weights[to], isoLevel );
				vertex.index = mesh->PushVert( &point, NULL, NULL, NULL );
				vertex.placed = 1;
				sharedVertices.SetAt( key, vertex );
			} else if ( vertex.placed != 1 ) {
				NiPoint3 point = GetEdgePoint( cube.corners[from], cube.corners[to], cube.weights[from], cube.weights[to], isoLevel );
				vertex.placed = 1;
				sharedVertices.SetAt( key, vertex );
				mesh->SetVert( vertex.index, &point, NULL, NULL, NULL );
			}
			cube.edgeVertices[edge] = vertex.index;
		}
	TriIndex triangles;
	memset( &triangles, 0xFF, sizeof( triangles ) );
	int added = 0;
	for ( int entry = 0; cubeTriangleTable[inverse][entry] != -1; entry += 3 ) {
		triangles.indices[added++] = mesh->PushTri( (unsigned short)cube.edgeVertices[cubeTriangleTable[inverse][entry]],
			(unsigned short)cube.edgeVertices[cubeTriangleTable[inverse][entry + 1]], (unsigned short)cube.edgeVertices[cubeTriangleTable[inverse][entry + 2]] );
	}
	voxelTris.SetAt( cube.key, triangles );
}


/*
================
MetaVolumePolygonizer::GetCornerBits
================
*/
// FUNCTION: STBC 0x004c04c0
int MetaVolumePolygonizer::GetCornerBits( unsigned short x, unsigned short y, unsigned short z ) {
	int corners = 0;
	if ( IsPointSet( x, y, z ) ) {
		corners = 1;
	}
	if ( IsPointSet( x + 1, y, z ) ) {
		corners |= 2;
	}
	if ( IsPointSet( x, y + 1, z ) ) {
		corners |= 4;
	}
	if ( IsPointSet( x + 1, y + 1, z ) ) {
		corners |= 8;
	}
	if ( IsPointSet( x, y, z + 1 ) ) {
		corners |= 0x10;
	}
	if ( IsPointSet( x + 1, y, z + 1 ) ) {
		corners |= 0x20;
	}
	if ( IsPointSet( x, y + 1, z + 1 ) ) {
		corners |= 0x40;
	}
	if ( IsPointSet( x + 1, y + 1, z + 1 ) ) {
		corners |= 0x80;
	}
	return corners;
}

/*
================
MetaVolumePolygonizer::GetNeighbourMask

(name invented: FloodRun keeps the result per cell as the run's
neighbour mask)
================
*/
// FUNCTION: STBC 0x004c0650
unsigned int MetaVolumePolygonizer::GetNeighbourMask( unsigned short x, unsigned short y, unsigned short z ) {
	unsigned int edges = voxelData->GetVoxelData()->GetSurfaceCrossings( x, y, z );
	if ( edges != 0 && grid->IsSet( x, y, z ) ) {
		return cubeEdges[GetCornerBits( x, y, z )] & edges;
	}
	return 0;
}

/*
================
MetaVolumePolygonizer::FindSetCell
================
*/
// FUNCTION: STBC 0x004c06f0
void MetaVolumePolygonizer::FindSetCell( unsigned short *x, unsigned short *y, unsigned short *z ) {
	for ( unsigned short cellZ = searchLower[2]; cellZ < searchUpper[2]; cellZ++ ) {
		for ( unsigned short cellY = searchLower[1]; cellY < searchUpper[1]; cellY++ ) {
			unsigned int index = ( size[1] * cellZ + cellY ) * size[0] + searchLower[0];
			for ( unsigned short cellX = searchLower[0]; cellX < searchUpper[0]; index++, cellX++ ) {
				if ( seedCells.IsSet( index ) ) {
					*x = cellX;
					*y = cellY;
					*z = cellZ;
					return;
				}
			}
		}
	}
}

/*
================
MetaVolumePolygonizer::FloodGroup

Marks in groupCells the cells of seedCells connected to the cell, through
the 26 neighbours, widening the box of groupLower and groupUpper around
them: a run along x at a time, queueing the cells beside it. Then the
cells of the box that the voxel data gives neighbours are marked in
neighbourCells, and neighbourCells is merged into groupCells (name
invented, from the flood fill).
================
*/
// FUNCTION: STBC 0x004c0830
// DRAFT: retail duplicates the queue's count test after a marked cell (a rotated loop; the do-while with a goto back to the run gives it, 63.9, but the loop stays as ruled on 2026-11-24); retail's frame is 4 bytes larger (0x158 against 0x154) and its slots and registers differ throughout; the closing scan's upper-bound loop steps a byte offset compared with 6 in retail, a counted pointer pair here; the box loops' bounds are hoisted into other preheaders
void MetaVolumePolygonizer::FloodGroup( unsigned short x, unsigned short y, unsigned short z ) {
	if ( runMaskCount < size[0] ) {
		delete [] runMasks;
		runMasks = new unsigned int[size[0]];
		runMaskCount = size[0];
	}
	// FloodRun leaves each run cell's neighbour bits here
	unsigned int *masks = runMasks;
	for ( ;; ) {
		unsigned int start;
		unsigned int end;
		FloodRun( x, y, z, &start, &end );
		if ( z > 0 ) {
			if ( y > 0 ) {
				{
					bool previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y - 1, z - 1 );
					bool open = !IsCellMarked( start, y - 1, z - 1 );
					for ( unsigned short cx = start; cx < (int)end; cx++ ) {
						unsigned int mask = masks[cx];
						if ( previousOpen && ( mask & 0x1 ) ) {
							DamageCell cell;
							cell.x = cx - 1;
							cell.y = y - 1;
							cell.z = z - 1;
							floodQueue.AddTail( cell );
						}
						if ( open ) {
							if ( mask & 0x2 ) {
								DamageCell cell;
								cell.x = cx;
								cell.y = y - 1;
								cell.z = z - 1;
								floodQueue.AddTail( cell );
								previousOpen = false;
							} else {
								previousOpen = true;
							}
						} else {
							previousOpen = false;
						}
						if ( cx + 1 < size[0] ) {
							if ( !IsCellMarked( cx + 1, y - 1, z - 1 ) ) {
								if ( mask & 0x4 ) {
									DamageCell cell;
									cell.x = cx + 1;
									cell.y = y - 1;
									cell.z = z - 1;
									floodQueue.AddTail( cell );
									open = false;
								} else {
									open = true;
								}
							} else {
								open = false;
							}
						}
					}
				}
			}
			{
				bool previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y, z - 1 );
				bool open = !IsCellMarked( start, y, z - 1 );
				for ( unsigned short cx = start; cx < (int)end; cx++ ) {
					unsigned int mask = masks[cx];
					if ( previousOpen && ( mask & 0x8 ) ) {
						DamageCell cell;
						cell.x = cx - 1;
						cell.y = y;
						cell.z = z - 1;
						floodQueue.AddTail( cell );
					}
					if ( open ) {
						if ( mask & 0x10 ) {
							DamageCell cell;
							cell.x = cx;
							cell.y = y;
							cell.z = z - 1;
							floodQueue.AddTail( cell );
							previousOpen = false;
						} else {
							previousOpen = true;
						}
					} else {
						previousOpen = false;
					}
					if ( cx + 1 < size[0] ) {
						if ( !IsCellMarked( cx + 1, y, z - 1 ) ) {
							if ( mask & 0x20 ) {
								DamageCell cell;
								cell.x = cx + 1;
								cell.y = y;
								cell.z = z - 1;
								floodQueue.AddTail( cell );
								open = false;
							} else {
								open = true;
							}
						} else {
							open = false;
						}
					}
				}
			}
			if ( y + 1 < size[1] ) {
				{
					// BUG: the cell before the run is not tested here, as the other seven rows test it
					bool previousOpen = (int)start > 0;
					bool open = !IsCellMarked( start, y + 1, z - 1 );
					for ( unsigned short cx = start; cx < (int)end; cx++ ) {
						unsigned int mask = masks[cx];
						if ( previousOpen && ( mask & 0x40 ) ) {
							DamageCell cell;
							cell.x = cx - 1;
							cell.y = y + 1;
							cell.z = z - 1;
							floodQueue.AddTail( cell );
						}
						if ( open ) {
							if ( mask & 0x80 ) {
								DamageCell cell;
								cell.x = cx;
								cell.y = y + 1;
								cell.z = z - 1;
								floodQueue.AddTail( cell );
								previousOpen = false;
							} else {
								previousOpen = true;
							}
						} else {
							previousOpen = false;
						}
						if ( cx + 1 < size[0] ) {
							if ( !IsCellMarked( cx + 1, y + 1, z - 1 ) ) {
								if ( mask & 0x100 ) {
									DamageCell cell;
									cell.x = cx + 1;
									cell.y = y + 1;
									cell.z = z - 1;
									floodQueue.AddTail( cell );
									open = false;
								} else {
									open = true;
								}
							} else {
								open = false;
							}
						}
					}
				}
			}
		}
		if ( y > 0 ) {
			{
				bool previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y - 1, z );
				bool open = !IsCellMarked( start, y - 1, z );
				for ( unsigned short cx = start; cx < (int)end; cx++ ) {
					unsigned int mask = masks[cx];
					if ( previousOpen && ( mask & 0x200 ) ) {
						DamageCell cell;
						cell.x = cx - 1;
						cell.y = y - 1;
						cell.z = z;
						floodQueue.AddTail( cell );
					}
					if ( open ) {
						if ( mask & 0x400 ) {
							DamageCell cell;
							cell.x = cx;
							cell.y = y - 1;
							cell.z = z;
							floodQueue.AddTail( cell );
							previousOpen = false;
						} else {
							previousOpen = true;
						}
					} else {
						previousOpen = false;
					}
					if ( cx + 1 < size[0] ) {
						if ( !IsCellMarked( cx + 1, y - 1, z ) ) {
							if ( mask & 0x800 ) {
								DamageCell cell;
								cell.x = cx + 1;
								cell.y = y - 1;
								cell.z = z;
								floodQueue.AddTail( cell );
								open = false;
							} else {
								open = true;
							}
						} else {
							open = false;
						}
					}
				}
			}
		}
		if ( y + 1 < size[1] ) {
			{
				bool previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y + 1, z );
				bool open = !IsCellMarked( start, y + 1, z );
				for ( unsigned short cx = start; cx < (int)end; cx++ ) {
					unsigned int mask = masks[cx];
					if ( previousOpen && ( mask & 0x4000 ) ) {
						DamageCell cell;
						cell.x = cx - 1;
						cell.y = y + 1;
						cell.z = z;
						floodQueue.AddTail( cell );
					}
					if ( open ) {
						if ( mask & 0x8000 ) {
							DamageCell cell;
							cell.x = cx;
							cell.y = y + 1;
							cell.z = z;
							floodQueue.AddTail( cell );
							previousOpen = false;
						} else {
							previousOpen = true;
						}
					} else {
						previousOpen = false;
					}
					if ( cx + 1 < size[0] ) {
						if ( !IsCellMarked( cx + 1, y + 1, z ) ) {
							if ( mask & 0x10000 ) {
								DamageCell cell;
								cell.x = cx + 1;
								cell.y = y + 1;
								cell.z = z;
								floodQueue.AddTail( cell );
								open = false;
							} else {
								open = true;
							}
						} else {
							open = false;
						}
					}
				}
			}
		}
		if ( z + 1 < size[2] ) {
			if ( y > 0 ) {
				{
					bool previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y - 1, z + 1 );
					bool open = !IsCellMarked( start, y - 1, z + 1 );
					for ( unsigned short cx = start; cx < (int)end; cx++ ) {
						unsigned int mask = masks[cx];
						if ( previousOpen && ( mask & 0x20000 ) ) {
							DamageCell cell;
							cell.x = cx - 1;
							cell.y = y - 1;
							cell.z = z + 1;
							floodQueue.AddTail( cell );
						}
						if ( open ) {
							if ( mask & 0x40000 ) {
								DamageCell cell;
								cell.x = cx;
								cell.y = y - 1;
								cell.z = z + 1;
								floodQueue.AddTail( cell );
								previousOpen = false;
							} else {
								previousOpen = true;
							}
						} else {
							previousOpen = false;
						}
						if ( cx + 1 < size[0] ) {
							if ( !IsCellMarked( cx + 1, y - 1, z + 1 ) ) {
								if ( mask & 0x80000 ) {
									DamageCell cell;
									cell.x = cx + 1;
									cell.y = y - 1;
									cell.z = z + 1;
									floodQueue.AddTail( cell );
									open = false;
								} else {
									open = true;
								}
							} else {
								open = false;
							}
						}
					}
				}
			}
			{
				bool previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y, z + 1 );
				bool open = !IsCellMarked( start, y, z + 1 );
				for ( unsigned short cx = start; cx < (int)end; cx++ ) {
					unsigned int mask = masks[cx];
					if ( previousOpen && ( mask & 0x100000 ) ) {
						DamageCell cell;
						cell.x = cx - 1;
						cell.y = y;
						cell.z = z + 1;
						floodQueue.AddTail( cell );
					}
					if ( open ) {
						if ( mask & 0x200000 ) {
							DamageCell cell;
							cell.x = cx;
							cell.y = y;
							cell.z = z + 1;
							floodQueue.AddTail( cell );
							previousOpen = false;
						} else {
							previousOpen = true;
						}
					} else {
						previousOpen = false;
					}
					if ( cx + 1 < size[0] ) {
						if ( !IsCellMarked( cx + 1, y, z + 1 ) ) {
							if ( mask & 0x400000 ) {
								DamageCell cell;
								cell.x = cx + 1;
								cell.y = y;
								cell.z = z + 1;
								floodQueue.AddTail( cell );
								open = false;
							} else {
								open = true;
							}
						} else {
							open = false;
						}
					}
				}
			}
			if ( y + 1 < size[1] ) {
				{
					bool previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y + 1, z + 1 );
					bool open = !IsCellMarked( start, y + 1, z + 1 );
					for ( unsigned short cx = start; cx < (int)end; cx++ ) {
						unsigned int mask = masks[cx];
						if ( previousOpen && ( mask & 0x800000 ) ) {
							DamageCell cell;
							cell.x = cx - 1;
							cell.y = y + 1;
							cell.z = z + 1;
							floodQueue.AddTail( cell );
						}
						if ( open ) {
							if ( mask & 0x1000000 ) {
								DamageCell cell;
								cell.x = cx;
								cell.y = y + 1;
								cell.z = z + 1;
								floodQueue.AddTail( cell );
								previousOpen = false;
							} else {
								previousOpen = true;
							}
						} else {
							previousOpen = false;
						}
						if ( cx + 1 < size[0] ) {
							if ( !IsCellMarked( cx + 1, y + 1, z + 1 ) ) {
								if ( mask & 0x2000000 ) {
									DamageCell cell;
									cell.x = cx + 1;
									cell.y = y + 1;
									cell.z = z + 1;
									floodQueue.AddTail( cell );
									open = false;
								} else {
									open = true;
								}
							} else {
								open = false;
							}
						}
					}
				}
			}
		}
		for ( ;; ) {
			if ( floodQueue.GetSize() == 0 ) {
				unsigned short lower[3];
				unsigned short upper[3];
				memcpy( lower, groupLower, sizeof( lower ) );
				int i;
				for ( i = 0; i < 3; i++ ) {
					upper[i] = groupUpper[i] + 1;
				}
				for ( int cz = lower[2]; cz < upper[2]; cz++ ) {
					for ( int cy = lower[1]; cy < upper[1]; cy++ ) {
						// the row's first cell; the index steps along the row, a cell at a time
						int index = ( size[1] * cz + cy ) * size[0] + lower[0];
						for ( int cx = lower[0]; cx < upper[0]; cx++ ) {
							int bit = index++;
							if ( groupCells[bit / 8] & (unsigned char)( 1 << ( bit % 8 ) ) ) {
								unsigned int neighbours = voxelData->GetVoxelData()->GetSurfaceCrossings( cx, cy, cz );
								if ( neighbours != 0 ) {
									for ( i = 0; i < 26; i++ ) {
										if ( neighbours & ( 1 << i ) ) {
											unsigned short nx = cx + neighbourOffsets[i][0];
											unsigned short ny = cy + neighbourOffsets[i][1];
											unsigned short nz = cz + neighbourOffsets[i][2];
											unsigned int cell = ( size[1] * nz + ny ) * size[0] + nx;
											neighbourCells[cell >> 3] |= 1 << ( cell & 7 );
											if ( nx < groupLower[0] ) {
												groupLower[0] = nx;
											} else if ( nx > groupUpper[0] ) {
												groupUpper[0] = nx;
											}
											if ( ny < groupLower[1] ) {
												groupLower[1] = ny;
											} else if ( ny > groupUpper[1] ) {
												groupUpper[1] = ny;
											}
											if ( nz < groupLower[2] ) {
												groupLower[2] = nz;
											} else if ( nz > groupUpper[2] ) {
												groupUpper[2] = nz;
											}
										}
									}
								}
							}
						}
					}
				}
				int bytes = (int)( size[2] * size[1] * size[0] ) / 8 + 1;
				int words = bytes / 4;
				unsigned int *marked = (unsigned int *)groupCells;
				unsigned int *added = (unsigned int *)neighbourCells;
				for ( i = 0; i < words; i++ ) {
					marked[i] |= added[i];
				}
				for ( i = 0; i < bytes % 4; i++ ) {
					groupCells[words * 4 + i] |= neighbourCells[words * 4 + i];
				}
				return;
			}
			DamageCell cell = floodQueue.RemoveHead();
			x = cell.x;
			y = cell.y;
			z = cell.z;
			if ( !IsCellMarked( x, y, z ) ) {
				break;
			}
		}
	}
}

/*
================
MetaVolumePolygonizer::FloodRun

Grows a run of the current grid's cells along x from the cell, marking each
in groupCells and clearing it in seedCells while the edge masks
(GetNeighbourMask, kept per x in runMasks) say the surface goes on to
the next cell; the run is from *start up to *end. A cell not set in the
grid gives an empty run (name invented: FloodGroup's step).
================
*/
// FUNCTION: STBC 0x004c2550
void MetaVolumePolygonizer::FloodRun( unsigned short x, unsigned short y, unsigned short z, unsigned int *start, unsigned int *end ) {
	if ( seedCount != 0 ) {
		ClearSeedCell( x, y, z );
	}
	if ( !grid->IsSet( x, y, z ) ) {
		*start = x;
		*end = x;
		return;
	}
	MarkGroupCell( x, y, z );
	unsigned short right = x;
	runMasks[x] = GetNeighbourMask( x, y, z );

	while ( runMasks[right] & 0x2000 ) {
		right++;
		if ( !grid->IsSet( right, y, z ) ) {
			right--;
			break;
		}
		MarkGroupCell( right, y, z );
		if ( seedCount != 0 ) {
			ClearSeedCell( right, y, z );
		}
		runMasks[right] = GetNeighbourMask( right, y, z );
	}
	*end = right + 1;

	while ( runMasks[x] & 0x1000 ) {
		x--;
		if ( !grid->IsSet( x, y, z ) ) {
			x++;
			break;
		}
		MarkGroupCell( x, y, z );
		if ( seedCount != 0 ) {
			ClearSeedCell( x, y, z );
		}
		runMasks[x] = GetNeighbourMask( x, y, z );
	}
	*start = x;
}

/*
================
MetaVolumePolygonizer::CreateGridLinesNode

(name invented: Refresh hangs the grids' lines under the node)
================
*/
// FUNCTION: STBC 0x004c2940
NiNode *MetaVolumePolygonizer::CreateGridLinesNode( void ) {
	gridLinesNode = new NiNode;
	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( true );
	gridLinesNode->AttachProperty( zBuffer );
	return gridLinesNode;
}

/*
================
MetaVolumePolygonizer::GetCell
================
*/
// FUNCTION: STBC 0x004c2a50
void MetaVolumePolygonizer::GetCell( const NiPoint3 *point, unsigned short *x, unsigned short *y, unsigned short *z ) {
	int cellX = (int)( ( point->x - boundMin.x ) / cellSize );
	int cellY = (int)( ( point->y - boundMin.y ) / cellSize );
	int cellZ = (int)( ( point->z - boundMin.z ) / cellSize );
	if ( cellX < 0 ) {
		cellX = 0;
	} else if ( cellX >= size[0] ) {
		cellX = size[0] - 1;
	}
	if ( cellY < 0 ) {
		cellY = 0;
	} else if ( cellY >= size[1] ) {
		cellY = size[1] - 1;
	}
	if ( cellZ < 0 ) {
		cellZ = 0;
	} else if ( cellZ >= size[2] ) {
		cellZ = size[2] - 1;
	}
	*x = cellX;
	*y = cellY;
	*z = cellZ;
}

/*
================
MetaVolumePolygonizer::IsPointInside

Whether a point in the model's frame lies in a cell of the current grid
that is set. With the flag, the cell must also be solid in the voxel data,
or a surface cell whose tree holds the point. Without voxel data the
result is the flag's opposite (name invented, from what it tests).
================
*/
// FUNCTION: STBC 0x004c2af0
bool MetaVolumePolygonizer::IsPointInside( const NiPoint3 *point, bool exact ) {
	if ( !voxelData ) {
		return exact ? false : true;
	}
	int x = (int)( ( point->x - boundMin.x ) / cellSize );
	int y = (int)( ( point->y - boundMin.y ) / cellSize );
	int z = (int)( ( point->z - boundMin.z ) / cellSize );
	if ( x < 0 || x >= size[0] || y < 0 || y >= size[1] || z < 0 || z >= size[2] || !grid->IsSet( x, y, z ) ) {
		return false;
	}
	if ( exact ) {
		if ( voxelData->GetVoxelData()->VoxelIsInside( x, y, z ) ) {
			return true;
		}
		const NiBinaryVoxelData::VoxelPackedBsp *cell;
		if ( !voxelData->GetVoxelData()->VoxelIsBoundary( x, y, z, cell ) ) {
			return false;
		}
		VoxelBsp *tree = voxelData->GetVoxelData()->Unpack( cell );
		return tree->IsInside( *point );
	}
	return true;
}

/*
================
MetaVolumePolygonizer::SetBufferPoint

Sets the grid point's bit in the shared point buffer; the points on the
grid's lower faces and beyond its size are left out (invented name).
================
*/
// FUNCTION: STBC 0x004c2c40
void MetaVolumePolygonizer::SetBufferPoint( unsigned short x, unsigned short y, unsigned short z ) {
	if ( x > 0 && y > 0 && z > 0 && x < size[0] && y < size[1] && z < size[2] ) {
		unsigned int index = ( ( size[1] - 1 ) * ( z - 1 ) + y - 1 ) * ( size[0] - 1 ) + x - 1;
		unsigned int byteIndex = index >> 3;
		pointBuffer[byteIndex] |= 1 << ( index & 7 );
	}
}

/*
================
MetaVolumePolygonizer::ClipPoints

Keeps in intactPoints only the grid points of the cells the other grid has
set within the box both grids share (no caller in retail; invented name).
================
*/
// FUNCTION: STBC 0x004c2cc0
// DRAFT: the box loop walks four element pointers in retail (the three grid-plane minimum and maximum pairs through one base); the cell loop and the word AND agree
void MetaVolumePolygonizer::ClipPoints( DamageVoxelGrid *other ) {
	DamageVoxelGrid *current = grid;
	unsigned int byteCount = ( size[2] - 1 ) * ( size[1] - 1 ) * ( size[0] - 1 ) / 8 + 1;
	if ( byteCount > pointBufferSize ) {
		delete [] pointBuffer;
		pointBuffer = new unsigned char[byteCount];
		pointBufferSize = byteCount;
	}
	memset( pointBuffer, 0, byteCount );

	unsigned short lower[3];
	unsigned short upper[3];
	int i;
	for ( i = 0; i < 3; i++ ) {
		lower[i] = current->lower[i] < other->lower[i] ? other->lower[i] : current->lower[i];
		upper[i] = current->upper[i] < other->upper[i] ? current->upper[i] : other->upper[i];
	}
	for ( unsigned short z = lower[2]; z < upper[2]; z++ ) {
		for ( unsigned short y = lower[1]; y < upper[1]; y++ ) {
			for ( unsigned short x = lower[0]; x < upper[0]; x++ ) {
				if ( other->IsSet( x, y, z ) ) {
					SetBufferPoint( x, y, z );
					SetBufferPoint( x + 1, y, z );
					SetBufferPoint( x, y + 1, z );
					SetBufferPoint( x + 1, y + 1, z );
					SetBufferPoint( x, y, z + 1 );
					SetBufferPoint( x + 1, y, z + 1 );
					SetBufferPoint( x, y + 1, z + 1 );
					SetBufferPoint( x + 1, y + 1, z + 1 );
				}
			}
		}
	}

	int words = (int)byteCount / 4;
	unsigned int *points = (unsigned int *)intactPoints;
	unsigned int *buffer = (unsigned int *)pointBuffer;
	for ( i = 0; i < words; i++ ) {
		*points++ &= *buffer++;
	}
	for ( i = 0; i < (int)byteCount % 4; i++ ) {
		intactPoints[words * 4 + i] &= pointBuffer[words * 4 + i];
	}
}

/*
================
MetaVolumePolygonizer::ClipToGrid

Keeps only the current grid's cells that the other grid has set and
narrows the box to the other's. With the volume damage geometry on, the
triangles built in the cells the other grid doesn't have are dropped from
the two maps and collapsed to a point in the shape's triangle list (name
invented: the polygonizer is clipped to the grid that stays).
================
*/
// FUNCTION: STBC 0x004c2f80
// DRAFT: structure and frame match; retail keeps this in EBP, counts the box loop 3 down through pointers fixed before it (grid reloaded only for the stores), calls DamageBitArray::IsSet (0x4BB2F0) out of line at the first walk's test (this build expands it), and the NiTList<__int64> block's deleting destructor (0x4C45F0) has no annotation yet (NiTList.h)
void MetaVolumePolygonizer::ClipToGrid( DamageVoxelGrid *other ) {
	int byteCount = (int)grid->cells.GetByteCount();
	int words = byteCount / 4;
	unsigned int *bits = (unsigned int *)grid->cells.bits;
	unsigned int *otherBits = (unsigned int *)other->cells.bits;
	int i;
	for ( i = 0; i < words; i++ ) {
		bits[i] &= otherBits[i];
	}
	for ( i = 0; i < byteCount % 4; i++ ) {
		grid->cells.bits[words * 4 + i] &= other->cells.bits[words * 4 + i];
	}
	for ( i = 0; i < 3; i++ ) {
		if ( other->lower[i] > grid->lower[i] ) {
			grid->lower[i] = other->lower[i];
		}
		if ( other->upper[i] < grid->upper[i] ) {
			grid->upper[i] = other->upper[i];
		}
	}
	if ( !volumeDamageGeometryEnabled ) {
		return;
	}
	NiTMapIterator pos = voxelTris.GetFirstPos();
	NiTList<__int64> keys( 2 );
	NiTList<int> dropped( 2 );
	__int64 key;
	while ( pos ) {
		TriIndex triangles;
		voxelTris.GetNext( pos, key, triangles );
		__int64 xy = key >> 16;
		__int64 x = xy >> 16;
		if ( !other->IsSet( (unsigned short)x, (unsigned short)xy, (unsigned short)key ) ) {
			for ( i = 0; triangles.indices[i] != 0xFFFF; i++ ) {
				dropped.AddTail( triangles.indices[i] );
			}
			keys.AddTail( key );
		}
	}
	NiTListIterator keyPos = keys.GetHeadPos();
	while ( keyPos ) {
		voxelTris.RemoveAt( keys.GetNext( keyPos ) );
	}
	keys.RemoveAll();
	pos = clippedVoxelTris.GetFirstPos();
	while ( pos ) {
		IndexChunk *block;
		clippedVoxelTris.GetNext( pos, key, block );
		__int64 xy = key >> 16;
		__int64 x = xy >> 16;
		if ( !other->IsSet( (unsigned short)x, (unsigned short)xy, (unsigned short)key ) ) {
			IndexChunk *b = block;
			do {
				for ( i = 0; i < 12 && b->indices[i] != 0xFFFF; i++ ) {
					dropped.AddTail( b->indices[i] );
				}
				b = b->next;
			} while ( b != NULL );
			delete block;
			keys.AddTail( key );
		}
	}
	keyPos = keys.GetHeadPos();
	while ( keyPos ) {
		clippedVoxelTris.RemoveAt( keys.GetNext( keyPos ) );
	}
	keys.RemoveAll();
	if ( dropped.GetSize() != 0 ) {
		unsigned short *triList = damageShape->GetTriList();
		NiTListIterator triPos = dropped.GetHeadPos();
		while ( triPos ) {
			int triangle = dropped.GetNext( triPos );
			triList[triangle * 3 + 1] = triList[triangle * 3];
			triList[triangle * 3 + 2] = triList[triangle * 3];
		}
	}
}

/*
================
MetaVolumePolygonizer::RayIntersectsGrid

(name invented, after Damage::RayIntersectsTriangle, whose callback it is)
================
*/
// FUNCTION: STBC 0x004c3680
// PARKED: register allocation: the call set and the frame (0x40) are retail's through the invented IsInGrid (one charged site after Unitize: Length's share 57 -> 45, operator+='s budget 65 -> under 54); retail keeps this in EBX and x, y in ESI, EDI where this build picks ESI for this (the allocator takes this first)
bool MetaVolumePolygonizer::RayIntersectsGrid( const NiPoint3 *origin, const NiPoint3 *direction, const NiPoint3 *, int, const float *t, int, int ) {
	if ( !volumeDamageGeometryEnabled ) {
		return true;
	}
	NiNode *node = grid->debugNode;
	float scale = 1.0f / node->GetWorldScale();
	NiPoint3 cell = ( scale * ( ( *t * *direction + *origin - node->GetWorldTranslate() ) * node->GetWorldRotate() ) - boundMin ) / cellSize;
	NiPoint3 step = *direction * node->GetWorldRotate();
	step.Unitize();
	step *= 0.25f;
	while ( true ) {
		int x = (int)cell.x;
		int y = (int)cell.y;
		int z = (int)cell.z;
		if ( !IsInGrid( x, y, z ) ) {
			break;
		}
		if ( grid->IsSet( x, y, z ) ) {
			return true;
		}
		cell += step;
	}
	return false;
}

/*
================
MetaVolumePolygonizer::SegmentIntersectsGrid

(name invented, after Damage::SegmentIntersectsTriangle, whose callback it is)
================
*/
// FUNCTION: STBC 0x004c38c0
// PARKED: register allocation: the call set and the frame (0x40) are retail's through the invented IsInGrid (one charged site after Unitize: Length's share 57 -> 45, operator+='s budget 65 -> under 54); retail keeps this in EBX and x, y in ESI, EDI where this build picks ESI for this (the allocator takes this first)
bool MetaVolumePolygonizer::SegmentIntersectsGrid( const NiPoint3 *origin, const NiPoint3 *direction, const NiPoint3 *, int, const float *t, int, int ) {
	if ( !volumeDamageGeometryEnabled ) {
		return true;
	}
	NiNode *node = grid->debugNode;
	float scale = 1.0f / node->GetWorldScale();
	NiPoint3 cell = ( scale * ( ( *t * *direction + *origin - node->GetWorldTranslate() ) * node->GetWorldRotate() ) - boundMin ) / cellSize;
	NiPoint3 step = *direction * node->GetWorldRotate();
	step.Unitize();
	step *= 0.25f;
	while ( true ) {
		int x = (int)cell.x;
		int y = (int)cell.y;
		int z = (int)cell.z;
		if ( !IsInGrid( x, y, z ) ) {
			break;
		}
		if ( grid->IsSet( x, y, z ) ) {
			return true;
		}
		cell += step;
	}
	return false;
}
