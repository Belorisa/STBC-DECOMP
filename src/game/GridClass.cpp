/*
===============================================================================

	GridClass.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "GridClass.h"
#include "TGEventHandlerTable.h"
#include "NiMatrix3.h"
#include "SetClass.h"
#include "SetManager.h"
#include "CameraObjectClass.h"
#include "TGStream.h"
#include "ImageManagerClass.h"
#include "NiLines.h"
#include "NiLinesData.h"
#include "NiBound.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00499d90 _$E469
// FUNCTION: STBC 0x00499db0 _$E468

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00499730 _$E32
// FUNCTION: STBC 0x00499740 _$E29
// FUNCTION: STBC 0x00499750 _$E31
// FUNCTION: STBC 0x00499760 _$E30
// FUNCTION: STBC 0x00499770 _$E38
// FUNCTION: STBC 0x00499780 _$E35
// FUNCTION: STBC 0x00499790 _$E37
// FUNCTION: STBC 0x004997a0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004997b0 _$E68
// FUNCTION: STBC 0x004997c0 _$E67
// FUNCTION: STBC 0x004997d0 _$E72
// FUNCTION: STBC 0x004997e0 _$E71
// FUNCTION: STBC 0x004997f0 _$E76
// FUNCTION: STBC 0x00499800 _$E75
// FUNCTION: STBC 0x00499810 _$E80
// FUNCTION: STBC 0x00499820 _$E79
// FUNCTION: STBC 0x00499830 _$E84
// FUNCTION: STBC 0x00499840 _$E83
// FUNCTION: STBC 0x00499850 _$E88
// FUNCTION: STBC 0x00499860 _$E87
// FUNCTION: STBC 0x00499870 _$E110
// FUNCTION: STBC 0x00499880 _$E109
// FUNCTION: STBC 0x00499890 _$E117
// FUNCTION: STBC 0x004998a0 _$E116
// FUNCTION: STBC 0x004998b0 _$E130
// FUNCTION: STBC 0x004998c0 _$E129
// FUNCTION: STBC 0x004998d0 _$E135
// FUNCTION: STBC 0x004998e0 _$E134
// FUNCTION: STBC 0x004998f0 _$E142
// FUNCTION: STBC 0x00499900 _$E141
// FUNCTION: STBC 0x00499910 _$E146
// FUNCTION: STBC 0x00499920 _$E145
// FUNCTION: STBC 0x00499930 _$E150
// FUNCTION: STBC 0x00499940 _$E149
// FUNCTION: STBC 0x00499950 _$E157
// FUNCTION: STBC 0x00499960 _$E156
// FUNCTION: STBC 0x00499970 _$E167
// FUNCTION: STBC 0x00499980 _$E166
// FUNCTION: STBC 0x00499990 _$E171
// FUNCTION: STBC 0x004999a0 _$E170
// FUNCTION: STBC 0x004999b0 _$E176
// FUNCTION: STBC 0x004999c0 _$E175
// FUNCTION: STBC 0x004999d0 _$E188
// FUNCTION: STBC 0x004999e0 _$E187
// FUNCTION: STBC 0x004999f0 _$E192
// FUNCTION: STBC 0x00499a00 _$E191
// FUNCTION: STBC 0x00499a10 _$E196
// FUNCTION: STBC 0x00499a20 _$E195
// FUNCTION: STBC 0x00499a30 _$E203
// FUNCTION: STBC 0x00499a40 _$E202
// FUNCTION: STBC 0x00499a50 _$E207
// FUNCTION: STBC 0x00499a60 _$E206
// FUNCTION: STBC 0x00499a70 _$E213
// FUNCTION: STBC 0x00499a80 _$E212
// FUNCTION: STBC 0x00499a90 _$E217
// FUNCTION: STBC 0x00499aa0 _$E216
// FUNCTION: STBC 0x00499ab0 _$E221
// FUNCTION: STBC 0x00499ac0 _$E220
// FUNCTION: STBC 0x00499ad0 _$E225
// FUNCTION: STBC 0x00499ae0 _$E224
// FUNCTION: STBC 0x00499af0 _$E229
// FUNCTION: STBC 0x00499b00 _$E228
// FUNCTION: STBC 0x00499b10 _$E233
// FUNCTION: STBC 0x00499b20 _$E232
// FUNCTION: STBC 0x00499b30 _$E237
// FUNCTION: STBC 0x00499b40 _$E236
// FUNCTION: STBC 0x00499b50 _$E241
// FUNCTION: STBC 0x00499b60 _$E240
// FUNCTION: STBC 0x00499b70 _$E245
// FUNCTION: STBC 0x00499b80 _$E244
// FUNCTION: STBC 0x00499b90 _$E249
// FUNCTION: STBC 0x00499ba0 _$E248
// FUNCTION: STBC 0x00499bb0 _$E253
// FUNCTION: STBC 0x00499bc0 _$E252
// FUNCTION: STBC 0x00499bd0 _$E258
// FUNCTION: STBC 0x00499be0 _$E257
// FUNCTION: STBC 0x00499bf0 _$E262
// FUNCTION: STBC 0x00499c00 _$E261
// FUNCTION: STBC 0x00499c10 _$E267
// FUNCTION: STBC 0x00499c20 _$E266
// FUNCTION: STBC 0x00499c30 _$E271
// FUNCTION: STBC 0x00499c40 _$E270
// FUNCTION: STBC 0x00499c50 _$E275
// FUNCTION: STBC 0x00499c60 _$E274
// FUNCTION: STBC 0x00499c70 _$E279
// FUNCTION: STBC 0x00499c80 _$E278
// FUNCTION: STBC 0x00499c90 _$E283
// FUNCTION: STBC 0x00499ca0 _$E282
// FUNCTION: STBC 0x00499cb0 _$E288
// FUNCTION: STBC 0x00499cc0 _$E287
// FUNCTION: STBC 0x00499cd0 _$E292
// FUNCTION: STBC 0x00499ce0 _$E291
// FUNCTION: STBC 0x00499cf0 _$E296
// FUNCTION: STBC 0x00499d00 _$E295
// FUNCTION: STBC 0x00499d10 _$E300
// FUNCTION: STBC 0x00499d20 _$E299
// FUNCTION: STBC 0x00499d30 _$E306
// FUNCTION: STBC 0x00499d40 _$E305
// FUNCTION: STBC 0x00499d50 _$E311
// FUNCTION: STBC 0x00499d60 _$E310
// FUNCTION: STBC 0x00499d70 _$E316
// FUNCTION: STBC 0x00499d80 _$E315
// FUNCTION: STBC 0x00499dc0 _$E320
// FUNCTION: STBC 0x00499dd0 _$E319
// FUNCTION: STBC 0x00499de0 _$E325
// FUNCTION: STBC 0x00499df0 _$E324
// FUNCTION: STBC 0x00499e00 _$E329
// FUNCTION: STBC 0x00499e10 _$E328
// FUNCTION: STBC 0x00499e20 _$E333
// FUNCTION: STBC 0x00499e30 _$E332
// FUNCTION: STBC 0x00499e40 _$E338
// FUNCTION: STBC 0x00499e50 _$E337
// FUNCTION: STBC 0x00499e60 _$E342
// FUNCTION: STBC 0x00499e70 _$E341
// FUNCTION: STBC 0x00499e80 _$E347
// FUNCTION: STBC 0x00499e90 _$E346
// FUNCTION: STBC 0x00499ea0 _$E351
// FUNCTION: STBC 0x00499eb0 _$E350
// FUNCTION: STBC 0x00499ec0 _$E355
// FUNCTION: STBC 0x00499ed0 _$E354
// FUNCTION: STBC 0x00499ee0 _$E360
// FUNCTION: STBC 0x00499ef0 _$E359
// FUNCTION: STBC 0x00499f00 _$E365
// FUNCTION: STBC 0x00499f10 _$E364
// FUNCTION: STBC 0x00499f20 _$E369
// FUNCTION: STBC 0x00499f30 _$E368
// FUNCTION: STBC 0x00499f40 _$E373
// FUNCTION: STBC 0x00499f50 _$E372
// FUNCTION: STBC 0x00499f60 _$E377
// FUNCTION: STBC 0x00499f70 _$E376
// FUNCTION: STBC 0x00499f80 _$E381
// FUNCTION: STBC 0x00499f90 _$E380
// FUNCTION: STBC 0x00499fa0 _$E385
// FUNCTION: STBC 0x00499fb0 _$E384
// FUNCTION: STBC 0x00499fc0 _$E389
// FUNCTION: STBC 0x00499fd0 _$E388
// FUNCTION: STBC 0x00499fe0 _$E393
// FUNCTION: STBC 0x00499ff0 _$E392
// FUNCTION: STBC 0x0049a000 _$E397
// FUNCTION: STBC 0x0049a010 _$E396
// FUNCTION: STBC 0x0049a020 _$E402
// FUNCTION: STBC 0x0049a030 _$E401
// FUNCTION: STBC 0x0049a040 _$E406
// FUNCTION: STBC 0x0049a050 _$E405
// FUNCTION: STBC 0x0049a060 _$E411
// FUNCTION: STBC 0x0049a070 _$E410
// FUNCTION: STBC 0x0049a080 _$E416
// FUNCTION: STBC 0x0049a090 _$E415
// FUNCTION: STBC 0x0049a0a0 _$E446
// FUNCTION: STBC 0x0049a0b0 _$E445
// FUNCTION: STBC 0x0049a0c0 _$E451
// FUNCTION: STBC 0x0049a0d0 _$E450
// FUNCTION: STBC 0x0049a0e0 _$E455
// FUNCTION: STBC 0x0049a0f0 _$E454

// The handler table's dynamic initialiser, the registration of its exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x00498c50 _$E461
// FUNCTION: STBC 0x00498c60 _$E457
// FUNCTION: STBC 0x00498c70 _$E460
// FUNCTION: STBC 0x00498c80 _$E458
// DATA: STBC 0x009832e8
TGEventHandlerTable GridClass::classHandlers;

/*
================
GridClass::AddToSet

Adds the object to the set's list of its class type, and to those of its
base classes.
================
*/
// FUNCTION: STBC 0x00498ca0
void GridClass::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_GRID );
		ObjectClass::AddToSet( set );
	}
}

