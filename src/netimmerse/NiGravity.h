/*
===============================================================================

	NiGravity.h

	A force that accelerates particles along a direction (planar) or toward
	a point (spherical), optionally weakening with distance.

	Evidence: the NiRTTI (0x9A0340) is named "NiGravity" with NiForce's as
	its base; the vtable at 0x898348 replaces GetRTTI, CreateClone, the five
	streaming slots, the destructor and NiForce's three slots; the
	constructor (0x79E810) sets the float at 0x10 to 1 and clears the rest;
	CreateClone allocates 0x48 bytes. The stream stores two floats, a type
	and two points; type 1 measures from the point, the others along the
	direction. The member names follow the Gamebryo lineage (m_fDecay,
	m_fStrength, m_eType, m_kPosition, m_kDirection; FORCE_PLANAR,
	FORCE_SPHERICAL).

===============================================================================
*/

#ifndef __NIGRAVITY_H__
#define __NIGRAVITY_H__

#include "NiForce.h"
#include "NiPoint3.h"
#include "NiStream.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x79F060 ??_GNiGravity@@UAEPAXI@Z @netimmerse/NiGravity
// FUNCTION: STBC 0x79F080 ??1NiGravity@@UAE@XZ @netimmerse/NiGravity
class NiGravity : public NiForce {
public:
	enum ForceType {
		FORCE_PLANAR,
		FORCE_SPHERICAL
	};

	// FUNCTION: STBC 0x79F050 ?GetRTTI@NiGravity@@UBEPBVNiRTTI@@XZ @netimmerse/NiGravity
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiGravity );
public:

	/*
	================
	NiGravity::LinkRecord

	The record CreateFromStream hands the stream: NiObject's link ID under a vtable
	of its own (0x8983C4). The class name follows DamageTool.exe's records (no build shows this one).
	================
	*/
	// FUNCTION: STBC 0x79ED60 ??_GLinkRecord@NiGravity@@UAEPAXI@Z @netimmerse/NiGravity
	// FUNCTION: STBC 0x79ED80 ??1LinkRecord@NiGravity@@UAE@XZ @netimmerse/NiGravity
	class LinkRecord : public NiObject::LinkRecord {
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual bool			Apply( NiPoint3 &position_, NiPoint3 &velocity, float &deltaTime, float time );
	virtual void			UpdateWorld( const NiMatrix3 &rotate, const NiPoint3 &translate, float scale );
	virtual void			UpdateWorldIdentity();

							NiGravity();

	// the setters (Gamebryo lineage names). Retail has no caller; the SDK's
	// STBCExporter.dlu expands them (0x1003BF7E to 0x1003C08D). The world copy
	// is set with the model one, until UpdateWorld comes
	void					SetDecay( float decay_ );
	void					SetStrength( float strength_ );
	void					SetType( ForceType type_ );
	void					SetPos( const NiPoint3 &pos );
	void					SetDir( const NiPoint3 &dir );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	float					decay;			// 0: no falloff with distance
	float					strength;
	ForceType				type;
	NiPoint3				position;		// model space
	NiPoint3				direction;
	NiPoint3				worldPosition;	// set by UpdateWorld
	NiPoint3				worldDirection;
};

NiRegisterStream( NiGravity );

/*
================
NiGravity::SetDecay
================
*/
inline void NiGravity::SetDecay( float decay_ ) {
	decay = decay_;
}

/*
================
NiGravity::SetStrength
================
*/
inline void NiGravity::SetStrength( float strength_ ) {
	strength = strength_;
}

/*
================
NiGravity::SetType
================
*/
inline void NiGravity::SetType( ForceType type_ ) {
	type = type_;
}

/*
================
NiGravity::SetPos
================
*/
inline void NiGravity::SetPos( const NiPoint3 &pos ) {
	position = worldPosition = pos;
}

/*
================
NiGravity::SetDir
================
*/
inline void NiGravity::SetDir( const NiPoint3 &dir ) {
	direction = worldDirection = dir;
}

#endif /* !__NIGRAVITY_H__ */
