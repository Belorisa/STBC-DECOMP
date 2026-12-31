/*
===============================================================================

	BlinkingLightProperty.h

	0x70 bytes: BlinkingLightProperty::Create allocates that much. The SWIG wrappers
	BlinkingLightProperty_* read the members inline (offsets at the members); SetColor writes the
	colour at 0x50. 

===============================================================================
*/

#ifndef __BLINKINGLIGHTPROPERTY_H__
#define __BLINKINGLIGHTPROPERTY_H__

#include "EffectEmitterProperty.h"
#include "TGColorA.h"
#include "TGStream.h"

class TGModelProperty;

// The type BlinkingLightProperty::Cast (0x67B510) checks.
#define CT_BLINKING_LIGHT_PROPERTY		0x8145

// FUNCTION: STBC 0x0067b7e0 ??_GBlinkingLightProperty@@UAEPAXI@Z @game/BlinkingLightProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class BlinkingLightProperty : public EffectEmitterProperty {
public:
					BlinkingLightProperty( long id = 0 );
	virtual			~BlinkingLightProperty( void );

	// TGObject
	// FUNCTION: STBC 0x0067b660 ?GetObjType@BlinkingLightProperty@@UAEHXZ @game/BlinkingLightProperty
	virtual int		GetObjType( void ) { return CT_BLINKING_LIGHT_PROPERTY; }
	// FUNCTION: STBC 0x0067b670 ?IsTypeOf@BlinkingLightProperty@@UAE_NH@Z @game/BlinkingLightProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_BLINKING_LIGHT_PROPERTY ) {
			return true;
		}
		return EffectEmitterProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0067b6b0 ?GetClassNameA@BlinkingLightProperty@@UAEPADXZ @game/BlinkingLightProperty
	virtual char *	GetClassName( void ) { return "BlinkingLightProperty"; }
	// FUNCTION: STBC 0x0067b6c0 ?GetSwigTypeName@BlinkingLightProperty@@UAEPADXZ @game/BlinkingLightProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_BlinkingLightProperty"; }
	// FUNCTION: STBC 0x0067b6d0 ?GetPythonClassName@BlinkingLightProperty@@UAEPADXZ @game/BlinkingLightProperty
	virtual char *	GetPythonClassName( void ) { return "BlinkingLightPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.BlinkingLightProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x0067b6e0 ?WriteScript@BlinkingLightProperty@@UAEXPAVTGStream@@@Z @game/BlinkingLightProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.BlinkingLightProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	WriteInit( TGStream *stream, char *variableName );
	virtual bool	Copy( TGModelProperty *property );

	static BlinkingLightProperty *	Cast( TGModelProperty * );
	static BlinkingLightProperty *	Create( char * );
	void	SetTextureName( char * );

	// The copies kept out of line are the SWIG wrappers' (Copy calls them).
	// FUNCTION: STBC 0x005b5380 ?GetColor@BlinkingLightProperty@@QAE?AVTGColorA@@XZ @game/ShipClassSetup
	TGColorA		GetColor( void ) { return color; }
	// FUNCTION: STBC 0x00646670 ?SetColor@BlinkingLightProperty@@QAEXVTGColorA@@@Z @game/AppWrap
	void			SetColor( TGColorA color_ ) { color = color_; }
	void			SetRadius( float radius_ ) { radius = radius_; }
	void			SetPeriod( float period_ ) { period = period_; }
	void			SetDuration( float duration_ ) { duration = duration_; }
	float			GetRadius( void ) { return ( radius ); }	// parentheses (invented)
	float			GetPeriod( void ) { return ( period ); }	// parentheses (invented)
	float			GetDuration( void ) { return ( duration ); }	// parentheses (invented)
	char *			GetTextureName( void ) { return textureName; }

protected:
	TGColorA		color;					// 0x50
	float			radius;					// 0x60
	float			period;					// 0x64
	float			duration;				// 0x68
	char *			textureName;			// 0x6C SetTextureName sets it
};

#endif /* !__BLINKINGLIGHTPROPERTY_H__ */
