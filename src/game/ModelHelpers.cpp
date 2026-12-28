/*
===============================================================================

	ModelHelpers.cpp

	Game functions on NetImmerse model trees: finding a node's controllers
	and copying the data of a cloned model. The unit these belong to is not
	known (the code lies at 0x45C200 to 0x45D1C6, after TGPoint3::Cross);
	the file name is invented.

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGModelUtils.h"
#include "NiMain.h"
#include "TGAnimBlender.h"
#include "NiKeyframeController.h"
#include "NiVisController.h"
#include "ModelHelpers.h"
#include "NiGeometry.h"
#include "NiGeometryData.h"
#include "NiMultiTextureProperty.h"
#include "NiNode.h"
#include "NiTextureProperty.h"
#include "NiTriShape.h"
#include "NiTriShapeData.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0045d920 _$E32
// FUNCTION: STBC 0x0045d930 _$E29
// FUNCTION: STBC 0x0045d940 _$E31
// FUNCTION: STBC 0x0045d950 _$E30
// FUNCTION: STBC 0x0045d960 _$E38
// FUNCTION: STBC 0x0045d970 _$E35
// FUNCTION: STBC 0x0045d980 _$E37
// FUNCTION: STBC 0x0045d990 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0045d9e0 _$E68
// FUNCTION: STBC 0x0045d9f0 _$E67
// FUNCTION: STBC 0x0045da00 _$E72
// FUNCTION: STBC 0x0045da10 _$E71
// FUNCTION: STBC 0x0045da20 _$E76
// FUNCTION: STBC 0x0045da30 _$E75
// FUNCTION: STBC 0x0045da40 _$E80
// FUNCTION: STBC 0x0045da50 _$E79
// FUNCTION: STBC 0x0045da60 _$E84
// FUNCTION: STBC 0x0045da70 _$E83
// FUNCTION: STBC 0x0045da80 _$E106
// FUNCTION: STBC 0x0045da90 _$E105
// FUNCTION: STBC 0x0045dad0 _$E110
// FUNCTION: STBC 0x0045dae0 _$E109
// FUNCTION: STBC 0x0045daf0 _$E117
// FUNCTION: STBC 0x0045db00 _$E116
// FUNCTION: STBC 0x0045db10 _$E130
// FUNCTION: STBC 0x0045db20 _$E129
// FUNCTION: STBC 0x0045db30 _$E135
// FUNCTION: STBC 0x0045db40 _$E134
// FUNCTION: STBC 0x0045db50 _$E142
// FUNCTION: STBC 0x0045db60 _$E141
// FUNCTION: STBC 0x0045db70 _$E146
// FUNCTION: STBC 0x0045db80 _$E145
// FUNCTION: STBC 0x0045db90 _$E150
// FUNCTION: STBC 0x0045dba0 _$E149
// FUNCTION: STBC 0x0045dbb0 _$E157
// FUNCTION: STBC 0x0045dbc0 _$E156
// FUNCTION: STBC 0x0045dbd0 _$E167
// FUNCTION: STBC 0x0045dbe0 _$E166
// FUNCTION: STBC 0x0045dbf0 _$E171
// FUNCTION: STBC 0x0045dc00 _$E170
// FUNCTION: STBC 0x0045dc10 _$E176
// FUNCTION: STBC 0x0045dc20 _$E175
// FUNCTION: STBC 0x0045dc30 _$E188
// FUNCTION: STBC 0x0045dc40 _$E187
// FUNCTION: STBC 0x0045dc50 _$E192
// FUNCTION: STBC 0x0045dc60 _$E191
// FUNCTION: STBC 0x0045dc70 _$E196
// FUNCTION: STBC 0x0045dc80 _$E195
// FUNCTION: STBC 0x0045dc90 _$E203
// FUNCTION: STBC 0x0045dca0 _$E202
// FUNCTION: STBC 0x0045dcb0 _$E207
// FUNCTION: STBC 0x0045dcc0 _$E206
// FUNCTION: STBC 0x0045dcd0 _$E213
// FUNCTION: STBC 0x0045dce0 _$E212
// FUNCTION: STBC 0x0045dcf0 _$E217
// FUNCTION: STBC 0x0045dd00 _$E216
// FUNCTION: STBC 0x0045dd10 _$E221
// FUNCTION: STBC 0x0045dd20 _$E220
// FUNCTION: STBC 0x0045dd30 _$E225
// FUNCTION: STBC 0x0045dd40 _$E224
// FUNCTION: STBC 0x0045dd50 _$E229
// FUNCTION: STBC 0x0045dd60 _$E228
// FUNCTION: STBC 0x0045dd70 _$E233
// FUNCTION: STBC 0x0045dd80 _$E232
// FUNCTION: STBC 0x0045dd90 _$E237
// FUNCTION: STBC 0x0045dda0 _$E236
// FUNCTION: STBC 0x0045ddb0 _$E241
// FUNCTION: STBC 0x0045ddc0 _$E240
// FUNCTION: STBC 0x0045ddd0 _$E245
// FUNCTION: STBC 0x0045dde0 _$E244
// FUNCTION: STBC 0x0045ddf0 _$E249
// FUNCTION: STBC 0x0045de00 _$E248
// FUNCTION: STBC 0x0045de10 _$E253
// FUNCTION: STBC 0x0045de20 _$E252
// FUNCTION: STBC 0x0045de30 _$E258
// FUNCTION: STBC 0x0045de40 _$E257
// FUNCTION: STBC 0x0045de50 _$E262
// FUNCTION: STBC 0x0045de60 _$E261
// FUNCTION: STBC 0x0045de70 _$E267
// FUNCTION: STBC 0x0045de80 _$E266
// FUNCTION: STBC 0x0045de90 _$E271
// FUNCTION: STBC 0x0045dea0 _$E270
// FUNCTION: STBC 0x0045deb0 _$E275
// FUNCTION: STBC 0x0045dec0 _$E274
// FUNCTION: STBC 0x0045ded0 _$E279
// FUNCTION: STBC 0x0045dee0 _$E278
// FUNCTION: STBC 0x0045def0 _$E283
// FUNCTION: STBC 0x0045df00 _$E282
// FUNCTION: STBC 0x0045df10 _$E288
// FUNCTION: STBC 0x0045df20 _$E287
// FUNCTION: STBC 0x0045df30 _$E292
// FUNCTION: STBC 0x0045df40 _$E291
// FUNCTION: STBC 0x0045df50 _$E296
// FUNCTION: STBC 0x0045df60 _$E295
// FUNCTION: STBC 0x0045df70 _$E300
// FUNCTION: STBC 0x0045df80 _$E299
// FUNCTION: STBC 0x0045df90 _$E306
// FUNCTION: STBC 0x0045dfa0 _$E305
// FUNCTION: STBC 0x0045dfb0 _$E311
// FUNCTION: STBC 0x0045dfc0 _$E310
// FUNCTION: STBC 0x0045dfd0 _$E316
// FUNCTION: STBC 0x0045dfe0 _$E315
// FUNCTION: STBC 0x0045e080 _$E320
// FUNCTION: STBC 0x0045e090 _$E319
// FUNCTION: STBC 0x0045e0a0 _$E325
// FUNCTION: STBC 0x0045e0b0 _$E324
// FUNCTION: STBC 0x0045e0c0 _$E329
// FUNCTION: STBC 0x0045e0d0 _$E328
// FUNCTION: STBC 0x0045e0e0 _$E333
// FUNCTION: STBC 0x0045e0f0 _$E332
// FUNCTION: STBC 0x0045e100 _$E338
// FUNCTION: STBC 0x0045e110 _$E337
// FUNCTION: STBC 0x0045e120 _$E342
// FUNCTION: STBC 0x0045e130 _$E341
// FUNCTION: STBC 0x0045e140 _$E347
// FUNCTION: STBC 0x0045e150 _$E346
// FUNCTION: STBC 0x0045e160 _$E351
// FUNCTION: STBC 0x0045e170 _$E350
// FUNCTION: STBC 0x0045e180 _$E355
// FUNCTION: STBC 0x0045e190 _$E354
// FUNCTION: STBC 0x0045e1a0 _$E360
// FUNCTION: STBC 0x0045e1b0 _$E359
// FUNCTION: STBC 0x0045e1d0 _$E365
// FUNCTION: STBC 0x0045e1e0 _$E364
// FUNCTION: STBC 0x0045e1f0 _$E369
// FUNCTION: STBC 0x0045e200 _$E368
// FUNCTION: STBC 0x0045e210 _$E373
// FUNCTION: STBC 0x0045e220 _$E372
// FUNCTION: STBC 0x0045e230 _$E377
// FUNCTION: STBC 0x0045e240 _$E376
// FUNCTION: STBC 0x0045e250 _$E381
// FUNCTION: STBC 0x0045e260 _$E380
// FUNCTION: STBC 0x0045e270 _$E385
// FUNCTION: STBC 0x0045e280 _$E384
// FUNCTION: STBC 0x0045e290 _$E389
// FUNCTION: STBC 0x0045e2a0 _$E388
// FUNCTION: STBC 0x0045e2b0 _$E393
// FUNCTION: STBC 0x0045e2c0 _$E392
// FUNCTION: STBC 0x0045e2d0 _$E397
// FUNCTION: STBC 0x0045e2e0 _$E396
// FUNCTION: STBC 0x0045e2f0 _$E402
// FUNCTION: STBC 0x0045e300 _$E401
// FUNCTION: STBC 0x0045e310 _$E406
// FUNCTION: STBC 0x0045e320 _$E405
// FUNCTION: STBC 0x0045e330 _$E411
// FUNCTION: STBC 0x0045e340 _$E410
// FUNCTION: STBC 0x0045e350 _$E416
// FUNCTION: STBC 0x0045e360 _$E415
// FUNCTION: STBC 0x0045e370 _$E425
// FUNCTION: STBC 0x0045e380 _$E424
// FUNCTION: STBC 0x0045e390 _$E439
// FUNCTION: STBC 0x0045e3a0 _$E438
// FUNCTION: STBC 0x0045e3b0 _$E448
// FUNCTION: STBC 0x0045e3c0 _$E447
// FUNCTION: STBC 0x0045e3d0 _$E452
// FUNCTION: STBC 0x0045e3e0 _$E451
// FUNCTION: STBC 0x0045e3f0 _$E458
// FUNCTION: STBC 0x0045e400 _$E457
// FUNCTION: STBC 0x0045e410 _$E462
// FUNCTION: STBC 0x0045e420 _$E461
// FUNCTION: STBC 0x0045e430 _$E466
// FUNCTION: STBC 0x0045e440 _$E465

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0045daa0 _$E478
// FUNCTION: STBC 0x0045dac0 _$E477

/*
================
FindKeyframeController

The first keyframe controller of the object's controllers; NULL when it has
none (invented name).
================
*/
// FUNCTION: STBC 0x0045c200 ?FindKeyframeController@@YAPAVNiKeyframeController@@PAVNiObjectNET@@@Z
NiKeyframeController *FindKeyframeController( NiObjectNET *object ) {
	NiTimeController *controller = object->GetControllers();
	while ( controller != NULL ) {
		if ( controller->IsKindOf( &NiKeyframeController::rtti ) ) {
			return (NiKeyframeController *)controller;
		}
		controller = controller->GetNext();
	}
	return NULL;
}

