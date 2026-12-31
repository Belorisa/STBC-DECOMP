/*
===============================================================================

	NiAVObject.h

	The base of the scene graph: an NiObjectNET with a local and a world
	transform, a world bound, velocities, a parent and a list of rendering
	properties.

	Evidence: the vtable at 0x898CA8 (39 slots: 27 new, 12 of them inline
	bodies the linker took from game units); the constructor (0x7DC0C0) and
	destructor (0x7DC210); the viewer strings (0x7DDA10) name the members
	("m_bAppCulled", "m_localTranslate", "m_localRotate", "m_fLocalScale",
	"m_localVelocity", "m_worldTranslate", "m_worldRotate", "m_worldScale",
	"m_worldVelocity", "m_worldBound") and the propagation mode packed in the
	flags ("m_ePropagate": NONE, USE_TRIANGLES, USE_OBBS). Slot 21 is the
	getter the viewer strings print as m_bAppCulled. NiGeometry's
	overrides give slots 12, 14-19 and 27-30 their meaning: slot 12
	transforms the model vertices by a rotation and translation, 14-19
	allocate, transform and free the world vertex (0xD4) and normal (0xD8)
	copies, 27 and 28 store the property and effect states that 29 and 30
	return. Their names follow the Gamebryo lineage, which keeps these
	slots.

===============================================================================
*/

#ifndef __NIAVOBJECT_H__
#define __NIAVOBJECT_H__

// In the alphabet's order, as Gamebryo 1.1.2 lists its own (NiBound, NiObjectNET,
// NiPlane, NiPoint3, NiProperty, NiQuaternion). DamageTool.exe's objects show
// where each stands: VC6 numbers a static initialiser past every static data
// member declared ahead of it, and in each object that begins with this header
// (NiAVObject.cpp's, NiBound.cpp's, NiOBBNode.cpp's) 16 stand ahead of
// NiExtraData's registration (NiPoint3's 5, NiBound's 2, NiBoundingVolume's 7,
// NiMatrix3's 2) and NiQuaternion's 2 between NiProperty's and this class's.
// Retail has little code between those two (CloakingSubsystem, 0x55F3C0 and
// 0x55F750).
#include "NiBound.h"
#include "NiBoundingVolume.h"
#include "NiCollisionGroup.h"
#include "NiMatrix3.h"
#include "NiObjectNET.h"
#include "NiPlane.h"
#include "NiPoint3.h"
#include "NiProperty.h"
#include "NiQuaternion.h"
#include "NiStreamMacros.h"

// Gamebryo 1.1.2's NiAVObject.h declares the two states (NiSmartPointer) and
// the renderer, and includes neither NiPropertyState.h, the property classes
// it pulls in, nor NiDynamicEffectState.h (NiGeometry.h includes that one):
// the registration runs of retail's units that include NiAVObject.h without
// NiMain.h hold none of the fifteen property classes but the ones the unit
// includes for itself (DamageVoxelGrid's run, 0x4C6590-0x4C6730).
class NiPropertyState;
class NiDynamicEffectState;
class NiRender;
class NiPick;
class NiCamera;
class NiBitVector;
class NiNode;

// FUNCTION: STBC 0x007ddfa0 ??_GNiAVObject@@UAEPAXI@Z @netimmerse/NiAVObject
class NiAVObject : public NiObjectNET {
public:
	// registers the class's loader once; every unit that includes this
	// header calls it from a static initializer (0x7DBF70)
	static int				RegisterLoader();
	static void				CreateFromStream( NiStream &stream, NiObject *&object );

	// told of a collision; a nonzero return stops the search (Gamebryo
	// lineage: NiAVObject's collide callback)
	typedef int				( *CollideCallback )( NiCollisionGroup::Intersect &intersect );

	CollideCallback			GetCollideCallback() const;

