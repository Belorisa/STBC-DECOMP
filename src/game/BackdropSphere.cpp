/*
===============================================================================

	BackdropSphere.cpp

	BackdropSphere and StarSphere, which derives from it. Retail holds both
	classes in one object: one list of static initialisers follows the code
	of both, and StarSphere::Cast stands among BackdropSphere's functions.
	Which of the two names the original file had is not shown.

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "StarSphere.h"
#include "ImageManagerClass.h"
#include "NiRawImageData.h"
#include "NiImageFile.h"
#include "NiCamera.h"
#include "NiTriShape.h"
#include "NiMath.h"
#include "NiVertexColorProperty.h"
#include "NiAlphaProperty.h"
#include "NiTextureProperty.h"
#include "NiTextureModeProperty.h"
#include "NiMaterialProperty.h"
#include <math.h>
#include "BackdropSphere.h"
#include "NiMultiTextureProperty.h"
#include "SetClass.h"
#include "SetManager.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0058f3f0 _$E569
// FUNCTION: STBC 0x0058f410 _$E568

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0058ed90 _$E36
// FUNCTION: STBC 0x0058eda0 _$E33
// FUNCTION: STBC 0x0058edb0 _$E35
// FUNCTION: STBC 0x0058edc0 _$E34
// FUNCTION: STBC 0x0058edd0 _$E42
// FUNCTION: STBC 0x0058ede0 _$E39
// FUNCTION: STBC 0x0058edf0 _$E41
// FUNCTION: STBC 0x0058ee00 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0058ee10 _$E87
// FUNCTION: STBC 0x0058ee20 _$E86
// FUNCTION: STBC 0x0058ee30 _$E91
// FUNCTION: STBC 0x0058ee40 _$E90
// FUNCTION: STBC 0x0058ee50 _$E111
// FUNCTION: STBC 0x0058ee60 _$E110
// FUNCTION: STBC 0x0058ee70 _$E115
// FUNCTION: STBC 0x0058ee80 _$E114
// FUNCTION: STBC 0x0058ee90 _$E119
// FUNCTION: STBC 0x0058eea0 _$E118
// FUNCTION: STBC 0x0058eeb0 _$E123
// FUNCTION: STBC 0x0058eec0 _$E122
// FUNCTION: STBC 0x0058eed0 _$E129
// FUNCTION: STBC 0x0058eee0 _$E128
// FUNCTION: STBC 0x0058eef0 _$E140
// FUNCTION: STBC 0x0058ef00 _$E139
// FUNCTION: STBC 0x0058ef10 _$E154
// FUNCTION: STBC 0x0058ef20 _$E153
// FUNCTION: STBC 0x0058ef30 _$E159
// FUNCTION: STBC 0x0058ef40 _$E158
// FUNCTION: STBC 0x0058ef50 _$E168
// FUNCTION: STBC 0x0058ef60 _$E167
// FUNCTION: STBC 0x0058ef70 _$E172
// FUNCTION: STBC 0x0058ef80 _$E171
// FUNCTION: STBC 0x0058ef90 _$E179
// FUNCTION: STBC 0x0058efa0 _$E178
// FUNCTION: STBC 0x0058efb0 _$E186
// FUNCTION: STBC 0x0058efc0 _$E185
// FUNCTION: STBC 0x0058efd0 _$E196
// FUNCTION: STBC 0x0058efe0 _$E195
// FUNCTION: STBC 0x0058eff0 _$E200
// FUNCTION: STBC 0x0058f000 _$E199
// FUNCTION: STBC 0x0058f010 _$E205
// FUNCTION: STBC 0x0058f020 _$E204
// FUNCTION: STBC 0x0058f030 _$E210
// FUNCTION: STBC 0x0058f040 _$E209
// FUNCTION: STBC 0x0058f050 _$E219
// FUNCTION: STBC 0x0058f060 _$E218
// FUNCTION: STBC 0x0058f070 _$E223
// FUNCTION: STBC 0x0058f080 _$E222
// FUNCTION: STBC 0x0058f090 _$E230
// FUNCTION: STBC 0x0058f0a0 _$E229
// FUNCTION: STBC 0x0058f0b0 _$E234
// FUNCTION: STBC 0x0058f0c0 _$E233
// FUNCTION: STBC 0x0058f0d0 _$E240
// FUNCTION: STBC 0x0058f0e0 _$E239
// FUNCTION: STBC 0x0058f0f0 _$E244
// FUNCTION: STBC 0x0058f100 _$E243
// FUNCTION: STBC 0x0058f110 _$E248
// FUNCTION: STBC 0x0058f120 _$E247
// FUNCTION: STBC 0x0058f130 _$E252
// FUNCTION: STBC 0x0058f140 _$E251
// FUNCTION: STBC 0x0058f150 _$E256
// FUNCTION: STBC 0x0058f160 _$E255
// FUNCTION: STBC 0x0058f170 _$E260
// FUNCTION: STBC 0x0058f180 _$E259
// FUNCTION: STBC 0x0058f190 _$E264
// FUNCTION: STBC 0x0058f1a0 _$E263
// FUNCTION: STBC 0x0058f1b0 _$E268
// FUNCTION: STBC 0x0058f1c0 _$E267
// FUNCTION: STBC 0x0058f1d0 _$E272
// FUNCTION: STBC 0x0058f1e0 _$E271
// FUNCTION: STBC 0x0058f1f0 _$E276
// FUNCTION: STBC 0x0058f200 _$E275
// FUNCTION: STBC 0x0058f210 _$E281
// FUNCTION: STBC 0x0058f220 _$E280
// FUNCTION: STBC 0x0058f230 _$E286
// FUNCTION: STBC 0x0058f240 _$E285
// FUNCTION: STBC 0x0058f250 _$E290
// FUNCTION: STBC 0x0058f260 _$E289
// FUNCTION: STBC 0x0058f270 _$E295
// FUNCTION: STBC 0x0058f280 _$E294
// FUNCTION: STBC 0x0058f290 _$E299
// FUNCTION: STBC 0x0058f2a0 _$E298
// FUNCTION: STBC 0x0058f2b0 _$E303
// FUNCTION: STBC 0x0058f2c0 _$E302
// FUNCTION: STBC 0x0058f2d0 _$E307
// FUNCTION: STBC 0x0058f2e0 _$E306
// FUNCTION: STBC 0x0058f2f0 _$E311
// FUNCTION: STBC 0x0058f300 _$E310
// FUNCTION: STBC 0x0058f310 _$E316
// FUNCTION: STBC 0x0058f320 _$E315
// FUNCTION: STBC 0x0058f330 _$E320
// FUNCTION: STBC 0x0058f340 _$E319
// FUNCTION: STBC 0x0058f350 _$E324
// FUNCTION: STBC 0x0058f360 _$E323
// FUNCTION: STBC 0x0058f370 _$E328
// FUNCTION: STBC 0x0058f380 _$E327
// FUNCTION: STBC 0x0058f390 _$E334
// FUNCTION: STBC 0x0058f3a0 _$E333
// FUNCTION: STBC 0x0058f3b0 _$E339
// FUNCTION: STBC 0x0058f3c0 _$E338
// FUNCTION: STBC 0x0058f3d0 _$E344
// FUNCTION: STBC 0x0058f3e0 _$E343
// FUNCTION: STBC 0x0058f420 _$E348
// FUNCTION: STBC 0x0058f430 _$E347
// FUNCTION: STBC 0x0058f440 _$E353
// FUNCTION: STBC 0x0058f450 _$E352
// FUNCTION: STBC 0x0058f460 _$E357
// FUNCTION: STBC 0x0058f470 _$E356
// FUNCTION: STBC 0x0058f480 _$E361
// FUNCTION: STBC 0x0058f490 _$E360
// FUNCTION: STBC 0x0058f4a0 _$E366
// FUNCTION: STBC 0x0058f4b0 _$E365
// FUNCTION: STBC 0x0058f4c0 _$E370
// FUNCTION: STBC 0x0058f4d0 _$E369
// FUNCTION: STBC 0x0058f4e0 _$E375
// FUNCTION: STBC 0x0058f4f0 _$E374
// FUNCTION: STBC 0x0058f500 _$E379
// FUNCTION: STBC 0x0058f510 _$E378
// FUNCTION: STBC 0x0058f520 _$E383
// FUNCTION: STBC 0x0058f530 _$E382
// FUNCTION: STBC 0x0058f540 _$E388
// FUNCTION: STBC 0x0058f550 _$E387
// FUNCTION: STBC 0x0058f560 _$E393
// FUNCTION: STBC 0x0058f570 _$E392
// FUNCTION: STBC 0x0058f580 _$E397
// FUNCTION: STBC 0x0058f590 _$E396
// FUNCTION: STBC 0x0058f5a0 _$E401
// FUNCTION: STBC 0x0058f5b0 _$E400
// FUNCTION: STBC 0x0058f5c0 _$E406
// FUNCTION: STBC 0x0058f5d0 _$E405
// FUNCTION: STBC 0x0058f5e0 _$E410
// FUNCTION: STBC 0x0058f5f0 _$E409
// FUNCTION: STBC 0x0058f600 _$E414
// FUNCTION: STBC 0x0058f610 _$E413
// FUNCTION: STBC 0x0058f620 _$E418
// FUNCTION: STBC 0x0058f630 _$E417
// FUNCTION: STBC 0x0058f640 _$E422
// FUNCTION: STBC 0x0058f650 _$E421
// FUNCTION: STBC 0x0058f660 _$E431
// FUNCTION: STBC 0x0058f670 _$E430
// FUNCTION: STBC 0x0058f680 _$E436
// FUNCTION: STBC 0x0058f690 _$E435
// FUNCTION: STBC 0x0058f6a0 _$E440
// FUNCTION: STBC 0x0058f6b0 _$E439
// FUNCTION: STBC 0x0058f6c0 _$E445
// FUNCTION: STBC 0x0058f6d0 _$E444
// FUNCTION: STBC 0x0058f6e0 _$E450
// FUNCTION: STBC 0x0058f6f0 _$E449
// FUNCTION: STBC 0x0058f700 _$E520
// FUNCTION: STBC 0x0058f710 _$E519
// FUNCTION: STBC 0x0058f720 _$E525
// FUNCTION: STBC 0x0058f730 _$E524
// FUNCTION: STBC 0x0058f740 _$E529
// FUNCTION: STBC 0x0058f750 _$E528

/*
================
BackdropSphere::AddToSet

Adds to the set's list of the class, then of the base class.
================
*/
// FUNCTION: STBC 0x0058d090
void BackdropSphere::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_BACKDROP_SPHERE );
		Backdrop::AddToSet( set );
	}
}

