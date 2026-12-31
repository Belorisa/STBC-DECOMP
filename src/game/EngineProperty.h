/*
===============================================================================

	EngineProperty.h

	0x4C bytes: the SWIG wrapper new_EngineProperty allocates that much.

	Evidence: the SWIG wrappers EngineProperty_* read and write the members inline
	(offsets at the members). The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __ENGINEPROPERTY_H__
#define __ENGINEPROPERTY_H__

#include "SubsystemProperty.h"
#include "TGStream.h"

class TGModelProperty;

// The type EngineProperty::Cast (0x6821C0) checks.
#define CT_ENGINE_PROPERTY		0x813D

// FUNCTION: STBC 0x006823e0 ??_GEngineProperty@@UAEPAXI@Z @game/EngineProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class EngineProperty : public SubsystemProperty {
public:
					EngineProperty( long id = 0 );
	virtual			~EngineProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00682260 ?GetObjType@EngineProperty@@UAEHXZ @game/EngineProperty
	virtual int		GetObjType( void ) { return CT_ENGINE_PROPERTY; }
	// FUNCTION: STBC 0x00682270 ?IsTypeOf@EngineProperty@@UAE_NH@Z @game/EngineProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_ENGINE_PROPERTY ) {
			return true;
		}
		return SubsystemProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x006822b0 ?GetClassNameA@EngineProperty@@UAEPADXZ @game/EngineProperty
	virtual char *	GetClassName( void ) { return "EngineProperty"; }
	// FUNCTION: STBC 0x006822c0 ?GetSwigTypeName@EngineProperty@@UAEPADXZ @game/EngineProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_EngineProperty"; }
	// FUNCTION: STBC 0x006822d0 ?GetPythonClassName@EngineProperty@@UAEPADXZ @game/EngineProperty
	virtual char *	GetPythonClassName( void ) { return "EnginePropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.EngineProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x006822e0 ?WriteScript@EngineProperty@@UAEXPAVTGStream@@@Z @game/EngineProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.EngineProperty_Create(" );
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

	static EngineProperty *	Cast( TGModelProperty * );
	static EngineProperty *	Create( char * );

	// Which engine the property describes (the SWIG constants
	// EngineProperty.EP_*, in value order).
	enum engineType_t {
		EP_IMPULSE,
		EP_WARP
	};

	int				GetEngineType( void ) { return engineType; }
	void			SetEngineType( int engineType_ ) { engineType = engineType_; }

protected:
	int				engineType;				// 0x48 an engineType_t
};

#endif /* !__ENGINEPROPERTY_H__ */