	// FUNCTION: STBC 0x7DDF90 ?GetRTTI@NiAVObject@@UBEPBVNiRTTI@@XZ @netimmerse/NiAVObject
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiAVObject );
public:

	/*
	================
	NiAVObject::LinkRecord

	The link IDs of the attached properties, read by LoadBinary (0x7DD480)
	and resolved by LinkObject (0x7DD5F0). The class name is DamageTool.exe's, and
	so is the array's type (NiTArray<NiProperty *>, 0x431BF0 there); its vtable is
	0x88B914.
	================
	*/
	// FUNCTION: STBC 0x7E6810 ??1LinkRecord@NiAVObject@@UAE@XZ @netimmerse/NiNode
	// FUNCTION: STBC 0x7E6830 ??_GLinkRecord@NiAVObject@@UAEPAXI@Z @netimmerse/NiNode
	class LinkRecord : public NiObjectNET::LinkRecord {
	public:
		NiTArray<NiProperty *>	propertyLinkIDs;
	};

	virtual void			ProcessClone( NiObject *clone );
	virtual void			CleanupClone();

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiAVObject();

	// transforms the model data (NiNode passes it on to the children)
	virtual void			ApplyTransform( const NiMatrix3 &rotate, const NiPoint3 &translate, bool onLeft );
	// DamageTool.exe's symbol is const and returns a const reference; retail's
	// callers write through it (TGUIBatch's constructor the center, 0x74853F)
	virtual NiBound &		GetWorldBound();

	// world-space copies of the model vertices and normals (NiGeometry
	// keeps them; NiNode passes the calls on to the children)
	virtual void			CreateWorldVertices();
	virtual void			UpdateWorldVertices();
	virtual void			DestroyWorldVertices();
	virtual void			CreateWorldNormals();
	virtual void			UpdateWorldNormals();
	virtual void			DestroyWorldNormals();
	virtual void			SetAppCulled( bool appCulled );
	// through GetBit, as its debug copy is (AnimOnly.exe 0x4174D0: GetBit( 0 ))
	virtual bool			GetAppCulled() const;
	virtual NiAVObject *	GetObjectByName( const char *name_ );
	// the oriented-bounding-box tree of the geometry below, and its release;
	// IsVisualObject is false for an object that draws nothing (cameras,
	// lights, sound sources); OnPreDisplay and OnPostDisplay run around
	// Display (names: DamageTool.exe's NiAVObject vtable, 0x4303F0, 0x430400,
	// 0x438B20, 0x437510, 0x437530)
	virtual void			CreateOBB( int );
	virtual void			DestroyOBB();
	virtual void			UpdateDownwardPass( float time );
	virtual bool			IsVisualObject();
	// the property and effect states, gathered on the way down
	virtual void			UpdatePropertiesDownward( NiPropertyState *parentState );
	virtual void			UpdateEffectsDownward( NiDynamicEffectState *parentState );
	virtual NiPointer<NiPropertyState>	GetPropertyState();
	virtual NiPointer<NiDynamicEffectState>	GetEffectState();
	// draws the object for a camera that sees it (Gamebryo lineage name;
	// the geometry draws through the camera's renderer)
	virtual void			Display( NiCamera *camera );
	virtual bool			TestCollision( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 );
	virtual int				FindCollisions( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 );
	virtual bool			FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick );
protected:
	virtual void			OnPreDisplay( NiCamera *camera );
	virtual void			OnPostDisplay( NiCamera *camera );
	virtual void			UpdateWorldData();
	virtual void			UpdateWorldBound();

							NiAVObject();
public:

	void					Update( float time );

	// rebuild the property and effect states of the subtree from the
	// parent's
	void					UpdateProperties();
	void					UpdateEffects();
	void					AttachParent( NiNode *parent_ );

	// unless app-culled, tests the world bound against the camera's active
	// culling planes and hands the visible object to Display with the camera
	// (0x7DCB80; NiCamera::Click's call; DamageTool.exe's name)
	void					CullShow( NiCamera *camera );
	// the renderer's key for the object's property and effect states
	// (NiRender::ValidateRenderState), 0x800000 without a renderer; nothing
	// in retail calls it (0x7DCC80; DamageTool.exe's name)
	unsigned int			ValidateRenderState( NiRender *renderer );
protected:
	// CullShow's two halves on their own (ViewScreen's 0x6763B0 calls them;
	// DamageTool.exe's names): disables the camera planes the world bound lies
	// wholly in front of, recording them in the mask, and is true when the
	// bound is wholly behind one (0x7DCA70); enables again the planes of the
	// mask (0x7DCB00)
	bool					CullAgainstPlanes( NiCamera *camera, NiBitVector &disabled );
	void					ResetPlanes( NiCamera *camera, NiBitVector &disabled );
