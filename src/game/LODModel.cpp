/*
===============================================================================

	LODModel.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "LODModel.h"
#include "LODModelManager.h"
#include "Glow.h"
#include "DamageableObject.h"
#include "ImageManagerClass.h"
#include "TGModelManager.h"
#include "TGStream.h"
#include "TGNetwork.h"
#include "UtopiaModule.h"
#include "OBBForest.h"
#include "ModelHelpers.h"
#include "ModelMerge.h"
#include "SpecularPass.h"
#include "TGIconGroup.h"
#include "TGIconManager.h"
#include "VisibleDamage.h"
#include "Voxelizer.h"
#include "NiAVObject.h"
#include "NiAccumulator.h"
#include "NiBinaryVoxelData.h"
#include "NiBinaryVoxelExtraData.h"
#include "NiDynamicEffect.h"
#include "NiExtraData.h"
#include "NiFile.h"
#include "NiFlipController.h"
#include "NiLODNode.h"
#include "NiObject.h"
#include "NiMaterialProperty.h"
#include "NiMultiTextureProperty.h"
#include "NiTextureProperty.h"
#include "NiTriShape.h"
#include "NiVertexColorProperty.h"
#include "NiNode.h"
#include "NiObjectNET.h"
#include "NiProperty.h"
#include "NiStream.h"
#include "renderer/NiImage.h"
#include "renderer/NiRender.h"
#include "NiTimeController.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00454c60 _$E513
// FUNCTION: STBC 0x00454c80 _$E512

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0044f380 _$E32
// FUNCTION: STBC 0x0044f390 _$E29
// FUNCTION: STBC 0x0044f3a0 _$E31
// FUNCTION: STBC 0x0044f3b0 _$E30
// FUNCTION: STBC 0x0044f3c0 _$E38
// FUNCTION: STBC 0x0044f3d0 _$E35
// FUNCTION: STBC 0x0044f3e0 _$E37
// FUNCTION: STBC 0x0044f3f0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0044f340 _$E328
// FUNCTION: STBC 0x0044f350 _$E327
// FUNCTION: STBC 0x0044f360 _$E334
// FUNCTION: STBC 0x0044f370 _$E333
// FUNCTION: STBC 0x0044f400 _$E341
// FUNCTION: STBC 0x0044f410 _$E340
// FUNCTION: STBC 0x0044f420 _$E54
// FUNCTION: STBC 0x0044f430 _$E53
// FUNCTION: STBC 0x0044f440 _$E58
// FUNCTION: STBC 0x0044f450 _$E57
// FUNCTION: STBC 0x00450560 _$E62
// FUNCTION: STBC 0x00450570 _$E61
// FUNCTION: STBC 0x00451330 _$E66
// FUNCTION: STBC 0x00451340 _$E65
// FUNCTION: STBC 0x00451350 _$E70
// FUNCTION: STBC 0x00451360 _$E69
// FUNCTION: STBC 0x00451370 _$E74
// FUNCTION: STBC 0x00451380 _$E73
// FUNCTION: STBC 0x00451480 _$E96
// FUNCTION: STBC 0x00451490 _$E95
// FUNCTION: STBC 0x004536f0 _$E142
// FUNCTION: STBC 0x00453700 _$E141
// FUNCTION: STBC 0x00453710 _$E155
// FUNCTION: STBC 0x00453720 _$E154
// FUNCTION: STBC 0x00453730 _$E160
// FUNCTION: STBC 0x00453740 _$E159
// FUNCTION: STBC 0x00453750 _$E242
// FUNCTION: STBC 0x00453760 _$E241
// FUNCTION: STBC 0x00453770 _$E281
// FUNCTION: STBC 0x00453780 _$E280
// FUNCTION: STBC 0x00453790 _$E300
// FUNCTION: STBC 0x004537a0 _$E299
// FUNCTION: STBC 0x004537b0 _$E307
// FUNCTION: STBC 0x004537c0 _$E306
// FUNCTION: STBC 0x004537d0 _$E359
// FUNCTION: STBC 0x004537e0 _$E358
// FUNCTION: STBC 0x004537f0 _$E363
// FUNCTION: STBC 0x00453800 _$E362
// FUNCTION: STBC 0x00453810 _$E165
// FUNCTION: STBC 0x00453820 _$E164
// FUNCTION: STBC 0x00453830 _$E110
// FUNCTION: STBC 0x00453840 _$E109
// FUNCTION: STBC 0x00453890 _$E114
// FUNCTION: STBC 0x004538a0 _$E113
// FUNCTION: STBC 0x004538b0 _$E118
// FUNCTION: STBC 0x004538c0 _$E117
// FUNCTION: STBC 0x004538d0 _$E125
// FUNCTION: STBC 0x004538e0 _$E124
// FUNCTION: STBC 0x004538f0 _$E129
// FUNCTION: STBC 0x00453900 _$E128
// FUNCTION: STBC 0x00453910 _$E135
// FUNCTION: STBC 0x00453920 _$E134
// FUNCTION: STBC 0x00453930 _$E261
// FUNCTION: STBC 0x00453940 _$E260
// FUNCTION: STBC 0x00453950 _$E367
// FUNCTION: STBC 0x00453960 _$E366
// FUNCTION: STBC 0x00453970 _$E371
// FUNCTION: STBC 0x00453980 _$E370
// FUNCTION: STBC 0x00453990 _$E375
// FUNCTION: STBC 0x004539a0 _$E374
// FUNCTION: STBC 0x004539b0 _$E379
// FUNCTION: STBC 0x004539c0 _$E378
// FUNCTION: STBC 0x004539d0 _$E383
// FUNCTION: STBC 0x004539e0 _$E382
// FUNCTION: STBC 0x004539f0 _$E387
// FUNCTION: STBC 0x00453a00 _$E386
// FUNCTION: STBC 0x00453a10 _$E391
// FUNCTION: STBC 0x00453a20 _$E390
// FUNCTION: STBC 0x00453a30 _$E395
// FUNCTION: STBC 0x00453a40 _$E394
// FUNCTION: STBC 0x00453ac0 _$E399
// FUNCTION: STBC 0x00453ad0 _$E398
// FUNCTION: STBC 0x00453b50 _$E170
// FUNCTION: STBC 0x00453b60 _$E169
// FUNCTION: STBC 0x00453ba0 _$E403
// FUNCTION: STBC 0x00453bb0 _$E402
// FUNCTION: STBC 0x00453bc0 _$E175
// FUNCTION: STBC 0x00453bd0 _$E174
// FUNCTION: STBC 0x00453bf0 _$E407
// FUNCTION: STBC 0x00453c00 _$E406
// FUNCTION: STBC 0x00453c40 _$E411
// FUNCTION: STBC 0x00453c50 _$E410
// FUNCTION: STBC 0x00453c60 _$E345
// FUNCTION: STBC 0x00453c70 _$E344
// FUNCTION: STBC 0x00453c80 _$E415
// FUNCTION: STBC 0x00453c90 _$E414
// FUNCTION: STBC 0x00453ca0 _$E180
// FUNCTION: STBC 0x00453cb0 _$E179
// FUNCTION: STBC 0x00453cc0 _$E419
// FUNCTION: STBC 0x00453cd0 _$E418
// FUNCTION: STBC 0x00453ce0 _$E423
// FUNCTION: STBC 0x00453cf0 _$E422
// FUNCTION: STBC 0x00453d00 _$E349
// FUNCTION: STBC 0x00453d10 _$E348
// FUNCTION: STBC 0x00453d20 _$E186
// FUNCTION: STBC 0x00453d30 _$E185
// FUNCTION: STBC 0x00453d40 _$E191
// FUNCTION: STBC 0x00453d50 _$E190
// FUNCTION: STBC 0x00453d60 _$E201
// FUNCTION: STBC 0x00453d70 _$E200
// FUNCTION: STBC 0x00453e10 _$E427
// FUNCTION: STBC 0x00453e20 _$E426
// FUNCTION: STBC 0x00453e30 _$E206
// FUNCTION: STBC 0x00453e40 _$E205
// FUNCTION: STBC 0x00453e50 _$E431
// FUNCTION: STBC 0x00453e60 _$E430
// FUNCTION: STBC 0x00453e70 _$E435
// FUNCTION: STBC 0x00453e80 _$E434
// FUNCTION: STBC 0x00453e90 _$E211
// FUNCTION: STBC 0x00453ea0 _$E210
// FUNCTION: STBC 0x00453eb0 _$E439
// FUNCTION: STBC 0x00453ec0 _$E438
// FUNCTION: STBC 0x00453ed0 _$E196
// FUNCTION: STBC 0x00453ee0 _$E195
// FUNCTION: STBC 0x00453ef0 _$E443
// FUNCTION: STBC 0x00453f00 _$E442
// FUNCTION: STBC 0x00453f10 _$E447
// FUNCTION: STBC 0x00453f20 _$E446
// FUNCTION: STBC 0x00453f30 _$E216
// FUNCTION: STBC 0x00453f40 _$E215
// FUNCTION: STBC 0x00454060 _$E221
// FUNCTION: STBC 0x00454070 _$E220
// FUNCTION: STBC 0x004541b0 _$E451
// FUNCTION: STBC 0x004541c0 _$E450
// FUNCTION: STBC 0x004541d0 _$E455
// FUNCTION: STBC 0x004541e0 _$E454
// FUNCTION: STBC 0x00454280 _$E459
// FUNCTION: STBC 0x00454290 _$E458
// FUNCTION: STBC 0x004542a0 _$E463
// FUNCTION: STBC 0x004542b0 _$E462
// FUNCTION: STBC 0x004542c0 _$E467
// FUNCTION: STBC 0x004542d0 _$E466
// FUNCTION: STBC 0x00454470 _$E471
// FUNCTION: STBC 0x00454480 _$E470
// FUNCTION: STBC 0x00454550 _$E475
// FUNCTION: STBC 0x00454560 _$E474
// FUNCTION: STBC 0x00454570 _$E479
// FUNCTION: STBC 0x00454580 _$E478
// FUNCTION: STBC 0x00454590 _$E226
// FUNCTION: STBC 0x004545a0 _$E225
// FUNCTION: STBC 0x004545b0 _$E483
// FUNCTION: STBC 0x004545c0 _$E482
// FUNCTION: STBC 0x004545d0 _$E231
// FUNCTION: STBC 0x004545e0 _$E230
// FUNCTION: STBC 0x004545f0 _$E236
// FUNCTION: STBC 0x00454600 _$E235
// FUNCTION: STBC 0x00454fa0 _$E487
// FUNCTION: STBC 0x00454fb0 _$E486
// FUNCTION: STBC 0x00454fc0 _$E492
// FUNCTION: STBC 0x00454fd0 _$E491
// FUNCTION: STBC 0x00454fe0 _$E496
// FUNCTION: STBC 0x00454ff0 _$E495

// The one model manager.
// FUNCTION: STBC 0x0044f460 _$E501
// FUNCTION: STBC 0x0044f470 _$E498
// FUNCTION: STBC 0x0044f480 _$E500
// FUNCTION: STBC 0x0044f490 _$E499
// DATA: STBC 0x00980798
LODModelManager g_kLODModelManager;

// DATA: STBC 0x008e103c
bool LODModelManager::specularMapsEnabled = true;

// DATA: STBC 0x008e103d
bool LODModelManager::motionBlurEnabled = true;

// The image details' texture subdirectories and the default shared texture
// path (.rdata beside the unit's vtables, 0x88B6FC to 0x88B714; the names
// are invented).
static const char LOW_DETAIL_DIRECTORY[] = "/Low";
static const char MEDIUM_DETAIL_DIRECTORY[] = "/Medium";
static const char HIGH_DETAIL_DIRECTORY[] = "/High";
static const char SHARED_TEXTURE_PATH[] = "data/Models/SharedTextures";

/*
================
BuildTexturePath

The texture search path of a model file: the file's directory with the
image detail's subdirectory, then the shared texture path (the shared
models' textures by default) with the same subdirectory, separated by a
semicolon. A new heap string. The name is invented.
================
*/
// FUNCTION: STBC 0x0044f4a0
char *BuildTexturePath( char *file, char *sharePath ) {
	const char *detail;	// BUG: left unset for an image detail past HIGH_DETAIL
	switch ( g_kImageManager.GetImageDetail() ) {
		case ImageManagerClass::LOW_IMAGE_DETAIL:
			detail = LOW_DETAIL_DIRECTORY;
			break;
		case ImageManagerClass::MED_IMAGE_DETAIL:
			detail = MEDIUM_DETAIL_DIRECTORY;
			break;
		case ImageManagerClass::HIGH_IMAGE_DETAIL:
			detail = HIGH_DETAIL_DIRECTORY;
			break;
	}

	char *slash = strrchr( file, '/' );
	unsigned int length = strlen( file ) - strlen( slash ) + strlen( detail ) + 1;
	if ( sharePath == NULL ) {
		sharePath = (char *)SHARED_TEXTURE_PATH;
	}
	if ( sharePath != NULL ) {	// BUG: redundant: sharePath was given a default above
		length += strlen( sharePath ) + strlen( detail ) + 1;
	}
	char *path = new char[length];

	*slash = '\0';
	strcpy( path, file );
	*slash = '/';
	strcat( path, detail );
	if ( sharePath != NULL ) {	// BUG: redundant: as above
		strcat( path, ";" );
		strcat( path, sharePath );
		strcat( path, detail );
	}
	return path;
}