/*
================
FindVisController

The first visibility controller of the object's controllers; NULL when it
has none (invented name).
================
*/
// FUNCTION: STBC 0x0045c240 ?FindVisController@@YAPAVNiVisController@@PAVNiObjectNET@@@Z
NiVisController *FindVisController( NiObjectNET *object ) {
	NiTimeController *controller = object->GetControllers();
	while ( controller != NULL ) {
		if ( controller->IsKindOf( &NiVisController::rtti ) ) {
			return (NiVisController *)controller;
		}
		controller = controller->GetNext();
	}
	return NULL;
}

/*
================
TGModelUtils::CastNodeToAVObject
================
*/
// FUNCTION: STBC 0x0045c280
NiAVObject *TGModelUtils::CastNodeToAVObject( NiNode *node ) {
	return node;
}

/*
================
EnableGlowAlphaMaps

Gives the object a glow alpha map of its texture's image when the image's
file name has the suffix in it (any image for NULL), making the
multi-texture property when it has none; then does the same for each
child.
================
*/
// FUNCTION: STBC 0x0045c290 ?EnableGlowAlphaMaps@@YAXPAVNiAVObject@@PBD@Z
void EnableGlowAlphaMaps( NiAVObject *object, const char *suffix ) {
	if ( object == NULL ) {
		return;
	}

	NiTextureProperty *texture = (NiTextureProperty *)(NiProperty *)object->GetProperty( NiTextureProperty::TEXTURE );
	if ( texture != NULL && texture->GetImage() != NULL
		 && ( suffix == NULL || ( texture->GetImage()->GetURL() != NULL && strstr( texture->GetImage()->GetURL(), suffix ) != NULL ) ) ) {
		NiMultiTextureProperty *property = NiDynamicCast( NiMultiTextureProperty, object->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
		if ( property == NULL ) {
			property = new NiMultiTextureProperty;
			object->AttachProperty( property );
		}
		property->SetMap( NiMultiTextureProperty::GLOW_ALPHA_INDEX,
			new NiMultiTextureProperty::Map( texture->GetImage(), 0, NiTextureModeProperty::WRAP_S_WRAP_T,
											 NiTextureModeProperty::FILTER_BILERP ) );
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			EnableGlowAlphaMaps( node->GetAt( i ), suffix );
		}
	}
}

