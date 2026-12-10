/*
===============================================================================

	DamageMesh.cpp

	The growable triangle meshes of the damage geometry.

===============================================================================
*/

#include <iostream>
#include "DamageMesh.h"

#include <new>

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004b3510 _$E57
// FUNCTION: STBC 0x004b3530 _$E56

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004b3540 _$E32
// FUNCTION: STBC 0x004b3550 _$E29
// FUNCTION: STBC 0x004b3560 _$E31
// FUNCTION: STBC 0x004b3570 _$E30
// FUNCTION: STBC 0x004b3580 _$E38
// FUNCTION: STBC 0x004b3590 _$E35
// FUNCTION: STBC 0x004b35a0 _$E37
// FUNCTION: STBC 0x004b35b0 _$E36

/*
================
VertPool::VertPool
================
*/
// FUNCTION: STBC 0x004b2750
VertPool::VertPool( bool hasTextures, bool hasNormals, bool hasColors ) {
	vertices = new NiPoint3[SIZE];
	if ( hasTextures ) {
		textures = new NiPoint2[SIZE];
	} else {
		textures = NULL;
	}
	if ( hasColors ) {
		colors = new NiColorA[SIZE];
	} else {
		colors = NULL;
	}
	if ( hasNormals ) {
		normals = new NiPoint3[SIZE];
	} else {
		normals = NULL;
	}
}

/*
================
SimpleFeatureCollector::SimpleFeatureCollector
================
*/
// FUNCTION: STBC 0x004b27f0
SimpleFeatureCollector::SimpleFeatureCollector( bool hasTextures_, bool hasNormals_, bool hasColors_ ) {
	hasTextures = hasTextures_;
	hasNormals = hasNormals_;
	vertexCount = 0;
	triangleCount = 0;
	vertexCapacity = 0;
	vertices = NULL;
	normals = NULL;
	textures = NULL;
	colors = NULL;
	triangleCapacity = 0;
	triangles = NULL;
	hasColors = hasColors_;
}

/*
================
SimpleFeatureCollector::~SimpleFeatureCollector
================
*/
// FUNCTION: STBC 0x004b28a0
SimpleFeatureCollector::~SimpleFeatureCollector() {
	unsigned int i;
	for ( i = 0; i < vertexBlocks.GetSize(); i++ ) {
		delete vertexBlocks.GetAt( i );
	}
	for ( i = 0; i < triangleBlocks.GetSize(); i++ ) {
		delete triangleBlocks.GetAt( i );
	}
}

/*
================
SimpleFeatureCollector::Reset
================
*/
// FUNCTION: STBC 0x004b2940
void SimpleFeatureCollector::Reset() {
	vertexCount = 0;
	triangleCount = 0;
	vertexCapacity = 0;
	vertices = NULL;
	normals = NULL;
	textures = NULL;
	colors = NULL;
	triangleCapacity = 0;
	triangles = NULL;
}

/*
================
SimpleFeatureCollector::Purge
================
*/
// FUNCTION: STBC 0x004b2970
void SimpleFeatureCollector::Purge() {
	unsigned int i;
	for ( i = 0; i < vertexBlocks.GetSize(); i++ ) {
		delete vertexBlocks.GetAt( i );
	}
	for ( i = 0; i < triangleBlocks.GetSize(); i++ ) {
		delete triangleBlocks.GetAt( i );
	}
}

/*
================
SimpleFeatureCollector::SetBaseVertBuffer
================
*/
// FUNCTION: STBC 0x004b29e0
void SimpleFeatureCollector::SetBaseVertBuffer( unsigned short capacity, NiPoint3 *vertices_, NiPoint2 *textures_, NiPoint3 *normals_,
										 NiColorA *colors_ ) {
	vertexCapacity = capacity;
	vertices = vertices_;
	normals = normals_;
	vertexCount = 0;
	textures = textures_;
	colors = colors_;
}

/*
================
SimpleFeatureCollector::SetBaseTriBuffer
================
*/
// FUNCTION: STBC 0x004b2a10
void SimpleFeatureCollector::SetBaseTriBuffer( unsigned short capacity, unsigned short *triangles_ ) {
	triangleCount = 0;
	triangleCapacity = capacity;
	triangles = triangles_;
}

