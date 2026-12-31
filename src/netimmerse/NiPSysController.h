/*
===============================================================================

	NiPSysController.h

	Emits, moves and retires the particles of its target: an NiParticles,
	whose model data holds the positions, or an NiNode, which gets one
	child node per particle carrying a clone of the particle object.

	Evidence: the static initializer at 0x7AE970 builds the NiRTTI at
	0x9A0770 ("NiParticleSystemController", based on NiTimeController's);
	the vtable at 0x898790 has NiTimeController's 20 slots and adds one
	(slot 20, 0x7AF450, which finds whether the target is an NiParticles
	or an NiNode); CreateFromStream (0x7B2320) allocates 0x150 bytes and a
	0x78-byte load record; the constructor (0x7AEB70) takes the color
	data, the destructor (0x7AED80) frees the per-particle arrays, the
	saved particles, the particle objects and the force and collider
	chains. The member names are invented unless noted: the class has no
	viewer strings beyond its banner, and NetImmerse 3.1's file layout
	differs from the later public descriptions.

===============================================================================
*/

#ifndef __NIPSYSCONTROLLER_H__
#define __NIPSYSCONTROLLER_H__

#include "NiColorData.h"
#include "NiObjectNET.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiTArray.h"
#include "NiTimeController.h"
#include "NiStreamMacros.h"

class NiAVObject;
// declared only: retail registers NiForce behind this class in its unit (0x8D5C54,
// 0x8D5C58)
class NiForce;
class NiNode;
class NiParticles;
class NiTriShape;

// FUNCTION: STBC 0x7B3AF0 ??_GNiParticleSystemController@@UAEPAXI@Z @netimmerse/NiPSysController
class NiParticleSystemController : public NiTimeController {
public:
	// flags, past NiTimeController's
	enum {
		UNKNOWN_10_POS		= 4,		// cleared by the constructor
		UNKNOWN_20_POS		= 5,		// set by the constructor
		UNKNOWN_C0_MASK		= 0x0003,	// a 2-bit field at 0x00C0, 1 after construction
		UNKNOWN_C0_POS		= 6,
		UNKNOWN_700_MASK	= 0x0007,	// a 3-bit field at 0x0700, 0 after construction
		UNKNOWN_700_POS		= 8,
		UNKNOWN_7800_MASK	= 0x000F,	// a 4-bit field at 0x7800
		UNKNOWN_7800_POS	= 11
	};

	/*
	================
	NiParticleSystemController::Rotation

	A particle's rotation: an angle about an axis (name invented).
	================
	*/
	struct Rotation {
		float				angle;
		NiPoint3			axis;
	};

	/*
	================
	NiParticleSystemController::Particle

	A particle saved with the controller and emitted again when the system
	restarts (name invented).
	================
	*/
	// FUNCTION: STBC 0x7AF9B0 ??0Particle@NiParticleSystemController@@QAE@XZ @netimmerse/NiPSysController
	// FUNCTION: STBC 0x7AF0B0 ??1Particle@NiParticleSystemController@@QAE@XZ @netimmerse/NiPSysController
	// FUNCTION: STBC 0x7AEFE0 ??_EParticle@NiParticleSystemController@@QAEPAXI@Z @netimmerse/NiPSysController
	struct Particle {
		float				rotationSpeed;	// radians a second (name invented: UpdateParticles turns rotation.angle by it)
		float				age;			// its age when saved; a spawned child starts lifeSpan younger (name invented)
		int					generation;		// the spawn generation, 0 for an emitted particle
		NiPoint3			position;
		NiPoint3			direction;		// scaled by the emission speed
		NiPointer<NiTriShape>	object;		// cloned into the particle's node, or NULL
		Rotation			rotation;
	};

