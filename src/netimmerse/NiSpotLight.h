/*
===============================================================================

	NiSpotLight.h

	A point light limited to a cone around its local x axis.

	Evidence: the vtable at 0x89A0D4 (NiLight's 40 slots, slot 39 returning
	3); the constructor (0x806C70) runs NiPointLight's inline one, sets the
	world direction at 0x154 to (1, 0, 0) and clears the floats at 0x160
	and 0x164; the world update (0x806D20) calls NiPointLight's, rotates
	NiPoint3::UNIT_X by the world rotation into the direction and bumps the
	revision again; the destructor (0x806CC0) first tells every renderer to
	drop the light, then runs NiPointLight's; the NiRTTI (0x9A23F8) is
	named "NiSpotLight" with NiPointLight's as its base; the viewer strings
	name the members ("m_wDir", "m_fSpotAngle", "m_fSpotExponent").

===============================================================================
*/

#ifndef __NISPOTLIGHT_H__
#define __NISPOTLIGHT_H__

#include "NiPointLight.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x008074B0 ??_GNiSpotLight@@UAEPAXI@Z @netimmerse/NiSpotLight
class NiSpotLight : public NiPointLight {
public:
	// FUNCTION: STBC 0x008074A0 ?GetRTTI@NiSpotLight@@UBEPBVNiRTTI@@XZ @netimmerse/NiSpotLight
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiSpotLight );
public:

	/*
	================
	NiSpotLight::LinkRecord

	CreateFromStream (0x806F10) allocates 0x40 bytes and stores the effect's record
	layout under its own vptr (0x89A174); it adds nothing to it. The class name
	is DamageTool.exe's.
	================
	*/
	// FUNCTION: STBC 0x807020 ??_GLinkRecord@NiSpotLight@@UAEPAXI@Z @netimmerse/NiSpotLight
	// FUNCTION: STBC 0x807040 ??1LinkRecord@NiSpotLight@@UAE@XZ @netimmerse/NiSpotLight
	class LinkRecord : public NiPointLight::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiSpotLight();

protected:
	virtual void			UpdateWorldData();
public:

	virtual EffectType		GetEffectType() const;

							NiSpotLight();

	const NiPoint3 &		GetWorldDirection() const;
	float					GetSpotAngle() const;
	float					GetSpotExponent() const;
	// each marks the light changed (Gamebryo lineage names)
	void					SetSpotAngle( float angle );
	// retail has no caller; the SDK's STBCExporter.dlu expands it (0x10027B06)
	void					SetSpotExponent( float exponent );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	NiPoint3				worldDirection;		// the local x axis in world space ("m_wDir")
	float					spotAngle;
	float					spotExponent;
};

NiRegisterStream( NiSpotLight );

/*
================
NiSpotLight::GetWorldDirection
================
*/
inline const NiPoint3 &NiSpotLight::GetWorldDirection() const {
	return worldDirection;
}

/*
================
NiSpotLight::GetSpotAngle
================
*/
inline float NiSpotLight::GetSpotAngle() const {
	return spotAngle;
}

/*
================
NiSpotLight::GetSpotExponent
================
*/
inline float NiSpotLight::GetSpotExponent() const {
	return spotExponent;
}

/*
================
NiSpotLight::SetSpotAngle
================
*/
inline void NiSpotLight::SetSpotAngle( float angle ) {
	spotAngle = angle;
	IncRevisionID();
}

/*
================
NiSpotLight::SetSpotExponent
================
*/
inline void NiSpotLight::SetSpotExponent( float exponent ) {
	spotExponent = exponent;
	IncRevisionID();
}

/*
================
NiSpotLight::GetEffectType
================
*/
// FUNCTION: STBC 0x008074E0 ?GetEffectType@NiSpotLight@@UBE?AW4EffectType@NiDynamicEffect@@XZ @netimmerse/NiSpotLight
inline NiDynamicEffect::EffectType NiSpotLight::GetEffectType() const {
	return SPOT_LIGHT;
}

#endif /* !__NISPOTLIGHT_H__ */