public:
	// whether a ray from origin along dir can meet the world bound; the
	// pick's first test (DamageTool.exe's name)
	bool					FindBoundIntersect( const NiPoint3 &origin, const NiPoint3 &dir );
	NiNode *				GetParent() const;
	void					DetachParent();

	// the local transform, relative to the parent, and the world transform
	// the last update computed (Gamebryo lineage names)
	void					SetTranslate( const NiPoint3 &translate );
	void					SetTranslate( float x, float y, float z );
	const NiPoint3 &		GetTranslate() const;
	void					SetRotate( const NiMatrix3 &rotate );
	// by an angle about an axis. Retail has no caller; the SDK's
	// STBCExporter.dlu keeps a copy (0x1000FBD0) and expands it (0x1001E288,
	// 0x1001E770)
	void					SetRotate( float angle, float x, float y, float z );
	const NiMatrix3 &		GetRotate() const;
	// the rotation as a unit quaternion (Gamebryo lineage overloads)
	void					SetRotate( const NiQuaternion &quat );
	void					GetRotate( NiQuaternion &quat ) const;
	void					SetScale( float scale );
	float					GetScale() const;
	const NiPoint3 &		GetWorldTranslate() const;
	void					SetWorldTranslate( const NiPoint3 &translate );
	const NiMatrix3 &		GetWorldRotate() const;
	float					GetWorldScale() const;
	// the local velocity (Gamebryo lineage names); PhysicsObjectClass
	// (0x5A04C0, 0x5A05A0) inlines both
	void					SetVelocity( const NiPoint3 &velocity );
	const NiPoint3 &		GetVelocity() const;

	// properties
	void					AttachProperty( NiProperty *property );
	void					DetachProperty( NiProperty *property );	// Gamebryo lineage
	// (Gamebryo 1.1.2's NiAVObject.inl; AnimOnly.exe 0x417890)
	void					DetachAllProperties();
	NiPointer<NiProperty>	GetProperty( int type );
	NiPointer<NiProperty>	RemoveProperty( int type );

	// collision propagation, packed in the flags
	enum PropagateMode {
		PROPAGATE_NONE,
		PROPAGATE_USE_TRIANGLES,
		PROPAGATE_USE_OBBS
	};

	// flags
	enum {
		APP_CULLED_MASK		= 0x0001,
		APP_CULLED_POS		= 0,
		PROPAGATE_MASK		= 0x0006,
		PROPAGATE_POS		= 1,
		UNKNOWN_08_MASK		= 0x0008,	// set by NiNode's constructor; NiNode's slot 26 reports it
		UNKNOWN_08_POS		= 3
	};

	void					SetPropagationMode( PropagateMode mode );

	// sets the field of width mask (unshifted) at pos in the flags (Gamebryo
	// lineage: NiDeclareFlags)
	// FUNCTION: STBC 0x4D4F90 ?SetField@NiAVObject@@QAEXGGG@Z @game/WarpFlash
	void					SetField( unsigned short value, unsigned short mask, unsigned short pos ) { flags = ( flags & ~( mask << pos ) ) | ( value << pos ); }
	// (AnimOnly.exe 0x417A30)
	unsigned short			GetField( unsigned short mask, unsigned short pos ) const { return ( flags >> pos ) & mask; }
	// one bit of the flags (NiDeclareFlags, as NiProperty's; AnimOnly.exe
	// 0x417470, 0x4174F0)
	void					SetBit( bool value, unsigned short pos ) { if ( value ) { flags |= 1 << pos; } else { flags &= ~( 1 << pos ); } }
	bool					GetBit( unsigned short pos ) const { return ( flags >> pos ) & 1; }
	PropagateMode			GetPropagationMode() const;

	// alternate bounding volumes (Gamebryo lineage: the model and world ABVs)
	void					SetModelSpaceBoundingVolume( NiBoundingVolume *volume );
	NiBoundingVolume *		GetModelABV() const;
	NiBoundingVolume *		GetWorldABV() const;
	// the properties attached to this object (Gamebryo lineage name)
	NiPropertyList &		GetPropertyList();
	const NiPoint3 &		GetWorldVelocity() const;

	// the collision tests of two moving objects by their world volumes,
	// the bound sphere standing in for a missing one: whether they meet
	// within deltaTime, and where and when they first do (DamageTool.exe's names
	// after NiBoundingVolume's)
	bool					BoundingVolumeTestIntersect( float deltaTime, NiAVObject *other );
	bool					BoundingVolumeFindIntersect( float deltaTime, NiAVObject *other, float &time, NiPoint3 &point,
												bool calcNormals, NiPoint3 &normal0, NiPoint3 &normal1 );

	// hands a collision to the collide callbacks of both roots, each from
	// its own side (DamageTool.exe's name, as NiOBBNode's twin 0x828F10 has)
	int						CollisionCallback( NiCollisionGroup::Intersect &intersect );

	// parentState with this object's properties in their type slots; a copy
	// when a property changes it and copyOnChange is set
	// (public: DamageTool.exe's ?PushLocalProperties@NiAVObject@@QAE...)
	NiPointer<NiPropertyState>	PushLocalProperties( NiPropertyState *parentState, bool copyOnChange );

	static const NiRTTI		rtti;

