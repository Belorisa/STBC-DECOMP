/*
===============================================================================

	StarSphere.h

	The members of StarSphere that the SWIG wrappers StarSphere_* call. Only what the
	wrappers prove is declared: no data members and no virtual functions yet.

===============================================================================
*/

#ifndef __STARSPHERE_H__
#define __STARSPHERE_H__

#include "BackdropSphere.h"

class NiCamera;
class TGObject;

// GetObjType's value for a StarSphere (the type its Cast checks).
#define CT_STAR_SPHERE		0x800D

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x0058e4e0 ??_GStarSphere@@UAEPAXI@Z @game/BackdropSphere
// FUNCTION: STBC 0x0058e510 ??1StarSphere@@UAE@XZ @game/BackdropSphere
class StarSphere : public BackdropSphere {
public:
	// 0xAC bytes: the constructor (0x58E400) runs BackdropSphere's, stores
	// the vtable 0x893C08 and clears 0xA4 and 0xA8 (WarpSet's constructor
	// calls it).
					StarSphere( long id = 0 );

	// TGObject
	// FUNCTION: STBC 0x0058e430 ?GetObjType@StarSphere@@UAEHXZ @game/BackdropSphere
	virtual int		GetObjType( void ) { return CT_STAR_SPHERE; }
	// FUNCTION: STBC 0x0058e440 ?IsTypeOf@StarSphere@@UAE_NH@Z @game/BackdropSphere
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_STAR_SPHERE ) {
			return true;
		}
		return BackdropSphere::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0058e4b0 ?GetClassNameA@StarSphere@@UAEPADXZ @game/BackdropSphere
	virtual char *	GetClassName( void ) { return "StarSphere"; }
	// FUNCTION: STBC 0x0058e4c0 ?GetSwigTypeName@StarSphere@@UAEPADXZ @game/BackdropSphere
	virtual char *	GetSwigTypeName( void ) { return "_p_StarSphere"; }
	// FUNCTION: STBC 0x0058e4d0 ?GetPythonClassName@StarSphere@@UAEPADXZ @game/BackdropSphere
	virtual char *	GetPythonClassName( void ) { return "StarSpherePtr"; }

	// Backdrop
	virtual bool	WriteScriptCreate( FILE *file );

	// BackdropSphere
	virtual void	SetTextureFileName( char *name );
	virtual NiPointer<NiTriShape>	CreateMesh( void );

	// Rescales the sphere's texture coordinates to the camera's field of
	// view and the screen width, when the scale has moved by more than 2
	// (0x58EBE0; SetClass::Render calls it; invented name).
	void	UpdateTextureScale( NiCamera *camera );

	static StarSphere *	Create( void );
	static StarSphere *	Cast( TGObject * );

protected:
	float			textureWidth;				// 0xA4 cleared by the constructor; SetTextureFileName sets it to the width of the texture file; the streams carry it
	float			textureScale;				// 0xA8 cleared by the constructor; the scale UpdateTextureScale last applied (invented name)
};

#endif /* !__STARSPHERE_H__ */
