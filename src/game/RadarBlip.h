/*
===============================================================================

	RadarBlip.h

	A radar scope's icon for one ship: Layout sizes it to its artwork and
	then turns the icon's poly to point the way the ship lies from the
	player.

	0x54 bytes, allocated from the pools.

	Evidence: the constructor (0x5431D0) calls TGIcon's with no color,
	stores the vtable 0x891DBC (TGIcon's 64 slots; the type and name slots,
	the stream slots, GetClassHandlers and Layout overridden) and the ship's
	ID at 0x50, which the SWIG wrappers RadarBlip_SetShipID and GetShipID
	write and read; RadarBlip_Create passes 0 for it. GetObjType (0x543200)
	returns 0x8105; the class strings are "RadarBlip", "_p_RadarBlip" and
	"RadarBlipPtr". The destructor (0x5432E0) stores the vtable before
	TGIcon's. The code lies in the radar scope's unit.

===============================================================================
*/

#ifndef __RADARBLIP_H__
#define __RADARBLIP_H__

#include "TGIcon.h"

// GetObjType's value for a RadarBlip.
#define CT_RADAR_BLIP			0x8105

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x005432b0 ??_GRadarBlip@@UAEPAXI@Z @game/RadarScope
class RadarBlip : public TGIcon {
public:
	// The stream loader's: the stream fills the members (InterfaceModule's creator).
	// FUNCTION: STBC 0x00558ca0 ??0RadarBlip@@QAE@J@Z @game/InterfaceModule
					RadarBlip( long id ) : TGIcon( id ) {}
	// The class's handler table, for the module that links the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

					RadarBlip( char *groupName, int iconNum, long shipID );
	virtual			~RadarBlip( void );

	static RadarBlip *	Create( char *groupName, int iconNum ) { return new RadarBlip( groupName, iconNum, 0 ); }

	// TGObject
	// FUNCTION: STBC 0x00543200 ?GetObjType@RadarBlip@@UAEHXZ @game/RadarScope
	virtual int		GetObjType( void ) { return CT_RADAR_BLIP; }
	// FUNCTION: STBC 0x00543210 ?IsTypeOf@RadarBlip@@UAE_NH@Z @game/RadarScope
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_RADAR_BLIP ) {
			return true;
		}
		return TGIcon::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00543270 ?GetClassNameA@RadarBlip@@UAEPADXZ @game/RadarScope
	virtual char *	GetClassName( void ) { return "RadarBlip"; }
	// FUNCTION: STBC 0x00543280 ?GetSwigTypeName@RadarBlip@@UAEPADXZ @game/RadarScope
	virtual char *	GetSwigTypeName( void ) { return "_p_RadarBlip"; }
	// FUNCTION: STBC 0x00543290 ?GetPythonClassName@RadarBlip@@UAEPADXZ @game/RadarScope
	virtual char *	GetPythonClassName( void ) { return "RadarBlipPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x005432a0 ?GetClassHandlers@RadarBlip@@UAEPAVTGEventHandlerTable@@XZ @game/RadarScope
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// TGUIObject
	virtual void	Layout( void );

	void			SetShipID( long id ) { shipID = id; }
	long			GetShipID( void ) { return shipID; }

protected:
	// Turns the poly to point the way the ship lies from the player
	// (invented name).
	void			UpdateDirection( void );

	long			shipID;					// 0x50 the ship the blip shows

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__RADARBLIP_H__ */
