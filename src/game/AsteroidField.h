/*
===============================================================================

	AsteroidField.h

	The members of AsteroidField that the SWIG wrappers AsteroidField_* call. Only what the
	wrappers prove is declared: no data members and no virtual functions yet.

===============================================================================
*/

#ifndef __ASTEROIDFIELD_H__
#define __ASTEROIDFIELD_H__

#include "ObjectClass.h"
#include "NiTArray.h"
#include "NiTList.h"

class AsteroidTile;
class SetClass;
class ProximityCheck;
class ProximityEvent;
class ShipClass;
class TGObject;
class TGStringEvent;
struct AsteroidTileSlot;

// One tile of asteroids the field has made (invented name). 0x0C bytes from
// operator new (CreateTile, 0x41A760, which makes the tile); the field's tile
// list at 0x78 owns them.
struct AsteroidTileEntry {
	AsteroidTile *		tile;		// 0x00 the pooled tile object (0x84 bytes, CreateTile's)
	AsteroidTileSlot *	slot;		// 0x04 the slot it is placed in, or NULL
	bool				kept;	// 0x08 a slot that loses its ships only hides the tile (UpdateSlot), and FindUnplacedTile skips it; nothing in retail sets it (name invented)
};

// A place around the field's centre that a tile can occupy (invented name);
// the field's slot list at 0x90 owns them.
struct AsteroidTileSlot {
	AsteroidTileEntry *	entry;		// 0x00 the tile placed here, or NULL
	bool				shipNear;	// 0x04 a ship of the field was near the slot at its last update (UpdateSlot; name invented)
	NiPoint3			offset;		// 0x08 from the field's centre
};

// The vtable 0x888B84 keeps ObjectClass's 67 slots; the two words after it
// (0x888C90, 0x888C94) are the vtables of the slot and tile arrays.
// The SWIG inline accessors read GetOuterFieldRadius 0x6C, GetInnerFieldRadius
// and GetTileSize 0x70, GetNumAsteroidsPerTile 0xC8 and
// GetAsteroidSizeFactor 0xCC; the setters (0x41A9D0-0x41AA20) write them.
// GetObjType's value for an AsteroidField (the type its Cast checks).
#define CT_ASTEROID_FIELD		0x8014

// The event type that fires the field's proximity handler (the SWIG table's name).
#define ET_PROXIMITY_ASTEROID_FIELD		0x800062

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x00419a30 ??_GAsteroidField@@UAEPAXI@Z @game/AsteroidField
class AsteroidField : public ObjectClass {
public:
					AsteroidField( long id, int tilesAcross_ );
	virtual			~AsteroidField( void );

