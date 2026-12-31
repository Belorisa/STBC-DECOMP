// NiMorphData.cpp -- the morph targets of a morphing animation

#include "NiRTLib.h"
#include <assert.h>
#include "NiBaryMorphKey.h"
#include "NiCubicMorphKey.h"
#include "NiLinFloatKey.h"
#include "NiBezFloatKey.h"
#include "NiMorphData.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007aab10 _$E32
// FUNCTION: STBC 0x007aab20 _$E31
// FUNCTION: STBC 0x007aab30 _$E35
// FUNCTION: STBC 0x007aab40 _$E34
// FUNCTION: STBC 0x007aab50 _$E38
// FUNCTION: STBC 0x007aab60 _$E37
// FUNCTION: STBC 0x007aab70 _$E41
// FUNCTION: STBC 0x007aab80 _$E40
// FUNCTION: STBC 0x007aab90 _$E44
// FUNCTION: STBC 0x007aaba0 _$E43
// FUNCTION: STBC 0x007aabb0 _$E47
// FUNCTION: STBC 0x007aabc0 _$E46
// FUNCTION: STBC 0x007aabd0 _$E50
// FUNCTION: STBC 0x007aabe0 _$E49
// FUNCTION: STBC 0x007aabf0 _$E83
// FUNCTION: STBC 0x007aac00 _$E82
// FUNCTION: STBC 0x007aac40 _$E92
// FUNCTION: STBC 0x007aac50 _$E91

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x007aaa60 _$E107
// FUNCTION: STBC 0x007aaa80 _$E106
// FUNCTION: STBC 0x007aaa90 _$E17
// FUNCTION: STBC 0x007aaaa0 _$E14
// FUNCTION: STBC 0x007aaab0 _$E16
// FUNCTION: STBC 0x007aaac0 _$E15
// FUNCTION: STBC 0x007aaad0 _$E23
// FUNCTION: STBC 0x007aaae0 _$E20
// FUNCTION: STBC 0x007aaaf0 _$E22
// FUNCTION: STBC 0x007aab00 _$E21

// FUNCTION: STBC 0x007a9e60 _$E98
// FUNCTION: STBC 0x007a9e70 _$E94
// FUNCTION: STBC 0x007a9e90 _$E97
// FUNCTION: STBC 0x007a9ea0 _$E95
// DATA: STBC 0x9A05D0 ?rtti@NiMorphData@@2VNiRTTI@@B
const NiRTTI NiMorphData::rtti( "NiMorphData", &NiObject::rtti );

/*
================
NiMorphData::RegisterLoader
================
*/
// FUNCTION: STBC 0x7A9EC0 ?RegisterLoader@NiMorphData@@SAHXZ
NiImplementRegister( NiMorphData )

/*
================
NiMorphData::MorphTarget::MorphTarget
================
*/
// FUNCTION: STBC 0x7AA010 ??0MorphTarget@NiMorphData@@QAE@XZ
NiMorphData::MorphTarget::MorphTarget() {
	targetVerts = 0;
	numKeys = 0;
	keyType = NiFloatKey::NOINTERP;
	keys = 0;
	lastIndex = 0;
}

/*
================
NiMorphData::MorphTarget::~MorphTarget
================
*/
// FUNCTION: STBC 0x7AA030 ??1MorphTarget@NiMorphData@@QAE@XZ
NiMorphData::MorphTarget::~MorphTarget() {
	delete [] targetVerts;
	for ( unsigned int i = 0; i < numKeys; i++ ) {
		delete keys[i];
	}
	delete [] keys;
}

/*
================
NiMorphData::MorphTarget::ReplaceAnim
================
*/
// FUNCTION: STBC 0x7AA080
void NiMorphData::MorphTarget::ReplaceAnim( NiFloatKey **keys_, unsigned int numKeys_, NiFloatKey::KeyType keyType_ ) {
	delete [] keys;
	keys = keys_;
	numKeys = numKeys_;
	keyType = keyType_;
	lastIndex = 0;
}

/*
================
NiMorphData::MorphTarget::ReplaceTargetVerts
================
*/
// FUNCTION: STBC 0x7AA0B0
void NiMorphData::MorphTarget::ReplaceTargetVerts( NiPoint3 *targetVerts_ ) {
	delete [] targetVerts;
	targetVerts = targetVerts_;
	lastIndex = 0;
}

