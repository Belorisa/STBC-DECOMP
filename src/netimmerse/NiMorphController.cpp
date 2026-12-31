// NiMorphController.cpp -- morphing between vertex sets

#include "NiRTLib.h"
#include <string.h>

// in the order of retail's initialisers (.CRT$XCU run of this unit)
#include "NiAVObject.h"
#include "NiMorphKey.h"
#include "NiMorphController.h"
#include "NiBound.h"
#include "NiTriShape.h"
#include "NiMorpherController.h"
#include "NiLinPosKey.h"
#include "NiBezPosKey.h"
#include "NiTCBPosKey.h"
#include "NiLinRotKey.h"
#include "NiBezRotKey.h"
#include "NiTCBRotKey.h"
#include "NiEulerRotKey.h"
#include "NiLinFloatKey.h"
#include "NiBezFloatKey.h"
#include "NiLinColorKey.h"
#include "NiBaryMorphKey.h"
#include "NiCubicMorphKey.h"
#include "NiBezierSkinController.h"
#include "NiBezierTriangle.h"
#include "NiBezierTriangle2.h"
#include "NiBezierTriangle3.h"
#include "NiBezierTriangle4.h"
#include "NiBezierRectangle.h"
#include "NiBezierRectangle2.h"
#include "NiBezierRectangle3.h"
#include "NiBezierCylinder.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007a97e0 _$E72
// FUNCTION: STBC 0x007a97f0 _$E71
// FUNCTION: STBC 0x007a9800 _$E76
// FUNCTION: STBC 0x007a9810 _$E75
// FUNCTION: STBC 0x007a9840 _$E80
// FUNCTION: STBC 0x007a9850 _$E79
// FUNCTION: STBC 0x007a9860 _$E84
// FUNCTION: STBC 0x007a9870 _$E83
// FUNCTION: STBC 0x007a9880 _$E88
// FUNCTION: STBC 0x007a9890 _$E87
// FUNCTION: STBC 0x007a98a0 _$E94
// FUNCTION: STBC 0x007a98b0 _$E93
// FUNCTION: STBC 0x007a98c0 _$E103
// FUNCTION: STBC 0x007a98d0 _$E102
// FUNCTION: STBC 0x007a98e0 _$E106
// FUNCTION: STBC 0x007a98f0 _$E105
// FUNCTION: STBC 0x007a9900 _$E109
// FUNCTION: STBC 0x007a9910 _$E108
// FUNCTION: STBC 0x007a9950 _$E113
// FUNCTION: STBC 0x007a9960 _$E112
// FUNCTION: STBC 0x007a99a0 _$E127
// FUNCTION: STBC 0x007a99b0 _$E126
// FUNCTION: STBC 0x007a99c0 _$E137
// FUNCTION: STBC 0x007a99d0 _$E136
// FUNCTION: STBC 0x007a99e0 _$E141
// FUNCTION: STBC 0x007a99f0 _$E140
// FUNCTION: STBC 0x007a9a00 _$E148
// FUNCTION: STBC 0x007a9a10 _$E147
// FUNCTION: STBC 0x007a9a20 _$E152
// FUNCTION: STBC 0x007a9a30 _$E151
// FUNCTION: STBC 0x007a9a40 _$E158
// FUNCTION: STBC 0x007a9a50 _$E157
// FUNCTION: STBC 0x007a9a60 _$E162
// FUNCTION: STBC 0x007a9a70 _$E161
// FUNCTION: STBC 0x007a9a80 _$E166
// FUNCTION: STBC 0x007a9a90 _$E165
// FUNCTION: STBC 0x007a9aa0 _$E180
// FUNCTION: STBC 0x007a9ab0 _$E179
// FUNCTION: STBC 0x007a9ac0 _$E183
// FUNCTION: STBC 0x007a9ad0 _$E182
// FUNCTION: STBC 0x007a9ae0 _$E186
// FUNCTION: STBC 0x007a9af0 _$E185
// FUNCTION: STBC 0x007a9b00 _$E189
// FUNCTION: STBC 0x007a9b10 _$E188
// FUNCTION: STBC 0x007a9b20 _$E198
// FUNCTION: STBC 0x007a9b30 _$E197
// FUNCTION: STBC 0x007a9b40 _$E201
// FUNCTION: STBC 0x007a9b50 _$E200
// FUNCTION: STBC 0x007a9b60 _$E204
// FUNCTION: STBC 0x007a9b70 _$E203
// FUNCTION: STBC 0x007a9b80 _$E207
// FUNCTION: STBC 0x007a9b90 _$E206
// FUNCTION: STBC 0x007a9ba0 _$E211
// FUNCTION: STBC 0x007a9bb0 _$E210
// FUNCTION: STBC 0x007a9bc0 _$E214
// FUNCTION: STBC 0x007a9bd0 _$E213
// FUNCTION: STBC 0x007a9be0 _$E217
// FUNCTION: STBC 0x007a9bf0 _$E216
// FUNCTION: STBC 0x007a9c00 _$E225
// FUNCTION: STBC 0x007a9c10 _$E224
// FUNCTION: STBC 0x007a9c20 _$E228
// FUNCTION: STBC 0x007a9c30 _$E227
// FUNCTION: STBC 0x007a9c40 _$E231
// FUNCTION: STBC 0x007a9c50 _$E230
// FUNCTION: STBC 0x007a9c60 _$E234
// FUNCTION: STBC 0x007a9c70 _$E233
// FUNCTION: STBC 0x007a9c80 _$E238
// FUNCTION: STBC 0x007a9c90 _$E237
// FUNCTION: STBC 0x007a9ca0 _$E243
// FUNCTION: STBC 0x007a9cb0 _$E242
// FUNCTION: STBC 0x007a9cc0 _$E247
// FUNCTION: STBC 0x007a9cd0 _$E246
// FUNCTION: STBC 0x007a9ce0 _$E251
// FUNCTION: STBC 0x007a9cf0 _$E250
// FUNCTION: STBC 0x007a9d00 _$E256
// FUNCTION: STBC 0x007a9d10 _$E255
// FUNCTION: STBC 0x007a9d20 _$E260
// FUNCTION: STBC 0x007a9d30 _$E259
// FUNCTION: STBC 0x007a9d40 _$E264
// FUNCTION: STBC 0x007a9d50 _$E263
// FUNCTION: STBC 0x007a9d60 _$E272
// FUNCTION: STBC 0x007a9d70 _$E271
// FUNCTION: STBC 0x007a9d80 _$E276
// FUNCTION: STBC 0x007a9d90 _$E275
// FUNCTION: STBC 0x007a9da0 _$E280
// FUNCTION: STBC 0x007a9db0 _$E279
// FUNCTION: STBC 0x007a9dc0 _$E284
// FUNCTION: STBC 0x007a9dd0 _$E283
// FUNCTION: STBC 0x007a9de0 _$E292
// FUNCTION: STBC 0x007a9df0 _$E291
// FUNCTION: STBC 0x007a9e00 _$E296
// FUNCTION: STBC 0x007a9e10 _$E295
// FUNCTION: STBC 0x007a9e20 _$E300
// FUNCTION: STBC 0x007a9e30 _$E299
// FUNCTION: STBC 0x007a9e40 _$E304
// FUNCTION: STBC 0x007a9e50 _$E303

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x007a97b0 _$E323
// FUNCTION: STBC 0x007a97d0 _$E322
// FUNCTION: STBC 0x007a9730 _$E17
// FUNCTION: STBC 0x007a9740 _$E14
// FUNCTION: STBC 0x007a9750 _$E16
// FUNCTION: STBC 0x007a9760 _$E15
// FUNCTION: STBC 0x007a9770 _$E23
// FUNCTION: STBC 0x007a9780 _$E20
// FUNCTION: STBC 0x007a9790 _$E22
// FUNCTION: STBC 0x007a97a0 _$E21

