/*
===============================================================================

	SensorProperty.h

	0x54 bytes: the SWIG wrapper new_SensorProperty allocates that much.

	Evidence: the SWIG wrappers SensorProperty_* read and write the members inline
	(offsets at the members). The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __SENSORPROPERTY_H__
#define __SENSORPROPERTY_H__

#include "PoweredSubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type SensorProperty::Cast (0x68F360) checks.
#define CT_SENSOR_PROPERTY		0x8139

// FUNCTION: STBC 0x0068f590 ??_GSensorProperty@@UAEPAXI@Z @game/SensorProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class SensorProperty : public PoweredSubsystemProperty {
public:
					SensorProperty( long id = 0 );
	virtual			~SensorProperty( void );

	// TGObject
	// FUNCTION: STBC 0x0068f410 ?GetObjType@SensorProperty@@UAEHXZ @game/SensorProperty
	virtual int		GetObjType( void ) { return CT_SENSOR_PROPERTY; }
	// FUNCTION: STBC 0x0068f420 ?IsTypeOf@SensorProperty@@UAE_NH@Z @game/SensorProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SENSOR_PROPERTY ) {
			return true;
		}
		return PoweredSubsystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0068f460 ?GetClassNameA@SensorProperty@@UAEPADXZ @game/SensorProperty
	virtual char *	GetClassName( void ) { return "SensorProperty"; }
	// FUNCTION: STBC 0x0068f470 ?GetSwigTypeName@SensorProperty@@UAEPADXZ @game/SensorProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_SensorProperty"; }
	// FUNCTION: STBC 0x0068f480 ?GetPythonClassName@SensorProperty@@UAEPADXZ @game/SensorProperty
	virtual char *	GetPythonClassName( void ) { return "SensorPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.SensorProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0068f490 ?WriteScript@SensorProperty@@UAEXPAVTGStream@@@Z @game/SensorProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.SensorProperty_Create(" );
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

	static SensorProperty *	Cast( TGModelProperty * );
	static SensorProperty *	Create( char * );

	float			GetBaseSensorRange( void ) { return baseSensorRange; }
	void			SetBaseSensorRange( float baseSensorRange_ ) { baseSensorRange = baseSensorRange_; }
	int				GetMaxProbes( void ) { return maxProbes; }
	void			SetMaxProbes( int maxProbes_ ) { maxProbes = maxProbes_; }

protected:
	float			baseSensorRange;		// 0x4C
	int				maxProbes;				// 0x50
};

#endif /* !__SENSORPROPERTY_H__ */