/*
================
NiMorphData::NiMorphData
================
*/
// FUNCTION: STBC 0x7AA0D0
NiMorphData::NiMorphData() {
	numTargets = 0;
	numVertsPerTarget = 0;
	targets = 0;
	relativeTargets = false;
}

/*
================
NiMorphData::~NiMorphData
================
*/
// FUNCTION: STBC 0x7AA0F0
NiMorphData::~NiMorphData() {
	delete [] targets;
}

/*
================
NiMorphData::ReplaceTargets
================
*/
// FUNCTION: STBC 0x7AA160
void NiMorphData::ReplaceTargets( MorphTarget *targets_, unsigned int numTargets_, unsigned int numVertsPerTarget_ ) {
	delete [] targets;
	targets = targets_;
	numTargets = numTargets_;
	numVertsPerTarget = numVertsPerTarget_;
}

/*
================
NiMorphData::SetAndAdjustRelativeTargets

Converts the vertices of the targets after the first between offsets from
the first and absolute positions.
================
*/
// FUNCTION: STBC 0x7AA1B0
void NiMorphData::SetAndAdjustRelativeTargets( bool relativeTargets_ ) {
	if ( relativeTargets == relativeTargets_ ) {
		return;
	}
	SetRelativeTargets( relativeTargets_ );
	if ( !targets ) {
		return;
	}

	NiPoint3 *base = targets[0].GetTargetVerts();
	if ( relativeTargets ) {
		for ( unsigned int i = 1; i < numTargets; i++ ) {
			NiPoint3 *verts = targets[i].GetTargetVerts();
			for ( unsigned int j = 0; j < numVertsPerTarget; j++ ) {
				verts[j] -= base[j];
			}
		}
	} else {
		for ( unsigned int i = 1; i < numTargets; i++ ) {
			NiPoint3 *verts = targets[i].GetTargetVerts();
			for ( unsigned int j = 0; j < numVertsPerTarget; j++ ) {
				verts[j] += base[j];
			}
		}
	}
}

/*
================
NiMorphData::CreateClone
================
*/
// FUNCTION: STBC 0x7AA2C0
NiObject *NiMorphData::CreateClone() {
	return this;
}

/*
================
NiMorphData::CopyMembers

Never called: the clone is the data itself (the assert: AnimOnly.exe 0x4985CB).
================
*/
// FUNCTION: STBC 0x7AA2D0
void NiMorphData::CopyMembers( NiMorphData *dest ) {
	assert( false );
}

/*
================
NiMorphData::CreateFromStream
================
*/
// FUNCTION: STBC 0x7AA2E0
void NiMorphData::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiMorphData *data = new NiMorphData;
	stream.SetLoadRecord( new NiMorphData::LinkRecord );
	data->LoadBinary( stream );
	object = data;
}

/*
================
NiMorphData::LoadBinary

The counts and the relative flag, then per target its keys (a count, a
type, the keys) and its vertices.
================
*/
// FUNCTION: STBC 0x7AA3A0
void NiMorphData::LoadBinary( NiStream &stream ) {
	NiObject::LoadBinary( stream );

	NiStreamLoadBinary( stream, numTargets );
	NiStreamLoadBinary( stream, numVertsPerTarget );
	unsigned char relative;
	NiStreamLoadBinary( stream, relative );
	relativeTargets = ( relative == true );

	assert( numTargets && numVertsPerTarget );
	targets = new MorphTarget[numTargets];
	for ( unsigned int i = 0; i < numTargets; i++ ) {
		unsigned int numKeys;
		NiStreamLoadBinary( stream, numKeys );
		NiFloatKey::KeyType keyType;
		NiStreamLoadEnum( stream, keyType );

		NiFloatKey::CreateFunction create = NiFloatKey::GetCreateFunction( keyType );
		NiFloatKey **keys = new NiFloatKey *[numKeys];
		for ( unsigned int j = 0; j < numKeys; j++ ) {
			keys[j] = create( stream, numTargets );
		}
		NiFloatKey::FillDerivedValuesFunction derived = NiFloatKey::GetFillDerivedFunction( keyType );
		derived( keys, numKeys, 0 );
		targets[i].ReplaceAnim( keys, numKeys, keyType );

		NiPoint3 *verts = new NiPoint3[numVertsPerTarget];
		for ( j = 0; j < numVertsPerTarget; j++ ) {
			verts[j].LoadBinary( stream );
		}
		targets[i].ReplaceTargetVerts( verts );
	}
}