// FUNCTION: STBC 0x007a82f0 _$E310
// FUNCTION: STBC 0x007a8300 _$E306
// FUNCTION: STBC 0x007a8320 _$E309
// FUNCTION: STBC 0x007a8330 _$E307
// DATA: STBC 0x9A0558 ?rtti@NiMorphController@@2VNiRTTI@@B
const NiRTTI NiMorphController::rtti( "NiMorphController", &NiTimeController::rtti );

/*
================
NiMorphController::RegisterLoader
================
*/
// FUNCTION: STBC 0x7A8350 ?RegisterLoader@NiMorphController@@SAHXZ
NiImplementRegister( NiMorphController )

/*
================
NiMorphController::GetController

The first NiMorphController of the target's controllers.
================
*/
// FUNCTION: STBC 0x7A84A0
NiMorphController *NiMorphController::GetController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		NiMorphController *morphController = NiDynamicCast( NiMorphController, controller );
		if ( morphController ) {
			return morphController;
		}
	}
	return 0;
}

/*
================
NiMorphController::NiMorphController

No vertex sets and no keys yet.
================
*/
// FUNCTION: STBC 0x7A84F0
NiMorphController::NiMorphController() {
	SetUnknown10( true );
	numTargets = 0;
	numVertices = 0;
	numKeys = 0;
	lastIndex = 0;
	morphBound = 0;
	keys = 0;
	targets = 0;
	type = NiFloatKey::NOINTERP;
	triBasedTarget = false;
}