/*
================
GridClass::RemoveFromSet
================
*/
// FUNCTION: STBC 0x00498cd0
void GridClass::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_GRID );
		ObjectClass::RemoveFromSet( set );
	}
}

/*
================
GridClass::GetClassObjects

The set's grids and their number; NULL and 0 when there are none.
================
*/
// FUNCTION: STBC 0x00498d00
GridClass **GridClass::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (GridClass **)set->objectTable.GetObjects( CT_GRID, count );
	}
	*count = 0;
	return NULL;
}

/*
================
GridClass::GetNumClassObjects

The number of the set's objects of the class.
================
*/
// FUNCTION: STBC 0x00498d30
int GridClass::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_GRID );
	}
	return 0;
}

/*
================
GridClass::GetObjectByID

The grid with the ID in the set, or among every object when the set is
NULL; NULL when it is not a grid.
================
*/
// FUNCTION: STBC 0x00498d50
GridClass *GridClass::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_GRID ) ) {
			return (GridClass *)object;
		}
		return NULL;
	}
	return (GridClass *)set->GetClassObject( CT_GRID, id );
}

/*
================
GridClass::GetObject

The object of the class and name in the set, or in any set when the set
is NULL, the last set first.
================
*/
// FUNCTION: STBC 0x00498dc0
GridClass *GridClass::GetObject( SetClass *set, char *name ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_GRID, name );
		}
		return (GridClass *)object;
	}
	return (GridClass *)set->GetClassObject( CT_GRID, name );
}