/*
================
NiMorphData::LinkObject
================
*/
// FUNCTION: STBC 0x7AA5A0
void NiMorphData::LinkObject( NiStream &stream ) {
	NiObject::LinkObject( stream );
}

/*
================
NiMorphData::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7AA5B0
bool NiMorphData::RegisterStreamables( NiStream &stream ) {
	return NiObject::RegisterStreamables( stream );
}

/*
================
NiMorphData::SaveBinary
================
*/
// FUNCTION: STBC 0x7AA5C0
void NiMorphData::SaveBinary( NiStream &stream ) {
	NiObject::SaveBinary( stream );

	NiStreamSaveBinary( stream, numTargets );
	NiStreamSaveBinary( stream, numVertsPerTarget );
	unsigned char relative = relativeTargets;
	NiStreamSaveBinary( stream, relative );

	for ( unsigned int i = 0; i < numTargets; i++ ) {
		unsigned int numKeys = targets[i].GetNumKeys();
		NiFloatKey::KeyType keyType = targets[i].GetKeyType();
		NiStreamSaveBinary( stream, numKeys );
		NiStreamSaveEnum( stream, keyType );

		NiFloatKey::SaveFunction save = NiFloatKey::GetSaveFunction( keyType );
		NiFloatKey **keys = targets[i].GetKeys();
		for ( unsigned int j = 0; j < numKeys; j++ ) {
			save( stream, keys[j], numTargets );
		}

		NiPoint3 *verts = targets[i].GetTargetVerts();
		for ( j = 0; j < numVertsPerTarget; j++ ) {
			verts[j].SaveBinary( stream );
		}
	}
}

/*
================
NiMorphData::IsEqual

Written as the SDK's debug NetImmerse 3.1 compiles it (AnimOnly.exe
0x498B04): the per-target accessors, the type's equality test through
NiFloatKey::GetEqualFunction, one index for both inner loops and the
vertices compared by value.
================
*/
// FUNCTION: STBC 0x7AA6F0
bool NiMorphData::IsEqual( NiObject *object ) {
	if ( !NiObject::IsEqual( object ) ) {
		return false;
	}

	NiMorphData *data = (NiMorphData *)object;
	if ( numTargets != data->numTargets || numVertsPerTarget != data->numVertsPerTarget ||
		relativeTargets != data->relativeTargets ) {
		return false;
	}

	for ( unsigned int i = 0; i < numTargets; i++ ) {
		unsigned int morphKeyCount = GetNumKeys( i );	// (name invented; fits the /Od frame order)
		NiFloatKey::KeyType keyType = GetKeyType( i );
		if ( GetNumKeys( i ) != data->GetNumKeys( i ) || GetKeyType( i ) != data->GetKeyType( i ) ) {
			return false;
		}

		NiFloatKey::EqualFunction equal = NiFloatKey::GetEqualFunction( keyType );
		assert( equal );
		unsigned int j;
		for ( j = 0; j < morphKeyCount; j++ ) {
			if ( !equal( targets[i].GetKeyAt( j ), data->targets[i].GetKeyAt( j ), 0 ) ) {
				return false;
			}
		}

		// the vertex array is read and left unused: the vertices are compared
		// one by one through GetTargetVert (AnimOnly.exe 0x498C75)
		NiPoint3 *morphVerts = targets[i].GetTargetVerts();	// (name invented; fits the /Od frame order)
		for ( j = 0; j < numVertsPerTarget; j++ ) {
			if ( targets[i].GetTargetVert( j ) != data->targets[i].GetTargetVert( j ) ) {
				return false;
			}
		}
	}
	return true;
}

/*
================
NiMorphData::GetViewerStrings
================
*/
// FUNCTION: STBC 0x7AA880
void NiMorphData::GetViewerStrings( NiTArray<char *> *strings ) {
	NiObject::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
	strings->Add( NiGetViewerString( "m_uiNumTargets", numTargets ) );
	strings->Add( NiGetViewerString( "m_uiNumVertsPerTarget", numVertsPerTarget ) );
}
