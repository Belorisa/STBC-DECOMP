/*
===============================================================================

	DamagePolygonizer.cpp

	Turns a Damage's volumes into triangles.

===============================================================================
*/

#include <iostream>
// retail's registration run has only these engine classes, in this order: no NiMain.h
// NiColor.h and NiPoint2.h first: DamageTool.exe's object counts their seven static members ahead of NiObject's registration (_$E79)
#include "NiColor.h"
#include "NiPoint2.h"
#include "NiTriShape.h"
#include "NiNode.h"
#include "NiTextureProperty.h"
#include "NiBinaryVoxelExtraData.h"
// retail keeps the two headers' inline copies (0x4C4BE0 to 0x4C5000) between NiBinaryVoxelExtraData's registration (0x4C4BA0)
// and NiFlipController's, MetaVolumePolygonizer's ahead of FeatureCollector's, as DamageTool.exe does (0x417060, 0x4170B0)
#include "DamagePolygonizer.h"
#include "DamageMesh.h"
// retail's run registers NiFlipController (0x4C50F0)
#include "NiFlipController.h"
#include "NiTextureModeProperty.h"
#include "NiMultiTextureProperty.h"
#include "NiMaterialProperty.h"
#include "NiVertexColorProperty.h"
#include "NiAlphaProperty.h"
#include "NiZBufferProperty.h"
#include "NiLines.h"
#include "NiLinesData.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004c4bb0 _$E268
// FUNCTION: STBC 0x004c4bd0 _$E267

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c50f0 _$E211
// FUNCTION: STBC 0x004c5100 _$E210

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004c2510 _$E36
// FUNCTION: STBC 0x004c2520 _$E33
// FUNCTION: STBC 0x004c2530 _$E35
// FUNCTION: STBC 0x004c2540 _$E34
// FUNCTION: STBC 0x004c2900 _$E42
// FUNCTION: STBC 0x004c2910 _$E39
// FUNCTION: STBC 0x004c2920 _$E41
// FUNCTION: STBC 0x004c2930 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c3b00 _$E98
// FUNCTION: STBC 0x004c3b10 _$E97
// FUNCTION: STBC 0x004c3b20 _$E102
// FUNCTION: STBC 0x004c3b30 _$E101
// FUNCTION: STBC 0x004c3b40 _$E106
// FUNCTION: STBC 0x004c3b50 _$E105
// FUNCTION: STBC 0x004c3b60 _$E110
// FUNCTION: STBC 0x004c3b70 _$E109
// FUNCTION: STBC 0x004c3b80 _$E114
// FUNCTION: STBC 0x004c3b90 _$E113
// FUNCTION: STBC 0x004c3ba0 _$E120
// FUNCTION: STBC 0x004c3bb0 _$E119
// FUNCTION: STBC 0x004c3c90 _$E127
// FUNCTION: STBC 0x004c3ca0 _$E126
// FUNCTION: STBC 0x004c3f90 _$E137
// FUNCTION: STBC 0x004c3fa0 _$E136
// FUNCTION: STBC 0x004c4150 _$E141
// FUNCTION: STBC 0x004c4160 _$E140
// FUNCTION: STBC 0x004c4170 _$E148
// FUNCTION: STBC 0x004c4180 _$E147
// FUNCTION: STBC 0x004c41d0 _$E152
// FUNCTION: STBC 0x004c41e0 _$E151
// FUNCTION: STBC 0x004c42a0 _$E158
// FUNCTION: STBC 0x004c42b0 _$E157
// FUNCTION: STBC 0x004c42c0 _$E163
// FUNCTION: STBC 0x004c42d0 _$E162
// FUNCTION: STBC 0x004c42e0 _$E167
// FUNCTION: STBC 0x004c42f0 _$E166
// FUNCTION: STBC 0x004c43c0 _$E174
// FUNCTION: STBC 0x004c43d0 _$E173
// FUNCTION: STBC 0x004c43e0 _$E188
// FUNCTION: STBC 0x004c43f0 _$E187
// FUNCTION: STBC 0x004c45d0 _$E193
// FUNCTION: STBC 0x004c45e0 _$E192
// FUNCTION: STBC 0x004c4890 _$E197
// FUNCTION: STBC 0x004c48a0 _$E196
// FUNCTION: STBC 0x004c4b90 _$E201
// FUNCTION: STBC 0x004c4ba0 _$E200
// FUNCTION: STBC 0x004c5110 _$E216
// FUNCTION: STBC 0x004c5120 _$E215
// FUNCTION: STBC 0x004c5130 _$E221
// FUNCTION: STBC 0x004c5140 _$E220
// FUNCTION: STBC 0x004c5150 _$E227
// FUNCTION: STBC 0x004c5160 _$E226
// FUNCTION: STBC 0x004c5170 _$E232
// FUNCTION: STBC 0x004c5180 _$E231
// FUNCTION: STBC 0x004c5190 _$E237
// FUNCTION: STBC 0x004c51a0 _$E236
// FUNCTION: STBC 0x004c51b0 _$E242
// FUNCTION: STBC 0x004c51c0 _$E241
// FUNCTION: STBC 0x004c51d0 _$E246
// FUNCTION: STBC 0x004c51e0 _$E245
// FUNCTION: STBC 0x004c51f0 _$E250
// FUNCTION: STBC 0x004c5200 _$E249

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x004bcbc0 _$E253