/*
================
BuildDetailFilePath

The path of a file under the image detail's subdirectory: in the directory
of the model file when asked, else in the given directory. A new heap
string. Nothing in the game calls it. The name is invented.
================
*/
// FUNCTION: STBC 0x0044f620
char *BuildDetailFilePath( char *directory, char *name, bool modelDirectory ) {
	const char *detail;	// BUG: left unset for an image detail past HIGH_DETAIL
	switch ( g_kImageManager.GetImageDetail() ) {
		case ImageManagerClass::LOW_IMAGE_DETAIL:
			detail = LOW_DETAIL_DIRECTORY;
			break;
		case ImageManagerClass::MED_IMAGE_DETAIL:
			detail = MEDIUM_DETAIL_DIRECTORY;
			break;
		case ImageManagerClass::HIGH_IMAGE_DETAIL:
			detail = HIGH_DETAIL_DIRECTORY;
			break;
	}

	if ( modelDirectory ) {
		char *slash = strrchr( directory, '/' );
		char *path = new char[strlen( directory ) - strlen( slash ) + strlen( detail ) + strlen( name ) + 2];
		*slash = '\0';
		strcpy( path, directory );
		*slash = '/';
		strcat( path, detail );
		strcat( path, "/" );
		strcat( path, name );
		return path;
	}
	char *path = new char[strlen( directory ) + strlen( detail ) + strlen( name ) + 2];
	strcpy( path, directory );
	strcat( path, detail );
	strcat( path, "/" );
	strcat( path, name );
	return path;
}