	// TGObject
	// FUNCTION: STBC 0x00419980 ?GetObjType@AsteroidField@@UAEHXZ @game/AsteroidField
	virtual int		GetObjType( void ) { return CT_ASTEROID_FIELD; }
	// FUNCTION: STBC 0x00419990 ?IsTypeOf@AsteroidField@@UAE_NH@Z @game/AsteroidField
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_ASTEROID_FIELD ) {
			return true;
		}
		return ObjectClass::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x004199f0 ?GetClassNameA@AsteroidField@@UAEPADXZ @game/AsteroidField
	virtual char *	GetClassName( void ) { return "AsteroidField"; }
	// FUNCTION: STBC 0x00419a00 ?GetSwigTypeName@AsteroidField@@UAEPADXZ @game/AsteroidField
	virtual char *	GetSwigTypeName( void ) { return "_p_AsteroidField"; }
	// FUNCTION: STBC 0x00419a10 ?GetPythonClassName@AsteroidField@@UAEPADXZ @game/AsteroidField
	virtual char *	GetPythonClassName( void ) { return "AsteroidFieldPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00419a20 ?GetClassHandlers@AsteroidField@@UAEPAVTGEventHandlerTable@@XZ @game/AsteroidField
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }
	// The class's handler methods by name, and in the class's table (invented names).
	static void		RegisterHandlerNames( void );
	static void		RegisterHandlers( void );

	void HandleEnterSet( TGEvent *event );
	void HandleExitSet( TGEvent *event );
	void HandleShipEnterSet( TGEvent *event );
	void HandleShipExitSet( TGStringEvent *event );
	void HandleProximityEvent( ProximityEvent *event );

	// BaseObjectClass
	virtual void	Update( float time );

	// ObjectClass
	virtual void	AddToSet( SetClass *set );
	virtual void	RemoveFromSet( SetClass *set );

	// a new field (the SWIG wrapper's default: 3 tiles across)
	static AsteroidField *	Create( int tilesAcross_ = 3 ) { return new AsteroidField( 0, tilesAcross_ ); }
	static AsteroidField *	Cast( TGObject * );
	void	SetOuterFieldRadius( float );
	void	SetInnerFieldRadius( float );
	void	SetNumAsteroidsPerTile( int );
	void	SetAsteroidSizeFactor( float );
	bool	IsShipInside( ShipClass * );
	static AsteroidField *	GetObject( SetClass *, char * );
	static AsteroidField *	GetObjectByID( SetClass *, long id );
	static AsteroidField **	GetClassObjects( SetClass *set, int *count );		// invented name
	static int	GetNumClassObjects( SetClass * );

	float			GetOuterFieldRadius( void ) { return outerFieldRadius; }
	float			GetInnerFieldRadius( void ) { return innerFieldRadius; }
	float			GetTileSize( void ) { return ( ( innerFieldRadius * 2.0f ) / tilesAcross ); }	// parentheses (invented): only the schedules of CreateSlots and IsShipNearSlot show them
	int				GetNumAsteroidsPerTile( void ) { return numAsteroidsPerTile; }
	float			GetAsteroidSizeFactor( void ) { return ( asteroidSizeFactor ); }	// parentheses (invented)

protected:
	float			nearMargin;				// 0x68 added to the outer radius for the proximity check, and in IsShipNearSlot's reach (name invented)
	float			outerFieldRadius;		// 0x6C
	float			innerFieldRadius;		// 0x70
	ProximityCheck *	proximityCheck;		// 0x74 its radius follows the outer radius; built by the event handler 0x419F00 (invented name)
	NiTArray<AsteroidTileEntry *>	tiles;	// 0x78 every tile made, placed or not (invented name)
	NiTArray<AsteroidTileSlot *>	slots;	// 0x90 (invented name)
	NiTList<ShipClass *>	shipsInRange;		// 0xA8 the ships inside the proximity check (HandleProximityEvent) (name invented); each is tested against the slots (IsShipNearSlot). Its AddTail/AddHead call AllocNode 0x417BF0, SetClass::UpdateEngineSounds's NiTList<ShipClass *> copy
	int				unknownC0;				// 0xC0 0 at first; only saved and loaded
	int				tilesAcross;			// 0xC4 tiles across the inner field: GetTileSize divides its width by it (invented name)
	int				numAsteroidsPerTile;	// 0xC8
	float			asteroidSizeFactor;		// 0xCC
	int				tileCount;				// 0xD0 numbers the tiles' names (invented name)

	void			UpdateSlot( AsteroidTileSlot *slot, unsigned int index );
	// Whether the ship is within a tile's diagonal (plus 0x68) of the slot (invented name).
	bool			IsShipNearSlot( AsteroidTileSlot *slot, ShipClass *ship );
	// Makes a tile, names it after the field and files it (invented name).
	AsteroidTileEntry *	CreateTile( void );
	// Lays the slots out on the tile grid around the centre (invented name).
	void			CreateSlots( void );
	// The first tile no slot holds that is not marked, or NULL (0x41A910; UpdateSlot
	// takes it before making a new one; invented name).
	AsteroidTileEntry *	FindUnplacedTile( void );
	void			DeleteSlots( void );	// invented name
	void			DeleteTiles( void );	// invented name

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__ASTEROIDFIELD_H__ */
