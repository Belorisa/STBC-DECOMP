// NiBezierSkinController.cpp -- skinning of Bezier meshes

#include "NiRTLib.h"
#include "NiBezierSkinController.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00834ff0 _$E17
// FUNCTION: STBC 0x00835010 _$E15
// FUNCTION: STBC 0x00835020 _$E23
// FUNCTION: STBC 0x00835040 _$E21
// FUNCTION: STBC 0x00835050 _$E159

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00834c20 _$E150
// FUNCTION: STBC 0x00834c40 _$E147
// FUNCTION: STBC 0x00835070 _$E56
// FUNCTION: STBC 0x00835080 _$E60
// FUNCTION: STBC 0x00835090 _$E69
// FUNCTION: STBC 0x008350a0 _$E84
// FUNCTION: STBC 0x008350b0 _$E88
// FUNCTION: STBC 0x008350c0 _$E92
// FUNCTION: STBC 0x008350d0 _$E98
// FUNCTION: STBC 0x008350e0 _$E103
// FUNCTION: STBC 0x008350f0 _$E107
// FUNCTION: STBC 0x00835100 _$E119
// FUNCTION: STBC 0x00835110 _$E123
// FUNCTION: STBC 0x00835120 _$E127
// FUNCTION: STBC 0x00835130 _$E131
// FUNCTION: STBC 0x00835140 _$E136
// FUNCTION: STBC 0x00835150 _$E140
// FUNCTION: STBC 0x00835170 _$E144

// DATA: STBC 0x9B2FE8 ?rtti@NiBezierSkinController@@2VNiRTTI@@B
const NiRTTI NiBezierSkinController::rtti( "NiBezierSkinController", &NiSkinController::rtti );

/*
================
NiBezierSkinController::RegisterLoader
================
*/
// FUNCTION: STBC 0x834C60 ?RegisterLoader@NiBezierSkinController@@SAHXZ
NiImplementRegister( NiBezierSkinController )

/*
================
NiBezierSkinController::GetMaxVertexCount
================
*/
// FUNCTION: STBC 0x834DB0
unsigned short NiBezierSkinController::GetMaxVertexCount() const {
	return ( (NiBezierMesh *)target )->GetVertexCount();
}

/*
================
NiBezierSkinController::AllocateClone
================
*/
// FUNCTION: STBC 0x834DC0
NiSkinController *NiBezierSkinController::AllocateClone() {
	return new NiBezierSkinController;
}

/*
================
NiBezierSkinController::Update

Deforms the mesh's control vertices, then has the mesh rebuild its
patches and its bound.
================
*/
// FUNCTION: STBC 0x834E70
void NiBezierSkinController::Update( float time ) {
	if ( !DontDoUpdate( time ) ) {
		lastTime = time;

		NiBezierMesh *mesh = (NiBezierMesh *)target;
		NiPoint3 *vertices = mesh->GetVertices();
		Deform( vertices );
		mesh->PlaceEdgePoints();
		mesh->Retessellate();
		mesh->UpdateWorldBound();
	}
}

/*
================
NiBezierSkinController::CreateFromStream
================
*/
// FUNCTION: STBC 0x834EC0
void NiBezierSkinController::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiBezierSkinController *controller = new NiBezierSkinController;
	stream.SetLoadRecord( new NiBezierSkinController::LinkRecord );
	controller->LoadBinary( stream );
	object = controller;
}

/*
================
NiBezierSkinController::LoadBinary
================
*/
// FUNCTION: STBC 0x834FA0
void NiBezierSkinController::LoadBinary( NiStream &stream ) {
	NiSkinController::LoadBinary( stream );
}

/*
================
NiBezierSkinController::LinkObject
================
*/
// FUNCTION: STBC 0x834FB0
void NiBezierSkinController::LinkObject( NiStream &stream ) {
	NiSkinController::LinkObject( stream );
}

/*
================
NiBezierSkinController::RegisterStreamables

Quirk: calls NiTimeController's, past NiSkinController's, so the bones
are not registered.
================
*/
// FUNCTION: STBC 0x834FC0
bool NiBezierSkinController::RegisterStreamables( NiStream &stream ) {
	return NiTimeController::RegisterStreamables( stream );
}

/*
================
NiBezierSkinController::SaveBinary
================
*/
// FUNCTION: STBC 0x834FD0
void NiBezierSkinController::SaveBinary( NiStream &stream ) {
	NiSkinController::SaveBinary( stream );
}

/*
================
NiBezierSkinController::IsEqual
================
*/
// FUNCTION: STBC 0x834FE0
bool NiBezierSkinController::IsEqual( NiObject *object ) {
	return NiSkinController::IsEqual( object );
}