/*
================
DisableGlowAlphaMaps

Frees the glow alpha map of the object's multi-texture property, then does
the same for each child.
================
*/
// FUNCTION: STBC 0x0045c540
void DisableGlowAlphaMaps( NiAVObject *object ) {
	if ( object == NULL ) {
		return;
	}

	NiMultiTextureProperty *property = NiDynamicCast( NiMultiTextureProperty, object->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
	if ( property != NULL ) {
		property->RemoveMap( NiMultiTextureProperty::GLOW_ALPHA_INDEX );
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			DisableGlowAlphaMaps( node->GetAt( i ) );
		}
	}
}

/*
================
TouchTextureImages

Counts a change on the image of the object's texture and on the images of
its first five multi-texture maps, then does the same for each child. The
model manager passes it to its model walks. The name is invented.
================
*/
// FUNCTION: STBC 0x0045c700
void TouchTextureImages( NiAVObject *object ) {
	if ( object == NULL ) {
		return;
	}

	NiTextureProperty *texture = (NiTextureProperty *)(NiProperty *)object->GetProperty( NiTextureProperty::TEXTURE );
	if ( texture != NULL && texture->GetImage() != NULL ) {
		texture->GetImage()->IncChangeCount();
	}

	NiMultiTextureProperty *property = NiDynamicCast( NiMultiTextureProperty, object->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
	if ( property != NULL ) {
		NiMultiTextureProperty::Map *map = property->GetMap( NiMultiTextureProperty::DARK_INDEX );
		if ( map != NULL && map->image != NULL ) {
			map->image->IncChangeCount();
		}
		map = property->GetMap( NiMultiTextureProperty::DETAIL_INDEX );
		if ( map != NULL && map->image != NULL ) {
			map->image->IncChangeCount();
		}
		map = property->GetMap( NiMultiTextureProperty::GLOSS_INDEX );
		if ( map != NULL && map->image != NULL ) {
			map->image->IncChangeCount();
		}
		map = property->GetMap( NiMultiTextureProperty::GLOW_INDEX );
		if ( map != NULL && map->image != NULL ) {
			map->image->IncChangeCount();
		}
		map = property->GetMap( NiMultiTextureProperty::GLOW_ALPHA_INDEX );
		if ( map != NULL && map->image != NULL ) {
			map->image->IncChangeCount();
		}
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			TouchTextureImages( node->GetAt( i ) );
		}
	}
}