/*
================
GridClass::GridClass

A grid of 1250-unit lines, 5 apart; neither hailable nor scannable, and
it collides with nothing.
================
*/
// FUNCTION: STBC 0x00498e20
GridClass::GridClass( long id ) : ObjectClass( id ) {
	SetCollisionFlags( ObjectClass::CFB_NO_COLLISIONS );
	lineLength = 1250;
	step = 5;
	SetHailable( false );
	SetScannable( false );
}

/*
================
GridClass::GetObjType
================
*/
// FUNCTION: STBC 0x00498e90
int GridClass::GetObjType( void ) {
	return CT_GRID;
}

/*
================
GridClass::IsTypeOf
================
*/
// FUNCTION: STBC 0x00498ea0
bool GridClass::IsTypeOf( int type ) {
	if ( type == CT_GRID ) {
		return true;
	}
	return ObjectClass::IsTypeOf( type );
}

/*
================
GridClass::GetClassName
================
*/
// FUNCTION: STBC 0x00498f00
char *GridClass::GetClassName( void ) {
	return "GridClass";
}

/*
================
GridClass::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x00498f10
char *GridClass::GetSwigTypeName( void ) {
	return "_p_GridClass";
}

/*
================
GridClass::GetPythonClassName
================
*/
// FUNCTION: STBC 0x00498f20
char *GridClass::GetPythonClassName( void ) {
	return "GridClassPtr";
}

