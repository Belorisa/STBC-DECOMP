/*
===============================================================================

	TorpedoTubeProperty.h

	0x90 bytes: the SWIG wrapper new_TorpedoTubeProperty allocates that much.

	Evidence: the SWIG wrappers TorpedoTubeProperty_* read and write the members inline
	(offsets at the members). The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __TORPEDOTUBEPROPERTY_H__
#define __TORPEDOTUBEPROPERTY_H__

#include "WeaponProperty.h"
#include "TGPoint3.h"
#include "TGStream.h"

class TGModelProperty;

// The type TorpedoTubeProperty::Cast (0x694FE0) checks.
#define CT_TORPEDO_TUBE_PROPERTY		0x8134

// FUNCTION: STBC 0x00695290 ??_GTorpedoTubeProperty@@UAEPAXI@Z @game/TorpedoTubeProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class TorpedoTubeProperty : public WeaponProperty {
public:
					TorpedoTubeProperty( long id = 0 );
	virtual			~TorpedoTubeProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00695110 ?GetObjType@TorpedoTubeProperty@@UAEHXZ @game/TorpedoTubeProperty
	virtual int		GetObjType( void ) { return CT_TORPEDO_TUBE_PROPERTY; }
	// FUNCTION: STBC 0x00695120 ?IsTypeOf@TorpedoTubeProperty@@UAE_NH@Z @game/TorpedoTubeProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_TORPEDO_TUBE_PROPERTY ) {
			return true;
		}
		return WeaponProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00695160 ?GetClassNameA@TorpedoTubeProperty@@UAEPADXZ @game/TorpedoTubeProperty
	virtual char *	GetClassName( void ) { return "TorpedoTubeProperty"; }
	// FUNCTION: STBC 0x00695170 ?GetSwigTypeName@TorpedoTubeProperty@@UAEPADXZ @game/TorpedoTubeProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_TorpedoTubeProperty"; }
	// FUNCTION: STBC 0x00695180 ?GetPythonClassName@TorpedoTubeProperty@@UAEPADXZ @game/TorpedoTubeProperty
	virtual char *	GetPythonClassName( void ) { return "TorpedoTubePropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.TorpedoTubeProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00695190 ?WriteScript@TorpedoTubeProperty@@UAEXPAVTGStream@@@Z @game/TorpedoTubeProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.TorpedoTubeProperty_Create(" );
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

	static TorpedoTubeProperty *	Cast( TGModelProperty * );
	static TorpedoTubeProperty *	Create( char * );

	// The out-of-line copies are TorpedoTube's.
	// FUNCTION: STBC 0x0057c370 ?GetDirection@TorpedoTubeProperty@@QAE?AVTGPoint3@@XZ @game/TorpedoTube
	TGPoint3		GetDirection( void ) { return direction; }
	void			SetDirection( TGPoint3 *direction_ ) { direction = *direction_; }
	// FUNCTION: STBC 0x0057c3d0 ?GetRight@TorpedoTubeProperty@@QAE?AVTGPoint3@@XZ @game/TorpedoTube
	TGPoint3		GetRight( void ) { return right; }
	void			SetRight( TGPoint3 *right_ ) { right = *right_; }
	float			GetImmediateDelay( void ) { return immediateDelay; }
	void			SetImmediateDelay( float immediateDelay_ ) { immediateDelay = immediateDelay_; }
	float			GetReloadDelay( void ) { return reloadDelay; }
	void			SetReloadDelay( float reloadDelay_ ) { reloadDelay = reloadDelay_; }
	int				GetMaxReady( void ) { return maxReady; }
	void			SetMaxReady( int maxReady_ ) { maxReady = maxReady_; }

protected:
	// Builds the display model's geometry under the root node (invented name, as PhaserProperty's).
	void			UpdateDisplayModel( NiNode *root );

	NiNode *		debugNode;				// 0x68 built by slot 15, as SubsystemProperty's; NULL until then (invented name)
	TGPoint3		direction;				// 0x6C the launch direction, in the ship's frame
	TGPoint3		right;					// 0x78
	float			immediateDelay;			// 0x84
	float			reloadDelay;			// 0x88
	int				maxReady;				// 0x8C
};

#endif /* !__TORPEDOTUBEPROPERTY_H__ */
