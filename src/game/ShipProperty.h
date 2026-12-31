/*
===============================================================================

	ShipProperty.h

	The members of ShipProperty that the SWIG wrappers ShipProperty_* call. Only what the
	wrappers prove is declared, and no virtual functions yet. The wrappers
	ShipProperty_GetGenus and ShipProperty_SetGenus (0x643FC0, 0x644470)
	read and write the genus (0x1C) inline.

===============================================================================
*/

#ifndef __SHIPPROPERTY_H__
#define __SHIPPROPERTY_H__

#include "TGModelProperty.h"
#include "TGStream.h"

// What kind of object a ship property describes (the SWIG constants
// GENUS_*, 0x904C28).
enum genus_t {
	GENUS_UNKNOWN,
	GENUS_SHIP,
	GENUS_STATION,
	GENUS_ASTEROID
};

// The species of no known ship class (the SWIG constant SPECIES_UNKNOWN; the
// others, SPECIES_GALAXY 101 to SPECIES_BORG 715, only the scripts use).
#define SPECIES_UNKNOWN		0

// The type ShipProperty::Cast (0x691190) checks.
#define CT_SHIP_PROPERTY		0x812E

// FUNCTION: STBC 0x00691470 ??_GShipProperty@@UAEPAXI@Z @game/ShipProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class ShipProperty : public TGModelProperty {
public:
					ShipProperty( long id = 0 );
	virtual			~ShipProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00691300 ?GetObjType@ShipProperty@@UAEHXZ @game/ShipProperty
	virtual int		GetObjType( void ) { return CT_SHIP_PROPERTY; }
	// FUNCTION: STBC 0x00691310 ?IsTypeOf@ShipProperty@@UAE_NH@Z @game/ShipProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SHIP_PROPERTY ) {
			return true;
		}
		return TGModelProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00691340 ?GetClassNameA@ShipProperty@@UAEPADXZ @game/ShipProperty
	virtual char *	GetClassName( void ) { return "ShipProperty"; }
	// FUNCTION: STBC 0x00691350 ?GetSwigTypeName@ShipProperty@@UAEPADXZ @game/ShipProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_ShipProperty"; }
	// FUNCTION: STBC 0x00691360 ?GetPythonClassName@ShipProperty@@UAEPADXZ @game/ShipProperty
	virtual char *	GetPythonClassName( void ) { return "ShipPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.ShipProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00691370 ?WriteScript@ShipProperty@@UAEXPAVTGStream@@@Z @game/ShipProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.ShipProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	WriteInit( TGStream *stream, char *variableName );
	virtual void	ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent );
	virtual bool	Copy( TGModelProperty *property );

	static ShipProperty *	Cast( TGModelProperty * );
	static ShipProperty *	Create( char * );
	void	SetShipName( char * );
	void	SetModelFilename( char * );
	void	SetAIString( char * );
	void	SetDeathExplosionSound( char * );

	genus_t			GetGenus( void ) { return genus; }
	void			SetGenus( genus_t genus_ ) { genus = genus_; }
	// The species is also the number of the ship's icon in the ShipIcons
	// group (RadarScope::CreateShipIcon).
	int				GetSpecies( void ) { return species; }
	void			SetSpecies( int species_ ) { species = species_; }
	float			GetMass( void ) { return mass; }
	void			SetMass( float mass_ ) { mass = mass_; }
	float			GetRotationalInertia( void ) { return rotationalInertia; }
	void			SetRotationalInertia( float inertia ) { rotationalInertia = inertia; }
	char *			GetShipName( void ) { return shipName; }
	char *			GetModelFilename( void ) { return modelFilename; }
	float			GetDamageResolution( void ) { return damageResolution; }
	void			SetDamageResolution( float resolution ) { damageResolution = resolution; }
	int				GetAffiliation( void ) { return affiliation; }
	void			SetAffiliation( int affiliation_ ) { affiliation = affiliation_; }
	bool			IsStationary( void ) { return stationary; }
	void			SetStationary( bool stationary_ ) { stationary = stationary_; }
	char *			GetAIString( void ) { return aiString; }
	char *			GetDeathExplosionSound( void ) { return deathExplosionSound; }

protected:
	genus_t			genus;			// 0x1C
	int				species;		// 0x20 0 at first
	float			mass;			// 0x24 1 at first
	float			rotationalInertia;	// 0x28 1 at first
	char *			shipName;		// 0x2C owned (ShipProperty_SetShipName)
	char *			modelFilename;	// 0x30 owned (ShipProperty_SetModelFilename)
	float			damageResolution;	// 0x34 15 at first
	int				affiliation;	// 0x38 0 at first
	bool			stationary;		// 0x3C false at first
	char *			aiString;		// 0x40 owned, "" at first (ShipProperty_SetAIString)
	char *			deathExplosionSound;	// 0x44 owned, "" at first (ShipProperty_SetDeathExplosionSound)
};

#endif /* !__SHIPPROPERTY_H__ */
