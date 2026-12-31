/*
===============================================================================

	NiMaterialProperty.h

	The material colours of lit surfaces: ambient, diffuse, specular and
	emissive, the shininess and the alpha.

	Evidence: the vtable at 0x899EF8 (NiProperty's 14 slots, none added;
	Type returns 3); CreateClone (0x8009B0) allocates 0x58 bytes; the
	renderer reads a key at 0x18, the colours at 0x1C, 0x28, 0x34 and 0x40,
	the shininess at 0x4C, the alpha at 0x50 and a revision at 0x54, and
	uses the default material at 0x9A21F8. The NiRTTI is 0x9A21E0, named
	"NiMaterialProperty". The constructor (0x800910) is out of line; it
	takes each new material's key from a counter (0x978B3C).

===============================================================================
*/

#ifndef __NIMATERIALPROPERTY_H__
#define __NIMATERIALPROPERTY_H__

#include "NiColor.h"
#include "NiPointer.h"
#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x00801090 ??_GNiMaterialProperty@@UAEPAXI@Z @netimmerse/NiMaterialProperty
// FUNCTION: STBC 0x8010B0 ??1NiMaterialProperty@@UAE@XZ @netimmerse/NiMaterialProperty
class NiMaterialProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x801080 ?GetRTTI@NiMaterialProperty@@UBEPBVNiRTTI@@XZ @netimmerse/NiMaterialProperty
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiMaterialProperty );
public:

	/*
	================
	NiMaterialProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x899F30). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x00800b70 ??_GLinkRecord@NiMaterialProperty@@UAEPAXI@Z @netimmerse/NiMaterialProperty
	// FUNCTION: STBC 0x800B90 ??1LinkRecord@NiMaterialProperty@@UAE@XZ @netimmerse/NiMaterialProperty
	class LinkRecord : public NiObjectNET::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual int				Type();
	static int				GetType();

							NiMaterialProperty();

	// accessors (Gamebryo lineage names)
	int						GetIndex() const;
	const NiColor &			GetAmbientColor() const;
	const NiColor &			GetDiffuseColor() const;
	const NiColor &			GetSpecularColor() const;
	const NiColor &			GetEmittance() const;
	float					GetShineness() const;
	float					GetAlpha() const;
	unsigned int			GetRevisionID() const;
	void					SetRevisionID( unsigned int revision_ );	// AnimOnly.exe 0x459E60
	// set by every setter; NiPropertyState::GetMaterial turns it into a new revision
	bool					GetChanged() const;
	void					SetChanged( bool changed );
	// retail has no caller; the SDK's STBCExporter.dlu expands it (0x1002A560,
	// 0x1002C084, 0x1002D2CD)
	void					SetShineness( float shine );
	void					SetAlpha( float alpha_ );	// NiAlphaController::Update (0x7959D0)
	// the colour setters of NiMaterialColorController::Update (0x7AC3B0)
	void					SetAmbientColor( const NiColor &color );
	void					SetDiffuseColor( const NiColor &color );
	void					SetSpecularColor( const NiColor &color );
	void					SetEmittance( const NiColor &color );

	// the material of objects without one
	static NiPointer<NiMaterialProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiMaterialProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

protected:
	int						index;			// the renderer's material cache key (Gamebryo 1.1.2: m_iIndex)
	NiColor					ambient;
	NiColor					diffuse;
	NiColor					specular;
	NiColor					emissive;
	float					shininess;
	float					alpha;
	unsigned int			revID;			// the renderer compares it with its cached copy's (Gamebryo 1.1.2: m_uiRevID)

	static int				nextIndex;		// the index of the next material (DamageTool.exe's ms_iNextIndex, 0x4CC888)

	// the fields of the flags
	enum {
		CHANGED_POS			= 0			// GetChanged's and SetChanged's (name invented, after them)
	};
};

NiRegisterStream( NiMaterialProperty );

/*
================
NiMaterialProperty::GetType
================
*/
inline int NiMaterialProperty::GetType() {
	return MATERIAL;
}

/*
================
NiMaterialProperty::GetIndex
================
*/
inline int NiMaterialProperty::GetIndex() const {
	return index;
}