/*
================
BackdropSphere::RemoveFromSet
================
*/
// FUNCTION: STBC 0x0058d0c0
void BackdropSphere::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_BACKDROP_SPHERE );
		Backdrop::RemoveFromSet( set );
	}
}

/*
================
BackdropSphere::GetClassObjects

The set's backdrop spheres and their count (name invented, as the other classes').
Nothing in retail calls it.
================
*/
// FUNCTION: STBC 0x0058d0f0
BackdropSphere **BackdropSphere::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (BackdropSphere **)set->objectTable.GetObjects( CT_BACKDROP_SPHERE, count );
	}
	*count = 0;
	return NULL;
}

/*
================
BackdropSphere::GetNumClassObjects

The number of the set's objects of the class.
================
*/
// FUNCTION: STBC 0x0058d120
int BackdropSphere::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_BACKDROP_SPHERE );
	}
	return 0;
}

/*
================
BackdropSphere::GetObjectByID

The object of the class with the given ID in the set, or among every
object when the set is NULL; NULL when it is none or of another class.
================
*/
// FUNCTION: STBC 0x0058d140
BackdropSphere *BackdropSphere::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_BACKDROP_SPHERE ) ) {
			return (BackdropSphere *)object;
		}
		return NULL;
	}
	return (BackdropSphere *)set->GetClassObject( CT_BACKDROP_SPHERE, id );
}