/*
================
EnableGlossMaps

Gives the object a gloss map on texture coordinate set 1 when its texture's
image file name has the suffix in it, making the multi-texture property
when it has none; then does the same for each child. The gloss image is
the texture's own image, or with glossSuffix the file of the texture's
name with glossSuffix before the extension. Nothing in the game calls it;
the name is invented, after DisableGlossMaps and EnableGlowAlphaMaps.
================
*/
// FUNCTION: STBC 0x0045c8d0
void EnableGlossMaps( NiAVObject *object, const char *suffix, const char *glossSuffix ) {
	if ( object == NULL ) {
		return;
	}

	NiTextureProperty *texture = (NiTextureProperty *)(NiProperty *)object->GetProperty( NiTextureProperty::TEXTURE );
	if ( texture != NULL && texture->GetImage() != NULL && texture->GetImage()->GetURL() != NULL
		 && strstr( texture->GetImage()->GetURL(), suffix ) != NULL ) {
		NiMultiTextureProperty *property = NiDynamicCast( NiMultiTextureProperty, object->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
		if ( property == NULL ) {
			property = new NiMultiTextureProperty;
			object->AttachProperty( property );
		}

		NiPointer<NiImage> image;
		if ( glossSuffix != NULL ) {
			char *name = new char[strlen( texture->GetImage()->GetURL() ) + strlen( glossSuffix ) + 1];
			strcpy( name, texture->GetImage()->GetURL() );
			char *dot = strrchr( name, '.' );
			if ( dot != NULL ) {
				char *extension = new char[strlen( dot ) + 1];
				strcpy( extension, dot );
				*dot = '\0';
				strcat( name, glossSuffix );
				strcat( name, extension );
				delete extension;
			}
			image = NiImage::Create( name, 2, 7, 2 );
			delete name;
		} else {
			image = texture->GetImage();
		}
		property->SetMap( NiMultiTextureProperty::GLOSS_INDEX,
			new NiMultiTextureProperty::Map( image, 1, NiTextureModeProperty::WRAP_S_WRAP_T,
											 NiTextureModeProperty::FILTER_BILERP ) );
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			EnableGlossMaps( node->GetAt( i ), suffix, glossSuffix );
		}
	}
}

