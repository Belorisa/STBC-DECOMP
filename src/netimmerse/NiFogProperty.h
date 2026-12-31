/*
===============================================================================

	NiFogProperty.h

	The fog that covers objects with distance: on/off and the fog function
	packed in NiProperty's flags, the depth, and the colour.

	Evidence: the vtable at 0x888998 (NiProperty's 14 slots, none added;
	Type returns 2); CreateClone (0x7FDB90) allocates 0x28 bytes, sets
	the float at 0x18 to 1.0 and clears the colour at 0x1C; the renderer
	reads the fog bit (0x2) and the function (bits 3-4). The NiRTTI is
	0x9A20C8, named "NiFogProperty".

===============================================================================
*/

#ifndef __NIFOGPROPERTY_H__
#define __NIFOGPROPERTY_H__

#include "NiColor.h"
#include "NiProperty.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x004127c0 ??_GNiFogProperty@@UAEPAXI@Z @game/SetClass
// FUNCTION: STBC 0x4127E0 ??1NiFogProperty@@UAE@XZ @game/SetClass
class NiFogProperty : public NiProperty {
public:
	// FUNCTION: STBC 0x4127B0 ?GetRTTI@NiFogProperty@@UBEPBVNiRTTI@@XZ @game/SetClass
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiFogProperty );
public:

	/*
	================
	NiFogProperty::LinkRecord

	The record CreateFromStream hands the stream: NiObjectNET's link IDs under a
	vtable of its own (0x899D3C). The class name is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x007fdd40 ??_GLinkRecord@NiFogProperty@@UAEPAXI@Z @netimmerse/NiFogProperty
	// FUNCTION: STBC 0x7FDD60 ??1LinkRecord@NiFogProperty@@UAE@XZ @netimmerse/NiFogProperty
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

	// the fields of the flags
	enum {
		FOG_ENABLE_MASK		= 0x0002,
		FOG_ENABLE_POS		= 1,
		FOG_FUNCTION_MASK	= 0x0018,
		FOG_FUNCTION_POS	= 3
	};

	// the fog functions, stored shifted into the flags (Gamebryo lineage
	// names). Evidence: the viewer strings (0x7FDE70) switch on the
	// shifted-down field; the renderer's test of the masked bits against
	// 8 is the compiler's folding of the shift.
	enum FogFunction {
		FOG_Z_LINEAR,
		FOG_RANGE_SQ,
		FOG_VERTEX_ALPHA
	};

							NiFogProperty() {
								SetFog( false );
								depth = 1.0f;
								SetFogFunction( FOG_Z_LINEAR );
								color = NiColor( 0.0f, 0.0f, 0.0f );
							}

	// accessors (Gamebryo lineage names)
	void					SetFog( bool fog );
	void					SetFogFunction( FogFunction function );
	bool					GetFog() const;
	FogFunction				GetFogFunction() const;
	void					SetDepth( float depth_ );
	float					GetDepth() const;
	const NiColor &			GetFogColor() const;
	void					SetFogColor( const NiColor &color_ );

	// the fog property of objects without one
	static NiPointer<NiFogProperty>	GetDefault();

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

	// the default property, which the file-scope init object creates
	static NiPointer<NiFogProperty>	defaultProperty;	// the original's ms_spDefault; `default` is a keyword

	// "<prefix> = <function>" in a new string that the caller deletes
	static char *			GetViewerString( const char *prefix, FogFunction function );
protected:

	float					depth;		// 1.0 after construction
	NiColor					color;
};

NiRegisterStream( NiFogProperty );

/*
================
NiFogProperty::GetType
================
*/
inline int NiFogProperty::GetType() {
	return FOG;
}

/*
================
NiFogProperty::SetFog
================
*/
inline void NiFogProperty::SetFog( bool fog ) {
	SetBit( fog, FOG_ENABLE_POS );
}

/*
================
NiFogProperty::SetFogFunction
================
*/
inline void NiFogProperty::SetFogFunction( FogFunction function ) {
	SetField( (unsigned short)function, FOG_FUNCTION_MASK >> FOG_FUNCTION_POS, FOG_FUNCTION_POS );
}

/*
================
NiFogProperty::GetFog
================
*/
inline bool NiFogProperty::GetFog() const {
	return ( flags & FOG_ENABLE_MASK ) != 0;
}

/*
================
NiFogProperty::GetFogFunction
================
*/
inline NiFogProperty::FogFunction NiFogProperty::GetFogFunction() const {
	return (FogFunction)( ( flags & FOG_FUNCTION_MASK ) >> FOG_FUNCTION_POS );
}

/*
================
NiFogProperty::SetDepth
================
*/
inline void NiFogProperty::SetDepth( float depth_ ) {
	depth = depth_;
}

/*
================
NiFogProperty::GetDepth
================
*/
inline float NiFogProperty::GetDepth() const {
	return depth;
}

/*
================
NiFogProperty::GetFogColor
================
*/
inline const NiColor &NiFogProperty::GetFogColor() const {
	return color;
}

/*
================
NiFogProperty::SetFogColor
================
*/
inline void NiFogProperty::SetFogColor( const NiColor &color_ ) {
	color = color_;
}

/*
================
NiFogProperty::GetDefault
================
*/
// FUNCTION: STBC 0x820BC0 ?GetDefault@NiFogProperty@@SA?AV?$NiPointer@VNiFogProperty@@@@XZ @netimmerse/NiPropertyState
inline NiPointer<NiFogProperty> NiFogProperty::GetDefault() {
	return defaultProperty;
}

/*
================
NiFogProperty::Type
================
*/
// FUNCTION: STBC 0x412810 ?Type@NiFogProperty@@UAEHXZ @game/SetClass
inline int NiFogProperty::Type() {
	return FOG;
}

#endif /* !__NIFOGPROPERTY_H__ */