/*
================
NiMorphController::~NiMorphController

Morph keys own arrays of their own, which their destructor frees.
================
*/
// FUNCTION: STBC 0x7A8530
NiMorphController::~NiMorphController() {
	unsigned int i;
	if ( targets ) {
		for ( i = 0; i < numTargets; i++ ) {
			delete [] targets[i];
		}
		delete [] targets;
	}

	if ( keys ) {
		if ( type == NiFloatKey::BARYKEY ) {
			for ( i = 0; i < numKeys; i++ ) {
				delete (NiBaryMorphKey *)keys[i];
			}
		} else {
			for ( i = 0; i < numKeys; i++ ) {
				delete keys[i];
			}
		}
		delete [] keys;
	}

	delete morphBound;
}

/*
================
NiMorphController::CalculateMorphBound
================
*/
// FUNCTION: STBC 0x7A8640
void NiMorphController::CalculateMorphBound() {
	ComputeMorphBound();
}

/*
================
NiMorphController::PostLinkObject
================
*/
// FUNCTION: STBC 0x7A8650
void NiMorphController::PostLinkObject() {
	CalculateMorphBound();
}

/*
================
NiMorphController::SetTarget

Notes whether the new target is an NiTriBasedGeom, then rebuilds the
bound.
================
*/
// FUNCTION: STBC 0x7A8660
void NiMorphController::SetTarget( NiObjectNET *target_ ) {
	if ( NiIsKindOf( NiTriBasedGeom, target_ ) ) {
		triBasedTarget = true;
	} else {
		assert( NiIsKindOf( NiBezierMesh, target_ ) );
		triBasedTarget = false;
	}
	NiTimeController::SetTarget( target_ );
	CalculateMorphBound();
}

/*
================
NiMorphController::SetKeys

The key times bound the controller's time.
================
*/
// FUNCTION: STBC 0x7A86C0
void NiMorphController::SetKeys( NiFloatKey **keys_, unsigned int numKeys_, NiFloatKey::KeyType keyType_ ) {
	if ( !keys_ || !numKeys_ ) {
		numKeys = 0;
		keys = 0;
		type = NiFloatKey::NOINTERP;
		return;
	}

	numKeys = numKeys_;
	keys = keys_;
	type = keyType_;
	loKeyTime = keys[0]->GetTime();
	hiKeyTime = keys[numKeys - 1]->GetTime();
}

/*
================
NiMorphController::SetTargets
================
*/
// FUNCTION: STBC 0x7A8710
void NiMorphController::SetTargets( NiPoint3 **targets_, unsigned int numTargets_, unsigned int numVertices_ ) {
	if ( !targets_ || !numTargets_ ) {
		numTargets = 0;
		numVertices = 0;
		targets = 0;
		return;
	}

	numTargets = numTargets_;
	numVertices = numVertices_;
	targets = targets_;
	ComputeMorphBound();
}