/*
================
GridClass::GetClassHandlers
================
*/
// FUNCTION: STBC 0x00498f30
TGEventHandlerTable *GridClass::GetClassHandlers( void ) {
	return &classHandlers;
}

/*
================
GridClass::~GridClass
================
*/
// FUNCTION: STBC 0x00498f70
GridClass::~GridClass( void ) {
}

/*
================
GridClass::Create

A new grid whose step makes its 125 lines span the line length.
================
*/
// FUNCTION: STBC 0x00498f80
GridClass *GridClass::Create( void ) {
	GridClass *grid = new GridClass;
	grid->step = grid->lineLength / 125;
	grid->CreateLines();
	return grid;
}

/*
================
GridClass::CreateLines

Builds the grid's lines: 125 pairs of lines lineLength long, one along X
and one along Y, step apart, white and untextured, as the object's model.
================
*/
// FUNCTION: STBC 0x00498fd0
void GridClass::CreateLines( void ) {
	NiPoint3 *vertices = new NiPoint3[500];
	NiPoint2 *textures = new NiPoint2[500];
	NiColorA *colors = new NiColorA[500];
	unsigned char *flags = new unsigned char[500];

	float x = 0.0f;
	float y = 0.0f;
	for ( int i = 0; i < 125; i++ ) {
		vertices[i * 4].x = 0.0f;
		vertices[i * 4].y = y;
		vertices[i * 4].z = 0.0f;
		vertices[i * 4 + 1].x = (float)GetLineLength();
		vertices[i * 4 + 1].y = y;
		vertices[i * 4 + 1].z = 0.0f;
		vertices[i * 4 + 2].x = x;
		vertices[i * 4 + 2].y = 0.0f;
		vertices[i * 4 + 2].z = 0.0f;
		vertices[i * 4 + 3].x = x;
		vertices[i * 4 + 3].y = (float)GetLineLength();
		vertices[i * 4 + 3].z = 0.0f;

		flags[i * 4] = true;
		flags[i * 4 + 1] = false;
		flags[i * 4 + 2] = true;
		flags[i * 4 + 3] = false;

		colors[i * 4].r = 1.0f;
		colors[i * 4].g = 1.0f;
		colors[i * 4].b = 1.0f;
		colors[i * 4 + 1].r = 1.0f;
		colors[i * 4 + 1].g = 1.0f;
		colors[i * 4 + 1].b = 1.0f;
		colors[i * 4 + 2].r = 1.0f;
		colors[i * 4 + 2].g = 1.0f;
		colors[i * 4 + 2].b = 1.0f;
		colors[i * 4 + 3].r = 1.0f;
		colors[i * 4 + 3].g = 1.0f;
		colors[i * 4 + 3].b = 1.0f;

		textures[i * 4].x = 0.0f;
		textures[i * 4].y = 0.0f;
		textures[i * 4 + 1].x = 0.0f;
		textures[i * 4 + 1].y = 0.0f;
		textures[i * 4 + 2].x = 0.0f;
		textures[i * 4 + 2].y = 0.0f;
		textures[i * 4 + 3].x = 0.0f;
		textures[i * 4 + 3].y = 0.0f;

		x += GetStep();
		y += GetStep();
	}

	NiLines *lines = new NiLines( 500, vertices, colors, textures, flags );
	SetNiObject( lines );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	lines->AttachProperty( vertexColor );

	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetAmbientColor( NiColor( 1.0f, 1.0f, 1.0f ) );
	material->SetDiffuseColor( NiColor( 1.0f, 1.0f, 1.0f ) );
	lines->AttachProperty( material );

	NiTextureProperty *texture = new NiTextureProperty;
	texture->SetImage( g_kImageManager.GetImage( "data/Textures/White.tga", true, true ) );
	lines->AttachProperty( texture );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	lines->AttachProperty( textureMode );

	lines->UpdateProperties();
}

