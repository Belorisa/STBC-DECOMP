// NiRender.cpp -- the abstract renderer

#include "NiRTLib.h"
#include "NiRender.h"
#include "NiStream.h"
#include "NiImage.h"
#include "NiAVObject.h"
#include "NiSortedObject.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007e3480 _$E37
// FUNCTION: STBC 0x007e3490 _$E41
// FUNCTION: STBC 0x007e34a0 _$E65
// FUNCTION: STBC 0x007e34b0 _$E69
// FUNCTION: STBC 0x007e34c0 _$E73
// FUNCTION: STBC 0x007e34d0 _$E77
// FUNCTION: STBC 0x007e34e0 _$E99
// FUNCTION: STBC 0x007e34f0 _$E48
// FUNCTION: STBC 0x007e3500 _$E61
// FUNCTION: STBC 0x007e3510 _$E104
// FUNCTION: STBC 0x007e35d0 _$E191
// FUNCTION: STBC 0x007e3620 _$E207

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007e3460 _$E240
// FUNCTION: STBC 0x007e3340 _$E17
// FUNCTION: STBC 0x007e3360 _$E15
// FUNCTION: STBC 0x007e3370 _$E23
// FUNCTION: STBC 0x007e3390 _$E21

// FUNCTION: STBC 0x007e2a00 _$E227
// FUNCTION: STBC 0x007e2a20 _$E224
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
// FUNCTION: STBC 0x007e2b90 _$E233
// FUNCTION: STBC 0x007e2bd0 _$E230
// DATA: STBC 0x9A16F0 ?allRenderers@NiRender@@2V?$NiTList@PAVNiRender@@@@A
NiTList<NiRender *> NiRender::allRenderers( 2 );

/*
================
NiRender::NiRender

Adds the renderer to the list of live ones.
================
*/
// FUNCTION: STBC 0x7E2C40
// PARKED: instructions match but for the operand order of the address that clears the last list item's next link in the inlined NiTList::Block constructor ([ebx+ecx-8] in retail, [ecx+ebx-8] here); no spelling of the store changed it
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
	NiRender *render;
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
	NiRender *render;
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
	SetEffectState( object->geometry->GetEffectState() );
	NiPointer<NiPropertyState> savedProperties = GetPropertyState();
	SetPropertyState( object->geometry->GetPropertyState() );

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