/*
================
NiMorphController::Update

Morphs the target at the scaled time. An NiTriBasedGeom's model data is
marked changed; an NiBezierMesh, the other kind of target, rebuilds its
edge points, its patches and its bound.
================
*/
// FUNCTION: STBC 0x7A8750
void NiMorphController::Update( float time ) {
	if ( !keys || DontDoUpdate( time ) ) {
		return;
	}

	// morph keys weight offsets from the first vertex set
	if ( GetUnknown10() && type == NiFloatKey::BARYKEY ) {
		SetUnknown10( false );
		for ( unsigned int i = 1; i < numTargets; i++ ) {
			for ( unsigned int j = 0; j < numVertices; j++ ) {
				targets[i][j] -= targets[0][j];
			}
		}
	}

	if ( !morphBound ) {
		ComputeMorphBound();
	}

	float scaledTime = ComputeScaledTime( time );
	GenMorphInterp( scaledTime );

	if ( triBasedTarget ) {
		NiTriBasedGeom *geom = (NiTriBasedGeom *)target;
		if ( GetUpdateNormals() && geom->GetNormals() ) {
			geom->CalculateNormals();
		}
		geom->GetModelDataPointer()->IncRevisionID();
	} else {
		NiBezierMesh *mesh = (NiBezierMesh *)target;
		mesh->PlaceEdgePoints();
		mesh->Retessellate();
		mesh->UpdateWorldBound();
	}
}

/*
================
NiMorphController::GenMorphInterp

Morphs the target's vertices to the time (statements as the debug copy,
AnimOnly.exe 0x4960F9): finds the keys around it
(starting from the pair of the previous call), takes the target weights
between them, and sums the weighted targets. Morph keys keep target 0 as
the base; the other keys start from zero.
================
*/
// FUNCTION: STBC 0x7A8880
void NiMorphController::GenMorphInterp( float time ) {
	if ( numKeys < 2 ) {
		return;
	}

	unsigned int next;
	float nextTime;
	float lastTime;
	if ( keys[0]->GetTime() >= time ) {
		lastIndex = 0;
		next = 1;
		lastTime = keys[0]->GetTime();
		nextTime = keys[1]->GetTime();
	} else if ( keys[numKeys - 1]->GetTime() <= time ) {
		lastIndex = numKeys - 2;
		next = numKeys - 1;
		lastTime = keys[lastIndex]->GetTime();
		nextTime = keys[next]->GetTime();
	} else {
		if ( keys[lastIndex]->GetTime() > time ) {
			lastIndex = 0;
			next = 1;
		} else {
			next = lastIndex + 1;
		}
		lastTime = keys[lastIndex]->GetTime();
		nextTime = keys[next]->GetTime();
		for ( ; next <= numKeys - 1; next++ ) {
			nextTime = keys[next]->GetTime();
			if ( time < nextTime ) {
				break;
			}
			lastIndex++;
			lastTime = nextTime;
		}
		assert( nextTime != lastTime );
	}

	float t = ( time - lastTime ) / ( nextTime - lastTime );
	float *weights;
	if ( type == NiFloatKey::BARYKEY ) {
		weights = NiBaryMorphKey::InterpolateValues( t, (NiBaryMorphKey *)keys[lastIndex], (NiBaryMorphKey *)keys[next], numTargets );
	} else {
		// AnimOnly.exe, NiMorphController.cpp line 242
		assert( type == NiFloatKey::CUBICKEY );
		weights = NiCubicMorphKey::InterpolateValues( t, keys[lastIndex], keys[next], numTargets );
	}

	unsigned short vertexCount;
	NiPoint3 *vertices;
	if ( triBasedTarget ) {
		NiTriBasedGeom *geom = (NiTriBasedGeom *)target;
		vertexCount = geom->GetVertexCount();
		vertices = geom->GetVertices();
	} else {
		NiBezierMesh *mesh = (NiBezierMesh *)target;
		vertexCount = mesh->GetVertexCount();
		vertices = mesh->GetVertices();
	}

	unsigned int first;	// the first target summed (name invented)
	unsigned short j;
	if ( type == NiFloatKey::BARYKEY ) {
		for ( j = 0; j < vertexCount; j++ ) {
			vertices[j] = targets[0][j];
		}
		first = 1;
	} else {
		for ( j = 0; j < vertexCount; j++ ) {
			vertices[j] = NiPoint3::ZERO;
		}
		first = 0;
	}
	for ( unsigned int i = first; i < numTargets; i++ ) {
		for ( j = 0; j < vertexCount; j++ ) {
			vertices[j] += weights[i] * targets[i][j];
		}
	}

	delete [] weights;
}