/*
================
BackdropSphere::GetObject

The object of the class and name in the set, or in any set when the set
is NULL, the last set first.
================
*/
// FUNCTION: STBC 0x0058d1b0 ?GetObjectA@BackdropSphere@@SAPAV1@PAVSetClass@@PAD@Z
BackdropSphere *BackdropSphere::GetObject( SetClass *set, char *name ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_BACKDROP_SPHERE, name );
		}
		return (BackdropSphere *)object;
	}
	return (BackdropSphere *)set->GetClassObject( CT_BACKDROP_SPHERE, name );
}

/*
================
BackdropSphere::Cast

The object as a BackdropSphere; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0058d210
BackdropSphere *BackdropSphere::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_BACKDROP_SPHERE ) ) {
		return (BackdropSphere *)object;
	}
	return NULL;
}

/*
================
StarSphere::Cast

The object as a StarSphere; NULL when it is none.
================
*/
// FUNCTION: STBC 0x0058d240
StarSphere *StarSphere::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_STAR_SPHERE ) ) {
		return (StarSphere *)object;
	}
	return NULL;
}

/*
================
BackdropSphere::Create
================
*/
// FUNCTION: STBC 0x0058d270
BackdropSphere *BackdropSphere::Create( void ) {
	return new BackdropSphere;
}

/*
================
BackdropSphere::BackdropSphere

Spans, tiles, radius and polygon count at their defaults.
================
*/
// FUNCTION: STBC 0x0058d2a0
BackdropSphere::BackdropSphere( long id ) : Backdrop( id ) {
	textureFileName = NULL;
	detailTextureFileName = NULL;
	horizontalSpan = 0.25f;
	verticalSpan = 0.5f;
	textureHTile = 1.0f;
	textureVTile = 1.0f;
	detailTextureHTile = 10.0f;
	detailTextureVTile = 10.0f;
	sphereRadius = 300.0f;
	decimate = false;
	srcBlendMode = 0;
	destBlendMode = 0;
	targetPolyCount = 256;
}