/*
================
LODModelPart::LODModelPart

Copies the strings; a missing damage texture, damage map or damage
texture directory takes its alternative, else the default.
================
*/
// FUNCTION: STBC 0x0044f800 ??0LODModelPart@@QAE@PADHMMMMM0000000000@Z
LODModelPart::LODModelPart( char *file_, int obbLeafSize_, float distance_, float surfaceDamageRes_, float voxelCellSize_,
							float surfaceScorchLevel_, float surfaceDamageLevel_, char *glowSuffix_, char *specularFilter_,
							char *specularSuffix_, char *damageTexture_, char *damageTextureGroup_, char *damageMap_,
							char *damageMapGroup_, char *insideTexture_, char *insideTextureGroup_, char *unknown30_ ) {
	loaded = false;
	surfaceDamageRes = surfaceDamageRes_;
	voxelCellSize = voxelCellSize_;
	surfaceScorchLevel = surfaceScorchLevel_;
	file = NULL;
	voxelFile = NULL;
	glowSuffix = NULL;
	specularFilter = NULL;
	specularSuffix = NULL;
	damageTexture = NULL;
	damageTextureGroup = NULL;
	damageMap = NULL;
	damageMapGroup = NULL;
	insideTexture = NULL;
	insideTextureGroup = NULL;
	unknown30 = NULL;
	textureSharePath = NULL;
	surfaceDamageLevel = surfaceDamageLevel_;
	distance = distance_;
	obbLeafSize = obbLeafSize_;

	if ( file_ == NULL ) {
		return;
	}

	file = new char[strlen( file_ ) + 1];
	strcpy( file, file_ );
	voxelFile = GetVoxelFileName();

	if ( glowSuffix_ != NULL ) {
		glowSuffix = new char[strlen( glowSuffix_ ) + 1];
		strcpy( glowSuffix, glowSuffix_ );
	}
	if ( specularFilter_ != NULL ) {
		specularFilter = new char[strlen( specularFilter_ ) + 1];
		strcpy( specularFilter, specularFilter_ );
	}
	if ( specularSuffix_ != NULL ) {
		specularSuffix = new char[strlen( specularSuffix_ ) + 1];
		strcpy( specularSuffix, specularSuffix_ );
	}

	if ( damageTexture_ != NULL ) {
		damageTexture = new char[strlen( damageTexture_ ) + 1];
		strcpy( damageTexture, damageTexture_ );
	} else if ( damageTextureGroup_ != NULL ) {
		damageTextureGroup = new char[strlen( damageTextureGroup_ ) + 1];
		strcpy( damageTextureGroup, damageTextureGroup_ );
	} else {
		damageTexture = new char[strlen( "data/Textures/Effects/Damage.tga" ) + 1];
		strcpy( damageTexture, "data/Textures/Effects/Damage.tga" );
	}

	if ( damageMap_ != NULL ) {
		damageMap = new char[strlen( damageMap_ ) + 1];
		strcpy( damageMap, damageMap_ );
	} else if ( damageMapGroup_ != NULL ) {
		damageMapGroup = new char[strlen( damageMapGroup_ ) + 1];
		strcpy( damageTexture, damageMapGroup_ );	// BUG: copies into damageTexture, not the new damageMapGroup
	} else {
		damageMap = new char[strlen( "data/Damage1.tga" ) + 1];
		strcpy( damageMap, "data/Damage1.tga" );
	}

	if ( insideTexture_ != NULL ) {
		insideTexture = new char[strlen( insideTexture_ ) + 1];
		strcpy( insideTexture, insideTexture_ );
	} else if ( insideTextureGroup_ != NULL ) {
		insideTextureGroup = new char[strlen( insideTextureGroup_ ) + 1];
		strcpy( insideTextureGroup, insideTextureGroup_ );
	} else {
		insideTextureGroup = new char[strlen( "DamageTextures" ) + 1];
		strcpy( insideTextureGroup, "DamageTextures" );
	}

	if ( unknown30_ != NULL ) {
		unknown30 = new char[strlen( unknown30_ ) + 1];
		strcpy( unknown30, unknown30_ );
	}
}

/*
================
LODModelPart::LODModelPart

An empty level, for UnSerialize to fill.
================
*/
// FUNCTION: STBC 0x0044fb70 ??0LODModelPart@@QAE@XZ
LODModelPart::LODModelPart() {
	loaded = false;
	textureSharePath = NULL;
	file = NULL;
	voxelFile = NULL;
	glowSuffix = NULL;
	specularFilter = NULL;
	specularSuffix = NULL;
	damageTexture = NULL;
	damageTextureGroup = NULL;
	damageMap = NULL;
	damageMapGroup = NULL;
	insideTexture = NULL;
	insideTextureGroup = NULL;
	unknown30 = NULL;
}

/*
================
LODModelPart::~LODModelPart

Gives the loaded files back to the model manager and frees the strings.
================
*/
// FUNCTION: STBC 0x0044fba0
LODModelPart::~LODModelPart() {
	if ( loaded ) {
		g_kModelManager.Unrefer( file );
		if ( voxelFile != NULL && g_kModelManager.IsModelLoaded( voxelFile ) ) {
			g_kModelManager.Unrefer( voxelFile );
		}
	}
	delete file;
	delete voxelFile;
	delete glowSuffix;
	delete specularFilter;
	delete specularSuffix;
	delete damageTextureGroup;
	delete damageMapGroup;
	delete damageTexture;
	delete damageTextureGroup;		// BUG: redundant: damageTextureGroup was deleted above
	delete damageMap;
	delete damageMapGroup;		// BUG: redundant: damageMapGroup was deleted above
	delete insideTexture;
	delete insideTextureGroup;
	delete unknown30;
}

