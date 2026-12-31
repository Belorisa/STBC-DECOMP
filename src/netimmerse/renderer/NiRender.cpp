// NiRender.cpp -- the abstract renderer

#include "NiRTLib.h"
// these two first, as in Gamebryo 1.2.2's NiRenderer.cpp: retail registers NiAVObject (0x7E34E0) ahead of
// NiRawImageData (0x7E34F0), which NiRender.h alone brings in before it
#include "NiAccumulator.h"
#include "NiAVObject.h"
#include "NiRender.h"
#include "NiStream.h"
#include "NiImage.h"
#include "NiNode.h"
#include "NiSortedObject.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007e3480 _$E56
// FUNCTION: STBC 0x007e3490 _$E60
// FUNCTION: STBC 0x007e34a0 _$E80
// FUNCTION: STBC 0x007e34b0 _$E84
// FUNCTION: STBC 0x007e34c0 _$E88
// FUNCTION: STBC 0x007e34d0 _$E92
// FUNCTION: STBC 0x007e34e0 _$E98
// FUNCTION: STBC 0x007e34f0 _$E109
// FUNCTION: STBC 0x007e3500 _$E123
// FUNCTION: STBC 0x007e3510 _$E128
// FUNCTION: STBC 0x007e35d0 _$E137
// FUNCTION: STBC 0x007e3620 _$E141

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007e3460 _$E164
// FUNCTION: STBC 0x007e3340 _$E17
// FUNCTION: STBC 0x007e3360 _$E15
// FUNCTION: STBC 0x007e3370 _$E23
// FUNCTION: STBC 0x007e3390 _$E21

// FUNCTION: STBC 0x007e2a00 _$E150
// FUNCTION: STBC 0x007e2a20 _$E147
// DATA: STBC 0x9A1720 ?rtti@NiRender@@2VNiRTTI@@B
const NiRTTI NiRender::rtti( "NiRender", &NiObject::rtti );

/*
================
NiRender::RegisterLoader
================
*/
// FUNCTION: STBC 0x7E2A40 ?RegisterLoader@NiRender@@SAHXZ
NiImplementRegister( NiRender )

// Defined after RegisterLoader: its initialisers follow RegisterLoader in retail (0x7E2B90),
// and its exit guard is bit 1 of a byte of its own (0x9A16ED).
// FUNCTION: STBC 0x007e2b90 _$E156
// FUNCTION: STBC 0x007e2bd0 _$E153
// DATA: STBC 0x9A16F0 ?allRenderers@NiRender@@2V?$NiTList@PAVNiRender@@@@A
NiTList<NiRender *> NiRender::allRenderers( 2 );

// Its .bss follows the class's rtti (0x9A1720), before NiNode's.
// DATA: STBC 0x9A1740 ?errorString@NiRender@@2PADA
char NiRender::errorString[256];

/*
================
NiRender::NiRender

Adds the renderer to the list of live ones.
================
*/
// FUNCTION: STBC 0x7E2C40
NiRender::NiRender() {
	sorter = NULL;
	allRenderers.AddTail( this );
}

/*
================
NiRender::~NiRender

Drops the renderer from the images and from the list of live ones.
================
*/
// FUNCTION: STBC 0x7E2DA0
NiRender::~NiRender() {
	NiImage::DeleteRendererFromPreloadList( this );
	allRenderers.Remove( this );
}

/*
================
NiRender::SortObject
================
*/
// FUNCTION: STBC 0x7E2EB0
bool NiRender::SortObject( NiAVObject *geometry ) {
	if ( sorter && sorter->RegisterObject( geometry ) ) {
		return true;
	}
	return false;
}

/*
================
NiRender::BeginPaint
================
*/
// FUNCTION: STBC 0x7E2ED0
void NiRender::BeginPaint( NiCamera *camera ) {
}

/*
================
NiRender::EndPaint
================
*/
// FUNCTION: STBC 0x7E2EE0
void NiRender::EndPaint() {
}