/*
================
BackdropSphere::~BackdropSphere

Frees the file names; the texture is released with the member.
================
*/
// FUNCTION: STBC 0x0058d3f0
BackdropSphere::~BackdropSphere( void ) {
	delete [] textureFileName;
	delete [] detailTextureFileName;
}

/*
================
BackdropSphere::SetDetailTextureFileName

The call does nothing.
================
*/
// FUNCTION: STBC 0x0058d470
void BackdropSphere::SetDetailTextureFileName( char * ) {
}

/*
================
BackdropSphere::SetDecimate

The call does nothing.
================
*/
// FUNCTION: STBC 0x0058d480
void BackdropSphere::SetDecimate( bool ) {
}

/*
================
BackdropSphere::SetDetailTextureHTile
================
*/
// FUNCTION: STBC 0x0058d490
void BackdropSphere::SetDetailTextureHTile( float tile ) {
	detailTextureHTile = tile;
}

/*
================
BackdropSphere::SetDetailTextureVTile
================
*/
// FUNCTION: STBC 0x0058d4a0
void BackdropSphere::SetDetailTextureVTile( float tile ) {
	detailTextureVTile = tile;
}

/*
================
BackdropSphere::SetTargetPolyCount
================
*/
// FUNCTION: STBC 0x0058d4b0
void BackdropSphere::SetTargetPolyCount( int count ) {
	targetPolyCount = count;
}

/*
================
BackdropSphere::GetHorizontalSpan
================
*/
// FUNCTION: STBC 0x0058d4c0
float BackdropSphere::GetHorizontalSpan( void ) {
	return horizontalSpan;
}

/*
================
BackdropSphere::GetVerticalSpan
================
*/
// FUNCTION: STBC 0x0058d4d0
float BackdropSphere::GetVerticalSpan( void ) {
	return verticalSpan;
}

/*
================
BackdropSphere::GetTextureFileName
================
*/
// FUNCTION: STBC 0x0058d4e0
char *BackdropSphere::GetTextureFileName( void ) {
	return textureFileName;
}

/*
================
BackdropSphere::GetTextureHTile
================
*/
// FUNCTION: STBC 0x0058d4f0
float BackdropSphere::GetTextureHTile( void ) {
	return textureHTile;
}

/*
================
BackdropSphere::GetTextureVTile
================
*/
// FUNCTION: STBC 0x0058d500
float BackdropSphere::GetTextureVTile( void ) {
	return textureVTile;
}

/*
================
BackdropSphere::GetDetailTextureFileName
================
*/
// FUNCTION: STBC 0x0058d510
char *BackdropSphere::GetDetailTextureFileName( void ) {
	return detailTextureFileName;
}

/*
================
BackdropSphere::GetDetailTextureHTile
================
*/
// FUNCTION: STBC 0x0058d520
float BackdropSphere::GetDetailTextureHTile( void ) {
	return detailTextureHTile;
}

/*
================
BackdropSphere::GetDetailTextureVTile
================
*/
// FUNCTION: STBC 0x0058d530
float BackdropSphere::GetDetailTextureVTile( void ) {
	return detailTextureVTile;
}

/*
================
BackdropSphere::GetDecimate
================
*/
// FUNCTION: STBC 0x0058d540
bool BackdropSphere::GetDecimate( void ) {
	return decimate;
}

/*
================
BackdropSphere::GetTargetPolyCount
================
*/
// FUNCTION: STBC 0x0058d550
int BackdropSphere::GetTargetPolyCount( void ) {
	return targetPolyCount;
}

/*
================
BackdropSphere::GetSphereRadius
================
*/
// FUNCTION: STBC 0x0058d560
float BackdropSphere::GetSphereRadius( void ) {
	return sphereRadius;
}

/*
================
BackdropSphere::SetSphereRadius
================
*/
// FUNCTION: STBC 0x0058d570
void BackdropSphere::SetSphereRadius( float radius ) {
	sphereRadius = radius;
}

/*
================
BackdropSphere::SetTextureFileName

Loads the texture of the name and keeps a copy of the name.
================
*/
// FUNCTION: STBC 0x0058d580
void BackdropSphere::SetTextureFileName( char *name ) {
	image = g_kImageManager.GetImage( name, true, false );
	delete [] textureFileName;
	textureFileName = new char[strlen( name ) + 1];
	strcpy( textureFileName, name );
}

/*
================
BackdropSphere::Rebuild

Makes the node again, once the sphere has been set up and decimate
is clear.
================
*/
// FUNCTION: STBC 0x0058d610
void BackdropSphere::Rebuild( void ) {
	if ( image != NULL && !decimate ) {
		NiPointer<NiTriShape> newObject = CreateMesh();
		SetNiObject( newObject );
	}
}

