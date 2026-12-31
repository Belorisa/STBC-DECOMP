/*
===============================================================================

	RepairSubsystemProperty.h

	0x54 bytes: the SWIG wrapper new_RepairSubsystemProperty allocates that much.

	Evidence: the SWIG wrappers RepairSubsystemProperty_* read and write the members inline
	(offsets at the members). The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __REPAIRSUBSYSTEMPROPERTY_H__
#define __REPAIRSUBSYSTEMPROPERTY_H__

#include "PoweredSubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type RepairSubsystemProperty::Cast (0x68E5D0) checks.
#define CT_REPAIR_SUBSYSTEM_PROPERTY		0x813F

// FUNCTION: STBC 0x0068e800 ??_GRepairSubsystemProperty@@UAEPAXI@Z @game/RepairSubsystemProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class RepairSubsystemProperty : public PoweredSubsystemProperty {
public:
					RepairSubsystemProperty( long id = 0 );
	virtual			~RepairSubsystemProperty( void );

	// TGObject
	// FUNCTION: STBC 0x0068e680 ?GetObjType@RepairSubsystemProperty@@UAEHXZ @game/RepairSubsystemProperty
	virtual int		GetObjType( void ) { return CT_REPAIR_SUBSYSTEM_PROPERTY; }
	// FUNCTION: STBC 0x0068e690 ?IsTypeOf@RepairSubsystemProperty@@UAE_NH@Z @game/RepairSubsystemProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_REPAIR_SUBSYSTEM_PROPERTY ) {
			return true;
		}
		return PoweredSubsystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0068e6d0 ?GetClassNameA@RepairSubsystemProperty@@UAEPADXZ @game/RepairSubsystemProperty
	virtual char *	GetClassName( void ) { return "RepairSubsystemProperty"; }
	// FUNCTION: STBC 0x0068e6e0 ?GetSwigTypeName@RepairSubsystemProperty@@UAEPADXZ @game/RepairSubsystemProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_RepairSubsystemProperty"; }
	// FUNCTION: STBC 0x0068e6f0 ?GetPythonClassName@RepairSubsystemProperty@@UAEPADXZ @game/RepairSubsystemProperty
	virtual char *	GetPythonClassName( void ) { return "RepairSubsystemPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.RepairSubsystemProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0068e700 ?WriteScript@RepairSubsystemProperty@@UAEXPAVTGStream@@@Z @game/RepairSubsystemProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.RepairSubsystemProperty_Create(" );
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

	static RepairSubsystemProperty *	Cast( TGModelProperty * );
	static RepairSubsystemProperty *	Create( char * );

	float			GetMaxRepairPoints( void ) { return maxRepairPoints; }
	void			SetMaxRepairPoints( float maxRepairPoints_ ) { maxRepairPoints = maxRepairPoints_; }
	int				GetNumRepairTeams( void ) { return numRepairTeams; }
	void			SetNumRepairTeams( int numRepairTeams_ ) { numRepairTeams = numRepairTeams_; }

protected:
	float			maxRepairPoints;		// 0x4C
	int				numRepairTeams;			// 0x50
};

#endif /* !__REPAIRSUBSYSTEMPROPERTY_H__ */
