/*
===============================================================================

	BackdropSphere.h

	The members of BackdropSphere that the SWIG wrappers BackdropSphere_* call. Only what the
	wrappers prove is declared: no data members and no virtual functions yet.

===============================================================================
*/

#ifndef __BACKDROPSPHERE_H__
#define __BACKDROPSPHERE_H__

#include "Backdrop.h"
#include "NiPointer.h"
#include "renderer/NiImage.h"

class SetClass;
class TGObject;

// GetObjType's value for a BackdropSphere (the type its Cast checks).
#define CT_BACKDROP_SPHERE		0x800C

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x0058d3c0 ??_GBackdropSphere@@UAEPAXI@Z @game/BackdropSphere
class BackdropSphere : public Backdrop {
public:
	// The constructor (0x58D2A0) runs Backdrop's, stores the vtable 0x893AE8
	// and sets the defaults below.
					BackdropSphere( long id = 0 );
	virtual			~BackdropSphere( void );

	// TGObject
	// FUNCTION: STBC 0x0058d320 ?GetObjType@BackdropSphere@@UAEHXZ @game/BackdropSphere
	virtual int		GetObjType( void ) { return CT_BACKDROP_SPHERE; }
	// FUNCTION: STBC 0x0058d330 ?IsTypeOf@BackdropSphere@@UAE_NH@Z @game/BackdropSphere
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_BACKDROP_SPHERE ) {
			return true;
		}
		return Backdrop::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x0058d390 ?GetClassNameA@BackdropSphere@@UAEPADXZ @game/BackdropSphere
	virtual char *	GetClassName( void ) { return "BackdropSphere"; }
	// FUNCTION: STBC 0x0058d3a0 ?GetSwigTypeName@BackdropSphere@@UAEPADXZ @game/BackdropSphere
	virtual char *	GetSwigTypeName( void ) { return "_p_BackdropSphere"; }
	// FUNCTION: STBC 0x0058d3b0 ?GetPythonClassName@BackdropSphere@@UAEPADXZ @game/BackdropSphere
	virtual char *	GetPythonClassName( void ) { return "BackdropSpherePtr"; }

	// BaseObjectClass
	virtual void	AddToSet( SetClass *set );
	virtual void	RemoveFromSet( SetClass *set );

	// Backdrop's slots 67 to 69, overridden
	virtual bool	WriteScriptCreate( FILE *file );
	virtual bool	WriteScriptProperties( FILE *file );
	virtual bool	WriteScriptEnd( FILE *file );

	// BackdropSphere's own slot (the SWIG wrapper
	// BackdropSphere_SetTextureFileName calls slot 70).
	virtual void	SetTextureFileName( char *name );
	// makes the sphere's mesh (invented name): a shape (the unwinds of the result and of
	// Rebuild's copy reach 0x46C460, NiTriShape's pointer destructor)
	virtual NiPointer<NiTriShape>	CreateMesh( void );

	static BackdropSphere *	Create( void );
	static BackdropSphere *	Cast( TGObject * );
	void	SetHorizontalSpan( float );
	void	SetVerticalSpan( float );
	void	SetTextureHTile( float );
	void	SetTextureVTile( float );
	void	SetDetailTextureFileName( char * );
	void	SetDetailTextureHTile( float );
	void	SetDetailTextureVTile( float );
	void	SetDecimate( bool );
	void	Rebuild( void );
	void	SetSphereRadius( float );
	void	SetTargetPolyCount( int );
	static BackdropSphere *	GetObject( SetClass *set, char *name );
	static BackdropSphere *	GetObjectByID( SetClass *set, long id );		// invented name
	static BackdropSphere **	GetClassObjects( SetClass *set, int *count );	// invented name
	static int	GetNumClassObjects( SetClass *set );
	void	SetAlphaBlendModes( int, int );

	// The getters, out of line beside the setters (0x58D4C0 to 0x58D560;
	// the background editor calls them; names after the setters).
	float	GetHorizontalSpan( void );
	float	GetVerticalSpan( void );
	float	GetTextureHTile( void );
	float	GetTextureVTile( void );
	float	GetDetailTextureHTile( void );
	float	GetDetailTextureVTile( void );
	int		GetTargetPolyCount( void );
	float	GetSphereRadius( void );
	char *	GetTextureFileName( void );			// invented names
	char *	GetDetailTextureFileName( void );
	bool	GetDecimate( void );

protected:
	// How many vertices the mesh has across and down: the texture's own size
	// when decimating, else from the polygon count at the texture's aspect
	// (0x58D6A0; slot 71 calls it; invented name).
	void	GetGridSize( int *across, int *down );

	// Evidence: the constructor 0x58D2A0 (after Backdrop's, which clears the
	// word at 0x68) and the setters; the allocation is 0xA4 bytes.
	NiPointer<NiImage>	image;			// 0x6C the texture, from g_kImageManager by textureFileName; Rebuild does nothing while it is NULL
	char *			textureFileName;	// 0x70 owned; the sphere's script lines and the streams carry it
	char *			detailTextureFileName;	// 0x74 owned; nothing sets it but the stream (SetDetailTextureFileName does nothing)
	float			horizontalSpan;		// 0x78 0.25 at first, up to 1 (invented name)
	float			verticalSpan;		// 0x7C 0.5 at first, up to 1 (invented name)
	float			detailTextureHTile;	// 0x80 10 at first
	float			detailTextureVTile;	// 0x84 10 at first
	float			textureHTile;		// 0x88 1 at first
	float			textureVTile;		// 0x8C 1 at first
	float			sphereRadius;		// 0x90 300 at first
	int				srcBlendMode;			// 0x94 the alpha property's source mode; SetAlphaBlendModes sets it (invented name)
	int				destBlendMode;			// 0x98 its destination mode (invented name)
	bool			decimate;			// 0x9C false at first (SetDecimate does nothing)
	int				targetPolyCount;	// 0xA0 256 at first
};

#endif /* !__BACKDROPSPHERE_H__ */
