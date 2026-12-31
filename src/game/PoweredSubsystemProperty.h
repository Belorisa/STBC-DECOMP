/*
===============================================================================

	PoweredSubsystemProperty.h

	The members of PoweredSubsystemProperty that the SWIG wrappers PoweredSubsystemProperty_* call.

	0x4C bytes (Create, 0x68A5B0, allocates that much from the pools). The
	wrappers GetNormalPowerPerSecond and SetNormalPowerPerSecond read and
	write 0x48 inline. The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __POWEREDSUBSYSTEMPROPERTY_H__
#define __POWEREDSUBSYSTEMPROPERTY_H__

#include "SubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type PoweredSubsystemProperty::Cast (0x68A580) checks.
#define CT_POWERED_SUBSYSTEM_PROPERTY		0x812C

// FUNCTION: STBC 0x0068a7a0 ??_GPoweredSubsystemProperty@@UAEPAXI@Z @game/PoweredSubsystemProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class PoweredSubsystemProperty : public SubsystemProperty {
public:
					PoweredSubsystemProperty( long id = 0 );
	virtual			~PoweredSubsystemProperty( void );

	// TGObject
	// FUNCTION: STBC 0x0068a620 ?GetObjType@PoweredSubsystemProperty@@UAEHXZ @game/PoweredSubsystemProperty
	virtual int		GetObjType( void ) { return CT_POWERED_SUBSYSTEM_PROPERTY; }
	// FUNCTION: STBC 0x0068a630 ?IsTypeOf@PoweredSubsystemProperty@@UAE_NH@Z @game/PoweredSubsystemProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_POWERED_SUBSYSTEM_PROPERTY ) {
			return true;
		}
		return SubsystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0068a670 ?GetClassNameA@PoweredSubsystemProperty@@UAEPADXZ @game/PoweredSubsystemProperty
	virtual char *	GetClassName( void ) { return "PoweredSubsystemProperty"; }
	// FUNCTION: STBC 0x0068a680 ?GetSwigTypeName@PoweredSubsystemProperty@@UAEPADXZ @game/PoweredSubsystemProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_PoweredSubsystemProperty"; }
	// FUNCTION: STBC 0x0068a690 ?GetPythonClassName@PoweredSubsystemProperty@@UAEPADXZ @game/PoweredSubsystemProperty
	virtual char *	GetPythonClassName( void ) { return "PoweredSubsystemPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.PoweredSubsystemProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0068a6a0 ?WriteScript@PoweredSubsystemProperty@@UAEXPAVTGStream@@@Z @game/PoweredSubsystemProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.PoweredSubsystemProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	WriteInit( TGStream *stream, char *variableName );
	virtual bool	Copy( TGModelProperty *property );

	static PoweredSubsystemProperty *	Cast( TGModelProperty * );
	static PoweredSubsystemProperty *	Create( char * );

	float			GetNormalPowerPerSecond( void ) { return ( normalPowerPerSecond ); }	// parentheses (invented)
	void			SetNormalPowerPerSecond( float power ) { normalPowerPerSecond = power; }

private:
	float			normalPowerPerSecond;	// 0x48
};

#endif /* !__POWEREDSUBSYSTEMPROPERTY_H__ */