/*
================
BackdropSphere::GetGridSize
================
*/
// FUNCTION: STBC 0x0058d6a0
void BackdropSphere::GetGridSize( int *across, int *down ) {
	if ( decimate ) {
		*across = image->GetWidth();
		*down = image->GetHeight();
		return;
	}
	unsigned int halfCount = (unsigned int)targetPolyCount >> 1;
	float root = (float)sqrt( (double)halfCount ) + 1.0f;
	float aspect = (float)image->GetWidth() / image->GetHeight();
	*across = (int)( root / aspect );
	*down = (int)( root * aspect );
}

/*
================
BackdropSphere::SetHorizontalSpan

The span is limited to 1.
================
*/
// FUNCTION: STBC 0x0058d730
void BackdropSphere::SetHorizontalSpan( float span ) {
	horizontalSpan = span;
	// BUG: the lower limit stores the value the member already holds.
	if ( span > 0.0f ) {
		horizontalSpan = span;
	}
	if ( span > 1.0f ) {
		horizontalSpan = 1.0f;
	}
}

/*
================
BackdropSphere::SetVerticalSpan

The span is limited to 1.
================
*/
// FUNCTION: STBC 0x0058d770
void BackdropSphere::SetVerticalSpan( float span ) {
	verticalSpan = span;
	// BUG: the lower limit stores the value the member already holds.
	if ( span > 0.0f ) {
		verticalSpan = span;
	}
	if ( span > 1.0f ) {
		verticalSpan = 1.0f;
	}
}

/*
================
BackdropSphere::SetTextureHTile
================
*/
// FUNCTION: STBC 0x0058d7b0
void BackdropSphere::SetTextureHTile( float tile ) {
	textureHTile = tile;
}

/*
================
BackdropSphere::SetTextureVTile
================
*/
// FUNCTION: STBC 0x0058d7c0
void BackdropSphere::SetTextureVTile( float tile ) {
	textureVTile = tile;
}

/*
================
BackdropSphere::WriteScriptCreate

The first lines of the sphere's script: its name and its creation.
================
*/
// FUNCTION: STBC 0x0058d7d0
bool BackdropSphere::WriteScriptCreate( FILE *file ) {
	fprintf( file, "\t# Backdrop Sphere \"%s\"\n", GetName() );
	fprintf( file, "\tkThis = App.BackdropSphere_Create()\n" );
	return true;
}

/*
================
BackdropSphere::WriteScriptProperties

The lines that give the sphere its texture, polygon count, spans, radius and
tiles, after the backdrop's own. False when the sphere has no texture.
================
*/
// FUNCTION: STBC 0x0058d800
bool BackdropSphere::WriteScriptProperties( FILE *file ) {
	Backdrop::WriteScriptProperties( file );
	if ( GetTextureFileName() == NULL ) {
		return false;
	}
	fprintf( file, "\tkThis.SetTextureFileName(\"%s\")\n", GetTextureFileName() );
	if ( GetDecimate() ) {
		fprintf( file, "\tkThis.SetDecimate(1)\n" );
	}
	fprintf( file, "\tkThis.SetTargetPolyCount(%i)\n", GetTargetPolyCount() );
	fprintf( file, "\tkThis.SetHorizontalSpan(%f)\n", GetHorizontalSpan() );
	fprintf( file, "\tkThis.SetVerticalSpan(%f)\n", GetVerticalSpan() );
	fprintf( file, "\tkThis.SetSphereRadius(%f)\n", GetSphereRadius() );
	fprintf( file, "\tkThis.SetTextureHTile(%f)\n", GetTextureHTile() );
	fprintf( file, "\tkThis.SetTextureVTile(%f)\n", GetTextureVTile() );
	if ( GetDetailTextureFileName() != NULL ) {
		fprintf( file, "\tkThis.SetDetailTextureFileName(\"%s\")\n", GetDetailTextureFileName() );
		fprintf( file, "\tkThis.SetDetailTextureHTile(%f)\n", GetDetailTextureHTile() );
		fprintf( file, "\tkThis.SetDetailTextureVTile(%f)\n", GetDetailTextureVTile() );
	}
	return true;
}

/*
================
BackdropSphere::WriteScriptEnd

The lines that put the sphere in the set, rebuild it and close its script.
================
*/
// FUNCTION: STBC 0x0058d950
bool BackdropSphere::WriteScriptEnd( FILE *file ) {
	fprintf( file, "\tkThis.Rebuild()\n" );
	fprintf( file, "\tpSet.AddBackdropToSet(kThis,\"%s\")\n", GetName() );
	fprintf( file, "\tkThis.Update(0)\n" );
	fprintf( file, "\tkThis = None\n" );
	fprintf( file, "\t# End Backdrop Sphere \"%s\"\n\n", GetName() );
	return true;
}