/*
================
NiMorphController::ComputeMorphBound

Rebuilds the bound: the target morphed at each key's time, the bounds of
its vertices merged. An NiTriBasedGeom takes the result as its model
bound.
================
*/
// FUNCTION: STBC 0x7A8AE0
void NiMorphController::ComputeMorphBound() {
	if ( !keys || !target ) {
		return;
	}

	if ( !morphBound ) {
		morphBound = new NiBound;
	}
	for ( unsigned int i = 0; i < numKeys; i++ ) {
		GenMorphInterp( keys[i]->GetTime() );

		unsigned short vertexCount;
		NiPoint3 *vertices;
		if ( triBasedTarget ) {
			NiTriBasedGeom *geom = (NiTriBasedGeom *)target;
			vertexCount = geom->GetVertexCount();
			vertices = geom->GetVertices();
		} else {
			NiBezierMesh *mesh = (NiBezierMesh *)target;
			vertexCount = mesh->GetVertexCount();
			vertices = mesh->GetVertices();
		}

		NiBound keyBound;
		keyBound.ComputeFromData( vertexCount, vertices );
		if ( i == 0 ) {
			*morphBound = keyBound;
		} else {
			morphBound->Merge( &keyBound );
		}
	}

	if ( triBasedTarget ) {
		( (NiTriBasedGeom *)target )->SetModelBound( *morphBound );
	}
}

/*
================
NiMorphController::CreateClone
================
*/
// FUNCTION: STBC 0x7A8C20
NiObject *NiMorphController::CreateClone() {
	NiMorphController *clone = new NiMorphController;
	CopyMembers( clone );
	return clone;
}

/*
================
NiMorphController::CopyMembers

The clone gets copies of the keys, the vertex sets and the bound.
================
*/
// FUNCTION: STBC 0x7A8C80
void NiMorphController::CopyMembers( NiMorphController *dest ) {
	NiTimeController::CopyMembers( dest );

	dest->numTargets = numTargets;
	dest->numVertices = numVertices;
	dest->numKeys = numKeys;
	dest->type = type;

	dest->keys = new NiFloatKey *[numKeys];
	assert( dest->keys );
	NiFloatKey::CopyFunction copy = NiFloatKey::GetCopyFunction( type );
	assert( copy );
	unsigned int i;
	for ( i = 0; i < numKeys; i++ ) {
		dest->keys[i] = copy( keys[i], numTargets );
	}

	dest->targets = new NiPoint3 *[numTargets];
	assert( dest->targets );
	for ( i = 0; i < numTargets; i++ ) {
		dest->targets[i] = new NiPoint3[numVertices];
		assert( dest->targets[i] );
		memcpy( dest->targets[i], targets[i], numVertices * sizeof( NiPoint3 ) );
	}

	dest->morphBound = new NiBound;
	assert( dest->morphBound );
	*dest->morphBound = *morphBound;
}