/*
================
DisableGlossMaps

DisableGlowAlphaMaps for the gloss maps. Nothing in the game calls it;
the name is invented.
================
*/
// FUNCTION: STBC 0x0045cd20
// PARKED: C2's jcc threading memo: the loop's back edge skips the inlined GetAt's bounds check unless its tuples reuse the addresses of EnableGlossMaps' last threaded pair, which the path's and the header names' lengths decide (tools/c2memo.py; docs/c2-backend.md, "The threading memo and the path's length"; listed in config/declaration_sensitive.txt)
void DisableGlossMaps( NiAVObject *object ) {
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
			DisableGlossMaps( node->GetAt( i ) );
		}
	}
}

/*
================
UnshareTriShapeData

Gives every triangle shape in the tree whose data other shapes share (or,
when always is set, every one at the object itself) its own copy of the
data: the vertices, normals, colours, texture coordinates and triangles.
TGModelManager::CopyModel calls it on its copies; the name is invented.
================
*/
// FUNCTION: STBC 0x0045cee0 ?UnshareTriShapeData@@YAXPAVNiObject@@_N@Z
void UnshareTriShapeData( NiObject *object, bool always ) {
	NiTriShape *shape = NiDynamicCast( NiTriShape, object );
	if ( shape != NULL ) {
		NiTriShapeData *data = shape->GetShapeData();
		if ( data->GetRefCount() > 1 || always == true ) {
			unsigned short vertexCount = data->GetVertexCount();
			NiPoint3 *vertices = new NiPoint3[vertexCount];
			memcpy( vertices, data->GetVertices(), vertexCount * sizeof( NiPoint3 ) );

			NiPoint3 *normals = NULL;
			if ( data->GetNormals() != NULL ) {
				normals = new NiPoint3[vertexCount];
				memcpy( normals, data->GetNormals(), vertexCount * sizeof( NiPoint3 ) );
			}

			NiColorA *colors = NULL;
			if ( data->GetColors() != NULL ) {
				colors = new NiColorA[vertexCount];
				memcpy( colors, data->GetColors(), vertexCount * sizeof( NiColorA ) );
			}

			NiPoint2 *textures = NULL;
			if ( data->GetTextures() != NULL ) {
				textures = new NiPoint2[data->GetTextureSets() * vertexCount];
				memcpy( textures, data->GetTextures(), data->GetTextureSets() * vertexCount * sizeof( NiPoint2 ) );
			}

			unsigned short triListLength = data->GetTriListLength();
			unsigned short *triList = new unsigned short[triListLength];
			memcpy( triList, data->GetTriList(), triListLength * sizeof( unsigned short ) );

			NiTriShapeData *copy = new NiTriShapeData( vertexCount, vertices, normals, colors, textures, triListLength / 3, triList );
			if ( data->GetTextureSets() > 1 ) {
				copy->SetTextureSets( data->GetTextureSets() );
			}
			shape->SetModelData( copy );
		}
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			UnshareTriShapeData( node->GetAt( i ), false );
		}
	}
}