/*
================
SimpleFeatureCollector::CollectVerts
================
*/
// FUNCTION: STBC 0x004b2a30
void SimpleFeatureCollector::CollectVerts( NiPoint3 *vertices_, NiPoint2 *textures_, NiPoint3 *normals_, NiColorA *colors_ ) {
	NiPoint3 *vertex = vertices;
	NiPoint2 *texture = textures;
	NiPoint3 *normal = normals;
	NiColorA *color = colors;
	unsigned int first = vertexCapacity < vertexCount ? vertexCapacity : vertexCount;
	unsigned int i = 0;
	for ( ; i < first; i++ ) {
		*vertices_ = *vertex;
		vertices_++;
		vertex++;
		if ( textures_ != NULL ) {
			*textures_ = *texture;
			textures_++;
			texture++;
		}
		if ( normals_ != NULL ) {
			*normals_ = *normal;
			normals_++;
			normal++;
		}
		if ( colors_ != NULL ) {
			*colors_ = *color;
			colors_++;
			color++;
		}
	}
	for ( unsigned int block = 0; i < vertexCount; block++ ) {
		if ( block >= vertexBlocks.GetSize() ) {
			return;
		}
		VertPool *vertexBlock = vertexBlocks.GetAt( block );
		vertex = vertexBlock->vertices;
		texture = vertexBlock->textures;
		normal = vertexBlock->normals;
		color = vertexBlock->colors;
		for ( unsigned int j = 0; i < vertexCount && j < VertPool::SIZE; i++, j++ ) {
			*vertices_ = *vertex;
			vertices_++;
			vertex++;
			if ( textures_ != NULL ) {
				*textures_ = *texture;
				textures_++;
				texture++;
			}
			if ( normals_ != NULL ) {
				*normals_ = *normal;
				normals_++;
				normal++;
			}
			if ( colors_ != NULL ) {
				*colors_ = *color;
				colors_++;
				color++;
			}
		}
	}
}

/*
================
SimpleFeatureCollector::CollectTris
================
*/
// FUNCTION: STBC 0x004b2c80
void SimpleFeatureCollector::CollectTris( unsigned short *triangles_ ) {
	unsigned short *triangle = triangles;
	unsigned int first = triangleCapacity < triangleCount ? triangleCapacity : triangleCount;
	unsigned int i;
	for ( i = 0; i < first; i++ ) {
		*triangles_++ = *triangle++;
		*triangles_++ = *triangle++;
		*triangles_++ = *triangle++;
	}
	for ( unsigned int block = 0; i < triangleCount; block++ ) {
		if ( block >= triangleBlocks.GetSize() ) {
			return;
		}
		triangle = *triangleBlocks.GetAt( block );
		for ( unsigned int j = 0; i < triangleCount && j < TriPool::SIZE; i++, j++ ) {
			*triangles_++ = *triangle++;
			*triangles_++ = *triangle++;
			*triangles_++ = *triangle++;
		}
	}
}

/*
================
FeatureCollector::FeatureCollector
================
*/
// FUNCTION: STBC 0x004b2d40
FeatureCollector::FeatureCollector( bool hasTextures_, bool hasNormals_, bool hasColors_ ) {
	hasNormals = hasNormals_;
	hasColors = hasColors_;
	triangleCount = 0;
	vertexCount = 0;
	vertexCapacity = 0;
	vertices = NULL;
	normals = NULL;
	textures = NULL;
	colors = NULL;
	triangleCapacity = 0;
	triangles = NULL;
	hasTextures = hasTextures_;
}

/*
================
FeatureCollector::~FeatureCollector
================
*/
// FUNCTION: STBC 0x004b2e20
FeatureCollector::~FeatureCollector() {
	unsigned int i;
	for ( i = 0; i < vertexBlocks.GetSize(); i++ ) {
		delete vertexBlocks.GetAt( i );
	}
	vertexBlocks.RemoveAll();
	for ( i = 0; i < triangleBlocks.GetSize(); i++ ) {
		delete triangleBlocks.GetAt( i );
	}
	triangleBlocks.RemoveAll();
}

/*
================
FeatureCollector::SetBaseVertBuffer
================
*/
// FUNCTION: STBC 0x004b2f00
void FeatureCollector::SetBaseVertBuffer( unsigned short capacity, NiPoint3 *vertices_, NiPoint3 *normals_, NiPoint2 *textures_,
											 NiColorA *colors_ ) {
	vertexCapacity = capacity;
	vertices = vertices_;
	// BUG: the normals take the vertex array; normals_ is never used
	normals = vertices_;
	textures = textures_;
	colors = colors_;
	vertexCount = capacity;
}

/*
================
FeatureCollector::SetBaseTriBuffer
================
*/
// FUNCTION: STBC 0x004b2f30
void FeatureCollector::SetBaseTriBuffer( unsigned short capacity, unsigned short *triangles_ ) {
	triangleCapacity = capacity;
	triangles = triangles_;
	triangleCount = capacity;
}