protected:
	// gives dest a clone of each property of the list, the last first
	// (this goes unused)
	void					CloneProperties( NiAVObject *dest, NiPropertyList *list );

public:
	static char *			GetViewerString( const char *prefix, PropagateMode mode );
protected:

	unsigned short			flags;			// the flags above
	NiNode *				parent;
	NiBound					worldBound;
	NiMatrix3				localRotate;
	NiPoint3				localTranslate;
	float					localScale;
	NiMatrix3				worldRotate;
	NiPoint3				worldTranslate;
	float					worldScale;
	NiPoint3				localVelocity;
	NiBoundingVolume *		modelABV;		// owned: the model-space bounding volume
	NiPoint3				worldVelocity;
	NiBoundingVolume *		worldABV;		// owned: the world-space copy of modelABV
	CollideCallback			collideCallback;	// called with each collision the OBB trees find, or NULL
	void *					collideCallbackData;
	NiPropertyList			properties;
};

NiRegisterStream( NiAVObject );

/*
================
NiAVObject::GetCollideCallback
================
*/
inline NiAVObject::CollideCallback NiAVObject::GetCollideCallback() const {
	return collideCallback;
}

/*
================
NiAVObject::IsVisualObject
================
*/
// FUNCTION: STBC 0x456E90 ?IsVisualObject@NiAVObject@@UAE_NXZ @game/TGFuzzyTriShape
inline bool NiAVObject::IsVisualObject() {
	return true;
}

/*
================
NiAVObject::SetVelocity
================
*/
inline void NiAVObject::SetVelocity( const NiPoint3 &velocity ) {
	localVelocity = velocity;
}

/*
================
NiAVObject::GetVelocity
================
*/
inline const NiPoint3 &NiAVObject::GetVelocity() const {
	return localVelocity;
}

/*
================
NiAVObject::DetachAllProperties
================
*/
inline void NiAVObject::DetachAllProperties() {
	properties.RemoveAll();
}

/*
================
NiAVObject::GetPropagationMode
================
*/
inline NiAVObject::PropagateMode NiAVObject::GetPropagationMode() const {
	return (PropagateMode)( ( flags & PROPAGATE_MASK ) >> PROPAGATE_POS );
}

/*
================
NiAVObject::GetModelABV
================
*/
inline NiBoundingVolume *NiAVObject::GetModelABV() const {
	return modelABV;
}

/*
================
NiAVObject::GetWorldABV
================
*/
inline NiBoundingVolume *NiAVObject::GetWorldABV() const {
	return worldABV;
}

/*
================
NiAVObject::GetWorldVelocity
================
*/
inline const NiPoint3 &NiAVObject::GetWorldVelocity() const {
	return worldVelocity;
}

/*
================
NiAVObject::SetAppCulled

The inline setter the linker took from a game unit (0x434180). Through
SetBit, as its debug copy is (AnimOnly.exe 0x417450: SetBit( appCulled, 0 )).
================
*/
// FUNCTION: STBC 0x00434180 ?SetAppCulled@NiAVObject@@UAEX_N@Z @game/LightObjectClass
inline void NiAVObject::SetAppCulled( bool appCulled ) {
	SetBit( appCulled, APP_CULLED_POS );
}

/*
================
NiAVObject::GetAppCulled
================
*/
// FUNCTION: STBC 0x004341a0 ?GetAppCulled@NiAVObject@@UBE_NXZ @game/LightObjectClass
inline bool NiAVObject::GetAppCulled() const {
	return GetBit( APP_CULLED_POS );
}

/*
================
NiAVObject::ApplyTransform
================
*/
// FUNCTION: STBC 0x4341B0 ?ApplyTransform@NiAVObject@@UAEXABVNiMatrix3@@ABVNiPoint3@@_N@Z @game/LightObjectClass
inline void NiAVObject::ApplyTransform( const NiMatrix3 &rotate, const NiPoint3 &translate, bool onLeft ) {
}