/*
================
BackdropSphere::SetAlphaBlendModes

Keeps the modes, and sets them in the node's alpha property.
================
*/
// FUNCTION: STBC 0x0058d9b0
void BackdropSphere::SetAlphaBlendModes( int srcMode, int destMode ) {
	srcBlendMode = srcMode;
	destBlendMode = destMode;
	if ( niObject != NULL ) {
		NiAlphaProperty *alpha = NiDynamicCast( NiAlphaProperty, niObject->GetProperty( NiAlphaProperty::ALPHA ) );
		if ( alpha ) {
			alpha->SetSrcBlendMode( (NiAlphaProperty::AlphaFunction)srcBlendMode );
			alpha->SetDestBlendMode( (NiAlphaProperty::AlphaFunction)destBlendMode );
		}
	}
}

/*
================
BackdropSphere::CreateMesh

Builds the backdrop's mesh: the part of a sphere the spans cover, centred
on the horizon, at the sphere radius and facing inward through its normals,
with the texture tiled across it. Unlit, blended by the alpha modes,
unsorted. A detail texture adds a second map over a copy of the texture
coordinates scaled by the detail tiling.
================
*/
// FUNCTION: STBC 0x0058db00
NiPointer<NiTriShape> BackdropSphere::CreateMesh( void ) {
	int across;
	int down;
	GetGridSize( &across, &down );
	int vertexCount = across * down;
	int triangleCount = ( 2 * across - 2 ) * ( down - 1 );

	NiPoint3 *vertices = new NiPoint3[vertexCount];
	NiPoint2 *textures = new NiPoint2[vertexCount];
	NiPoint3 *normals = new NiPoint3[vertexCount];
	unsigned short *triList = new unsigned short[triangleCount * 3];

	// MATCH-PENDING: R17, the detail map as a local: only the operand order of the detail products (0x58E133) shows it
	float verticalAngle = NI_PI * verticalSpan;
	float theta = NI_HALF_PI - verticalAngle * 0.5f;
	float phiStep = NI_TWO_PI * horizontalSpan;
	phiStep /= across - 1;
	float thetaStep = verticalAngle / ( down - 1 );
	int triangle = 0;
	for ( int row = 0; row < down; row++ ) {
		float phi = -( NI_TWO_PI * horizontalSpan * 0.5f );
		float v = (float)row / ( down - 1 );
		v *= textureVTile;
		float cosTheta = (float)cos( theta );
		float sinTheta = (float)sin( theta );
		for ( int column = 0; column < across; column++ ) {
			float sinPhi = (float)sin( phi );
			int index = row * across + column;
			normals[index] = NiPoint3( sinPhi * sinTheta, (float)cos( phi ) * sinTheta, cosTheta );
			vertices[index] = sphereRadius * normals[index];
			textures[index] = NiPoint2( (float)column / ( across - 1 ) * textureHTile, v );
			if ( row > 0 && column > 0 ) {
				int above = index - across;
				triList[triangle++] = index;
				triList[triangle++] = above;
				triList[triangle++] = index - 1;
				triList[triangle++] = above;
				triList[triangle++] = above - 1;
				triList[triangle++] = index - 1;
			}
			phi += phiStep;
		}
		theta += thetaStep;
	}

	NiTriShape *shape = new NiTriShape( vertexCount, vertices, normals, NULL, textures, triangleCount, triList );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	shape->AttachProperty( vertexColor );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetSrcBlendMode( (NiAlphaProperty::AlphaFunction)srcBlendMode );
	alpha->SetDestBlendMode( (NiAlphaProperty::AlphaFunction)destBlendMode );
	alpha->SetNoSorter( true );
	shape->AttachProperty( alpha );

	NiPointer<NiTextureProperty> texture = new NiTextureProperty;
	texture->SetImage( image );
	shape->AttachProperty( texture );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	textureMode->SetFilterMode( NiTextureModeProperty::FILTER_BILERP );
	textureMode->SetClampMode( NiTextureModeProperty::WRAP_S_WRAP_T );
	shape->AttachProperty( textureMode );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( NiColor::WHITE );
	shape->AttachProperty( material );

	if ( detailTextureFileName != NULL ) {
		// BUG: the property is never attached to the shape, and leaks
		NiMultiTextureProperty *multiTexture = new NiMultiTextureProperty;
		NiPointer<NiImage> detailImage = g_kImageManager.GetImage( detailTextureFileName, true, false );
		if ( detailImage != NULL ) {
			NiMultiTextureProperty::Map *map = new NiMultiTextureProperty::Map( detailImage, 0, NiTextureModeProperty::WRAP_S_WRAP_T, NiTextureModeProperty::FILTER_BILERP );
			multiTexture->SetDetailMap( map );
			for ( int i = 0; i < vertexCount; i++ ) {
				textures[i].x *= detailTextureHTile;
				textures[i].y *= detailTextureVTile;
			}
			// BUG: textures is the shape's own first set, which
			// AppendTextureSet frees before it copies from it
			shape->GetShapeData()->AppendTextureSet( textures );
		}
	}

	shape->UpdateProperties();
	shape->GetShapeData()->SetRevisionID( 0 );
	return shape;
}

