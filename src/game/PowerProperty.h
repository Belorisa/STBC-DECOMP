/*
===============================================================================

	PowerProperty.h

	0x5C bytes: the SWIG wrapper new_PowerProperty allocates that much.

	Evidence: the SWIG wrappers PowerProperty_* read and write the members inline
	(offsets at the members). The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __POWERPROPERTY_H__
#define __POWERPROPERTY_H__

#include "SubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type PowerProperty::Cast (0x68B290) checks.
#define CT_POWER_PROPERTY		0x813E

// FUNCTION: STBC 0x0068b4d0 ??_GPowerProperty@@UAEPAXI@Z @game/PowerProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class PowerProperty : public SubsystemProperty {
public:
					PowerProperty( long id = 0 );
	virtual			~PowerProperty( void );

	// TGObject
	// FUNCTION: STBC 0x0068b350 ?GetObjType@PowerProperty@@UAEHXZ @game/PowerProperty
	virtual int		GetObjType( void ) { return CT_POWER_PROPERTY; }
	// FUNCTION: STBC 0x0068b360 ?IsTypeOf@PowerProperty@@UAE_NH@Z @game/PowerProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_POWER_PROPERTY ) {
			return true;
		}
		return SubsystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0068b3a0 ?GetClassNameA@PowerProperty@@UAEPADXZ @game/PowerProperty
	virtual char *	GetClassName( void ) { return "PowerProperty"; }
	// FUNCTION: STBC 0x0068b3b0 ?GetSwigTypeName@PowerProperty@@UAEPADXZ @game/PowerProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_PowerProperty"; }
	// FUNCTION: STBC 0x0068b3c0 ?GetPythonClassName@PowerProperty@@UAEPADXZ @game/PowerProperty
	virtual char *	GetPythonClassName( void ) { return "PowerPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.PowerProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0068b3d0 ?WriteScript@PowerProperty@@UAEXPAVTGStream@@@Z @game/PowerProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.PowerProperty_Create(" );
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

	static PowerProperty *	Cast( TGModelProperty * );
	static PowerProperty *	Create( char * );

	float			GetMainBatteryLimit( void ) { return mainBatteryLimit; }
	void			SetMainBatteryLimit( float mainBatteryLimit_ ) { mainBatteryLimit = mainBatteryLimit_; }
	float			GetBackupBatteryLimit( void ) { return backupBatteryLimit; }
	void			SetBackupBatteryLimit( float backupBatteryLimit_ ) { backupBatteryLimit = backupBatteryLimit_; }
	float			GetMainConduitCapacity( void ) { return mainConduitCapacity; }
	void			SetMainConduitCapacity( float mainConduitCapacity_ ) { mainConduitCapacity = mainConduitCapacity_; }
	float			GetBackupConduitCapacity( void ) { return backupConduitCapacity; }
	void			SetBackupConduitCapacity( float backupConduitCapacity_ ) { backupConduitCapacity = backupConduitCapacity_; }
	float			GetPowerOutput( void ) { return powerOutput; }
	void			SetPowerOutput( float powerOutput_ ) { powerOutput = powerOutput_; }

protected:
	float			mainBatteryLimit;		// 0x48
	float			backupBatteryLimit;		// 0x4C
	float			mainConduitCapacity;	// 0x50
	float			backupConduitCapacity;	// 0x54
	float			powerOutput;			// 0x58
};

#endif /* !__POWERPROPERTY_H__ */
