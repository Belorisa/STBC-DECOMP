/*
===============================================================================

	TractorBeamProperty.h

	0x140 bytes: the SWIG wrapper new_TractorBeamProperty allocates that much.

	Evidence: the SWIG wrappers TractorBeamProperty_* read and write the members inline
	(offsets at the members). The virtual functions are not declared yet.

===============================================================================
*/

#ifndef __TRACTORBEAMPROPERTY_H__
#define __TRACTORBEAMPROPERTY_H__

#include "EnergyWeaponProperty.h"
#include "NiColor.h"
#include "TGPoint3.h"
#include "TGStream.h"

class TGModelProperty;

// The type TractorBeamProperty::Cast (0x6966B0) checks.
#define CT_TRACTOR_BEAM_PROPERTY		0x8136

// FUNCTION: STBC 0x00696b20 ??_GTractorBeamProperty@@UAEPAXI@Z @game/TractorBeamProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class TractorBeamProperty : public EnergyWeaponProperty {
public:
					TractorBeamProperty( long id = 0 );
	virtual			~TractorBeamProperty( void );

	// TGObject
	// FUNCTION: STBC 0x00696990 ?GetObjType@TractorBeamProperty@@UAEHXZ @game/TractorBeamProperty
	virtual int		GetObjType( void ) { return CT_TRACTOR_BEAM_PROPERTY; }
	// FUNCTION: STBC 0x006969a0 ?IsTypeOf@TractorBeamProperty@@UAE_NH@Z @game/TractorBeamProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_TRACTOR_BEAM_PROPERTY ) {
			return true;
		}
		return EnergyWeaponProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x006969f0 ?GetClassNameA@TractorBeamProperty@@UAEPADXZ @game/TractorBeamProperty
	virtual char *	GetClassName( void ) { return "TractorBeamProperty"; }
	// FUNCTION: STBC 0x00696a00 ?GetSwigTypeName@TractorBeamProperty@@UAEPADXZ @game/TractorBeamProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_TractorBeamProperty"; }
	// FUNCTION: STBC 0x00696a10 ?GetPythonClassName@TractorBeamProperty@@UAEPADXZ @game/TractorBeamProperty
	virtual char *	GetPythonClassName( void ) { return "TractorBeamPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.TractorBeamProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00696a20 ?WriteScript@TractorBeamProperty@@UAEXPAVTGStream@@@Z @game/TractorBeamProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.TractorBeamProperty_Create(" );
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

	static TractorBeamProperty *	Cast( TGModelProperty * );
	static TractorBeamProperty *	Create( char * );
	void	SetTextureName( char * );

	TGPoint3		GetOrientationForward( void );
	TGPoint3		GetOrientationUp( void );
	TGPoint3		GetOrientationRight( void );
	// Sets the forward and up axes; right is their cross product.
	void			SetOrientation( const NiPoint3 &forward, const NiPoint3 &up );
	void			SetOrientation( const TGPoint3 &forward, const TGPoint3 &up ) { SetOrientation( (NiPoint3)forward, (NiPoint3)up ); }
	// Copies the forward and up axes out (invented: no SWIG name or out-of-line copy; the two-output
	// GetOrientation of TractorBeamProjector 0x57EB60 and TGSound 0x70BE80 is the idiom). Copy's two axis
	// copies are NiPoint3::operator= calls one inline level down in retail.
	void			GetOrientation( NiPoint3 &forward, NiPoint3 &up ) { forward = orientationForward; up = orientationUp; }
	void			SetArcWidthAngles( float min, float max ) { arcWidthAngleMin = min; arcWidthAngleMax = max; }
	void			SetArcHeightAngles( float min, float max ) { arcHeightAngleMin = min; arcHeightAngleMax = max; }
	void			GetArcWidthAngles( float *min, float *max ) { *min = arcWidthAngleMin; *max = arcWidthAngleMax; }
	void			GetArcHeightAngles( float *min, float *max ) { *min = arcHeightAngleMin; *max = arcHeightAngleMax; }
	float			GetArcWidthAngleMin( void ) { return arcWidthAngleMin; }
	float			GetArcWidthAngleMax( void ) { return arcWidthAngleMax; }
	float			GetArcHeightAngleMin( void ) { return arcHeightAngleMin; }
	float			GetArcHeightAngleMax( void ) { return arcHeightAngleMax; }
	int				GetTextureStart( void ) { return textureStart; }
	void			SetTextureStart( int textureStart_ ) { textureStart = textureStart_; }
	int				GetTextureEnd( void ) { return textureEnd; }
	void			SetTextureEnd( int textureEnd_ ) { textureEnd = textureEnd_; }
	char *			GetTextureName( void ) { return textureName; }
	NiColorA		GetOuterShellColor( void ) { return outerShellColor; }
	NiColorA		GetInnerShellColor( void ) { return innerShellColor; }
	NiColorA		GetOuterCoreColor( void ) { return outerCoreColor; }
	NiColorA		GetInnerCoreColor( void ) { return innerCoreColor; }
	// The copies kept out of line are the SWIG wrappers' (Copy calls them).
	// FUNCTION: STBC 0x00640b20 ?SetOuterShellColor@TractorBeamProperty@@QAEXVNiColorA@@@Z @game/AppWrap
	void			SetOuterShellColor( NiColorA color ) { outerShellColor = color; }
	// FUNCTION: STBC 0x00640c10 ?SetInnerShellColor@TractorBeamProperty@@QAEXVNiColorA@@@Z @game/AppWrap
	void			SetInnerShellColor( NiColorA color ) { innerShellColor = color; }
	// FUNCTION: STBC 0x00640d00 ?SetOuterCoreColor@TractorBeamProperty@@QAEXVNiColorA@@@Z @game/AppWrap
	void			SetOuterCoreColor( NiColorA color ) { outerCoreColor = color; }
	// FUNCTION: STBC 0x00640df0 ?SetInnerCoreColor@TractorBeamProperty@@QAEXVNiColorA@@@Z @game/AppWrap
	void			SetInnerCoreColor( NiColorA color ) { innerCoreColor = color; }
	int				GetNumSides( void ) { return numSides; }
	void			SetNumSides( int numSides_ ) { numSides = numSides_; }
	float			GetMainRadius( void ) { return mainRadius; }
	void			SetMainRadius( float mainRadius_ ) { mainRadius = mainRadius_; }
	float			GetTaperRadius( void ) { return taperRadius; }
	void			SetTaperRadius( float taperRadius_ ) { taperRadius = taperRadius_; }
	float			GetCoreScale( void ) { return coreScale; }
	void			SetCoreScale( float coreScale_ ) { coreScale = coreScale_; }
	float			GetTaperRatio( void ) { return taperRatio; }
	void			SetTaperRatio( float taperRatio_ ) { taperRatio = taperRatio_; }
	float			GetTaperMinLength( void ) { return taperMinLength; }
	void			SetTaperMinLength( float taperMinLength_ ) { taperMinLength = taperMinLength_; }
	float			GetTaperMaxLength( void ) { return taperMaxLength; }
	void			SetTaperMaxLength( float taperMaxLength_ ) { taperMaxLength = taperMaxLength_; }
	float			GetLengthTextureTilePerUnit( void ) { return lengthTextureTilePerUnit; }
	void			SetLengthTextureTilePerUnit( float lengthTextureTilePerUnit_ ) { lengthTextureTilePerUnit = lengthTextureTilePerUnit_; }
	float			GetPerimeterTile( void ) { return perimeterTile; }
	void			SetPerimeterTile( float perimeterTile_ ) { perimeterTile = perimeterTile_; }
	float			GetTextureSpeed( void ) { return textureSpeed; }
	void			SetTextureSpeed( float textureSpeed_ ) { textureSpeed = textureSpeed_; }
	float			GetTractorBeamWidth( void ) { return ( tractorBeamWidth ); }	// parentheses (invented)
	void			SetTractorBeamWidth( float tractorBeamWidth_ ) { tractorBeamWidth = tractorBeamWidth_; }