/*
================
NiMorphController::CreateFromStream

A file of the old format holds the controller itself: it is loaded, then
converted at once to an NiMorpherController over an NiMorphData. Its keys
become TCB keys holding the weight of each target: a morph key's own value
for the target, or, for the keys that name a target, one for that target
and zero for the others. The new controller takes the old one's flags,
timing and, once the old one is released, nothing else.
================
*/
// FUNCTION: STBC 0x7A8DD0
void NiMorphController::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiMorphController *controller = new NiMorphController;
	stream.SetLoadRecord( new NiMorphController::LinkRecord );
	controller->LoadBinary( stream );

	unsigned int numTargets_;
	unsigned int numVertices_;
	NiPoint3 **oldTargets = controller->GetTargetVerts( numTargets_, numVertices_ );
	unsigned int numKeys_;
	NiFloatKey::KeyType oldKeyType;
	NiFloatKey **oldKeys = controller->GetMorphKeys( numKeys_, oldKeyType, numTargets_ );
	// AnimOnly.exe, NiMorphController.cpp line 424
	assert( oldKeyType == NiFloatKey::BARYKEY || oldKeyType == NiFloatKey::CUBICKEY );

	bool relative = oldKeyType == NiFloatKey::BARYKEY;

	NiMorphData *data = new NiMorphData;
	NiMorphData::MorphTarget *morphTargets = new NiMorphData::MorphTarget[numTargets_];
	for ( unsigned int i = 0; i < numTargets_; i++ ) {
		NiPoint3 *verts = new NiPoint3[numVertices_];
		for ( unsigned int j = 0; j < numVertices_; j++ ) {
			verts[j] = oldTargets[i][j];
		}
		morphTargets[i].ReplaceTargetVerts( verts );

		NiFloatKey **newKeys = new NiFloatKey *[numKeys_];
		if ( relative ) {
			for ( j = 0; j < numKeys_; j++ ) {
				NiBaryMorphKey *key = (NiBaryMorphKey *)oldKeys[j];
				newKeys[j] = new NiTCBFloatKey( key->GetTime(), key->GetValues()[i], key->GetTension(), key->GetContinuity(), key->GetBias() );
			}
		} else {
			for ( j = 0; j < numKeys_; j++ ) {
				NiTCBFloatKey *key = (NiTCBFloatKey *)oldKeys[j];
				float weight = 0.0f;
				if ( (unsigned int)( oldKeys[j]->GetValue() + 0.5f ) == i ) {
					weight = 1.0f;
				}
				newKeys[j] = new NiTCBFloatKey( key->GetTime(), weight, key->GetTension(), key->GetContinuity(), key->GetBias() );
			}
		}
		NiFloatKey::FillDerivedValuesFunction fill = NiFloatKey::GetFillDerivedFunction( NiFloatKey::TCBKEY );
		fill( newKeys, numKeys_, 0 );
		morphTargets[i].ReplaceAnim( newKeys, numKeys_, NiFloatKey::TCBKEY );
	}
	data->SetRelativeTargets( relative );
	data->ReplaceTargets( morphTargets, numTargets_, numVertices_ );

	NiMorpherController *morpher = new NiMorpherController( data );
	morpher->SetUpdateNormals( controller->GetUpdateNormals() );
	morpher->SetAnimType( controller->GetAnimType() );
	morpher->SetCycleType( controller->GetCycleType() );
	morpher->SetFrequency( controller->GetFrequency() );
	morpher->SetPhase( controller->GetPhase() );
	morpher->SetBeginKeyTime( controller->GetBeginKeyTime() );
	morpher->SetEndKeyTime( controller->GetEndKeyTime() );
	object = morpher;
	NiObject::LinkRecord *record = (NiObject::LinkRecord *)stream.GetLoadRecord();
	stream.ChangeHashObject( record->linkID, object );
	delete controller;
}

/*
================
NiMorphController::LoadBinary

The counts, the bound, the keys (each read by the function of their
type, with one value per target) and the vertex sets. Only files older
than 3.05 hold this controller. The locals keep their original Hungarian
names, which the debug copy's asserts give (ppKeys, derived, pVerts) and
whose hashes give its /Od frame order (AnimOnly.exe 0x497039).
================
*/
// FUNCTION: STBC 0x7A9280
void NiMorphController::LoadBinary( NiStream &stream ) {
	assert( strcmp( stream.GetFileVersion(), "3.05" ) < 0 );
	NiTimeController::LoadBinary( stream );

	unsigned int uiNumTargets;
	NiStreamLoadBinary( stream, uiNumTargets );
	unsigned int uiNumVertsPerTarget;
	NiStreamLoadBinary( stream, uiNumVertsPerTarget );
	unsigned int uiNumKeys;
	NiStreamLoadBinary( stream, uiNumKeys );

	morphBound = new NiBound;
	assert( morphBound );
	morphBound->LoadBinary( stream );

	NiFloatKey::KeyType eType;
	NiStreamLoadEnum( stream, eType );
	type = eType;

	NiFloatKey **ppKeys = new NiFloatKey *[uiNumKeys];
	assert( ppKeys );
	NiFloatKey::CreateFunction cf = NiFloatKey::GetCreateFunction( type );
	unsigned int uiI;
	for ( uiI = 0; uiI < uiNumKeys; uiI++ ) {
		ppKeys[uiI] = cf( stream, uiNumTargets );
	}
	NiFloatKey::FillDerivedValuesFunction derived = NiFloatKey::GetFillDerivedFunction( eType );
	assert( derived );
	derived( ppKeys, uiNumKeys, uiNumTargets );
	SetKeys( ppKeys, uiNumKeys, eType );

	NiPoint3 **pVerts = new NiPoint3 *[uiNumTargets];
	assert( pVerts );
	for ( uiI = 0; uiI < uiNumTargets; uiI++ ) {
		pVerts[uiI] = new NiPoint3[uiNumVertsPerTarget];
		assert( pVerts[uiI] );
		for ( unsigned int uiJ = 0; uiJ < uiNumVertsPerTarget; uiJ++ ) {
			pVerts[uiI][uiJ].LoadBinary( stream );
		}
	}
	SetTargets( pVerts, uiNumTargets, uiNumVertsPerTarget );
}