/*
================
RemovePropertyFromTree

Takes the property of the type off the object and off every object below it
(invented name; BaseObjectClass::RemovePropertyFromTree is the same walk
without the NULL test first).
================
*/
// FUNCTION: STBC 0x0045d1d0 ?RemovePropertyFromTree@@YAXPAVNiAVObject@@H@Z
void RemovePropertyFromTree( NiAVObject *object, int type ) {
	if ( object == NULL ) {
		return;
	}
	object->RemoveProperty( type );
	if ( object->IsKindOf( &NiNode::rtti ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			RemovePropertyFromTree( node->GetAt( i ), type );
		}
	}
}

/*
================
ClearRevisionIDs
================
*/
// FUNCTION: STBC 0x0045d2a0
void ClearRevisionIDs( NiAVObject *object ) {
	if ( object == NULL ) {
		return;
	}

	NiGeometry *geometry = NiDynamicCast( NiGeometry, object );
	if ( geometry != NULL ) {
		geometry->GetModelDataPointer()->SetRevisionID( 0 );
	}

	NiNode *node = NiDynamicCast( NiNode, object );
	if ( node != NULL ) {
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			ClearRevisionIDs( node->GetAt( i ) );
		}
	}
}

/*
================
ReplaceTextureImages

Gives the image to the object's texture and to its first five
multi-texture maps wherever the image they have now has the name in its
file name, then does the same for each child. ObjectClass::ReplaceTexture
and the character's body and head replacement call it; the name is
invented.
================
*/
// FUNCTION: STBC 0x0045d340
void ReplaceTextureImages( NiAVObject *object, NiImage *image, const char *name ) {
	// MATCH-PENDING: R17, each image's `url` is held in a named local, tested and then used: no instruction shows the local, only that the call written twice doesn't match
	NiPointer<NiTextureProperty> texture = NiDynamicCast( NiTextureProperty, object->GetProperty( NiTextureProperty::TEXTURE ) );
	if ( texture != NULL && texture->GetImage() != NULL ) {
		const char *url = texture->GetImage()->GetURL();
		if ( url != NULL && strstr( url, name ) != NULL ) {
			texture->SetImage( image );
		}
	}

	NiMultiTextureProperty *property = NiDynamicCast( NiMultiTextureProperty, object->GetProperty( NiMultiTextureProperty::MULTI_TEXTURE ) );
	if ( property != NULL ) {
		NiMultiTextureProperty::Map *map = property->GetMap( NiMultiTextureProperty::DARK_INDEX );
		if ( map != NULL && map->image != NULL ) {
			const char *url = map->image->GetURL();
			if ( url != NULL && strstr( url, name ) != NULL ) {
				map->SetImage( image );
			}
		}
		map = property->GetMap( NiMultiTextureProperty::DETAIL_INDEX );
		if ( map != NULL && map->image != NULL ) {
			const char *url = map->image->GetURL();
			if ( url != NULL && strstr( url, name ) != NULL ) {
				map->SetImage( image );
			}
		}
		map = property->GetMap( NiMultiTextureProperty::GLOSS_INDEX );
		if ( map != NULL && map->image != NULL ) {
			const char *url = map->image->GetURL();
			if ( url != NULL && strstr( url, name ) != NULL ) {
				map->SetImage( image );
			}
		}
		map = property->GetMap( NiMultiTextureProperty::GLOW_INDEX );
		if ( map != NULL && map->image != NULL ) {
			const char *url = map->image->GetURL();
			if ( url != NULL && strstr( url, name ) != NULL ) {
				map->SetImage( image );
			}
		}
		map = property->GetMap( NiMultiTextureProperty::GLOW_ALPHA_INDEX );
		if ( map != NULL && map->image != NULL ) {
			const char *url = map->image->GetURL();
			if ( url != NULL && strstr( url, name ) != NULL ) {
				map->SetImage( image );
			}
		}
	}

	if ( NiIsKindOf( NiNode, object ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			NiAVObject *child = node->GetAt( i );
			if ( child != NULL ) {
				ReplaceTextureImages( child, image, name );
			}
		}
	}
}

