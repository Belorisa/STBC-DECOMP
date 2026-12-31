/*
===============================================================================

	TGFuzzyTriShape.cpp

	A triangle shape whose vertices fade with the angle between their
	normal and the camera's view: each vertex's alpha is the cosine of
	that angle times the vertex's fuzziness, raised to the fourth power.

===============================================================================
*/

#include <iostream>
#include "TGFuzzyTriShape.h"
#include "NiCamera.h"
#include "NiMatrix3.h"
#include "NiNode.h"	// the unit registers NiNode (its stub at 0x457070, among the unit's own)

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00456da0 _$E91
// FUNCTION: STBC 0x00456db0 _$E90
// FUNCTION: STBC 0x00456dc0 _$E95
// FUNCTION: STBC 0x00456dd0 _$E94
// FUNCTION: STBC 0x00456de0 _$E99
// FUNCTION: STBC 0x00456df0 _$E98
// FUNCTION: STBC 0x00456e30 _$E103
// FUNCTION: STBC 0x00456e40 _$E102
// FUNCTION: STBC 0x00456e50 _$E107
// FUNCTION: STBC 0x00456e60 _$E106
// FUNCTION: STBC 0x00456e70 _$E113
// FUNCTION: STBC 0x00456e80 _$E112
// FUNCTION: STBC 0x00456ea0 _$E127
// FUNCTION: STBC 0x00456eb0 _$E126
// FUNCTION: STBC 0x00456ec0 _$E137
// FUNCTION: STBC 0x00456ed0 _$E136
// FUNCTION: STBC 0x00456ee0 _$E141
// FUNCTION: STBC 0x00456ef0 _$E140
// FUNCTION: STBC 0x00456f00 _$E148
// FUNCTION: STBC 0x00456f10 _$E147
// FUNCTION: STBC 0x00456f20 _$E152
// FUNCTION: STBC 0x00456f30 _$E151
// FUNCTION: STBC 0x00456f40 _$E158
// FUNCTION: STBC 0x00456f50 _$E157
// FUNCTION: STBC 0x00456fd0 _$E163
// FUNCTION: STBC 0x00456fe0 _$E162
// FUNCTION: STBC 0x00456ff0 _$E170
// FUNCTION: STBC 0x00457000 _$E169
// FUNCTION: STBC 0x00457010 _$E184
// FUNCTION: STBC 0x00457020 _$E183
// FUNCTION: STBC 0x00457050 _$E195
// FUNCTION: STBC 0x00457060 _$E194
// FUNCTION: STBC 0x00457070 _$E199
// FUNCTION: STBC 0x00457080 _$E198
// FUNCTION: STBC 0x00457090 _$E203
// FUNCTION: STBC 0x004570a0 _$E202
// FUNCTION: STBC 0x004570b0 _$E210
// FUNCTION: STBC 0x004570c0 _$E209

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00456cc0 _$E36
// FUNCTION: STBC 0x00456cd0 _$E33
// FUNCTION: STBC 0x00456ce0 _$E35
// FUNCTION: STBC 0x00456cf0 _$E34
// FUNCTION: STBC 0x00456d00 _$E42
// FUNCTION: STBC 0x00456d10 _$E39
// FUNCTION: STBC 0x00456d20 _$E41
// FUNCTION: STBC 0x00456d30 _$E40

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x00457030 _$E189
// FUNCTION: STBC 0x00457040 _$E188

// std::ctype<unsigned short>::id (<string>, through <iostream>).
// FUNCTION: STBC 0x00456d70 _$E225
// FUNCTION: STBC 0x00456d90 _$E224

// The run-time type's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x004566e0 _$E216
// FUNCTION: STBC 0x004566f0 _$E212
// FUNCTION: STBC 0x00456710 _$E215
// FUNCTION: STBC 0x00456720 _$E213

// DATA: STBC 0x00980ae8 ?rtti@TGFuzzyTriShape@@2VNiRTTI@@B
const NiRTTI TGFuzzyTriShape::rtti( "TGFuzzyTriShape", &NiTriShape::rtti );

/*
================
TGFuzzyTriShape::RegisterLoader
================
*/
// FUNCTION: STBC 0x00456740 ?RegisterLoader@TGFuzzyTriShape@@SAHXZ
NiImplementRegister( TGFuzzyTriShape )

/*
================
TGFuzzyTriShape::TGFuzzyTriShape

A shape over new data made of the arrays.
================
*/
// FUNCTION: STBC 0x00456890 ??0TGFuzzyTriShape@@QAE@GPAVNiPoint3@@0PAVNiColorA@@PAVNiPoint2@@GPAG@Z
TGFuzzyTriShape::TGFuzzyTriShape( unsigned short vertexCount_, NiPoint3 *vertices_, NiPoint3 *normals_, NiColorA *colors_,
								  NiPoint2 *textures_, unsigned short triangleCount_, unsigned short *triList_ ) :
	NiTriShape( vertexCount_, vertices_, normals_, colors_, textures_, triangleCount_, triList_ ),
	fuzziness( NULL ) {
}

