/*
===============================================================================

	LODModel.h

	A ship's or station's model at several levels of detail: the scripts
	make one through LODModelManager::Create, add a level per model file
	(AddLOD), the glow textures (AddGlowPassTexture), and load the files
	(Load, LoadIncremental). The SWIG wrappers LODModel_* call the methods.

	0x78 bytes (LODModelManager::Create, 0x452880, allocates it and inlines
	the constructor): the users, a float and three ints of Create's
	arguments, the shared texture path, the glow textures' geometry names
	and image files (two NiTArray<char *>), their images (an
	NiTArray<NiPointer<NiImage>>) and the levels (an NiTArray of
	LODModelPart pointers). The destructor (0x451580) deletes the levels,
	the strings and the path.

===============================================================================
*/

#ifndef __LODMODEL_H__
#define __LODMODEL_H__

#include "NiPointer.h"
#include "NiTArray.h"

class NiAVObject;
class NiImage;
class NiLODNode;
class OBBForest;
class TGStream;
class Damage;

/*
================
LODModelPart

One level of detail: the model file, the voxel file made from its name
(the file name with "_vox" before the extension), the texture suffixes
and damage textures AddLOD gives, the shared texture path and five floats
and an int of AddLOD's arguments. 0x54 bytes (AddLOD allocates it). The
class name is invented, and so are the member names unless noted.
================
*/
class LODModelPart {
public:
							LODModelPart();
							LODModelPart( char *file_, int obbLeafSize_, float distance_, float surfaceDamageRes_, float voxelCellSize_,
										  float surfaceScorchLevel_, float surfaceDamageLevel_, char *glowSuffix_, char *specularFilter_,
										  char *specularSuffix_, char *damageTexture_, char *damageTextureGroup_,
										  char *damageMap_, char *damageMapGroup_, char *insideTexture_,
										  char *insideTextureGroup_, char *unknown30_ );
							~LODModelPart();

	// reads the model file (and the voxel file, when voxelCellSize is
	// positive) through the model manager, once
	void					Load();
	void					LoadIncremental();

	// the voxel file of the model file (a new heap string)
	char *					GetVoxelFileName();

	// Builds the level's model (a clone of the model file's, with its glow
	// passes, specular maps, a specular and a motion blur pass), its
	// collision model when obbLeafSize is positive and its visible damage,
	// making and saving the voxel file first when there is none.
	// LODModel::BuildModel calls it per level with the model's glow names
	// and images; the float is its last argument (name invented, after what
	// it does).
	void					BuildModel( NiPointer<NiAVObject> &model, NiPointer<OBBForest> &collisionModel,
										   Damage *&damage, float unknown, NiTArray<char *> &glowNames,
										   NiTArray< NiPointer<NiImage> > &glowImages );

	bool					UnSerialize( TGStream *stream );
	bool					Serialize( TGStream *stream );

	float					GetDistance( void ) { return distance; }	// (invented)

	char *					file;				// 0x00 the model file
	char *					voxelFile;			// 0x04
	char *					glowSuffix;			// 0x08 "_glow" in the scripts
	char *					specularFilter;		// 0x0C only textures whose file names have it get a specular map (EnableSpecularMaps' filter; name invented)
	char *					specularSuffix;		// 0x10 "_specular" in the scripts
	char *					damageTexture;		// 0x14 "data/Textures/Effects/Damage.tga" by default
	char *					damageTextureGroup;	// 0x18 the constructor's alternative to damageTexture, kept and saved but never read (name invented, after insideTextureGroup's place beside insideTexture)
	char *					unknown1C;			// 0x1C never set
	char *					damageMap;			// 0x20 "data/Damage1.tga" by default
	char *					damageMapGroup;		// 0x24 the alternative to damageMap, as damageTextureGroup is to damageTexture (name invented)
	char *					insideTexture;		// 0x28 the image file of the damage's inside texture (Damage::SetInsideTexture; name invented)
	char *					insideTextureGroup;	// 0x2C without insideTexture, the icon group the inside texture flips through; "DamageTextures" by default (name invented)
	char *					unknown30;			// 0x30 owned copy of AddLOD's last argument; only saved and loaded
	char *					textureSharePath;	// 0x34 the model's (not owned)
	float					surfaceDamageRes;	// 0x38 the damage's Damage::SetSurfaceDamageRes (name invented, after it)
	float					voxelCellSize;		// 0x3C the voxelizer's cell size (SetCellSize); positive: the level has a voxel file (name invented)
	float					surfaceScorchLevel;	// 0x40 the damage's Damage::SetSurfaceScorchLevel (name invented, after it)
	float					surfaceDamageLevel;	// 0x44 the damage's Damage::SetSurfaceDamageLevel (name invented, after it)
	float					distance;			// 0x48 the level's switch distance
	int						obbLeafSize;		// 0x4C the collision model's OBBForest leaf size; positive: the level has one (name invented)
	bool					loaded;				// 0x50
};