/*
================
NiMaterialProperty::GetAmbientColor
================
*/
inline const NiColor &NiMaterialProperty::GetAmbientColor() const {
	return ambient;
}

/*
================
NiMaterialProperty::GetDiffuseColor
================
*/
inline const NiColor &NiMaterialProperty::GetDiffuseColor() const {
	return diffuse;
}

/*
================
NiMaterialProperty::GetSpecularColor
================
*/
inline const NiColor &NiMaterialProperty::GetSpecularColor() const {
	return specular;
}

/*
================
NiMaterialProperty::GetEmittance
================
*/
inline const NiColor &NiMaterialProperty::GetEmittance() const {
	return emissive;
}

/*
================
NiMaterialProperty::GetShineness
================
*/
inline float NiMaterialProperty::GetShineness() const {
	return shininess;
}

/*
================
NiMaterialProperty::GetAlpha
================
*/
inline float NiMaterialProperty::GetAlpha() const {
	return alpha;
}

/*
================
NiMaterialProperty::GetRevisionID
================
*/
inline unsigned int NiMaterialProperty::GetRevisionID() const {
	return revID;
}

/*
================
NiMaterialProperty::SetRevisionID
================
*/
inline void NiMaterialProperty::SetRevisionID( unsigned int revision_ ) {
	revID = revision_;
}

/*
================
NiMaterialProperty::GetChanged
================
*/
inline bool NiMaterialProperty::GetChanged() const {
	return GetBit( CHANGED_POS );
}

// The setters stand in Gamebryo's order, SetChanged behind them, as the copies in Dark
// Age of Camelot's game.dll do (NetImmerse 3.1, 0x4358A2's callees).

/*
================
NiMaterialProperty::SetAmbientColor
================
*/
// FUNCTION: STBC 0x004a3dd0 ?SetAmbientColor@NiMaterialProperty@@QAEXABVNiColor@@@Z @game/PlacementObject
inline void NiMaterialProperty::SetAmbientColor( const NiColor &color ) {
	ambient = color;
	SetChanged( true );
}

/*
================
NiMaterialProperty::SetDiffuseColor
================
*/
// FUNCTION: STBC 0x004a3df0 ?SetDiffuseColor@NiMaterialProperty@@QAEXABVNiColor@@@Z @game/PlacementObject
inline void NiMaterialProperty::SetDiffuseColor( const NiColor &color ) {
	diffuse = color;
	SetChanged( true );
}

/*
================
NiMaterialProperty::SetSpecularColor
================
*/
inline void NiMaterialProperty::SetSpecularColor( const NiColor &color ) {
	specular = color;
	SetChanged( true );
}

/*
================
NiMaterialProperty::SetEmittance
================
*/
// FUNCTION: STBC 0x46C6D0 ?SetEmittance@NiMaterialProperty@@QAEXABVNiColor@@@Z @game/OBBRoot
inline void NiMaterialProperty::SetEmittance( const NiColor &color ) {
	emissive = color;
	SetChanged( true );
}

/*
================
NiMaterialProperty::SetShineness
================
*/
inline void NiMaterialProperty::SetShineness( float shine ) {
	shininess = shine;
	SetChanged( true );
}

/*
================
NiMaterialProperty::SetAlpha
================
*/
inline void NiMaterialProperty::SetAlpha( float alpha_ ) {
	alpha = alpha_;
	SetChanged( true );
}

/*
================
NiMaterialProperty::SetChanged
================
*/
inline void NiMaterialProperty::SetChanged( bool changed ) {
	SetBit( changed, CHANGED_POS );
}

/*
================
NiMaterialProperty::GetDefault
================
*/
// FUNCTION: STBC 0x7D8490 ?GetDefault@NiMaterialProperty@@SA?AV?$NiPointer@VNiMaterialProperty@@@@XZ @netimmerse/renderer/D3DMaterialState
inline NiPointer<NiMaterialProperty> NiMaterialProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiMaterialProperty::Type
================
*/
// FUNCTION: STBC 0x8010D0 ?Type@NiMaterialProperty@@UAEHXZ @netimmerse/NiMaterialProperty
inline int NiMaterialProperty::Type() {
	return MATERIAL;
}

#endif /* !__NIMATERIALPROPERTY_H__ */
