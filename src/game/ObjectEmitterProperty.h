/*
===============================================================================

	ObjectEmitterProperty.h

	The members of ObjectEmitterProperty that the SWIG wrappers ObjectEmitterProperty_* call. Only what the
	wrappers prove is declared: no data members yet.

===============================================================================
*/

#ifndef __OBJECTEMITTERPROPERTY_H__
#define __OBJECTEMITTERPROPERTY_H__

#include "PositionOrientationProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type ObjectEmitterProperty::Cast (0x684A80) checks.
#define CT_OBJECT_EMITTER_PROPERTY		0x8146

// FUNCTION: STBC 0x00684ca0 ??_GObjectEmitterProperty@@UAEPAXI@Z @game/ObjectEmitterProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class ObjectEmitterProperty : public PositionOrientationProperty {
public:
					ObjectEmitterProperty( long id = 0 );
	virtual			~ObjectEmitterProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00684b20 ?GetObjType@ObjectEmitterProperty@@UAEHXZ @game/ObjectEmitterProperty
	virtual int		GetObjType( void ) { return CT_OBJECT_EMITTER_PROPERTY; }
	// FUNCTION: STBC 0x00684b30 ?IsTypeOf@ObjectEmitterProperty@@UAE_NH@Z @game/ObjectEmitterProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_OBJECT_EMITTER_PROPERTY ) {
			return true;
		}
		return PositionOrientationProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00684b70 ?GetClassNameA@ObjectEmitterProperty@@UAEPADXZ @game/ObjectEmitterProperty
	virtual char *	GetClassName( void ) { return "ObjectEmitterProperty"; }
	// FUNCTION: STBC 0x00684b80 ?GetSwigTypeName@ObjectEmitterProperty@@UAEPADXZ @game/ObjectEmitterProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_ObjectEmitterProperty"; }
	// FUNCTION: STBC 0x00684b90 ?GetPythonClassName@ObjectEmitterProperty@@UAEPADXZ @game/ObjectEmitterProperty
	virtual char *	GetPythonClassName( void ) { return "ObjectEmitterPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.ObjectEmitterProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00684ba0 ?WriteScript@ObjectEmitterProperty@@UAEXPAVTGStream@@@Z @game/ObjectEmitterProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.ObjectEmitterProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	WriteInit( TGStream *stream, char *variableName );
	virtual bool	Copy( TGModelProperty *property );

	static ObjectEmitterProperty *	Cast( TGModelProperty * );
	static ObjectEmitterProperty *	Create( char * );

	// What the emitter launches (the SWIG constants
	// ObjectEmitterProperty.OEP_*, in value order).
	enum emittedObjectType_t {
		OEP_UNKNOWN,
		OEP_SHUTTLE,
		OEP_PROBE,
		OEP_DECOY
	};

	int				GetEmittedObjectType( void ) { return emittedObjectType; }
	void			SetEmittedObjectType( int type ) { emittedObjectType = type; }

protected:
	int				emittedObjectType;	// 0x50 an emittedObjectType_t
};

#endif /* !__OBJECTEMITTERPROPERTY_H__ */