/*
================
LODModelPart::Load
================
*/
// FUNCTION: STBC 0x0044fc60
void LODModelPart::Load() {
	if ( loaded ) {
		return;
	}
	loaded = true;

	char *texturePath = BuildTexturePath( file, textureSharePath );
	g_kModelManager.LoadModel( file, NULL, texturePath );
	delete texturePath;

	if ( voxelCellSize > 0.0f ) {
		NiFile voxels( voxelFile, NiFile::READ_ONLY, 0 );
		if ( voxels ) {
			g_kModelManager.LoadModel( voxelFile, NULL, NULL );
		}
	}
}

/*
================
LODModelPart::LoadIncremental

Load's queued form: the files go to the model manager's incremental load
queue, once.
================
*/
// FUNCTION: STBC 0x0044fd30
void LODModelPart::LoadIncremental() {
	if ( loaded ) {
		return;
	}
	loaded = true;

	char *texturePath = BuildTexturePath( file, textureSharePath );
	g_kModelManager.LoadModelIncremental( file, NULL, texturePath );
	delete texturePath;

	if ( voxelCellSize > 0.0f ) {
		NiFile voxels( voxelFile, NiFile::READ_ONLY, 0 );
		if ( voxels ) {
			g_kModelManager.LoadModelIncremental( voxelFile, NULL, NULL );
		}
	}
}

/*
================
LODModelPart::GetVoxelFileName
================
*/
// FUNCTION: STBC 0x0044fe00
char *LODModelPart::GetVoxelFileName() {
	char suffix[] = "_vox";
	char *name = new char[strlen( file ) + strlen( suffix ) + 1];
	strcpy( name, file );
	char *dot = strrchr( name, '.' );
	char *extension = new char[strlen( dot ) + 1];
	strcpy( extension, dot );
	*dot = '\0';
	strcat( name, suffix );
	strcat( name, extension );
	delete extension;
	return name;
}

/*
================
AddGlowPasses

Gives every triangle shape in the tree whose texture's image file name has
the suffix in it a GlowPass: no vertex colours, a black emissive material,
no texture and the image as the glow alpha map. The name is invented.
================
*/
// FUNCTION: STBC 0x0044ff10
void AddGlowPasses( NiAVObject *object, const char *suffix, NiImage *image ) {
	NiTriShape *shape = NiDynamicCast( NiTriShape, object );
	if ( shape != NULL ) {
		NiTextureProperty *texture = NiDynamicCast( NiTextureProperty, shape->GetProperty( NiTextureProperty::TEXTURE ) );
		if ( texture && texture->GetImage() && texture->GetImage()->GetURL()
			 && strstr( texture->GetImage()->GetURL(), suffix ) ) {
			GlowPass *pass = new GlowPass;
			pass->skipGlow = false;

			NiPointer<NiVertexColorProperty> vertexColor = new NiVertexColorProperty;
			vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
			vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
			pass->properties.AddHead( (NiVertexColorProperty *)vertexColor );

			NiPointer<NiMaterialProperty> material = new NiMaterialProperty;
			material->SetEmittance( NiColor::BLACK );
			pass->properties.AddHead( (NiMaterialProperty *)material );

			NiPointer<NiTextureProperty> noTexture = new NiTextureProperty;
			pass->properties.AddHead( (NiTextureProperty *)noTexture );

			NiPointer<NiMultiTextureProperty> multiTexture = new NiMultiTextureProperty;
			multiTexture->SetMap( NiMultiTextureProperty::GLOW_ALPHA_INDEX,
				new NiMultiTextureProperty::Map( image, 0, NiTextureModeProperty::WRAP_S_WRAP_T,
												 NiTextureModeProperty::FILTER_BILERP ) );
			pass->properties.AddHead( (NiMultiTextureProperty *)multiTexture );

			shape->PrependExtraData( pass );
		}
	} else {
		NiNode *node = NiDynamicCast( NiNode, object );
		if ( node != NULL ) {
			for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
				if ( node->GetAt( i ) != NULL ) {
					AddGlowPasses( node->GetAt( i ), suffix, image );
				}
			}
		}
	}
}

void EnableSpecularMaps( NiAVObject *object, const char *filter, const char *specularSuffix, const char *glowSuffix );

