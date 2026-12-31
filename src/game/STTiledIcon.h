/*
===============================================================================

	STTiledIcon.h

	An icon whose art can repeat across it instead of stretching, per
	axis: a tiling axis repeats the art either as often as the icon's
	size holds the art's own size (tile size) or a set number of times
	(the tile number).

	0x58 bytes (its scalar deleting destructor frees 0x58).

	Evidence: the constructor (0x53A700) builds the icon, stores the
	vtable 0x891644 (TGIcon's 64 slots) and sets both tile numbers (0x50,
	0x54) to 1. GetObjType returns 0x80FA; the class name is
	"STTiledIcon". The SWIG wrappers STTiledIcon_* name IsTiling and
	SetTiling (flag bits 31 and 30), IsTileSize and SetTileSize (bits 29
	and 28) and GetTileNum and SetTileNum, each by axis (0 horizontal,
	1 vertical).

===============================================================================
*/

#ifndef __STTILEDICON_H__
#define __STTILEDICON_H__

#include "TGIcon.h"

class TGObject;

// GetObjType's value for an STTiledIcon.
#define CT_ST_TILED_ICON		0x80FA

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x0053a7d0 ??_GSTTiledIcon@@UAEPAXI@Z @game/STTiledIcon
class STTiledIcon : public TGIcon {
public:
	// The axes (the SWIG constants STTiledIcon_DIRECTION_*).
	enum {
		DIRECTION_X = 0,
		DIRECTION_Y = 1
	};
	// The icon's own state flags in TGUIObject's flags, above the TGUIO_*
	// flags (the SWIG constants STTiledIcon_TILE_*: TILE_X is -0x80000000
	// there, an int; IsTiling's test of it is signed).
	enum {
		TILE_X = -0x80000000,
		TILE_Y = 0x40000000,
		TILE_SIZE_X = 0x20000000,
		TILE_SIZE_Y = 0x10000000
	};

	// The stream loader's: the stream fills the members (InterfaceModule's creator).
	// FUNCTION: STBC 0x00558330 ??0STTiledIcon@@QAE@J@Z @game/InterfaceModule
					STTiledIcon( long id ) : TGIcon( id ) {}
					STTiledIcon( char *groupName, int iconNum, NiColorA *color = NULL );
	static STTiledIcon *	Create( char *groupName, int iconNum, NiColorA *color = NULL ) { return new STTiledIcon( groupName, iconNum, color ); }	// the SWIG wrapper STTiledIcon_Create expands it
	virtual			~STTiledIcon( void );

	// TGObject
	// FUNCTION: STBC 0x0053a730 ?GetObjType@STTiledIcon@@UAEHXZ @game/STTiledIcon
	virtual int		GetObjType( void ) { return CT_ST_TILED_ICON; }
	// FUNCTION: STBC 0x0053a740 ?IsTypeOf@STTiledIcon@@UAE_NH@Z @game/STTiledIcon
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_ST_TILED_ICON ) {
			return true;
		}
		return TGIcon::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0053a7a0 ?GetClassNameA@STTiledIcon@@UAEPADXZ @game/STTiledIcon
	virtual char *	GetClassName( void ) { return "STTiledIcon"; }
	// FUNCTION: STBC 0x0053a7b0 ?GetSwigTypeName@STTiledIcon@@UAEPADXZ @game/STTiledIcon
	virtual char *	GetSwigTypeName( void ) { return "_p_STTiledIcon"; }
	// FUNCTION: STBC 0x0053a7c0 ?GetPythonClassName@STTiledIcon@@UAEPADXZ @game/STTiledIcon
	virtual char *	GetPythonClassName( void ) { return "STTiledIconPtr"; }

	// TGUIObject: the poly's texture coordinates repeat the art on the
	// tiling axes.
	virtual void	Layout( void );

	static STTiledIcon *	Cast( TGObject *object );

	bool			IsTiling( int axis );
	bool			IsTileSize( int axis );
	void			SetTiling( int axis, bool tiling );
	void			SetTileSize( int axis, bool tileSize );
	void			SetTileNum( int axis, float tileNum );
	float			GetTileNum( int axis );

protected:
	float			tileNumX;				// 0x50 the times the art repeats across, without tile size
	float			tileNumY;				// 0x54
};

#endif /* !__STTILEDICON_H__ */
