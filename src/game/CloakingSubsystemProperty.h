/*
===============================================================================

	CloakingSubsystemProperty.h

	The members of CloakingSubsystemProperty that the SWIG wrappers CloakingSubsystemProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __CLOAKINGSUBSYSTEMPROPERTY_H__
#define __CLOAKINGSUBSYSTEMPROPERTY_H__

#include "PoweredSubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type CloakingSubsystemProperty::Cast (0x680270) checks.
#define CT_CLOAKING_SUBSYSTEM_PROPERTY		0x813A

// FUNCTION: STBC 0x00680490 ??_GCloakingSubsystemProperty@@UAEPAXI@Z @game/CloakingSubsystemProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class CloakingSubsystemProperty : public PoweredSubsystemProperty {
public:
					CloakingSubsystemProperty( long id = 0 );
	virtual			~CloakingSubsystemProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00680310 ?GetObjType@CloakingSubsystemProperty@@UAEHXZ @game/CloakingSubsystemProperty
	virtual int		GetObjType( void ) { return CT_CLOAKING_SUBSYSTEM_PROPERTY; }
	// FUNCTION: STBC 0x00680320 ?IsTypeOf@CloakingSubsystemProperty@@UAE_NH@Z @game/CloakingSubsystemProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_CLOAKING_SUBSYSTEM_PROPERTY ) {
			return true;
		}
		return PoweredSubsystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00680360 ?GetClassNameA@CloakingSubsystemProperty@@UAEPADXZ @game/CloakingSubsystemProperty
	virtual char *	GetClassName( void ) { return "CloakingSubsystemProperty"; }
	// FUNCTION: STBC 0x00680370 ?GetSwigTypeName@CloakingSubsystemProperty@@UAEPADXZ @game/CloakingSubsystemProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_CloakingSubsystemProperty"; }
	// FUNCTION: STBC 0x00680380 ?GetPythonClassName@CloakingSubsystemProperty@@UAEPADXZ @game/CloakingSubsystemProperty
	virtual char *	GetPythonClassName( void ) { return "CloakingSubsystemPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.CloakingSubsystemProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00680390 ?WriteScript@CloakingSubsystemProperty@@UAEXPAVTGStream@@@Z @game/CloakingSubsystemProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.CloakingSubsystemProperty_Create(" );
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

	static CloakingSubsystemProperty *	Cast( TGModelProperty * );
	static CloakingSubsystemProperty *	Create( char * );

	float			GetCloakStrength( void ) { return cloakStrength; }
	void			SetCloakStrength( float strength ) { cloakStrength = strength; }

protected:
	float			cloakStrength;			// 0x4C
};

#endif /* !__CLOAKINGSUBSYSTEMPROPERTY_H__ */
