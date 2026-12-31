/*
===============================================================================

	TextureAnimManager.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TextureAnimManager.h"
#include "ImageManagerClass.h"
#include "NiTextureProperty.h"

// The standard streams' initialisers and exit-time destructors (<iostream>),
// and the guard of std::ctype<unsigned short>::id with its exit-time thunk.
// FUNCTION: STBC 0x004f4400 _$E138
// FUNCTION: STBC 0x004f4420 _$E137
// FUNCTION: STBC 0x004f4430 _$E36
// FUNCTION: STBC 0x004f4440 _$E33
// FUNCTION: STBC 0x004f4450 _$E35
// FUNCTION: STBC 0x004f4460 _$E34
// FUNCTION: STBC 0x004f4470 _$E42
// FUNCTION: STBC 0x004f4480 _$E39
// FUNCTION: STBC 0x004f4490 _$E41
// FUNCTION: STBC 0x004f44a0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004f44b0 _$E78
// FUNCTION: STBC 0x004f44c0 _$E77
// FUNCTION: STBC 0x004f44d0 _$E85
// FUNCTION: STBC 0x004f44e0 _$E84
// FUNCTION: STBC 0x004f44f0 _$E99
// FUNCTION: STBC 0x004f4500 _$E98
// FUNCTION: STBC 0x004f4510 _$E104
// FUNCTION: STBC 0x004f4520 _$E103
// FUNCTION: STBC 0x004f4530 _$E108
// FUNCTION: STBC 0x004f4540 _$E107
// FUNCTION: STBC 0x004f4550 _$E112
// FUNCTION: STBC 0x004f4560 _$E111
// FUNCTION: STBC 0x004f4570 _$E116
// FUNCTION: STBC 0x004f4580 _$E115
// FUNCTION: STBC 0x004f4590 _$E121
// FUNCTION: STBC 0x004f45a0 _$E120
// FUNCTION: STBC 0x004f45b0 _$E126
// FUNCTION: STBC 0x004f45c0 _$E125

// The global's constructor and exit-time destructor, with their thunks.
// FUNCTION: STBC 0x004f3ff0 _$E131
// FUNCTION: STBC 0x004f4000 _$E128
// FUNCTION: STBC 0x004f4010 _$E130
// FUNCTION: STBC 0x004f4020 _$E129
// DATA: STBC 0x986938 ?g_kTextureAnimManager@@3VTextureAnimManager@@A
TextureAnimManager g_kTextureAnimManager;

/*
================
TextureAnimContainer::TextureAnimContainer

Copies the name and takes the image of that name, with mipmaps.
================
*/
// FUNCTION: STBC 0x4F3DA0
TextureAnimContainer::TextureAnimContainer( char *name_ ) {
	if ( name_ ) {
		name = new char[strlen( name_ ) + 1];
		strcpy( name, name_ );
	}
	image = g_kImageManager.GetImage( name, true, true );
}

/*
================
TextureAnimContainer::~TextureAnimContainer
================
*/
// FUNCTION: STBC 0x4F3E90
TextureAnimContainer::~TextureAnimContainer() {
	delete [] name;
	for ( unsigned int i = 0; i < tracks.GetSize(); i++ ) {
		delete tracks.GetAt( i );
	}
}

/*
================
TextureAnimManager::DeleteAllContainers
================
*/
// FUNCTION: STBC 0x4F3F00
void TextureAnimManager::DeleteAllContainers() {
	NiTMapIterator pos = g_kTextureAnimManager.containers.GetFirstPos();
	while ( pos ) {
		const char *name;
		TextureAnimContainer *container;
		g_kTextureAnimManager.containers.GetNext( pos, name, container );
		delete container;
	}
	g_kTextureAnimManager.containers.RemoveAll();
}