/*
================
NiRender::RemoveEffect
================
*/
// FUNCTION: STBC 0x7E2EF0
void NiRender::RemoveEffect( NiDynamicEffect *effect ) {
	NiTListIterator pos = allRenderers.GetHeadPos();
	NiRender *render = NULL;
	while ( ( render = allRenderers.GetNext( pos ) ) != 0 ) {
		render->PurgeEffect( effect );
	}
}

/*
================
NiRender::RemoveGeometryData
================
*/
// FUNCTION: STBC 0x7E2F20
void NiRender::RemoveGeometryData( NiGeometryData *data ) {
	NiTListIterator pos = allRenderers.GetHeadPos();
	NiRender *render = NULL;
	while ( ( render = allRenderers.GetNext( pos ) ) != 0 ) {
		render->PurgeGeometryData( data );
	}
}

/*
================
NiRender::MapWindowPointToBufferPoint
================
*/
// FUNCTION: STBC 0x7E2F50
bool NiRender::MapWindowPointToBufferPoint( unsigned int x, unsigned int y, float &bufferX, float &bufferY ) {
	unsigned int width = GetBackbufferWidth();
	unsigned int height = GetBackbufferHeight();
	if ( width && height ) {
		bufferX = (float)x / (float)width;
		bufferY = 1.0f - (float)y / (float)height;
		return true;
	}
	return false;
}

/*
================
NiRender::DrawDrawable

Draws a sorted object with its geometry's own properties and lights and no
sorter, then puts back the renderer's.
================
*/
// FUNCTION: STBC 0x7E2FD0
void NiRender::DrawDrawable( NiCamera *camera, NiDrawableItem *object ) {
	NiPointer<NiAccumulator> savedSorter = sorter;
	sorter = 0;
	NiPointer<NiDynamicEffectState> savedEffects = GetEffectState();
	SetEffectState( object->GetGeometry()->GetEffectState() );
	NiPointer<NiPropertyState> savedProperties = GetPropertyState();
	SetPropertyState( object->GetGeometry()->GetPropertyState() );

	object->DisplaySorted( camera );

	SetPropertyState( savedProperties );
	SetEffectState( savedEffects );
	sorter = savedSorter;
}

/*
================
NiRender::CreateFromStream
================
*/
// FUNCTION: STBC 0x7E31B0
void NiRender::CreateFromStream( NiStream &stream, NiObject *&object ) {
}

/*
================
NiRender::LoadBinary
================
*/
// FUNCTION: STBC 0x7E31C0
void NiRender::LoadBinary( NiStream &stream ) {
	NiObject::LoadBinary( stream );
}

/*
================
NiRender::LinkObject
================
*/
// FUNCTION: STBC 0x7E31D0
void NiRender::LinkObject( NiStream &stream ) {
	NiObject::LinkObject( stream );
}

/*
================
NiRender::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7E31E0
bool NiRender::RegisterStreamables( NiStream &stream ) {
	return NiObject::RegisterStreamables( stream );
}

/*
================
NiRender::SaveBinary
================
*/
// FUNCTION: STBC 0x7E31F0
void NiRender::SaveBinary( NiStream &stream ) {
	NiObject::SaveBinary( stream );
}

/*
================
NiRender::IsEqual
================
*/
// FUNCTION: STBC 0x7E3200
bool NiRender::IsEqual( NiObject *object ) {
	return NiObject::IsEqual( object );
}

/*
================
NiRender::GetViewerStrings
================
*/
// FUNCTION: STBC 0x7E3210
void NiRender::GetViewerStrings( NiTArray<char *> *strings ) {
	NiObject::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
}

/*
================
NiRender::PushScreenPolyTransform

Releases the lights of the object drawn last.
================
*/
// FUNCTION: STBC 0x7E3310
void NiRender::PushScreenPolyTransform( bool orthographic ) {
	effectState = 0;
}