// DATA: STBC 0x00983c60
// FUNCTION: STBC 0x004bcbd0 _$E252
FeatureCollector *MetaVolumePolygonizer::featureCollector = new FeatureCollector( false, false, false );
// DATA: STBC 0x00984478
// FUNCTION: STBC 0x004bcc40 _$E256
// FUNCTION: STBC 0x004bcc50 _$E255
NiColor MetaVolumePolygonizer::gridColors[5];
// DATA: STBC 0x0098406c
unsigned int MetaVolumePolygonizer::cubeEdges[256];
// DATA: STBC 0x00983c68
unsigned int MetaVolumePolygonizer::cubeNeighbours[256];

// The scratch buffers the instances share. File statics with an explicit zero:
// retail lays them out in this order after every other .bss datum of the unit
// (0x984504-0x98453B, then the functions' own statics from 0x98453C on), where
// VC6 puts data initialised to zero; it scatters the uninitialised ones, as it
// does the class's statics (0x983C60-0x9844B4). DamageTool.exe's symbols show
// one static of the class, ms_FeatureCollector.
// DATA: STBC 0x00984504
static DamageBitArray *unknown984504 = NULL;
// DATA: STBC 0x00984508
static unsigned int *runMasks = NULL;				// FloodRun's neighbour mask per cell of a row (name invented)
// DATA: STBC 0x0098450c
static unsigned short runMaskCount = 0;				// its entries
// DATA: STBC 0x00984510
static unsigned char *unknown984510 = NULL;
// DATA: STBC 0x00984514
static unsigned char *cellBuffers[2] = { NULL, NULL };	// bit-per-cell blocks for groupCells and neighbourCells
// DATA: STBC 0x0098451c
static unsigned int cellBufferSize = 0;				// their bytes
// DATA: STBC 0x00984520
static unsigned char *pointBuffer = NULL;			// ClipPoints's scratch: a bit per inner grid point (name invented)
// DATA: STBC 0x00984524
static unsigned int pointBufferSize = 0;			// its bytes
// The blocks layerWeights and layerWeighed point into and their points, named
// after the statics of DamageTool.exe's WalkVoxels (spSampleBuffer1,
// spSampleBuffer2, spVisitedBuffer1, spVisitedBuffer2, siSampleBuffersSize)
// DATA: STBC 0x00984528
static float *sampleBuffer1 = NULL;
// DATA: STBC 0x0098452c
static float *sampleBuffer2 = NULL;
// DATA: STBC 0x00984530
static unsigned char *visitedBuffer1 = NULL;
// DATA: STBC 0x00984534
static unsigned char *visitedBuffer2 = NULL;
// DATA: STBC 0x00984538
static int sampleBuffersSize = 0;