/*
================
LODModelPart::BuildModel

Builds the level: its collision model when obbLeafSize is positive (the model's
first child merged into one shape first, unless the model already has
OBB roots), its voxel data when voxelCellSize is positive (from the voxel file, or
voxelized from the model and saved to a new voxel file when there is
none), and its visible damage with the damage textures; then a clone of
the model with a specular and a motion blur pass. The float is not used.
================
*/
// FUNCTION: STBC 0x00450580
// DRAFT: calls and branches as retail but for the inline budget: retail calls NiObject::DecRefCount out of line once more than this build (eight against seven, with the single-statement bodies unbraced) in the merge block's smart pointer destructors (DetachChild's result, merged, child); child and merged share one slot in retail; ~NiPointer<NiAVObject> resolves to no address (retail takes LoadEpisodeAction's 0x401EA0)
void LODModelPart::BuildModel( NiPointer<NiAVObject> &model, NiPointer<OBBForest> &collisionModel, Damage *&damage,
								  float unknown, NiTArray<char *> &glowNames, NiTArray< NiPointer<NiImage> > &glowImages ) {
	model = NULL;
	collisionModel = NULL;
	damage = NULL;
	NiPointer<OBBForest> obbModel;

	bool hasCollision = obbLeafSize > 0;
	TGAnimNode *source = NULL;
	if ( hasCollision ) {
		source = g_kModelManager.GetModel( file );
		if ( !OBBForest::HasOBBRoots( source ) ) {
			{
				NiPointer<NiAVObject> child = source->GetAt( 0 );
				NiPointer<NiAVObject> merged = ModelMerge_Merge( child );
				source->DetachChild( child );
				source->AttachChild( merged, true );
			}
			EnableSpecularMaps( source, specularFilter, specularSuffix, glowSuffix );
			obbModel = new OBBForest( source, obbLeafSize );
			if ( glowSuffix != NULL && glowNames.GetSize() != 0 ) {
				for ( unsigned int i = 0; i < glowNames.GetSize(); i++ )
					AddGlowPasses( source, glowNames.GetAt( i ), glowImages.GetAt( i ) );
			}
		}
	}

	bool hasVoxels = voxelCellSize > 0.0f;
	if ( hasVoxels ) {
		if ( source == NULL )
			source = g_kModelManager.GetModel( file );
		NiBinaryVoxelExtraData *voxels = NULL;
		NiExtraData *extra = source->GetExtraData();
		if ( extra != NULL ) {
			while ( true ) {
				if ( NiIsExactKindOf( NiBinaryVoxelExtraData, extra ) ) {
					voxels = (NiBinaryVoxelExtraData *)extra;
					break;
				}
				extra = extra->GetNext();
				if ( extra == NULL )
					break;
			}
		}
		if ( voxels == NULL ) {
			NiFile voxelStream( voxelFile, NiFile::READ_ONLY, 0 );
			if ( voxelStream ) {
				// the voxel file's data, moved onto the model
				TGAnimNode *voxelModel = g_kModelManager.GetModel( voxelFile );
				extra = voxelModel->GetAt( 0 )->GetExtraData();
				if ( extra != NULL ) {
					while ( true ) {
						if ( NiIsExactKindOf( NiBinaryVoxelExtraData, extra ) ) {
							voxels = (NiBinaryVoxelExtraData *)extra;
							break;
						}
						extra = extra->GetNext();
						if ( extra == NULL )
							break;
					}
				}
				source->PrependExtraData( voxels );
			} else {
				// voxelized now, and saved for the next time
				if ( obbModel == NULL )
					obbModel = new OBBForest( source, obbLeafSize );
				BinaryVoxelizer *voxelizer = new BinaryVoxelizer;
				voxelizer->SetOBBForest( obbModel );
				voxelizer->SetModel( source );
				voxelizer->SetCellSize( voxelCellSize );
				voxelizer->SetFileName( file );
				float progress = 0.0f;
				while ( voxelizer->Build( progress ) ) {
				}

				NiBinaryVoxelExtraData *newVoxels = new NiBinaryVoxelExtraData;
				newVoxels->SetVoxelData( voxelizer->GetVoxelData() );
				NiPointer<NiBinaryVoxelExtraData> keep = newVoxels;
				{
					NiPointer<NiNode> root = new NiNode;
					root->SetName( "Scene Root" );
					root->PrependExtraData( newVoxels );
					NiStream stream;
					stream.InsertObject( root );
					voxelFile = GetVoxelFileName();
					stream.Save( voxelFile );
					root->RemoveExtraData( newVoxels );
				}
				source->PrependExtraData( newVoxels );
				delete voxelizer;
			}
		}
	}

	TGAnimNode *clone = g_kModelManager.CloneModel( file );
	if ( clone == NULL )
		return;
	model = clone;
	model->Update( 0.0f );
	if ( g_kLODModelManager.AreGlowMapsEnabled() && glowSuffix != NULL )
		EnableGlowAlphaMaps( clone, glowSuffix );
	if ( hasCollision )
		collisionModel = new OBBForest( clone, obbLeafSize );

	NiBinaryVoxelExtraData *cloneVoxels = NULL;
	if ( hasVoxels ) {
		NiExtraData *extra = clone->GetExtraData();
		if ( extra != NULL ) {
			while ( true ) {
				if ( NiIsExactKindOf( NiBinaryVoxelExtraData, extra ) ) {
					cloneVoxels = (NiBinaryVoxelExtraData *)extra;
					break;
				}
				extra = extra->GetNext();
				if ( extra == NULL )
					break;
			}
		}
	}

	if ( surfaceDamageRes <= 0.0f ) {
		damage = new Damage;
		damage->SetSurfaceDamageRes( surfaceDamageRes );
		damage->SetSurfaceScorchLevel( surfaceScorchLevel );
		damage->SetSurfaceDamageLevel( surfaceDamageLevel );
		damage->SetVolumeIsoLevel( surfaceScorchLevel * 0.75f );
	} else {
		damage = new Damage;
		damage->SetSurfaceDamageRes( surfaceDamageRes );
		damage->SetSurfaceScorchLevel( surfaceScorchLevel );
		damage->SetSurfaceDamageLevel( surfaceDamageLevel );
		damage->SetVolumeIsoLevel( surfaceScorchLevel * 0.75f );
		damage->SetSurfaceGenerateHoleGeometry( !DamageableObject::IsVolumeDamageGeometryEnabled() );
		if ( cloneVoxels != NULL )
			damage->SetVolumeClipper( cloneVoxels );
		if ( damageTexture != NULL ) {
			NiPointer<NiTextureProperty> texture = new NiTextureProperty;
			texture->SetImage( g_kImageManager.GetImage( damageTexture, true, true ) );
			damage->SetSurfaceDamageTexture( texture );
		}
		if ( damageMap != NULL ) {
			NiPointer<NiTextureProperty> texture = new NiTextureProperty;
			texture->SetImage( g_kImageManager.GetImage( damageMap, true, true ) );
			damage->SetSurfaceHoleTexture( texture );
		}
		if ( insideTexture != NULL ) {
			NiPointer<NiTextureProperty> texture = new NiTextureProperty;
			texture->SetImage( g_kImageManager.GetImage( insideTexture, true, true ) );
			damage->SetInsideTexture( texture );
		} else if ( insideTextureGroup != NULL ) {
			// the icon group's textures flipped through, five a second
			NiTextureProperty *texture = new NiTextureProperty;
			damage->SetInsideTexture( texture );
			NiFlipController *controller = new NiFlipController;
			TGIconGroup *group = g_kIconManager.GetIconGroup( insideTextureGroup );
			unsigned int count = group->GetTextures()->GetSize();
			for ( unsigned int i = 0; i < count; i++ )
				controller->AttachImage( group->GetIconTexture( i )->GetImage(), i );
			controller->SetAnimType( NiTimeController::APP_INIT );
			controller->SetSecsPerFrame( 0.2f );
			controller->SetCycleType( NiTimeController::LOOP );
			controller->SetTarget( texture );
			controller->SetStartTime( 0.0f );
			controller->Start( 0.0f );
			controller->SetBeginKeyTime( 0.0f );
			controller->SetEndKeyTime( controller->GetImageCount() * controller->GetSecondsPerFrame() );
		}
		damage->SetSurfaceOBBs( collisionModel );
		damage->SetSurfaceGeometry( NiDynamicCast( NiNode, clone->GetAt( 0 ) ) );
		collisionModel->callback = damage;
	}

	clone->AttachChild( new SpecularPass( clone->GetAt( 0 ), 1.0f, 4.0f ), false );
	clone->AttachChild( new MotionBlurPass( clone->GetAt( 0 ) ), false );
	model->UpdateProperties();
}

/*
================
LODModelPart::Serialize
================
*/
// FUNCTION: STBC 0x00451390
bool LODModelPart::Serialize( TGStream *stream ) {
	stream->WriteAllocatedString( file );
	stream->WriteAllocatedString( glowSuffix );
	stream->WriteAllocatedString( specularFilter );
	stream->WriteAllocatedString( specularSuffix );
	stream->WriteAllocatedString( damageTexture );
	stream->WriteAllocatedString( damageTextureGroup );
	stream->WriteAllocatedString( damageMap );
	stream->WriteAllocatedString( damageMapGroup );
	stream->WriteAllocatedString( insideTexture );
	stream->WriteAllocatedString( insideTextureGroup );
	stream->WriteAllocatedString( unknown30 );
	stream->WriteFloat( surfaceDamageRes );
	stream->WriteFloat( voxelCellSize );
	stream->WriteFloat( surfaceScorchLevel );
	stream->WriteFloat( surfaceDamageLevel );
	stream->WriteFloat( distance );
	stream->WriteLong( obbLeafSize );
	return true;
}