/*
================
BackdropSphere::Serialize
================
*/
// FUNCTION: STBC 0x0058e200
bool BackdropSphere::Serialize( TGStream *stream ) {
	if ( !Backdrop::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( textureFileName );
	stream->WriteAllocatedString( detailTextureFileName );
	stream->WriteFloat( horizontalSpan );
	stream->WriteFloat( verticalSpan );
	stream->WriteFloat( detailTextureHTile );
	stream->WriteFloat( detailTextureVTile );
	stream->WriteFloat( textureHTile );
	stream->WriteFloat( textureVTile );
	stream->WriteFloat( sphereRadius );
	stream->WriteInt( srcBlendMode );
	stream->WriteInt( destBlendMode );
	stream->WriteBool( decimate );
	stream->WriteLong( targetPolyCount );
	return true;
}

/*
================
BackdropSphere::UnSerialize
================
*/
// FUNCTION: STBC 0x0058e2d0
bool BackdropSphere::UnSerialize( TGStream *stream ) {
	if ( !Backdrop::UnSerialize( stream ) ) {
		return false;
	}
	textureFileName = stream->ReadAllocatedString( -1 );
	detailTextureFileName = stream->ReadAllocatedString( -1 );
	horizontalSpan = stream->ReadFloat();
	verticalSpan = stream->ReadFloat();
	detailTextureHTile = stream->ReadFloat();
	detailTextureVTile = stream->ReadFloat();
	textureHTile = stream->ReadFloat();
	textureVTile = stream->ReadFloat();
	sphereRadius = stream->ReadFloat();
	srcBlendMode = stream->ReadInt();
	destBlendMode = stream->ReadInt();
	decimate = stream->ReadBool();
	targetPolyCount = stream->ReadLong();
	return true;
}

/*
================
BackdropSphere::PostFixUp

Loads the texture again by its name, and rebuilds the sphere.
================
*/
// FUNCTION: STBC 0x0058e390
void BackdropSphere::PostFixUp( void ) {
	ObjectClass::PostFixUp();
	char *name_ = textureFileName;
	textureFileName = NULL;
	SetTextureFileName( name_ );
	delete [] name_;
	Rebuild();
}

/*
================
StarSphere::Create
================
*/
// FUNCTION: STBC 0x0058e3d0
StarSphere *StarSphere::Create( void ) {
	return new StarSphere;
}

/*
================
StarSphere::StarSphere
================
*/
// FUNCTION: STBC 0x0058e400
StarSphere::StarSphere( long id ) : BackdropSphere( id ) {
	textureWidth = 0;
	textureScale = 0;
}

/*
================
StarSphere::CreateMesh

Builds the star sphere's mesh: a full sphere of the grid size's rows and
columns at the sphere radius, facing inward through its normals, with a
second texture set that keeps the unscaled coordinates for
UpdateTextureScale. Lit by nothing, additively blended, unsorted. NULL
while the sphere has no texture.
================
*/
// FUNCTION: STBC 0x0058e520
// cleanup (3 and 6 of 8; ours has 6): behind BackdropSphere::CreateMesh the engine setters they call seem to count as compiled
NiPointer<NiTriShape> StarSphere::CreateMesh( void ) {
	if ( image == NULL ) {
		return NULL;
	}

	int across;
	int down;
	GetGridSize( &across, &down );
	int vertexCount = across * down;
	int triangleCount = ( 2 * across - 2 ) * ( down - 1 );

	NiPoint3 *vertices = new NiPoint3[vertexCount];
	NiPoint2 *textures = new NiPoint2[vertexCount * 2];
	NiPoint3 *normals = new NiPoint3[vertexCount];
	unsigned short *triList = new unsigned short[triangleCount * 3];

	float theta = 0.0f;
	float phiStep = NI_TWO_PI / ( across - 1 );
	float thetaStep = NI_PI / ( down - 1 );
	int triangle = 0;
	for ( int row = 0; row < down; row++ ) {
		float phi = -NI_PI;
		float v = (float)row / ( down - 1 ) * 0.5f;
		float cosTheta = (float)cos( theta );
		float sinTheta = (float)sin( theta );
		for ( int column = 0; column < across; column++ ) {
			float sinPhi = (float)sin( phi );
			int index = row * across + column;
			normals[index] = NiPoint3( sinPhi * sinTheta, (float)cos( phi ) * sinTheta, cosTheta );
			vertices[index] = sphereRadius * normals[index];
			textures[vertexCount + index] = textures[index] = NiPoint2( (float)column / ( across - 1 ), v );
			if ( row > 0 && column > 0 ) {
				int above = index - across;
				triList[triangle++] = index;
				triList[triangle++] = above;
				triList[triangle++] = index - 1;
				triList[triangle++] = above;
				triList[triangle++] = above - 1;
				triList[triangle++] = index - 1;
			}
			phi += phiStep;
		}
		theta += thetaStep;
	}

	NiTriShape *shape = new NiTriShape( vertexCount, vertices, normals, NULL, textures, triangleCount, triList );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	shape->AttachProperty( vertexColor );

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetSrcBlendMode( NiAlphaProperty::ALPHA_ONE );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );
	alpha->SetNoSorter( true );
	shape->AttachProperty( alpha );

	if ( image != NULL ) {
		NiTextureProperty *texture = new NiTextureProperty;
		texture->SetImage( image );
		shape->AttachProperty( texture );
	}

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	textureMode->SetFilterMode( g_kImageManager.GetTextureFilterMode() );
	textureMode->SetClampMode( NiTextureModeProperty::WRAP_S_WRAP_T );
	shape->AttachProperty( textureMode );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetEmittance( NiColor::WHITE );
	shape->AttachProperty( material );

	shape->UpdateProperties();
	return shape;
}