/*
================
NiAVObject::GetWorldBound
================
*/
// FUNCTION: STBC 0x004341c0 ?GetWorldBound@NiAVObject@@UAEAAVNiBound@@XZ @game/LightObjectClass
inline NiBound &NiAVObject::GetWorldBound() {
	return worldBound;
}

/*
================
NiAVObject::UpdateWorldBound
================
*/
// FUNCTION: STBC 0x4341D0 ?UpdateWorldBound@NiAVObject@@MAEXXZ @game/LightObjectClass
inline void NiAVObject::UpdateWorldBound() {
}

/*
================
NiAVObject::Display
================
*/
// FUNCTION: STBC 0x4341E0 ?Display@NiAVObject@@UAEXPAVNiCamera@@@Z @game/LightObjectClass
inline void NiAVObject::Display( NiCamera *camera ) {
}

/*
================
NiAVObject::TestCollision
================
*/
// FUNCTION: STBC 0x4341F0 ?TestCollision@NiAVObject@@UAE_NMAAVRecord@NiCollisionGroup@@0@Z @game/LightObjectClass
inline bool NiAVObject::TestCollision( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 ) {
	return false;
}

/*
================
NiAVObject::FindCollisions
================
*/
// FUNCTION: STBC 0x434200 ?FindCollisions@NiAVObject@@UAEHMAAVRecord@NiCollisionGroup@@0@Z @game/LightObjectClass
inline int NiAVObject::FindCollisions( float deltaTime, NiCollisionGroup::Record &record0, NiCollisionGroup::Record &record1 ) {
	return 0;
}

/*
================
NiAVObject::CreateOBB
================
*/
// FUNCTION: STBC 0x434210 ?CreateOBB@NiAVObject@@UAEXH@Z @game/LightObjectClass
inline void NiAVObject::CreateOBB( int ) {
}

/*
================
NiAVObject::DestroyOBB
================
*/
// FUNCTION: STBC 0x434220 ?DestroyOBB@NiAVObject@@UAEXXZ @game/LightObjectClass
inline void NiAVObject::DestroyOBB() {
}

/*
================
NiAVObject::FindIntersections
================
*/
// FUNCTION: STBC 0x434230 ?FindIntersections@NiAVObject@@UAE_NABVNiPoint3@@0AAVNiPick@@@Z @game/LightObjectClass
inline bool NiAVObject::FindIntersections( const NiPoint3 &origin, const NiPoint3 &dir, NiPick &pick ) {
	return false;
}

/*
================
NiAVObject::CreateWorldVertices
================
*/
// FUNCTION: STBC 0x434240 ?CreateWorldVertices@NiAVObject@@UAEXXZ @game/LightObjectClass
inline void NiAVObject::CreateWorldVertices() {
}

/*
================
NiAVObject::UpdateWorldVertices
================
*/
// FUNCTION: STBC 0x434250 ?UpdateWorldVertices@NiAVObject@@UAEXXZ @game/LightObjectClass
inline void NiAVObject::UpdateWorldVertices() {
}

/*
================
NiAVObject::DestroyWorldVertices
================
*/
// FUNCTION: STBC 0x434260 ?DestroyWorldVertices@NiAVObject@@UAEXXZ @game/LightObjectClass
inline void NiAVObject::DestroyWorldVertices() {
}

/*
================
NiAVObject::CreateWorldNormals
================
*/
// FUNCTION: STBC 0x434270 ?CreateWorldNormals@NiAVObject@@UAEXXZ @game/LightObjectClass
inline void NiAVObject::CreateWorldNormals() {
}

/*
================
NiAVObject::UpdateWorldNormals
================
*/
// FUNCTION: STBC 0x434280 ?UpdateWorldNormals@NiAVObject@@UAEXXZ @game/LightObjectClass
inline void NiAVObject::UpdateWorldNormals() {
}

/*
================
NiAVObject::DestroyWorldNormals
================
*/
// FUNCTION: STBC 0x434290 ?DestroyWorldNormals@NiAVObject@@UAEXXZ @game/LightObjectClass
inline void NiAVObject::DestroyWorldNormals() {
}

/*
================
NiAVObject::GetParent
================
*/
inline NiNode *NiAVObject::GetParent() const {
	return parent;
}