/*
================
LODModelPart::UnSerialize
================
*/
// FUNCTION: STBC 0x004514a0
bool LODModelPart::UnSerialize( TGStream *stream ) {
	file = stream->ReadAllocatedString( -1 );
	voxelFile = GetVoxelFileName();
	glowSuffix = stream->ReadAllocatedString( -1 );
	specularFilter = stream->ReadAllocatedString( -1 );
	specularSuffix = stream->ReadAllocatedString( -1 );
	damageTexture = stream->ReadAllocatedString( -1 );
	damageTextureGroup = stream->ReadAllocatedString( -1 );
	damageMap = stream->ReadAllocatedString( -1 );
	damageMapGroup = stream->ReadAllocatedString( -1 );
	insideTexture = stream->ReadAllocatedString( -1 );
	insideTextureGroup = stream->ReadAllocatedString( -1 );
	unknown30 = stream->ReadAllocatedString( -1 );
	surfaceDamageRes = stream->ReadFloat();
	voxelCellSize = stream->ReadFloat();
	surfaceScorchLevel = stream->ReadFloat();
	surfaceDamageLevel = stream->ReadFloat();
	distance = stream->ReadFloat();
	obbLeafSize = stream->ReadLong();
	return true;
}

/*
================
LODModel::~LODModel
================
*/
// FUNCTION: STBC 0x00451580
LODModel::~LODModel() {
	unsigned int i;
	for ( i = 0; i < parts.GetSize(); i++ ) {
		delete parts.GetAt( i );
	}
	for ( i = 0; i < glowNames.GetSize(); i++ ) {
		delete glowNames.GetAt( i );
	}
	for ( i = 0; i < glowFiles.GetSize(); i++ ) {
		delete glowFiles.GetAt( i );
	}
	if ( textureSharePath != NULL ) {
		delete textureSharePath;
	}
}

/*
================
LODModel::SetTextureSharePath

Keeps a copy of the path, and gives it to every level of the model.
================
*/
// FUNCTION: STBC 0x004516a0
void LODModel::SetTextureSharePath( char *path ) {
	delete textureSharePath;
	if ( path != NULL ) {
		textureSharePath = new char[strlen( path ) + 1];
		strcpy( textureSharePath, path );
	} else {
		textureSharePath = NULL;
	}
	for ( unsigned int i = 0; i < parts.GetSize(); i++ ) {
		parts.GetAt( i )->textureSharePath = textureSharePath;
	}
}

/*
================
LODModel::AddLOD
================
*/
// FUNCTION: STBC 0x00451720
void LODModel::AddLOD( char *file, int obbLeafSize, float distance, float surfaceDamageRes, float voxelCellSize, float surfaceScorchLevel,
					   float surfaceDamageLevel, char *glowSuffix, char *specularFilter, char *specularSuffix, char *damageTexture,
					   char *damageTextureGroup, char *damageMap, char *damageMapGroup, char *insideTexture, char *insideTextureGroup,
					   char *unknown30 ) {
	LODModelPart *part = new LODModelPart( file, obbLeafSize, distance, surfaceDamageRes, voxelCellSize, surfaceScorchLevel, surfaceDamageLevel,
										   glowSuffix, specularFilter, specularSuffix, damageTexture, damageTextureGroup, damageMap,
										   damageMapGroup, insideTexture, insideTextureGroup, unknown30 );
	part->textureSharePath = textureSharePath;
	parts.Add( part );
}

/*
================
LODModel::Load

Loads the levels the dropped LOD level leaves, at least the last one.
================
*/
// FUNCTION: STBC 0x004518a0
void LODModel::Load( void ) {
	int level = g_kLODModelManager.GetDropLODLevel();
	if ( level > maxDropLODLevel ) {
		level = maxDropLODLevel;
	}
	int count = parts.GetSize();
	if ( level >= count ) {
		level = count - 1;
	}
	for ( int i = level; i < count; i++ ) {
		parts.GetAt( i )->Load();
	}
}

/*
================
LODModel::LoadIncremental

Load's queued form, for the same levels.
================
*/
// FUNCTION: STBC 0x004518e0
void LODModel::LoadIncremental( void ) {
	int level = g_kLODModelManager.GetDropLODLevel();
	if ( level > maxDropLODLevel ) {
		level = maxDropLODLevel;
	}
	int count = parts.GetSize();
	if ( level >= count ) {
		level = count - 1;
	}
	for ( int i = level; i < count; i++ ) {
		parts.GetAt( i )->LoadIncremental();
	}
}

/*
================
LODModel::AddGlowPassTexture

Files the image under the geometry's name, when the image loads.
================
*/
// FUNCTION: STBC 0x00451920
void LODModel::AddGlowPassTexture( char *name, char *file ) {
	NiPointer<NiImage> image = g_kImageManager.GetImage( file, true, true );
	if ( image != NULL ) {
		char *nameCopy = new char[strlen( name ) + 1];
		strcpy( nameCopy, name );
		glowNames.Add( nameCopy );
		char *fileCopy = new char[strlen( file ) + 1];
		strcpy( fileCopy, file );
		glowFiles.Add( fileCopy );
		glowImages.Add( image );
	}
}

/*
================
LODModel::BuildModel

Builds an NiLODNode of the levels, skipping the manager's dropped levels
(at most maxDropLODLevel, and never every level), each level's model
under it with its collision model and visible damage appended to the
arrays, sized to the levels first. The switch distances are the levels'
distances over the model's scale. refreshLevel receives damageRefreshLevel or the
last level, testDepth boxTestDepth.
================
*/
// FUNCTION: STBC 0x00451ac0
// DRAFT: inline budget: the level model's release in the level loop expands DecRefCount (share 71) where retail calls it (needs under 68); retail also keeps parts.GetSize() in a local from the level loop on (its bound, the range loop's count, the last range's level), which this source doesn't yet: written so, both releases and SetSize's nested sites move (own cost falls 7); retail's NiPointer<OBBForest> destructor call goes to 0x436D40 (an identity-TODO copy); the loader 0x450580 is a claim
void LODModel::BuildModel( NiPointer<NiLODNode> &model, NiTArray< NiPointer<OBBForest> > &collisionModels,
							  NiTArray<Damage *> &damages, int &refreshLevel, int &testDepth, float unknown ) {
	Refer();
	if ( parts.GetSize() == 0 ) {
		return;
	}

	NiLODNode *lod = new NiLODNode;
	model = lod;

	int drop = g_kLODModelManager.GetDropLODLevel();
	if ( drop >= (int)parts.GetSize() ) {
		drop = parts.GetSize() - 1;
	}
	if ( drop > maxDropLODLevel ) {
		drop = maxDropLODLevel;
	}
	collisionModels.SetSize( parts.GetSize() - drop );
	damages.SetSize( parts.GetSize() - drop );

	for ( int i = drop; i < (int)parts.GetSize(); i++ ) {
		NiPointer<NiAVObject> levelModel;
		NiPointer<OBBForest> collisionModel;
		Damage *damage;
		parts.GetAt( i )->BuildModel( levelModel, collisionModel, damage, unknown, glowNames, glowImages );
		if ( g_kUtopiaModule.GetNetwork() != NULL ) {
			g_kUtopiaModule.GetNetwork()->Update();
		}
		lod->AttachChild( levelModel, false );
		collisionModels.Add( collisionModel );
		damages.Add( damage );
	}

	// BUG: the ranges are read from the first levels, not from the levels
	// kept past the dropped ones
	unsigned int level = 0;
	float nearDistance = 0.0f;
	for ( ; (int)level < (int)GetNumLevels() - 1 - drop; level++ ) {
		float scale = 1.0f / modelScale;
		float farDistance = GetLevel( level )->distance;
		lod->SetRange( scale * nearDistance, scale * farDistance, level );
		nearDistance = farDistance;
	}
	float scale = 1.0f / modelScale;
	lod->SetRange( scale * nearDistance, GetLevel( GetNumLevels() - 1 )->distance * scale, level );

	float nodeScale = modelScale;
	if ( nodeScale <= 0.0f ) {
		nodeScale = -nodeScale;
	}
	lod->SetScale( nodeScale );
	lod->Update( 0.0f );
	lod->UpdateProperties();
	lod->UpdateEffects();

	int levels = GetNumLevels() - drop;
	if ( damageRefreshLevel < levels ) {
		refreshLevel = damageRefreshLevel;
	} else {
		refreshLevel = levels - 1;
	}
	testDepth = boxTestDepth;
}