/*
================
MetaVolumePolygonizer::Initialize
================
*/
// FUNCTION: STBC 0x004bcc70
void MetaVolumePolygonizer::Initialize() {
	if ( featureCollector == NULL ) {
		featureCollector = new FeatureCollector( false, false, false );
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
void MetaVolumePolygonizer::Terminate() {
	delete featureCollector;
	featureCollector = NULL;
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
	delete [] sampleBuffer1;
	sampleBuffer1 = NULL;
	delete [] sampleBuffer2;
	sampleBuffer2 = NULL;
	delete [] visitedBuffer1;
	visitedBuffer1 = NULL;
	delete [] visitedBuffer2;
	visitedBuffer2 = NULL;
	sampleBuffersSize = 0;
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
// same at z + 1 (DamageTool.exe's Vert2dKeyTable, a static of UpdateVoxel there)
// DATA: STBC 0x0088c6f4
static const int vert2dKeyTable[4][2] = {
	{ 0, 0 },
	{ 0, 1 },
	{ 1, 1 },
	{ 1, 0 }
};
// the order the corners' bits are tested in (name invented)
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
		int index = ( y + vert2dKeyTable[i][1] - boxLower[1] ) * layerSize[0] - boxLower[0] + x + vert2dKeyTable[i][0];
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
				ClearPoint( x + vert2dKeyTable[corner][0], y + vert2dKeyTable[corner][1], z );
			}
			corners |= 1 << corner;
		}
		if ( cube.weights[corner + 4] > breakLevel ) {
			if ( weighed[corner] ) {
				ClearPoint( x + vert2dKeyTable[corner][0], y + vert2dKeyTable[corner][1], z + 1 );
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
void MetaVolumePolygonizer::WalkVoxels( void ) {
	// MATCH-PENDING: R17, MarkVisited and ClearBuffer (invented) are shown only by the order of the two reloads at 0x4BE433
	layerSize[0] = boxUpper[0] - boxLower[0] + 1;
	layerSize[1] = boxUpper[1] - boxLower[1] + 1;
	int count = layerSize[1] * layerSize[0];
	if ( sampleBuffersSize < count ) {
		delete [] sampleBuffer1;
		sampleBuffer1 = new float[count];
		delete [] sampleBuffer2;
		sampleBuffer2 = new float[count];
		delete [] visitedBuffer1;
		visitedBuffer1 = new unsigned char[count];
		delete [] visitedBuffer2;
		visitedBuffer2 = new unsigned char[count];
		sampleBuffersSize = count;
	}
	layerWeights[0] = sampleBuffer1;
	layerWeights[1] = sampleBuffer2;
	layerWeighed[0] = visitedBuffer1;
	layerWeighed[1] = visitedBuffer2;
	ClearBuffer( layerWeighed[0], count );
	ClearBuffer( layerWeighed[1], count );

	Voxel cube;
	float *weights;
	unsigned char *weighed;
	if ( volumeDamageGeometryEnabled ) {
		for ( unsigned short z = boxLower[2]; z < boxUpper[2]; z++ ) {
			for ( unsigned short y = boxLower[1]; y < boxUpper[1]; y++ ) {
				for ( unsigned short x = boxLower[0]; x < boxUpper[0]; x++ ) {
					if ( grid->IsSet( x, y, z ) && !MarkVisited( x, y, z ) ) {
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
			ClearBuffer( weighed, count );
		}
	} else {
		for ( unsigned short z = boxLower[2]; z < boxUpper[2]; z++ ) {
			for ( unsigned short y = boxLower[1]; y < boxUpper[1]; y++ ) {
				for ( unsigned short x = boxLower[0]; x < boxUpper[0]; x++ ) {
					if ( grid->IsSet( x, y, z ) && !MarkVisited( x, y, z ) ) {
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
			ClearBuffer( weighed, layerSize[1] * layerSize[0] );
		}
	}
}

/*
================
IsTriangleIndex

(invented) Whether an entry of a TriIndex or an IndexChunk is a triangle,
not the end mark. ClipToGrid's inline budget shows the two calls: with them
DamageBitArray::IsSet stays out of line in the first walk (0x4C31C7) and
the last GetNext is expanded, as in retail.
================
*/
inline bool IsTriangleIndex( unsigned short index ) {
	return index != 0xFFFF;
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
void MetaVolumePolygonizer::CollectFeatures( void ) {
	// MATCH-PENDING: R17, only the frame shows the vertices' remap in a variable of its own (as remap reused, it trades its slot with newVertexCount)
	int meshTriangles = featureCollector->GetTriangleCount();
	if ( meshTriangles == 0 ) {
		return;
	}
	// where each triangle, then each vertex, goes
	// DATA: STBC 0x0098453c _?buffer1@?4??CollectFeatures@MetaVolumePolygonizer@@IAEXXZ@4PAGA
	static unsigned short *buffer1 = NULL;
	// DATA: STBC 0x00984540 _?buffer1Size@?4??CollectFeatures@MetaVolumePolygonizer@@IAEXXZ@4HA
	static int buffer1Size = 0;
	if ( buffer1Size < meshTriangles * 2 ) {
		delete [] buffer1;
		buffer1 = new unsigned short[meshTriangles];
		buffer1Size = meshTriangles * 2;
	}
	unsigned short *remap = buffer1;
	memset( remap, 0xFF, meshTriangles * 2 );
	NiTMapIterator pos = voxelTris.GetFirstPos();
	int triangleCount = 0;
	while ( pos ) {
		__int64 key;
		TriIndex triangles;
		voxelTris.GetNext( pos, key, triangles );
		for ( int i = 0; IsTriangleIndex( triangles.indices[i] ); i++ ) {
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
			for ( int i = 0; i < 12 && IsTriangleIndex( block->indices[i] ); i++ ) {
				remap[block->indices[i]] = triangleCount;
				block->indices[i] = triangleCount++;
			}
			block = block->next;
		} while ( block != NULL );
	}
	unsigned short *triList = new unsigned short[triangleCount * 3];
	featureCollector->PackTris( triList, remap );

	int vertexCount = featureCollector->GetVertexCount();
	// whether each vertex is used
	// DATA: STBC 0x00984544 _?buffer2@?BC@??CollectFeatures@MetaVolumePolygonizer@@IAEXXZ@4PAEA
	static unsigned char *buffer2 = NULL;
	// DATA: STBC 0x00984548 _?buffer2Size@?BC@??CollectFeatures@MetaVolumePolygonizer@@IAEXXZ@4HA
	static int buffer2Size = 0;
	if ( buffer2Size < vertexCount ) {
		delete [] buffer2;
		buffer2 = new unsigned char[vertexCount];
		buffer2Size = vertexCount;
	}
	unsigned char *used = buffer2;
	memset( used, 0, vertexCount );
	int corner = 0;
	int t;
	for ( t = 0; t < triangleCount; t++ ) {
		used[triList[corner++]] = 1;
		used[triList[corner++]] = 1;
		used[triList[corner++]] = 1;
	}
	if ( buffer1Size < vertexCount * 2 ) {
		delete [] buffer1;
		buffer1 = new unsigned short[vertexCount];
		buffer1Size = vertexCount * 2;
	}
	unsigned short *vertexRemap = buffer1;
	memset( vertexRemap, 0xFF, vertexCount * 2 );
	int newVertexCount = 0;
	int v;
	for ( v = 0; v < vertexCount; v++ ) {
		if ( used[v] ) {
			vertexRemap[v] = newVertexCount++;
		}
	}
	pos = sharedVertices.GetFirstPos();
	while ( pos ) {
		__int64 key;
		VertexInfo vertex;
		sharedVertices.GetNext( pos, key, vertex );
		unsigned short moved = vertexRemap[vertex.index];
		if ( moved == 0xFFFF ) {
			sharedVertices.RemoveAt( key );
		} else {
			vertex.index = moved;
			vertex.placed = 0;
			sharedVertices.SetAt( key, vertex );
		}
	}
	NiPoint3 *vertices = new NiPoint3[newVertexCount];
	featureCollector->PackVerts( vertexRemap, vertices, NULL, NULL, NULL );
	corner = 0;
	for ( t = 0; t < triangleCount; t++ ) {
		triList[corner] = vertexRemap[triList[corner]];
		corner++;
		triList[corner] = vertexRemap[triList[corner]];
		corner++;
		triList[corner] = vertexRemap[triList[corner]];
		corner++;
	}
	if ( damageShape != NULL && damageShape->GetParent() != NULL ) {
		damageShape->GetParent()->DetachChild( damageShape );
	}
	// room for every vertex there was, not only the kept ones (0x4BED21)
	NiPoint2 *textures = new NiPoint2[vertexCount];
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
		seedCells.ClearAll();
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
void MetaVolumePolygonizer::Refresh( void ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented GetCellCount: written out in place, RemoveAll's ~NiPointer expands where retail calls it (0x4BF15B): 86.5
	if ( !volumeDamageGeometryEnabled && !breakableComponentsEnabled ) {
		return;
	}
	if ( breakableComponentsEnabled ) {
		seedCells.ClearAll();
		seedCount = 0;
		DeleteGrids();
	}
	if ( volumes.GetSize() == 0 ) {
		return;
	}
	if ( volumeDamageGeometryEnabled ) {
		if ( damageShape != NULL ) {
			featureCollector->SetBaseVertBuffer( damageShape->GetShapeData()->GetVertexCount(), damageShape->GetShapeData()->GetVertices(), NULL, NULL, NULL );
			featureCollector->SetBaseTriBuffer( damageShape->GetShapeData()->GetTriangleCount(), damageShape->GetTriList() );
		} else {
			featureCollector->SetBaseVertBuffer( 0, NULL, NULL, NULL, NULL );
			featureCollector->SetBaseTriBuffer( 0, NULL );
		}
	}
	visitedCells.ClearAll();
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
	unsigned int bytes = GetCellCount() / 8 + 1;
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
		groupCellCount = 0;
		groupLower[0] = cell[0];
		groupLower[1] = cell[1];
		groupLower[2] = cell[2];
		groupUpper[0] = groupLower[0];
		groupUpper[1] = groupLower[1];
		groupUpper[2] = groupLower[2];
		FloodGroup( cell[0], cell[1], cell[2] );
		DamageVoxelGrid *grid_ = new DamageVoxelGrid( groupCells, size, groupCellCount, groupLower, groupUpper, boundMin, cellSize, debugNode );
		grids.AddTail( grid_ );
		if ( gridLinesNode != NULL ) {
			// DATA: STBC 0x0098454c _?gridColorIndex@?CJ@??Refresh@MetaVolumePolygonizer@@QAEXXZ@4HA
			static int gridColorIndex = 0;	// the next colour
			gridLinesNode->AttachChild( grid_->CreateLines( &gridColors[gridColorIndex++ % 5] ), false );
		}
	} while ( seedCount > 0 );
}

/*
================
MetaVolumePolygonizer::SetClippingVolume
================
*/
// FUNCTION: STBC 0x004bf440
void MetaVolumePolygonizer::SetClippingVolume( NiBinaryVoxelExtraData *data, bool clear ) {
	voxelData = data;
	// Retail calls NiPoint3's operator= (cost 57) for both corners (0x4BF49C, 0x4BF4A8) and then expands SetSize (129,
	// 0x4BF4F2) and the grid's Clear (66): the top-level budget never rises, so the corners were copied inside an
	// inline (user's ruling, 2026-12-06; GetBounds, name and extent invented).
	// MATCH-PENDING: R17, only the inline budget shows GetBounds' second level (NiBinaryVoxelExtraData.h; one level
	// 79.0). GetSize (invented) stands for a pointer retail holds over the three sizes (one load, 0x4BF4B5, where each
	// plain read loads it again); a pointer local gives the same bytes
	voxelData->GetBounds( boundMin, boundMax );
	voxelData->GetVoxelData()->GetSize( size[0], size[1], size[2] );
	cellSize = voxelData->GetVoxelData()->cellSize;
	cellCount = size[2] * size[1] * size[0];
	visitedCells.SetSize( cellCount );

	unsigned short lower[3];
	unsigned short upper[3];
	lower[0] = 0;
	lower[1] = 0;
	lower[2] = 0;
	upper[0] = size[0] - 1;
	upper[1] = size[1] - 1;
	upper[2] = size[2] - 1;
	grid = new DamageVoxelGrid( NULL, size, size[2] * size[1] * size[0], lower, upper, boundMin, cellSize, debugNode );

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

// The marching-cube tables, under DamageTool.exe's names. Retail holds them, with neighbourOffsets (name
// invented), as one run of .data in this order (0x8DD350-0x8E0CDC), so none of them is const. The edges
// a pattern of set corners makes the surface cross, one bit per edge (EdgesNeeds there)
// DATA: STBC 0x008dd350
static unsigned int edgesNeeds[256] = {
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
// (DamageTool.exe's TriTable)
// DATA: STBC 0x008dd750
static int triTable[256][13] = {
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
// is a neighbour in this order (name invented)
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

// each edge's two corners (DamageTool.exe's EdgeTable)
// DATA: STBC 0x008e0bec
static int edgeTable[12][2] = {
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

// each edge's midpoint in half cells from the cell's lower corner (DamageTool.exe's VertKeyTable)
// DATA: STBC 0x008e0c4c
static int vertKeyTable[12][3] = {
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
	if ( (float)fabs( iso - weightA ) < EDGE_EPSILON )
		return a;
	if ( (float)fabs( iso - weightB ) < EDGE_EPSILON )
		return b;
	if ( (float)fabs( weightA - weightB ) < EDGE_EPSILON )
		return a;
	float t = ( iso - weightA ) / ( weightB - weightA );
	return NiPoint3( a + t * ( b - a ) );
}

/*
================
MetaVolumePolygonizer::Polygonize

Builds the triangles of a cell the model's surface crosses: the surface
cell's tree cuts what the corner pattern gives, and the parts inside the
model are added to the mesh as fans; the cell's key then lists the
triangles added, in blocks of twelve. A cell with every corner set, with
the breakable components off, is cleared from the grid.
================
*/
// FUNCTION: STBC 0x004bf700 ?Polygonize@MetaVolumePolygonizer@@IAEXAAVVoxel@@PAVVoxelBsp@@@Z
void MetaVolumePolygonizer::Polygonize( Voxel &cube, VoxelBsp *tree ) {
	// MATCH-PENDING: R17, PopVoxelClipedTris' named result and VertPool's invented accessors in PushVert are shown only by the registers (this in edx at 0x4BF722, the vertices in ebp at 0x4BFBE6)
	unsigned int pattern = 0;
	for ( int i = 0; i < 8; i++ ) {
		if ( cube.weights[i] > isoLevel ) {
			pattern |= 1 << i;
		}
	}
	PopVoxelClipedTris( cube.key );
	if ( !edgesNeeds[pattern] ) {
		if ( pattern == 0xFF && !breakableComponentsEnabled ) {
			grid->Clear( cube.x, cube.y, cube.z );
		}
		return;
	}
	pattern = ~pattern & 0xFF;
	for ( int edge = 0; edge < 12; edge++ ) {
		if ( edgesNeeds[pattern] & ( 1 << edge ) ) {
			int from = edgeTable[edge][0];
			int to = edgeTable[edge][1];
			cube.edgePoints[edge] = GetEdgePoint( cube.corners[from], cube.corners[to], cube.weights[from], cube.weights[to], isoLevel );
			cube.edgeVertices[edge] = -1;
		} else {
			cube.edgeVertices[edge] = -2;
		}
	}
	NiTList<VoxelBsp::ClipedPoly *> clipped( 2 );
	for ( int entry = 0; triTable[pattern][entry] != -1; entry += 3 ) {
		VoxelBsp::ClipedPoly *polygon = new VoxelBsp::ClipedPoly( 12 );
		polygon->vertices[0] = cube.edgePoints[triTable[pattern][entry]];
		polygon->vertices[1] = cube.edgePoints[triTable[pattern][entry + 1]];
		polygon->vertices[2] = cube.edgePoints[triTable[pattern][entry + 2]];
		polygon->count = 3;
		tree->Clip( polygon, clipped );
	}
	if ( clipped.GetSize() > 0 ) {
		NiTListIterator pos = clipped.GetHeadPos();
		int slot = 0;
		IndexChunk *list = new IndexChunk;
		IndexChunk *block = list;
		while ( pos ) {
			VoxelBsp::ClipedPoly *polygon = clipped.GetNext( pos );
			unsigned short *indices = new unsigned short[polygon->count];
			int i;
			for ( i = 0; i < polygon->count; i++ ) {
				indices[i] = featureCollector->PushVert( &polygon->vertices[i], NULL, NULL, NULL );
			}
			unsigned short first = indices[0];
			for ( i = 2; i < polygon->count; i++ ) {
				if ( slot == 12 ) {
					slot = 0;
					block->next = new IndexChunk;
					block = block->next;
				}
				block->indices[slot++] = featureCollector->PushTri( first, indices[i - 1], indices[i] );
			}
			delete [] indices;
			delete polygon;
		}
		if ( slot < 12 ) {
			block->indices[slot] = 0xFFFF;
		}
		clippedVoxelTris.SetAt( cube.key, list );
	}
}

/*
================
GetEdgeKey

The key the cells that share an edge find its vertex by: the edge's
midpoint in half cells, packed as a cell's key is (invented)
================
*/
inline __int64 GetEdgeKey( const Voxel &cube, int edge ) {
	return ( ( ( (__int64)(unsigned short)( cube.x * 2 + vertKeyTable[edge][0] ) << 16 )
		| (unsigned short)( cube.y * 2 + vertKeyTable[edge][1] ) ) << 16 ) | (unsigned short)( cube.z * 2 + vertKeyTable[edge][2] );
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
void MetaVolumePolygonizer::Polygonize( Voxel &cube ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented GetEdgeKey and VertexInfo's IsPlaced, Set and constructor (all eleven sites' verdicts are retail's with them), and only DamageVoxelGrid::Clear's registers its index local
	unsigned int pattern = 0;
	for ( int i = 0; i < 8; i++ ) {
		if ( cube.weights[i] > isoLevel ) {
			pattern |= 1 << i;
		}
	}
	voxelTris.RemoveAt( cube.key );
	if ( !edgesNeeds[pattern] ) {
		if ( pattern == 0xFF && !breakableComponentsEnabled ) {
			grid->Clear( cube.x, cube.y, cube.z );
		}
		return;
	}
	pattern = ~pattern & 0xFF;
	for ( int edge = 0; edge < 12; edge++ ) {
		if ( edgesNeeds[pattern] & ( 1 << edge ) ) {
			int from = edgeTable[edge][0];
			int to = edgeTable[edge][1];
			__int64 key = GetEdgeKey( cube, edge );
			VertexInfo vertex;
			if ( !sharedVertices.GetAt( key, vertex ) ) {
				NiPoint3 point = GetEdgePoint( cube.corners[from], cube.corners[to], cube.weights[from], cube.weights[to], isoLevel );
				vertex.Set( featureCollector->PushVert( &point, NULL, NULL, NULL ) );
				sharedVertices.SetAt( key, vertex );
			} else if ( !vertex.IsPlaced() ) {
				NiPoint3 point = GetEdgePoint( cube.corners[from], cube.corners[to], cube.weights[from], cube.weights[to], isoLevel );
				vertex.placed = 1;
				sharedVertices.SetAt( key, vertex );
				featureCollector->SetVert( vertex.index, &point, NULL, NULL, NULL );
			}
			cube.edgeVertices[edge] = vertex.index;
		}
	}
	TriIndex triangles;
	memset( &triangles, 0xFF, sizeof( triangles ) );
	int added = 0;
	for ( int entry = 0; triTable[pattern][entry] != -1; entry += 3 ) {
		triangles.indices[added++] = featureCollector->PushTri( (unsigned short)cube.edgeVertices[triTable[pattern][entry]],
			(unsigned short)cube.edgeVertices[triTable[pattern][entry + 1]], (unsigned short)cube.edgeVertices[triTable[pattern][entry + 2]] );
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
// PARKED: complete; register: calls, branches and frame size are retail's. Left: where the next cell is popped retail keeps x in ebp and y in edi (cell.z in edx, cell.y read again from memory, 0x4C2143, 0x4C21B7), ours x in edi and y in ebp: x's priority (44) is below the popped cell's members (112). It moves the first two rows' registers and the order of equal-sized frame slots
void MetaVolumePolygonizer::FloodGroup( unsigned short x, unsigned short y, unsigned short z ) {
	if ( runMaskCount < size[0] ) {
		delete [] runMasks;
		runMasks = new unsigned int[size[0]];
		runMaskCount = size[0];
	}
	// FloodRun leaves each run cell's neighbour bits here
	unsigned int *masks = runMasks;
	bool found;
	do {
		unsigned int start;
		unsigned int end;
		// the eight rows below share these: retail keeps each in one frame slot throughout
		bool previousOpen;
		bool open;
		unsigned short cx;
		unsigned int mask;
		FloodRun( x, y, z, &start, &end );
		if ( z > 0 ) {
			if ( y > 0 ) {
				previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y - 1, z - 1 );
				open = !IsCellMarked( start, y - 1, z - 1 );
				for ( cx = start; cx < (int)end; cx++ ) {
					mask = masks[cx];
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
			previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y, z - 1 );
			open = !IsCellMarked( start, y, z - 1 );
			for ( cx = start; cx < (int)end; cx++ ) {
				mask = masks[cx];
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
			if ( y + 1 < size[1] ) {
				// BUG: the cell before the run is not tested here, as the other seven rows test it
				previousOpen = (int)start > 0;
				open = !IsCellMarked( start, y + 1, z - 1 );
				for ( cx = start; cx < (int)end; cx++ ) {
					mask = masks[cx];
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
		if ( y > 0 ) {
			previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y - 1, z );
			open = !IsCellMarked( start, y - 1, z );
			for ( cx = start; cx < (int)end; cx++ ) {
				mask = masks[cx];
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
		if ( y + 1 < size[1] ) {
			previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y + 1, z );
			open = !IsCellMarked( start, y + 1, z );
			for ( cx = start; cx < (int)end; cx++ ) {
				mask = masks[cx];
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
		if ( z + 1 < size[2] ) {
			if ( y > 0 ) {
				previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y - 1, z + 1 );
				open = !IsCellMarked( start, y - 1, z + 1 );
				for ( cx = start; cx < (int)end; cx++ ) {
					mask = masks[cx];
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
			previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y, z + 1 );
			open = !IsCellMarked( start, y, z + 1 );
			for ( cx = start; cx < (int)end; cx++ ) {
				mask = masks[cx];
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
			if ( y + 1 < size[1] ) {
				previousOpen = (int)start > 0 && !IsCellMarked( start - 1, y + 1, z + 1 );
				open = !IsCellMarked( start, y + 1, z + 1 );
				for ( cx = start; cx < (int)end; cx++ ) {
					mask = masks[cx];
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
		found = false;
		while ( floodQueue.GetSize() != 0 ) {
			DamageCell cell = floodQueue.RemoveHead();
			if ( !IsCellMarked( cell.x, cell.y, cell.z ) ) {
				x = cell.x;
				y = cell.y;
				z = cell.z;
				found = true;
				break;
			}
		}
	} while ( found );
	unsigned short lower[3];
	unsigned short upper[3];
	int cell[3];
	int i;
	for ( i = 0; i < 3; i++ ) {
		lower[i] = groupLower[i];
		upper[i] = groupUpper[i] + 1;
	}
	for ( cell[2] = lower[2]; cell[2] < upper[2]; cell[2]++ ) {
		for ( cell[1] = lower[1]; cell[1] < upper[1]; cell[1]++ ) {
			// the row's first cell; the index steps along the row, a cell at a time
			int index = ( size[1] * cell[2] + cell[1] ) * size[0] + lower[0];
			for ( cell[0] = lower[0]; cell[0] < upper[0]; cell[0]++ ) {
				int byte = index / 8;
				unsigned char mask = 1 << ( index % 8 );
				index++;
				if ( groupCells[byte] & mask ) {
					unsigned int neighbours = voxelData->GetVoxelData()->GetSurfaceCrossings( cell[0], cell[1], cell[2] );
					if ( neighbours != 0 ) {
						for ( i = 0; i < 26; i++ ) {
							if ( neighbours & ( 1 << i ) ) {
								unsigned short nx = cell[0] + neighbourOffsets[i][0];
								unsigned short ny = cell[1] + neighbourOffsets[i][1];
								unsigned short nz = cell[2] + neighbourOffsets[i][2];
								unsigned int bitIndex = ( size[1] * nz + ny ) * size[0] + nx;
								neighbourCells[bitIndex >> 3] |= 1 << ( bitIndex & 7 );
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
	int bytes = GetBitBytes( GetCellCount() );
	int words = bytes / 4;
	unsigned int *marked = (unsigned int *)groupCells;
	unsigned int *added = (unsigned int *)neighbourCells;
	for ( i = 0; i < words; i++ ) {
		marked[i] |= added[i];
	}
	for ( i = 0; i < bytes % 4; i++ ) {
		groupCells[words * 4 + i] |= neighbourCells[words * 4 + i];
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
void MetaVolumePolygonizer::ClipPoints( DamageVoxelGrid *other ) {
	// retail takes the box's addresses here, before the byte count (0x4C2CDB)
	const unsigned short *currentLower = grid->lower;
	const unsigned short *currentUpper = grid->upper;
	const unsigned short *otherLower = other->lower;
	const unsigned short *otherUpper = other->upper;
	unsigned int byteCount = GetBitBytes( ( size[2] - 1 ) * ( size[1] - 1 ) * ( size[0] - 1 ) );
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
		lower[i] = currentLower[i] < otherLower[i] ? otherLower[i] : currentLower[i];
		upper[i] = currentUpper[i] < otherUpper[i] ? currentUpper[i] : otherUpper[i];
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
		points[i] &= buffer[i];
	}
	for ( i = 0; i < (int)byteCount % 4; i++ ) {
		intactPoints[words * 4 + i] &= pointBuffer[words * 4 + i];
	}
}

/*
================
IsCellSet

(invented) Whether a grid has the cell of a map key, x << 32 | y << 16 | z,
set. Each walk of ClipToGrid leaves the high half of the key's second shift
in a frame slot of its own, stored and never read (0x4C318F, 0x4C3471): the
key is a parameter shifted in place.
================
*/
inline bool IsCellSet( const DamageVoxelGrid *grid, __int64 key ) {
	unsigned short z = (unsigned short)key;
	key >>= 16;
	unsigned short y = (unsigned short)key;
	key >>= 16;
	unsigned int index = ( grid->size[1] * z + y ) * grid->size[0] + (unsigned short)key;
	return grid->cells.IsSet( index );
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
void MetaVolumePolygonizer::ClipToGrid( DamageVoxelGrid *other ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented IsTriangleIndex, only the frame that IsCellSet's key is a parameter (the inline level around IsSet is proven: 0x4C31C7 calls it, the costlier AddTail is expanded after), and only the registers the byte loop's two pointer locals (retail loads both on each turn, 0x4C3004 to 0x4C300D, and adds words * 4 to each with a lea)
	int byteCount = (int)grid->cells.GetByteCount();
	int words = byteCount / 4;
	unsigned int *bits = (unsigned int *)grid->cells.bits;
	unsigned int *otherBits = (unsigned int *)other->cells.bits;
	int i;
	for ( i = 0; i < words; i++ ) {
		bits[i] &= otherBits[i];
	}
	for ( i = 0; i < byteCount % 4; i++ ) {
		unsigned char *bytes = grid->cells.bits;
		const unsigned char *otherBytes = other->cells.bits;
		bytes[words * 4 + i] &= otherBytes[words * 4 + i];
	}
	const unsigned short *lower = grid->lower;
	const unsigned short *upper = grid->upper;
	const unsigned short *otherLower = other->lower;
	const unsigned short *otherUpper = other->upper;
	for ( i = 0; i < 3; i++ ) {
		if ( otherLower[i] > lower[i] ) {
			grid->lower[i] = otherLower[i];
		}
		if ( otherUpper[i] < upper[i] ) {
			grid->upper[i] = otherUpper[i];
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
		if ( !IsCellSet( other, key ) ) {
			for ( i = 0; IsTriangleIndex( triangles.indices[i] ); i++ ) {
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
		if ( !IsCellSet( other, key ) ) {
			IndexChunk *b = block;
			do {
				for ( i = 0; i < 12 && IsTriangleIndex( b->indices[i] ); i++ ) {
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
		unsigned short *triList = damageShape->GetShapeData()->GetTriList();
		NiTListIterator triPos = dropped.GetHeadPos();
		while ( triPos ) {
			int corner = dropped.GetNext( triPos ) * 3;
			triList[corner + 1] = triList[corner];
			triList[corner + 2] = triList[corner];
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
bool MetaVolumePolygonizer::RayIntersectsGrid( const NiPoint3 &origin, const NiPoint3 &direction, NiPoint3 &, NiPoint3 &, float &distance, NiTriShape *&, unsigned int & ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented IsInGrid (Length and operator+= out of line as in retail), and only the registers DamageVoxelGrid::IsSet's index local
	if ( !volumeDamageGeometryEnabled ) {
		return true;
	}
	NiNode *node = grid->debugNode;
	float scale = 1.0f / node->GetWorldScale();
	NiPoint3 cell = ( scale * ( ( distance * direction + origin - node->GetWorldTranslate() ) * node->GetWorldRotate() ) - boundMin ) / cellSize;
	NiPoint3 step = direction * node->GetWorldRotate();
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
bool MetaVolumePolygonizer::SegmentIntersectsGrid( const NiPoint3 &origin, const NiPoint3 &direction, NiPoint3 &, NiPoint3 &, float &distance, NiTriShape *&, unsigned int & ) {
	// MATCH-PENDING: R17, only the inline budget shows the invented IsInGrid (Length and operator+= out of line as in retail), and only the registers DamageVoxelGrid::IsSet's index local
	if ( !volumeDamageGeometryEnabled ) {
		return true;
	}
	NiNode *node = grid->debugNode;
	float scale = 1.0f / node->GetWorldScale();
	NiPoint3 cell = ( scale * ( ( distance * direction + origin - node->GetWorldTranslate() ) * node->GetWorldRotate() ) - boundMin ) / cellSize;
	NiPoint3 step = direction * node->GetWorldRotate();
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