/*
================
FeatureCollector::SetVert
================
*/
// FUNCTION: STBC 0x004b2f50
// PARKED: register allocation in the pool arm: retail keeps the slot in EAX (shifted in place to the block number) and its remainder in EDX, the block in EAX after GetAt; this build keeps the block in EDI and the remainder in EAX
void FeatureCollector::SetVert( unsigned short index, const NiPoint3 *vertex, const NiPoint2 *texture, const NiPoint3 *normal,
									   const NiColorA *color ) {
	if ( index < vertexCapacity ) {
		vertices[index] = *vertex;
		if ( normal != NULL ) {
			normals[index] = *normal;
		}
		if ( texture != NULL ) {
			textures[index] = *texture;
		}
		if ( color != NULL ) {
			colors[index] = *color;
		}
	} else {
		unsigned int slot = index - vertexCapacity;
		VertPool *block = vertexBlocks.GetAt( slot / VertPool::SIZE );
		slot %= VertPool::SIZE;
		block->vertices[slot] = *vertex;
		if ( normal != NULL ) {
			block->normals[slot] = *normal;
		}
		if ( texture != NULL ) {
			block->textures[slot] = *texture;
		}
		if ( color != NULL ) {
			block->colors[slot] = *color;
		}
	}
}

/*
================
FeatureCollector::Purge
================
*/
// FUNCTION: STBC 0x004b3090
void FeatureCollector::Purge() {
	unsigned int i;
	for ( i = 0; i < vertexBlocks.GetSize(); i++ ) {
		delete vertexBlocks.GetAt( i );
	}
	vertexBlocks.RemoveAll();
	for ( i = 0; i < triangleBlocks.GetSize(); i++ ) {
		delete triangleBlocks.GetAt( i );
	}
	triangleBlocks.RemoveAll();
}

/*
================
FeatureCollector::PackVerts
================
*/
// FUNCTION: STBC 0x004b3140
void FeatureCollector::PackVerts( unsigned short *remap, NiPoint3 *vertices_, NiPoint2 *textures_, NiPoint3 *normals_,
										 NiColorA *colors_ ) {
	unsigned short i;
	for ( i = 0; i < vertexCapacity; i++ ) {
		if ( remap[i] != 0xFFFF ) {
			vertices_[remap[i]] = vertices[i];
			if ( normals_ != NULL ) {
				normals_[remap[i]] = normals[i];
			}
			if ( textures_ != NULL ) {
				textures_[remap[i]] = textures[i];
			}
			if ( colors_ != NULL ) {
				colors_[remap[i]] = colors[i];
			}
		}
	}
	for ( unsigned short b = 0; b < vertexBlocks.GetSize(); b++ ) {
		if ( i >= vertexCount ) {
			return;
		}
		VertPool *block = vertexBlocks.GetAt( b );
		for ( unsigned short k = 0; k < VertPool::SIZE; k++, i++ ) {
			if ( i >= vertexCount ) {
				break;
			}
			if ( remap[i] != 0xFFFF ) {
				vertices_[remap[i]] = block->vertices[k];
				if ( normals_ != NULL ) {
					normals_[remap[i]] = block->normals[k];
				}
				if ( textures_ != NULL ) {
					textures_[remap[i]] = block->textures[k];
				}
				if ( colors_ != NULL ) {
					colors_[remap[i]] = block->colors[k];
				}
			}
		}
	}
}

/*
================
FeatureCollector::PackTris
================
*/
// FUNCTION: STBC 0x004b3390
void FeatureCollector::PackTris( unsigned short *triangles_, unsigned short *remap ) {
	unsigned short first = triangleCapacity < triangleCount ? triangleCapacity : triangleCount;
	unsigned short t;
	for ( t = 0; t < first; t++ ) {
		unsigned short j = remap[t];
		if ( j != 0xFFFF ) {
			int index = j * 3;
			int source = t * 3;
			triangles_[index++] = triangles[source++];
			triangles_[index++] = triangles[source++];
			triangles_[index] = triangles[source];
		}
	}
	for ( unsigned short b = 0; b < triangleBlocks.GetSize(); b++ ) {
		unsigned short *triangle = *triangleBlocks.GetAt( b );
		for ( unsigned short k = 0; k < TriPool::SIZE; t++, k++ ) {
			if ( t >= triangleCount ) {
				break;
			}
			unsigned short j = remap[t];
			if ( j != 0xFFFF ) {
				int index = j * 3;
				// BUG: the block's cursor only moves past triangles that are
				// kept, so a skipped one shifts every later triangle of the block
				triangles_[index++] = *triangle++;
				triangles_[index++] = *triangle++;
				triangles_[index] = *triangle++;
			}
		}
	}
}