/*
================
LODModel::Unrefer

Takes a user off the model.
================
*/
// FUNCTION: STBC 0x00451ee0
void LODModel::Unrefer( void ) {
	users--;
}

/*
================
LODModel::ClearUsers
================
*/
// FUNCTION: STBC 0x00451ef0
void LODModel::ClearUsers( void ) {
	users = 0;
}

/*
================
LODModel::Refer
================
*/
// FUNCTION: STBC 0x00451f00
void LODModel::Refer( void ) {
	users++;
}

/*
================
LODModel::Serialize
================
*/
// FUNCTION: STBC 0x00451f10
bool LODModel::Serialize( TGStream *stream ) {
	stream->WriteFloat( modelScale );
	stream->WriteInt( boxTestDepth );
	stream->WriteLong( damageRefreshLevel );
	stream->WriteLong( maxDropLODLevel );
	stream->WriteAllocatedString( textureSharePath );
	stream->WriteLong( parts.GetSize() );
	for ( unsigned int i = 0; i < parts.GetSize(); i++ ) {
		parts.GetAt( i )->Serialize( stream );
	}
	return true;
}

/*
================
LODModel::UnSerialize

Reads the settings and the levels, then loads the levels.
================
*/
// FUNCTION: STBC 0x00451f80
bool LODModel::UnSerialize( TGStream *stream ) {
	modelScale = stream->ReadFloat();
	boxTestDepth = stream->ReadInt();
	damageRefreshLevel = stream->ReadLong();
	maxDropLODLevel = stream->ReadLong();
	textureSharePath = stream->ReadAllocatedString( -1 );
	int count = stream->ReadLong();
	if ( count > 0 ) {
		parts.SetSize( count );
		for ( int i = 0; i < count; i++ ) {
			LODModelPart *part = new LODModelPart;
			part->UnSerialize( stream );
			part->textureSharePath = textureSharePath;
			parts.SetAt( i, part );
		}
	}
	Load();
	return true;
}

/*
================
LODModelManager::LODModelManager
================
*/
// FUNCTION: STBC 0x004520e0
LODModelManager::LODModelManager() {
	glowMapsEnabled = true;
	dropLODLevel = 0;
}

/*
================
LODModelManager::~LODModelManager
================
*/
// FUNCTION: STBC 0x004521a0
LODModelManager::~LODModelManager() {
	ForgetAll();
}

/*
================
LODModelManager::Purge

Deletes the loaded models nothing uses, then the model manager's.
================
*/
// FUNCTION: STBC 0x00452320 ?Purge@LODModelManager@@QAEXXZ
void LODModelManager::Purge( void ) {
	NiTMapIterator pos = unusedModels.GetFirstPos();
	while ( pos ) {
		const char *name;
		LODModel *model;
		unusedModels.GetNext( pos, name, model );
		delete model;
	}
	unusedModels.RemoveAll();
	g_kModelManager.Purge();
}

/*
================
LODModelManager::ForgetAll

Deletes every model, the used ones too.
================
*/
// FUNCTION: STBC 0x00452400 ?ForgetAll@LODModelManager@@QAEXXZ
void LODModelManager::ForgetAll( void ) {
	NiTMapIterator pos = models.GetFirstPos();
	while ( pos ) {
		const char *name;
		LODModel *model;
		models.GetNext( pos, name, model );
		delete model;
	}
	models.RemoveAll();
	Purge();
}

/*
================
LODModelManager::Unrefer

Takes a user off the model; one nothing uses any more moves to the unused
models, where Purge deletes it.
================
*/
// FUNCTION: STBC 0x004524e0 ?Unrefer@LODModelManager@@QAEXPAD@Z
void LODModelManager::Unrefer( char *name ) {
	LODModel *model;
	if ( models.GetAt( name, model ) ) {
		model->Unrefer();
		if ( model->users < 1 ) {
			unusedModels.SetAt( name, model );
			models.RemoveAt( name );
		}
	}
}

/*
================
LODModelManager::Contains
================
*/
// FUNCTION: STBC 0x00452650 ?Contains@LODModelManager@@QAE_NPAD@Z
bool LODModelManager::Contains( char *name ) {
	LODModel *model;
	if ( models.GetAt( name, model ) ) {
		return true;
	}
	if ( unusedModels.GetAt( name, model ) ) {
		return true;
	}
	return false;
}

/*
================
LODModelManager::GetModel
================
*/
// FUNCTION: STBC 0x004526d0
LODModel *LODModelManager::GetModel( char *name ) {
	LODModel *model = NULL;
	if ( !models.GetAt( name, model ) && unusedModels.GetAt( name, model ) ) {
		models.SetAt( name, model );
		unusedModels.RemoveAt( name );
	}
	return model;
}

/*
================
LODModelManager::Create
================
*/
// FUNCTION: STBC 0x00452880
LODModel *LODModelManager::Create( char *name, int boxTestDepth, int maxDropLODLevel, int damageRefreshLevel, float modelScale,
								   char *unused ) {
	LODModel *model = new LODModel( modelScale, boxTestDepth, maxDropLODLevel, damageRefreshLevel );
	models.SetAt( name, model );
	return model;
}


/*
================
LODModelManager::AreGlowMapsEnabled
================
*/
// FUNCTION: STBC 0x00452a40
bool LODModelManager::AreGlowMapsEnabled( void ) {
	return glowMapsEnabled;
}

/*
================
LODModelManager::SetGlowMapsEnabled
================
*/
// FUNCTION: STBC 0x00452a50
void LODModelManager::SetGlowMapsEnabled( bool enabled ) {
	if ( glowMapsEnabled != enabled ) {
		glowMapsEnabled = enabled;
		UpdateGlowMaps( enabled );
	}
}

