/*
===============================================================================

	D3DVBManager.h

	The renderer's vertex buffer manager: a map of Direct3D vertex buffers
	it created on the device.

	Evidence: NiD3DRender's creation (0x7C3480) allocates 0x2C bytes and
	runs the constructor (0x7CB2C0) with the Direct3D object, the device and
	whether the device is hardware transform and lighting; the constructor
	takes a reference to both, builds a hash map at 0x0C (vtable 0x898AEC,
	37 buckets) and picks the vertex buffer capabilities: D3DVBCAPS_WRITEONLY
	(0x10000), plus D3DVBCAPS_SYSTEMMEMORY (0x800) for a software device. The
	destructor (0x7CB370) releases both interfaces, then each map entry's
	two vertex buffers. The class name is DamageTool.exe's
	(D3DVBManager::D3DVBManager, 0x4A1C50, byte-identical to 0x7CB2C0), and
	AnimOnly.exe's asserts name the file D3DVBManager.cpp.

===============================================================================
*/

#ifndef __D3DVBMANAGER_H__
#define __D3DVBMANAGER_H__

#include <string.h>

#include "NiD3D7.h"
#include "NiTMap.h"

class NiGeometryData;
class NiPoint3;
class NiPoint2;
class NiColorA;

/*
================
D3DVBManager::ManagerItem

The two vertex buffers kept for one vertex format, used in turn, each with
the description it was created from. The class name is DamageTool.exe's
(its map, NiTMap<unsigned int, D3DVBManager::ManagerItem *>, ~NiTMap 0x4A25E0).

Evidence: the manager's buffer lookup (0x7CB570) allocates 0x2C bytes,
clears both buffers and both descriptions and starts at buffer 0; it
grows the current buffer's description to the vertex count it needs and
toggles the current index after each use. ~D3DVBManager (0x7CB370) expands
the entry's destructor.
================
*/
class D3DVBManager {
public:
	class ManagerItem {
	public:
								ManagerItem() {
									vertexBuffers[1] = NULL;
									vertexBuffers[0] = NULL;
									memset( descs, 0, sizeof( descs ) );
									current = 0;
								}
								// releases both buffers (AnimOnly.exe 0x52D7D0, which
								// ~D3DVBManager's delete calls through 0x52CFD0)
								~ManagerItem() {
									if ( vertexBuffers[0] ) {
										vertexBuffers[0]->Release();
										vertexBuffers[0] = NULL;
									}
									if ( vertexBuffers[1] ) {
										vertexBuffers[1]->Release();
										vertexBuffers[1] = NULL;
									}
								}

		IDirect3DVertexBuffer7 *	vertexBuffers[2];
		D3DVERTEXBUFFERDESC		descs[2];		// dwSize is never set
		unsigned char			current;		// the buffer the next lookup hands out
	};

							D3DVBManager( IDirect3D7 *direct3D, IDirect3DDevice7 *device, bool softwareVertices );
							~D3DVBManager();

	// a vertex buffer of the format for at least vertexCount vertices, one
	// of two kept per format and used in turn; NULL when it can't create one
	IDirect3DVertexBuffer7 *	GetBuffer( unsigned int fvf, unsigned int vertexCount );
	// an index block of at least count indices (contents left to the caller)
	unsigned short *		ResizeTempLineConnectivity( unsigned int count );
	// indices for quadCount quads as two triangles each: 0 1 2, 0 2 3
	unsigned short *		ResizeTempPointConnectivity( unsigned int quadCount );

	// a vertex buffer holding the data's vertices: positions, then
	// normals, colors and up to eight texture coordinate sets as the data
	// has them; reuses the given buffer when it has the same format and
	// size; NULL when the data has no vertices or the buffer can't be
	// created or filled
	IDirect3DVertexBuffer7 *	PackUntransformedVB( NiGeometryData *data, IDirect3DVertexBuffer7 *reuse );

	// a vertex buffer holding a screen polygon: the positions with their
	// depth set from the z of each (near plus z times range), then the
	// colors packed to 32 bits and the texture coordinates when given; NULL
	// when it can't be created or locked
	IDirect3DVertexBuffer7 *	PackScreenPolyVB( unsigned short vertexCount, const NiPoint3 *vertices, const NiPoint2 *textures, const NiColorA *colors, float nearDistance, float depthRange );

	IDirect3D7 *			direct3D;		// referenced at construction
	IDirect3DDevice7 *		device;			// referenced at construction
	DWORD					capabilities;	// D3DVBCAPS flags of the buffers it creates
	NiTMap<unsigned int, ManagerItem *>	entries;	// by vertex format (vtable 0x898AEC)
	// the index blocks of ResizeTempLineConnectivity and ResizeTempPointConnectivity
	// (names invented after DamageTool.exe's names of those functions)
	unsigned int			lineConnectivitySize;		// the size of lineConnectivity, in indices
	unsigned short *		lineConnectivity;		// an index block, grown on demand
	unsigned int			pointConnectivitySize;		// the size of pointConnectivity, in indices
	unsigned short *		pointConnectivity;		// quad list indices, grown on demand
};

#endif /* !__D3DVBMANAGER_H__ */