/*
================
TGFuzzyTriShape::TGFuzzyTriShape
================
*/
// FUNCTION: STBC 0x004568e0 ??0TGFuzzyTriShape@@QAE@PAVNiTriShapeData@@@Z
TGFuzzyTriShape::TGFuzzyTriShape( NiTriShapeData *data ) : NiTriShape( data ), fuzziness( NULL ) {
}

/*
================
TGFuzzyTriShape::CreateClone
================
*/
// FUNCTION: STBC 0x00456910
NiObject *TGFuzzyTriShape::CreateClone() {
	TGFuzzyTriShape *clone = new TGFuzzyTriShape( NULL );
	CopyMembers( clone );
	return clone;
}

/*
================
TGFuzzyTriShape::CreateFromStream

Creates the shape and loads it.
================
*/
// FUNCTION: STBC 0x00456980
void TGFuzzyTriShape::CreateFromStream( NiStream &stream, NiObject *&object ) {
	TGFuzzyTriShape *shape = new TGFuzzyTriShape( NULL );
	stream.SetLoadRecord( new NiTriShape::LinkRecord );
	shape->LoadBinary( stream );
	object = shape;
}

/*
================
TGFuzzyTriShape::CopyMembers

The clone gets no fuzziness: it allocates its own when it is first drawn.
================
*/
// FUNCTION: STBC 0x00456aa0
void TGFuzzyTriShape::CopyMembers( TGFuzzyTriShape *dest ) {
	NiTriShape::CopyMembers( dest );
}

/*
================
TGFuzzyTriShape::LoadBinary
================
*/
// FUNCTION: STBC 0x00456ab0
void TGFuzzyTriShape::LoadBinary( NiStream &stream ) {
	NiTriShape::LoadBinary( stream );
}

/*
================
TGFuzzyTriShape::LinkObject
================
*/
// FUNCTION: STBC 0x00456ac0
void TGFuzzyTriShape::LinkObject( NiStream &stream ) {
	NiTriShape::LinkObject( stream );
}

/*
================
TGFuzzyTriShape::RegisterStreamables
================
*/
// FUNCTION: STBC 0x00456ad0
bool TGFuzzyTriShape::RegisterStreamables( NiStream &stream ) {
	return NiTriShape::RegisterStreamables( stream );
}

/*
================
TGFuzzyTriShape::SaveBinary
================
*/
// FUNCTION: STBC 0x00456ae0
void TGFuzzyTriShape::SaveBinary( NiStream &stream ) {
	NiTriShape::SaveBinary( stream );
}

/*
================
TGFuzzyTriShape::IsEqual
================
*/
// FUNCTION: STBC 0x00456af0
bool TGFuzzyTriShape::IsEqual( NiObject *object ) {
	return NiTriShape::IsEqual( object );
}

/*
================
TGFuzzyTriShape::AllocateFuzziness

Frees the values and allocates one per vertex, each 1.
================
*/
// FUNCTION: STBC 0x00456b00
void TGFuzzyTriShape::AllocateFuzziness() {
	delete [] fuzziness;
	fuzziness = NULL;
	unsigned short count = GetVertexCount();
	if ( count > 0 ) {
		fuzziness = new float[count];
		for ( unsigned short i = 0; i < count; i++ ) {
			fuzziness[i] = 1.0f;
		}
	}
}

/*
================
TGFuzzyTriShape::OnPreDisplay

Sets each vertex's alpha from the angle between its normal and the
camera's view, before the shape is drawn. A shape without normals or
colours is drawn as it is.
================
*/
// FUNCTION: STBC 0x00456b70
void TGFuzzyTriShape::OnPreDisplay( NiCamera *camera ) {
	NiPoint3 *normals = GetShapeData()->GetNormals();
	NiColorA *colors = GetShapeData()->GetColors();
	if ( normals != NULL && colors != NULL ) {
		if ( fuzziness == NULL ) {
			AllocateFuzziness();
		}
		// the direction towards the camera, in model space
		NiPoint3 toCamera = -camera->GetWorldDirection();
		toCamera = toCamera * GetWorldRotate();
		int count = GetVertexCount();
		for ( int i = 0; i < count; i++ ) {
			// written out twice: retail stores the local and the colour from the FPU and loads the local back (0x456C37)
			float alpha = ( toCamera * normals[i] ) * fuzziness[i];
			colors[i].a = ( toCamera * normals[i] ) * fuzziness[i];
			if ( alpha > 0.0f ) {
				if ( alpha < 1.0f ) {
					alpha = alpha * alpha;
					colors[i].a = alpha * alpha;
				} else {
					colors[i].a = 1.0f;
				}
			} else {
				colors[i].a = 0.0f;
			}
		}
		GetShapeData()->IncRevisionID();
	}
	NiTriShape::OnPreDisplay( camera );
}