/*
================
LODModelManager::AreSpecularMapsEnabled
================
*/
// FUNCTION: STBC 0x00452a70
bool LODModelManager::AreSpecularMapsEnabled( void ) {
	return specularMapsEnabled;
}

/*
================
LODModelManager::SetSpecularMapsEnabled
================
*/
// FUNCTION: STBC 0x00452a80
void LODModelManager::SetSpecularMapsEnabled( bool enabled ) {
	specularMapsEnabled = enabled;
}

/*
================
LODModelManager::IsMotionBlurEnabled
================
*/
// FUNCTION: STBC 0x00452a90
bool LODModelManager::IsMotionBlurEnabled( void ) {
	return motionBlurEnabled;
}

/*
================
LODModelManager::SetMotionBlurEnabled
================
*/
// FUNCTION: STBC 0x00452aa0
void LODModelManager::SetMotionBlurEnabled( bool enabled ) {
	motionBlurEnabled = enabled;
}

/*
================
LODModelManager::SetDropLODLevel
================
*/
// FUNCTION: STBC 0x00452ab0
void LODModelManager::SetDropLODLevel( int level ) {
	dropLODLevel = level;
}

/*
================
LODModelManager::GetDropLODLevel
================
*/
// FUNCTION: STBC 0x00452ac0
int LODModelManager::GetDropLODLevel( void ) {
	return dropLODLevel;
}

/*
================
LODModelManager::UpdateGlowMaps

Turns the glow alpha maps of every damageable object on or off.
================
*/
// FUNCTION: STBC 0x00452ad0
void LODModelManager::UpdateGlowMaps( bool enabled ) {
	NiTMap<long, TGObject *> *objects = TGObject::objectTable;
	NiTMapIterator pos = objects->GetFirstPos();
	while ( pos ) {
		long id;
		TGObject *object;
		objects->GetNext( pos, id, object );
		if ( object != NULL && object->IsTypeOf( CT_DAMAGEABLE_OBJECT ) ) {
			if ( enabled ) {
				( (DamageableObject *)object )->EnableGlowAlphaMaps();
			} else {
				( (DamageableObject *)object )->DisableGlowAlphaMaps();
			}
		}
	}
}

/*
================
LODModelManager::Serialize
================
*/
// FUNCTION: STBC 0x00452b70
bool LODModelManager::Serialize( TGStream *stream ) {
	const char *name;
	LODModel *model;

	NiTMapIterator pos = models.GetFirstPos();
	while ( pos != NULL ) {
		stream->WriteBool( true );
		models.GetNext( pos, name, model );
		stream->WriteAllocatedString( (char *)name );
		model->Serialize( stream );
	}
	stream->WriteBool( false );

	pos = unusedModels.GetFirstPos();
	while ( pos != NULL ) {
		stream->WriteBool( true );
		unusedModels.GetNext( pos, name, model );
		stream->WriteAllocatedString( (char *)name );
		model->Serialize( stream );
	}
	stream->WriteBool( false );
	return true;
}

/*
================
LODModelManager::UnSerialize
================
*/
// FUNCTION: STBC 0x00452cb0
bool LODModelManager::UnSerialize( TGStream *stream ) {
	while ( stream->ReadBool() == true ) {
		char *name = stream->ReadAllocatedString( -1 );
		LODModel *model = new LODModel;
		model->UnSerialize( stream );
		models.SetAt( name, model );
	}
	while ( stream->ReadBool() == true ) {
		char *name = stream->ReadAllocatedString( -1 );
		LODModel *model = new LODModel;
		model->UnSerialize( stream );
		unusedModels.SetAt( name, model );
	}
	return true;
}

/*
================
EnableSpecularMaps

Gives every textured object in the tree whose image file name has the
filter in it (every one for NULL) a gloss (specular) map, in a multi-texture
property it gets when it has none. The map's image is the texture's file
with the specular suffix before the extension; failing that, the file with
the glow suffix replaced by the specular suffix; failing both, the texture's
own image. LODModelPart::BuildModel passes its specularFilter, specular and
glow suffixes. The name is invented, after DisableSpecularMaps.
================
*/
// FUNCTION: STBC 0x00452f50
void EnableSpecularMaps( NiAVObject *object, const char *filter, const char *specularSuffix, const char *glowSuffix ) {
	if ( object == NULL ) {
		return;
	}

	NiTextureProperty *texture = (NiTextureProperty *)(NiProperty *)object->GetProperty( NiTextureProperty::TEXTURE );
	if ( texture != NULL && texture->GetImage() != NULL && texture->GetImage()->GetURL() != NULL
		 && ( filter == NULL || strstr( texture->GetImage()->GetURL(), filter ) != NULL ) ) {
		NiMultiTextureProperty *multiTexture = NiDynamicCast( NiMultiTextureProperty, object->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
		if ( multiTexture == NULL ) {
			multiTexture = new NiMultiTextureProperty;
			object->AttachProperty( multiTexture );
		}

		NiPointer<NiImage> image;
		if ( g_kLODModelManager.AreSpecularMapsEnabled() && specularSuffix != NULL ) {
			char extension[16];
			char name[MAX_PATH];
			strcpy( name, texture->GetImage()->GetURL() );
			char *dot = strrchr( name, '.' );
			if ( dot != NULL ) {
				strcpy( extension, dot );
				*dot = '\0';
			}
			strcat( name, specularSuffix );
			if ( dot != NULL ) {
				strcat( name, extension );
			}
			image = g_kImageManager.GetImage( name, true, true );

			if ( image == NULL && glowSuffix != NULL ) {
				strcpy( name, texture->GetImage()->GetURL() );
				char *glow = strstr( name, glowSuffix );
				if ( glow != NULL ) {
					dot = strrchr( name, '.' );
					if ( dot != NULL ) {
						strcpy( extension, dot );
					}
					*glow = '\0';
					strcat( name, specularSuffix );
					if ( dot != NULL ) {
						strcat( name, extension );
					}
				}
				image = g_kImageManager.GetImage( name, true, true );
			}
		}
		if ( image == NULL ) {
			image = texture->GetImage();
		}

		multiTexture->SetMap( NiMultiTextureProperty::GLOSS_INDEX,
			new NiMultiTextureProperty::Map( image, 1, NiTextureModeProperty::WRAP_S_WRAP_T, NiTextureModeProperty::FILTER_BILERP ) );
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			EnableSpecularMaps( node->GetAt( i ), filter, specularSuffix, glowSuffix );
		}
	}
}

/*
================
DisableSpecularMaps

Drops the gloss (specular) map of every multi-texture property in the tree;
the counterpart of the specular map set-up (0x452F50). Nothing calls it. The
name is invented.
================
*/
// FUNCTION: STBC 0x00453530
void DisableSpecularMaps( NiAVObject *object ) {
	if ( object == NULL ) {
		return;
	}

	NiMultiTextureProperty *property = NiDynamicCast( NiMultiTextureProperty, object->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
	if ( property != NULL ) {
		property->RemoveMap( NiMultiTextureProperty::GLOSS_INDEX );
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			DisableSpecularMaps( node->GetAt( i ) );
		}
	}
}