class LODModel {
public:
	// LODModelManager::Create's arguments (Create inlines it)
			LODModel( float modelScale_, int boxTestDepth_, int maxDropLODLevel_, int damageRefreshLevel_ ) :
				users( 0 ), modelScale( modelScale_ ), textureSharePath( NULL ), boxTestDepth( boxTestDepth_ ),
				damageRefreshLevel( damageRefreshLevel_ ), maxDropLODLevel( maxDropLODLevel_ ) {}
	// a model for UnSerialize to fill (LODModelManager::UnSerialize
	// inlines it)
			LODModel() : users( 0 ), modelScale( 1.0f ), textureSharePath( NULL ), boxTestDepth( 0 ), damageRefreshLevel( 0 ),
				maxDropLODLevel( 0 ) {}
	// The destructor is not inline; the model manager deletes models.
	~LODModel();

	// Takes a user off the model (name invented; 0x451EE0).
	void	Unrefer( void );
	// Adds a user (name invented; BuildModel calls it).
	void	Refer( void );
	// Forgets the users (name invented; no caller in retail).
	void	ClearUsers( void );

	// The model's settings and levels, for LODModelManager's saves; reading
	// loads the levels (names invented).
	bool	Serialize( TGStream *stream );
	bool	UnSerialize( TGStream *stream );

	int		users;						// 0x00 (invented name)

	void	SetTextureSharePath( char *path );
	void	AddGlowPassTexture( char *name, char *file );
	void	Load( void );
	void	LoadIncremental( void );

	// Builds the model's NiLODNode of its levels (past the dropped LOD
	// level) into model, sizes the collision models and the visible
	// damages to the levels, and gives the level whose damage is refreshed
	// with the shown one and the box test depth, which
	// DamageableObject::SetupModel keeps (0x1B0, 0x1B4). The last argument
	// is a float, 0 there (name invented, after what it does; the level
	// parts' BuildModel builds each level). The model is an NiLODNode pointer: its two
	// callers' unwinds destroy it with a NiPointer destructor of its own (0x596270),
	// not the NiAVObject pointer's (0x401EA0).
	void	BuildModel( NiPointer<NiLODNode> &model, NiTArray< NiPointer<OBBForest> > &collisionModels, NiTArray<Damage *> &damages, int &refreshLevel, int &testDepth, float );

	void	AddLOD( char *file, int obbLeafSize, float distance, float surfaceDamageRes, float voxelCellSize, float surfaceScorchLevel,
					float surfaceDamageLevel, char *glowSuffix, char *specularFilter, char *specularSuffix, char *damageTexture,
					char *damageTextureGroup, char *damageMap, char *damageMapGroup, char *insideTexture, char *insideTextureGroup,
					char *unknown30 );

	// The levels, the most detailed first (invented names).
	unsigned int			GetNumLevels( void ) { return parts.GetSize(); }
	LODModelPart *			GetLevel( unsigned int index ) { return parts.GetAt( index ); }

protected:
	float						modelScale;			// 0x04 Create's float (0.01 by default): the NiLODNode's scale, the switch distances divided by it (name invented)
	char *						textureSharePath;	// 0x08 a heap copy of the path other models' textures are shared from (invented name)
	NiTArray<char *>			glowNames;			// 0x0C AddGlowPassTexture's names, heap copies (invented name)
	NiTArray<char *>			glowFiles;			// 0x24 AddGlowPassTexture's image files, heap copies (invented name)
	NiTArray< NiPointer<NiImage> >	glowImages;		// 0x3C AddGlowPassTexture's images (invented name)
	int							boxTestDepth;		// 0x54 Create's first int (0 by default; 10000 for asteroids, the dry dock and the starbase): DamageableObject's boxTestDepth (name invented)
	int							damageRefreshLevel;	// 0x58 Create's third int (10000 by default): DamageableObject's damageRefreshLevel, at most the last level (name invented)
	int							maxDropLODLevel;	// 0x5C Create's second int: the most levels Load drops (invented name)
	NiTArray<LODModelPart *>	parts;				// 0x60 the levels (invented name)
};

#endif /* !__LODMODEL_H__ */