	// FUNCTION: STBC 0x7B3AE0 ?GetRTTI@NiParticleSystemController@@UBEPBVNiRTTI@@XZ @netimmerse/NiPSysController
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiParticleSystemController );
public:

	/*
	================
	NiParticleSystemController::LinkRecord

	The link IDs LoadBinary (0x7B2460) reads and LinkObject (0x7B2910)
	resolves: the particle object's and the color data's, the particle
	objects', the saved particles' objects', the forces' and the colliders'.
	The class name is DamageTool.exe's convention (no build shows this one); its vtable is 0x8987E8.
	================
	*/
	// FUNCTION: STBC 0x7B3B10 ??_GLinkRecord@NiParticleSystemController@@UAEPAXI@Z @netimmerse/NiPSysController
	// FUNCTION: STBC 0x7B3B30 ??1LinkRecord@NiParticleSystemController@@UAE@XZ @netimmerse/NiPSysController
	class LinkRecord : public NiTimeController::LinkRecord {
	public:
								LinkRecord() : forceLinkIDs( 1, 1 ), colliderLinkIDs( 1, 1 ) {
									particleObjectLinkID = 0;
									colorDataLinkID = 0;
								}

		NiNode *				particleObjectLinkID;
		NiColorData *			colorDataLinkID;
		// The first array's vtable (0x8987F0) is NiDynamicEffect::LinkRecord's
		// NiTArray<NiNode *>; the second (0x88BA2C, destructors 0x46C540 and
		// 0x46C630) is OBBForest's array of triangle shapes (built at 0x463FC0),
		// so it is an NiTArray<NiTriShape *>; the force and collider arrays
		// share the third (0x8987EC), taken as the pointer type the IDs stand
		// for, as NiNode::LinkRecord's are
		NiTArray<NiNode *>		particleObjectLinkIDs;
		NiTArray<NiTriShape *>	savedParticleLinkIDs;
		NiTArray<NiForce *>		forceLinkIDs;
		NiTArray<NiForce *>		colliderLinkIDs;
	};

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiParticleSystemController();

	virtual void			PostLinkObject();

	virtual void			Update( float time );
	virtual void			SetTarget( NiObjectNET *target_ );
	virtual bool			TargetIsRequiredType() const;

	// finds whether the target is an NiParticles or an NiNode, and sizes
	// the arrays for an NiParticles' vertices (name invented: PostLinkObject
	// and SetTarget call it)
	virtual void			InitializeTarget();

							NiParticleSystemController( NiColorData *colorData_ = 0 );

	// the particles' colour over their lives (Gamebryo lineage name)
	void					SetColorData( NiColorData *colorData_ ) { colorData = colorData_; }

	// the first NiParticleSystemController of the target's list (name
	// invented)
	static NiParticleSystemController *	GetController( NiObjectNET *target );

	// the normal the particles are emitted about, and two unit vectors
	// perpendicular to it and to each other
	NiPoint3				GetInitialNormal() const { return initialNormal; }	// Gamebryo lineage name
	void					SetInitialNormal( const NiPoint3 &normal );

	// each member, as the debug copy's CopyMembers reads and writes them
	// (AnimOnly.exe 0x4A1A53; named after the members they reach)
	bool					GetUnknown10() const { return GetBit( UNKNOWN_10_POS ); }
	void					SetUnknown10( bool value ) { SetBit( value, UNKNOWN_10_POS ); }
	float					GetInitialSize() const { return initialSize; }
	void					SetInitialSize( float value ) { initialSize = value; }
	float					GetSpeed() const { return speed; }
	void					SetSpeed( float value ) { speed = value; }
	float					GetSpeedRandom() const { return speedRandom; }
	void					SetSpeedRandom( float value ) { speedRandom = value; }
	float					GetLifeSpan() const { return lifeSpan; }
	void					SetLifeSpan( float value ) { lifeSpan = value; }
	float					GetLifeSpanVar() const { return lifeSpanVar; }
	void					SetLifeSpanVar( float value ) { lifeSpanVar = value; }
	float					GetBirthRate() const { return birthRate; }
	void					SetBirthRate( float value ) { birthRate = value; }
	float					GetEmitterHeight() const { return emitterHeight; }
	void					SetEmitterHeight( float value ) { emitterHeight = value; }
	float					GetEmitterWidth() const { return emitterWidth; }
	void					SetEmitterWidth( float value ) { emitterWidth = value; }
	float					GetEmitterDepth() const { return emitterDepth; }
	void					SetEmitterDepth( float value ) { emitterDepth = value; }
	float					GetNormalJitter() const { return normalJitter; }
	void					SetNormalJitter( float value ) { normalJitter = value; }
	float					GetDirDeclinationVar() const { return dirDeclinationVar; }
	void					SetDirDeclinationVar( float value ) { dirDeclinationVar = value; }
	float					GetDirDeclination() const { return dirDeclination; }
	void					SetDirDeclination( float value ) { dirDeclination = value; }
	float					GetDirPlanarAngleVar() const { return dirPlanarAngleVar; }
	void					SetDirPlanarAngleVar( float value ) { dirPlanarAngleVar = value; }
	float					GetDirPlanarAngle() const { return dirPlanarAngle; }
	void					SetDirPlanarAngle( float value ) { dirPlanarAngle = value; }
	float					GetUnknown108() const { return unknown108; }
	void					SetUnknown108( float value ) { unknown108 = value; }
	float					GetRotationPeriod() const { return rotationPeriod; }
	void					SetRotationPeriod( float value ) { rotationPeriod = value; }
	float					GetRotationPeriodVar() const { return rotationPeriodVar; }
	void					SetRotationPeriodVar( float value ) { rotationPeriodVar = value; }
	float					GetRunUpTime() const { return runUpTime; }
	void					SetRunUpTime( float value ) { runUpTime = value; }
	float					GetEmitStop() const { return emitStop; }
	void					SetEmitStop( float value ) { emitStop = value; }
	int						GetUnknown54() const { return unknown54; }
	void					SetUnknown54( int value ) { unknown54 = value; }
	int						GetUnknown58() const { return unknown58; }
	void					SetUnknown58( int value ) { unknown58 = value; }
	int						GetNumGenerations() const { return numGenerations; }
	void					SetNumGenerations( int value ) { numGenerations = value; }
	int						GetUseRotationAxis() const { return useRotationAxis; }
	void					SetUseRotationAxis( int value ) { useRotationAxis = value; }
	unsigned int			GetNumParticleObjects() const { return numParticleObjects; }
	NiPoint3				GetRotationAxis() const { return rotationAxis; }
	void					SetRotationAxis( const NiPoint3 &value ) { rotationAxis = value; }
	int						GetUnknownC0() const { return GetField( UNKNOWN_C0_MASK, UNKNOWN_C0_POS ); }
	void					SetUnknownC0( int value ) { SetField( (unsigned short)value, UNKNOWN_C0_MASK, UNKNOWN_C0_POS ); }
	int						GetUnknown700() const { return GetField( UNKNOWN_700_MASK, UNKNOWN_700_POS ); }
	void					SetUnknown700( int value ) { SetField( (unsigned short)value, UNKNOWN_700_MASK, UNKNOWN_700_POS ); }
	int						GetUnknown7800() const { return GetField( UNKNOWN_7800_MASK, UNKNOWN_7800_POS ); }
	void					SetUnknown7800( int value ) { SetField( (unsigned short)value, UNKNOWN_7800_MASK, UNKNOWN_7800_POS ); }
	float					GetGrowTime() const { return growTime; }
	void					SetGrowTime( float value ) { growTime = value; }
	float					GetFadeTime() const { return fadeTime; }
	void					SetFadeTime( float value ) { fadeTime = value; }
	bool					GetUnknown20() const { return GetBit( UNKNOWN_20_POS ); }
	void					SetUnknown20( bool value ) { SetBit( value, UNKNOWN_20_POS ); }
	unsigned int			GetMaxNumParticles() const { return maxNumParticles; }
	NiNode *				GetParticleObject() const { return particleObject; }

	NiAVObject *			GetParticleObjectAt( unsigned int index );
	void					SetParticleObjectAt( NiAVObject *object, unsigned int index );
	void					SetNumParticleObjects( unsigned int count );
	void					SetParticleObject( NiNode *object );

	// reallocates the per-particle arrays, dropping every particle and
	// every saved particle
	void					SetMaxNumParticles( unsigned int count );

	void					AddSavedParticle( const Particle &particle );
	void					AddParticle( const Particle &particle );
	void					SpawnParticle( const Particle &parent );
	// replaces a particle with the last one
	void					RemoveParticle( unsigned int index );

	void					AddForce( NiForce *force );
	void					AddCollider( NiForce *collider );

	// the color keys
	void					ReplaceAnim( NiColorKey **keys, unsigned int numKeys, NiColorKey::KeyType keyType );
	NiColorKey **			GetAnim( unsigned int &numKeys, NiColorKey::KeyType &keyType ) const;
	unsigned int			GetNumKeys() const;

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	// the particle's size factor at its age: growing after birth, fading
	// before its end
	float					GetGrowFade( float age, int generation );
	// the color keys' color at the particle's age, clamped to [0,1]
	NiColorA				GetColor( float age );
	// emits and moves the particles up to time (Gamebryo 1.2.2's name: its
	// Update and run-up loop call UpdateParticles where BC's call this;
	// AnimOnly.exe 0x49F6FF, NiPSysController.cpp)
	void					UpdateParticles( float time );
	// restarts the system: the saved particles again, the forces reset
	void					ResetParticles();
	// the world transform of an object's local frame under its parent
	static void				GetWorldTransform( NiAVObject *object, float &scale, NiPoint3 &translate, NiMatrix3 &rotate );

	// Names after Gamebryo 1.2.2's NiParticleSystemController (m_fInitialSize,
	// m_fLifeSpan, m_fBirthRate, m_fEmitterWidth, m_fEmitterHeight, m_fEmitStop,
	// m_fDirDeclination[Var], m_fDirPlanarAngle[Var]) where the member has the
	// same role in the code: a particle dies past lifeSpan, birthRate particles
	// a second are born, a new particle starts at a random point of the emitter's
	// width by height, none is born after emitStop, and the direction is
	// declination and planar angle plus their variations times NiSymmetricRandom.
	float					initialSize;		// 1 after construction; the radius is half of it
	float					speed;				// the emission speed
	float					speedRandom;		// the spread of the emission speed about speed
	float					lifeSpan;			// the lifetime the color keys and the fade measure against
	float					birthRate;			// 1 after construction
	float					emitterWidth;		// 1 after construction
	float					emitterHeight;		// 1 after construction
	// emitterDepth and lifeSpanVar: names from the lineage's stream order
	// (Gamebryo 1.1.2 m_fEmitterDepth after m_fEmitterHeight, m_fLifeSpanVar
	// after m_fLifeSpan; nif.xml: NiParticleSystemController.Emitter
	// Dimensions, Lifetime Variation); BC's code only streams, copies and
	// compares them
	float					emitterDepth;
	float					lifeSpanVar;
	int						unknown54;			// both 0 after construction; only streamed, copied and compared
	int						unknown58;
	unsigned int			numParticleObjects;
	unsigned int			maxNumParticles;
	unsigned int			numParticles;
	NiPointer<NiNode> *	particleObjects;	// numParticleObjects; nodes: their array releases them through NiNode's pointer destructor (0x416F80)
	// A node: the constructor's and destructor's unwinds release it through
	// NiNode's pointer destructor (0x416F80).
	NiPointer<NiNode>		particleObject;		// cloned into each particle's node
	NiPoint3				initialNormal;
	NiPoint3				initialNormalU;		// perpendicular to initialNormal
	NiPoint3				initialNormalV;		// perpendicular to both
	float					normalJitter;		// nonzero: the emission direction is jittered about initialNormal (name invented)
	float					lastTime;			// -1 after construction
	float					emitRemainder;		// the fraction of a particle left over from the last emission (name invented)
	float *					rotationSpeeds;		// maxNumParticles each: radians a second (name invented)
	float *					ages;
	int *					generations;
	NiForce *				forces;				// owned chains
	NiForce *				colliders;
	NiPointer<NiNode> *		particleNodes;		// the nodes under an NiNode target
	NiPoint3 *				positions;			// used without an NiParticles target
	NiPoint3 *				velocities;
	Rotation *				rotations;
	int						numGenerations;		// the spawn generations
	NiMatrix3				worldRotate;		// the emitter's world transform
	NiPoint3				worldTranslate;
	float					worldScale;
	// a new particle turns once in rotationPeriod times ( 1 + a random part of
	// rotationPeriodVar ), about rotationAxis when useRotationAxis is set,
	// else about a random axis (names invented)
	float					rotationPeriod;
	float					rotationPeriodVar;
	int						useRotationAxis;
	float					unknown108;			// 0 after construction; only streamed, copied and compared
	NiPoint3				rotationAxis;		// NiPoint3::UNIT_X after construction
	// the time ResetParticles runs the system for before the start, five
	// steps a second (name invented, after the lineage's "run-up")
	float					runUpTime;
	float					emitStop;			// -1 after construction: no stop
	float					dirDeclinationVar;
	float					dirDeclination;
	float					dirPlanarAngleVar;
	float					dirPlanarAngle;
	unsigned int			numSavedParticles;
	// maxNumParticles; emitted again when the system restarts (AnimOnly.exe
	// 0x4A1A53, NiPSysController.cpp, CopyMembers: pDest->m_pParticleReset)
	Particle *				particleReset;
	NiPointer<NiColorData>	colorData;
	unsigned int			lastColorIndex;		// the key the last color interpolation found
	float					growTime;
	float					fadeTime;
	NiParticles *			particles;			// the target, when an NiParticles
	NiNode *				node2;				// the target, when an NiNode (AnimOnly.exe 0x4A1679, NiPSysController.cpp: m_pNode2)

	// the cutoff for a period near zero (Gamebryo 1.1.2: ms_fEpsilon)
	static const float		epsilon;
};

NiRegisterStream( NiParticleSystemController );

/*
================
NiParticleSystemController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x7B3BA0 ?TargetIsRequiredType@NiParticleSystemController@@UBE_NXZ @netimmerse/NiPSysController
inline bool NiParticleSystemController::TargetIsRequiredType() const {
	return NiIsKindOf( NiObjectNET, target );
}

#endif /* !__NIPSYSCONTROLLER_H__ */