/*
================
FindNamedObject
================
*/
// FUNCTION: STBC 0x0045d6c0 ?FindNamedObject@@YAPAVNiAVObject@@PAV1@PBD@Z
NiAVObject *FindNamedObject( NiAVObject *object, const char *name ) {
	if ( object != NULL ) {
		if ( object->GetName() != NULL && strcmp( name, object->GetName() ) == 0 ) {
			return object;
		}
		NiNode *node = NiDynamicCast( NiNode, object );
		if ( node != NULL ) {
			for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
				if ( node->GetAt( i ) != NULL ) {
					NiAVObject *found = FindNamedObject( node->GetAt( i ), name );
					if ( found != NULL ) {
						return found;
					}
				}
			}
		}
	}
	return NULL;
}

/*
================
FindNamedProperty
================
*/
// FUNCTION: STBC 0x0045d790 ?FindNamedProperty@@YAPAVNiProperty@@PAVNiAVObject@@PBDH@Z
NiProperty *FindNamedProperty( NiAVObject *object, const char *name, int type ) {
	if ( object != NULL ) {
		if ( object->GetName() != NULL && strcmp( name, object->GetName() ) == 0 ) {
			return object->GetProperty( type );
		}
		NiNode *node = NiDynamicCast( NiNode, object );
		if ( node != NULL ) {
			for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
				if ( node->GetAt( i ) != NULL ) {
					NiProperty *found = FindNamedProperty( node->GetAt( i ), name, type );
					if ( found != NULL ) {
						return found;
					}
				}
			}
		}
	}
	return NULL;
}