/*
================
NiMorphController::LinkObject

Notes whether the linked target is an NiTriBasedGeom.
================
*/
// FUNCTION: STBC 0x7A9450
void NiMorphController::LinkObject( NiStream &stream ) {
	NiTimeController::LinkObject( stream );
	if ( NiIsKindOf( NiTriBasedGeom, target ) ) {
		triBasedTarget = true;
	} else {
		assert( NiIsKindOf( NiBezierMesh, target ) );
		triBasedTarget = false;
	}
}

/*
================
NiMorphController::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7A9490
bool NiMorphController::RegisterStreamables( NiStream &stream ) {
	return NiTimeController::RegisterStreamables( stream );
}

/*
================
NiMorphController::SaveBinary

As LoadBinary reads it; a controller without a bound saves an empty one
at the origin, which it keeps.
================
*/
// FUNCTION: STBC 0x7A94A0
void NiMorphController::SaveBinary( NiStream &stream ) {
	NiTimeController::SaveBinary( stream );
	NiStreamSaveBinary( stream, numTargets );
	NiStreamSaveBinary( stream, numVertices );
	NiStreamSaveBinary( stream, numKeys );

	if ( !morphBound ) {
		morphBound = new NiBound;
		assert( morphBound );
		morphBound->SetCenter( NiPoint3::ZERO );
		morphBound->SetRadius( 0.0f );
	}
	morphBound->SaveBinary( stream );

	NiStreamSaveEnum( stream, type );
	NiFloatKey::SaveFunction saveFunc = NiFloatKey::GetSaveFunction( type );	// (name invented; fits the /Od frame order)
	unsigned int i;
	for ( i = 0; i < numKeys; i++ ) {
		saveFunc( stream, keys[i], numTargets );
	}

	for ( i = 0; i < numTargets; i++ ) {
		for ( unsigned int j = 0; j < numVertices; j++ ) {
			targets[i][j].SaveBinary( stream );
		}
	}
}

/*
================
NiMorphController::IsEqual

The two flags, the counts, the bound, the keys and every vertex.
================
*/
// FUNCTION: STBC 0x7A95F0
bool NiMorphController::IsEqual( NiObject *object ) {
	if ( !NiTimeController::IsEqual( object ) ) {
		return false;
	}

	NiMorphController *other = (NiMorphController *)object;	// (name invented; fits the /Od frame order)
	if ( GetUnknown10() != other->GetUnknown10()
		|| GetUpdateNormals() != other->GetUpdateNormals()
		|| numTargets != other->numTargets
		|| numVertices != other->numVertices
		|| numKeys != other->numKeys
		|| type != other->type ) {
		return false;
	}

	if ( *morphBound != *other->morphBound ) {
		return false;
	}

	NiFloatKey::EqualFunction equal = NiFloatKey::GetEqualFunction( type );
	assert( equal );
	unsigned int i;
	for ( i = 0; i < numKeys; i++ ) {
		if ( !equal( keys[i], other->keys[i], numTargets ) ) {
			return false;
		}
	}

	for ( i = 0; i < numTargets; i++ ) {
		for ( unsigned int j = 0; j < numVertices; j++ ) {
			if ( targets[i][j] != other->targets[i][j] ) {
				return false;
			}
		}
	}
	return true;
}