protected:
	// Builds the display model's geometry under the root node (invented name, as PhaserProperty's).
	void			UpdateDisplayModel( NiNode *root );
	// The display model's pieces and their updates (invented name, as PhaserProperty's).
	NiAVObject *	CreateAxisLines( float radius );
	NiAVObject *	CreateArcLines( float size );
	void			UpdateAxisLines( float radius );
	void			UpdateArcLines( float size );

	NiNode *		debugNode;				// 0x90 built by slot 15, as SubsystemProperty's; NULL until then; saved as its address and resolved on load (invented name)
	float			arcWidthAngleMin;		// 0x94
	float			arcWidthAngleMax;		// 0x98
	float			arcHeightAngleMin;		// 0x9C
	float			arcHeightAngleMax;		// 0xA0
	NiPoint3		orientationForward;		// 0xA4 the projector's facing, in the ship's frame
	NiPoint3		orientationUp;			// 0xB0
	NiPoint3		orientationRight;		// 0xBC (the name follows TractorBeamProperty_GetOrientationRight)
	int				textureStart;			// 0xC8
	int				textureEnd;				// 0xCC
	char *			textureName;			// 0xD0 SetTextureName sets it
	NiColorA		outerShellColor;		// 0xD4
	NiColorA		innerShellColor;		// 0xE4
	NiColorA		outerCoreColor;			// 0xF4
	NiColorA		innerCoreColor;			// 0x104
	int				numSides;				// 0x114
	float			mainRadius;				// 0x118
	float			taperRadius;			// 0x11C
	float			coreScale;				// 0x120
	float			taperRatio;				// 0x124
	float			taperMinLength;			// 0x128
	float			taperMaxLength;			// 0x12C
	float			lengthTextureTilePerUnit; // 0x130
	float			perimeterTile;			// 0x134
	float			textureSpeed;			// 0x138
	float			tractorBeamWidth;		// 0x13C
};

/*
================
TractorBeamProperty::GetOrientationForward
================
*/
// FUNCTION: STBC 0x0057ead0 @game/TractorBeamProjector
inline TGPoint3 TractorBeamProperty::GetOrientationForward( void ) {
	return orientationForward;
}

/*
================
TractorBeamProperty::GetOrientationUp
================
*/
// FUNCTION: STBC 0x0057eb30 @game/TractorBeamProjector
inline TGPoint3 TractorBeamProperty::GetOrientationUp( void ) {
	return orientationUp;
}

/*
================
TractorBeamProperty::GetOrientationRight
================
*/
// FUNCTION: STBC 0x0057f530 @game/TractorBeamProjector
inline TGPoint3 TractorBeamProperty::GetOrientationRight( void ) {
	return orientationRight;
}

#endif /* !__TRACTORBEAMPROPERTY_H__ */