/*
================
GridClass::Update

Follows the containing set's active camera.
================
*/
// FUNCTION: STBC 0x00499380
void GridClass::Update( float time ) {
	if ( GetContainingSet() != NULL ) {
		CameraObjectClass *camera = GetContainingSet()->GetActiveCamera();
		if ( camera != NULL ) {
			// UpdatePosition takes a non-const point (its SWIG signature)
			UpdatePosition( (NiPoint3 *)&camera->GetWorldLocation() );
		}
	}
	ObjectClass::Update( time );
}

/*
================
GridClass::GetLines
================
*/
// FUNCTION: STBC 0x004993c0
NiLines *GridClass::GetLines( void ) {
	return NiDynamicCast( NiLines, GetNiObject() );
}

/*
================
GridClass::UpdatePosition

Moves the lines to the step nearest below the point, the grid centered on
it, with a bound of radius 50 around the point.
================
*/
// FUNCTION: STBC 0x00499400
void GridClass::UpdatePosition( NiPoint3 *position ) {
	NiLines *lines = GetLines();
	NiLinesData *data = lines->GetLinesData();
	int stepSize = step;
	int count = data->GetVertexCount();
	NiPoint3 *vertices = data->GetVertices();
	float x = position->x;
	float y = position->y;
	int length = lineLength;
	x = x - (int)x % stepSize - length / 2;
	y = y - (int)y % stepSize - length / 2;
	float startX = x;
	float startY = y;
	for ( int i = 0; i < count / 4; i++ ) {
		vertices[i * 4].x = startX;
		vertices[i * 4].y = y;
		vertices[i * 4].z = 0.0f;
		vertices[i * 4 + 1].x = startX + length;
		vertices[i * 4 + 1].y = y;
		vertices[i * 4 + 1].z = 0.0f;
		vertices[i * 4 + 2].x = x;
		vertices[i * 4 + 2].y = startY;
		vertices[i * 4 + 2].z = 0.0f;
		vertices[i * 4 + 3].x = x;
		vertices[i * 4 + 3].y = startY + length;
		vertices[i * 4 + 3].z = 0.0f;
		x += stepSize;
		y += stepSize;
	}

	NiBound bound;
	bound.SetRadius( 50.0f );
	bound.SetCenter( *position );
	lines->GetLinesData()->GetBound() = bound;
}

/*
================
GridClass::GetPlaneIntersection

Where the ray from the origin along the direction meets the grid's plane;
the rotation's third column is the plane's normal (name invented).
================
*/
// FUNCTION: STBC 0x00499590 ?GetPlaneIntersection@GridClass@@QAE?AVNiPoint3@@V2@0@Z
// PARKED: register: the two dot products of the line load the normal's x first, retail the argument's x (the operand sort reads symbol numbers: point.x must be numbered before direction.x, origin.x and center.x, point.y and point.z after direction's and origin's and before center's)
NiPoint3 GridClass::GetPlaneIntersection( NiPoint3 origin, NiPoint3 direction ) {
	// The plane's normal, and at the end the point where the line crosses the plane.
	NiPoint3 point( 0.0f, 0.0f, 1.0f );
	point = point * NiMatrix3( GetWorldRotation() );
	NiPoint3 center = GetWorldLocation();
	float planeDistance = -( center * point );
	float denominator = planeDistance + point * direction;
	if ( denominator == 0.0f ) {
		denominator = 1e-06f;
	}
	float t = -( point * origin ) / denominator;
	point.x = direction.x * t + origin.x;
	point.y = direction.y * t + origin.y;
	point.z = direction.z * t + origin.z;
	return point;
}

/*
================
GridClass::Serialize
================
*/
// FUNCTION: STBC 0x004996b0
bool GridClass::Serialize( TGStream *stream ) {
	if ( !ObjectClass::Serialize( stream ) ) {
		return false;
	}
	stream->WriteLong( lineLength );
	stream->WriteLong( step );
	return true;
}

/*
================
GridClass::UnSerialize

Reads the line length and step and builds the lines again.
================
*/
// FUNCTION: STBC 0x004996f0
bool GridClass::UnSerialize( TGStream *stream ) {
	if ( !ObjectClass::UnSerialize( stream ) ) {
		return false;
	}
	lineLength = stream->ReadLong();
	step = stream->ReadLong();
	CreateLines();
	return true;
}