/*
================
StarSphere::SetTextureFileName

Reads the file once for its width, loads the texture of the name and keeps a
copy of the name; a NULL name leaves the sphere without a texture file name.
================
*/
// FUNCTION: STBC 0x0058eaa0
void StarSphere::SetTextureFileName( char *name ) {
	delete [] textureFileName;
	textureFileName = NULL;
	if ( name != NULL ) {
		NiPointer<NiRawImageData> raw = new NiRawImageData;
		if ( NiImageFilter::ReadImageFile( name, raw ) ) {
			textureWidth = (float)raw->GetWidth();
		}
		image = g_kImageManager.GetImage( name, true, false );
		textureFileName = new char[strlen( name ) + 1];
		strcpy( textureFileName, name );
	}
}

/*
================
StarSphere::UpdateTextureScale

Scales the sphere's texture coordinates by the screen width over the part
of a turn the camera's view spans, in texture widths, once that scale is
more than 2 from the one last applied. The scaled coordinates are made
from the second texture set, which keeps the unscaled ones.
================
*/
// FUNCTION: STBC 0x0058ebe0
void StarSphere::UpdateTextureScale( NiCamera *camera ) {
	if ( camera == NULL ) {
		return;
	}
	NiAVObject *object = niObject;
	NiTriShape *shape = NiDynamicCast( NiTriShape, object );
	if ( shape == NULL ) {
		return;
	}
	const NiFrustum &frustum = camera->GetViewFrustum();
	float scale = g_kIconManager.GetScreenWidth() * 0.6f / ( (float)atan( ( frustum.right - frustum.left ) * 0.5f ) / NI_TWO_PI * textureWidth );
	if ( fabsf( textureScale - scale ) <= 2.0f ) {
		return;
	}
	NiTriShapeData *data = shape->GetShapeData();
	NiPoint2 *textures = data->GetTextures();
	if ( textures != NULL ) {
		unsigned short count = data->GetVertexCount();
		for ( unsigned short i = 0; i < count; i++ ) {
			textures[i] = textures[count + i] * scale;
		}
	}
	shape->GetShapeData()->IncRevisionID();
	textureScale = scale;
}

/*
================
StarSphere::WriteScriptCreate

The first lines of the star sphere's script: its name and its creation.
================
*/
// FUNCTION: STBC 0x0058ed00
bool StarSphere::WriteScriptCreate( FILE *file ) {
	fprintf( file, "\t# Star Sphere \"%s\"\n", GetName() );
	fprintf( file, "\tkThis = App.StarSphere_Create()\n" );
	return true;
}

/*
================
StarSphere::Serialize
================
*/
// FUNCTION: STBC 0x0058ed30
bool StarSphere::Serialize( TGStream *stream ) {
	if ( !BackdropSphere::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( textureWidth );
	return true;
}

/*
================
StarSphere::UnSerialize
================
*/
// FUNCTION: STBC 0x0058ed60
bool StarSphere::UnSerialize( TGStream *stream ) {
	if ( !BackdropSphere::UnSerialize( stream ) ) {
		return false;
	}
	textureWidth = stream->ReadFloat();
	return true;
}
