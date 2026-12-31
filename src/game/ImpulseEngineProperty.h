/*
===============================================================================

	ImpulseEngineProperty.h

	0x60 bytes: the SWIG wrapper new_ImpulseEngineProperty allocates that much.

	Evidence: the SWIG wrappers ImpulseEngineProperty_* read and write the members inline
	(offsets at the members). The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __IMPULSEENGINEPROPERTY_H__
#define __IMPULSEENGINEPROPERTY_H__

#include "PoweredSubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type ImpulseEngineProperty::Cast (0x683BC0) checks.
#define CT_IMPULSE_ENGINE_PROPERTY		0x813C

// FUNCTION: STBC 0x00683e00 ??_GImpulseEngineProperty@@UAEPAXI@Z @game/ImpulseEngineProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class ImpulseEngineProperty : public PoweredSubsystemProperty {
public:
					ImpulseEngineProperty( long id = 0 );
	virtual			~ImpulseEngineProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00683c80 ?GetObjType@ImpulseEngineProperty@@UAEHXZ @game/ImpulseEngineProperty
	virtual int		GetObjType( void ) { return CT_IMPULSE_ENGINE_PROPERTY; }
	// FUNCTION: STBC 0x00683c90 ?IsTypeOf@ImpulseEngineProperty@@UAE_NH@Z @game/ImpulseEngineProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_IMPULSE_ENGINE_PROPERTY ) {
			return true;
		}
		return PoweredSubsystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00683cd0 ?GetClassNameA@ImpulseEngineProperty@@UAEPADXZ @game/ImpulseEngineProperty
	virtual char *	GetClassName( void ) { return "ImpulseEngineProperty"; }
	// FUNCTION: STBC 0x00683ce0 ?GetSwigTypeName@ImpulseEngineProperty@@UAEPADXZ @game/ImpulseEngineProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_ImpulseEngineProperty"; }
	// FUNCTION: STBC 0x00683cf0 ?GetPythonClassName@ImpulseEngineProperty@@UAEPADXZ @game/ImpulseEngineProperty
	virtual char *	GetPythonClassName( void ) { return "ImpulseEnginePropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.ImpulseEngineProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00683d00 ?WriteScript@ImpulseEngineProperty@@UAEXPAVTGStream@@@Z @game/ImpulseEngineProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.ImpulseEngineProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	WriteInit( TGStream *stream, char *variableName );
	virtual bool	Copy( TGModelProperty *property );

	static ImpulseEngineProperty *	Cast( TGModelProperty * );
	static ImpulseEngineProperty *	Create( char * );
	void	SetEngineSound( char * );

	// The named local is (invented): retail's callers copy the speed through
	// fld/fstp, which needs a second copy level here; an inner inline, a named
	// local or a value wrapper give the same code, so its spelling is unknown.
	float			GetMaxSpeed( void ) { float speed = maxSpeed; return speed; }
	void			SetMaxSpeed( float maxSpeed_ ) { maxSpeed = maxSpeed_; }
	// The same second copy level (invented spelling) in the class's other three
	// maximum getters: ImpulseEngineSubsystem's GetMaxAccel, GetMaxAngularVelocity
	// and GetMaxAngularAccel load the maximum after the child count only with it;
	// no fld/fstp copy of their own shows it, only that schedule.
	float			GetMaxAccel( void ) { float accel = maxAccel; return accel; }
	void			SetMaxAccel( float maxAccel_ ) { maxAccel = maxAccel_; }
	float			GetMaxAngularVelocity( void ) { float velocity = maxAngularVelocity; return velocity; }
	void			SetMaxAngularVelocity( float maxAngularVelocity_ ) { maxAngularVelocity = maxAngularVelocity_; }
	float			GetMaxAngularAccel( void ) { float accel = maxAngularAccel; return accel; }
	void			SetMaxAngularAccel( float maxAngularAccel_ ) { maxAngularAccel = maxAngularAccel_; }
	char *			GetEngineSound( void ) { return engineSound; }

protected:
	float			maxSpeed;				// 0x4C
	float			maxAccel;				// 0x50
	float			maxAngularVelocity;		// 0x54
	float			maxAngularAccel;		// 0x58
	char *			engineSound;			// 0x5C the sound's name (SetEngineSound sets it)
};

#endif /* !__IMPULSEENGINEPROPERTY_H__ */