/*
================
NiAVObject::DetachParent

Clears the parent without leaving it: the parent's own detach calls it
(Gamebryo 1.2.2's NiAVObject.inl; AnimOnly.exe's NiNode::DetachChildAt,
DetachChild and SetAt call it).
================
*/
inline void NiAVObject::DetachParent() {
	parent = 0;
}

/*
================
NiAVObject::SetTranslate
================
*/
inline void NiAVObject::SetTranslate( const NiPoint3 &translate ) {
	localTranslate = translate;
}

/*
================
NiAVObject::SetTranslate
================
*/
inline void NiAVObject::SetTranslate( float x, float y, float z ) {
	localTranslate = NiPoint3( x, y, z );
}

/*
================
NiAVObject::GetTranslate
================
*/
inline const NiPoint3 &NiAVObject::GetTranslate() const {
	return localTranslate;
}

/*
================
NiAVObject::SetRotate
================
*/
inline void NiAVObject::SetRotate( const NiMatrix3 &rotate ) {
	localRotate = rotate;
}

/*
================
NiAVObject::SetRotate
================
*/
inline void NiAVObject::SetRotate( float angle, float x, float y, float z ) {
	localRotate.MakeRotation( angle, x, y, z );
}

/*
================
NiAVObject::GetRotate
================
*/
inline const NiMatrix3 &NiAVObject::GetRotate() const {
	return localRotate;
}

/*
================
NiAVObject::GetRotate
================
*/
inline void NiAVObject::GetRotate( NiQuaternion &quat ) const {
	quat.FromRotation( localRotate );
}

/*
================
NiAVObject::SetRotate
================
*/
inline void NiAVObject::SetRotate( const NiQuaternion &quat ) {
	quat.ToRotation( localRotate );
}

/*
================
NiAVObject::SetScale

A negative scale is stored as its magnitude: the SDK's debug build has the
test under the assert (AnimOnly.exe 0x4042D0, niavobject.inl line 96).
================
*/
inline void NiAVObject::SetScale( float scale ) {
	assert( scale > 0.0f );
	if ( scale > 0.0f )
		localScale = scale;
	else
		localScale = -scale;
}

/*
================
NiAVObject::SetWorldTranslate
================
*/
inline void NiAVObject::SetWorldTranslate( const NiPoint3 &translate ) {
	worldTranslate = translate;
}

/*
================
NiAVObject::GetScale
================
*/
inline float NiAVObject::GetScale() const {
	return localScale;
}

/*
================
NiAVObject::GetWorldTranslate
================
*/
// FUNCTION: STBC 0x8541E0 ?GetWorldTranslate@NiAVObject@@QBEABVNiPoint3@@XZ @netimmerse/NiBezierPatchEvaluate
inline const NiPoint3 &NiAVObject::GetWorldTranslate() const {
	return worldTranslate;
}

/*
================
NiAVObject::GetWorldRotate
================
*/
// FUNCTION: STBC 0x8541F0 ?GetWorldRotate@NiAVObject@@QBEABVNiMatrix3@@XZ @netimmerse/NiBezierPatchEvaluate
inline const NiMatrix3 &NiAVObject::GetWorldRotate() const {
	return worldRotate;
}

/*
================
NiAVObject::GetWorldScale
================
*/
// FUNCTION: STBC 0x854200 ?GetWorldScale@NiAVObject@@QBEMXZ @netimmerse/NiBezierPatchEvaluate
inline float NiAVObject::GetWorldScale() const {
	return worldScale;
}

/*
================
NiAVObject::GetPropertyList
================
*/
inline NiPropertyList &NiAVObject::GetPropertyList() {
	return properties;
}

/*
================
NiAVObject::SetPropagationMode
================
*/
inline void NiAVObject::SetPropagationMode( PropagateMode mode ) {
	flags = ( flags & ~PROPAGATE_MASK ) | ( mode << PROPAGATE_POS );
}

/*
================
NiAVObject::AttachProperty

The out-of-line copy (0x46C250) comes from a game unit.
================
*/
// FUNCTION: STBC 0x46C250 @game/OBBRoot
inline void NiAVObject::AttachProperty( NiProperty *property ) {
	properties.AddHead( property );
}

/*
================
NiAVObject::DetachProperty
================
*/
inline void NiAVObject::DetachProperty( NiProperty *property ) {
	properties.Remove( property );
}

#endif /* !__NIAVOBJECT_H__ */
