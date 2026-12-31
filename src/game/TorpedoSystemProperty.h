/*
===============================================================================

	TorpedoSystemProperty.h

	The members of TorpedoSystemProperty that the SWIG wrappers TorpedoSystemProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __TORPEDOSYSTEMPROPERTY_H__
#define __TORPEDOSYSTEMPROPERTY_H__

#include "WeaponSystemProperty.h"
#include "TorpedoAmmoType.h"
#include "TGStream.h"

class TGModelProperty;

// The type TorpedoSystemProperty::Cast (0x693ED0) checks.
#define CT_TORPEDO_SYSTEM_PROPERTY		0x8133

// FUNCTION: STBC 0x00694170 ??_GTorpedoSystemProperty@@UAEPAXI@Z @game/TorpedoSystemProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class TorpedoSystemProperty : public WeaponSystemProperty {
public:
					TorpedoSystemProperty( long id = 0 );
	virtual			~TorpedoSystemProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00693fe0 ?GetObjType@TorpedoSystemProperty@@UAEHXZ @game/TorpedoSystemProperty
	virtual int		GetObjType( void ) { return CT_TORPEDO_SYSTEM_PROPERTY; }
	// FUNCTION: STBC 0x00693ff0 ?IsTypeOf@TorpedoSystemProperty@@UAE_NH@Z @game/TorpedoSystemProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_TORPEDO_SYSTEM_PROPERTY ) {
			return true;
		}
		return WeaponSystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00694040 ?GetClassNameA@TorpedoSystemProperty@@UAEPADXZ @game/TorpedoSystemProperty
	virtual char *	GetClassName( void ) { return "TorpedoSystemProperty"; }
	// FUNCTION: STBC 0x00694050 ?GetSwigTypeName@TorpedoSystemProperty@@UAEPADXZ @game/TorpedoSystemProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_TorpedoSystemProperty"; }
	// FUNCTION: STBC 0x00694060 ?GetPythonClassName@TorpedoSystemProperty@@UAEPADXZ @game/TorpedoSystemProperty
	virtual char *	GetPythonClassName( void ) { return "TorpedoSystemPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.TorpedoSystemProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00694070 ?WriteScript@TorpedoSystemProperty@@UAEXPAVTGStream@@@Z @game/TorpedoSystemProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.TorpedoSystemProperty_Create(" );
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

	static TorpedoSystemProperty *	Cast( TGModelProperty * );
	static TorpedoSystemProperty *	Create( char * );
	void	SetMaxTorpedoes( int, int );
	int	GetMaxTorpedoes( int );
	void	SetTorpedoScript( int, char * );
	char *	GetTorpedoScript( int );
	TorpedoAmmoType *	GetAmmoType( int index );		// invented name

	int				GetNumAmmoTypes( void ) { return numAmmoTypes; }
	void			SetNumAmmoTypes( int numAmmoTypes_ ) { numAmmoTypes = numAmmoTypes_; }

protected:
	TorpedoAmmoType	ammoTypes[MAX_AMMO_TYPES];	// 0x64
	int				numAmmoTypes;			// 0xA4
};

#endif /* !__TORPEDOSYSTEMPROPERTY_H__ */
