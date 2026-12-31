/*
===============================================================================

	SetClass.h

	A region of space and what is in it: the objects by ID, name and class
	type, the cameras, the lights and the backdrops, and the scene graph
	they render through.

	The vtable (0x888A7C) has 31 slots: TGEventHandlerObject's 21 and ten
	of SetClass's own. The SWIG wrappers name AddObjectToSet (slot 21); the
	wrappers' RemoveObjectFromSet and DeleteObjectFromSet by name call
	slots 22 and 23 with the object's ID; slot 24 steps the objects, the
	cameras and the lights by the time (Update); slot 26 (RenderActiveCamera) calls
	slot 25 (Render) with the active camera's renderer camera. Slots 27 and 28 compare a name
	with the set's (strcmp), and a set by its name.

	Evidence: the constructor (0x40D150) calls TGEventHandlerObject's and
	constructs the object table at 0x14 (0x40AF40); the classes' AddToSet,
	RemoveFromSet, GetObjectByID and GetNumClassObjects reach it through
	the set (BaseObjectClass 0x4306A0-0x430730). The members from 0x2C on
	are those the constructor proves: the ID-sorted object array at 0x30
	(GetNextObject 0x40FE80 searches it), the name at 0x74, the map from
	object names to IDs at 0x80 (an NiTStringMap of 37 buckets, vtable
	0x888AF8; GetClassObject by name 0x40FE00 reads it), the smart node
	pointers at 0x98 and 0x9C and the nodes at 0xA0-0xAC that the
	constructor creates and attaches under 0x98. The objects' nodes go
	under 0xA0 (BaseObjectClass::SetContainingSet 0x430E20). The SWIG
	wrappers name the members they read: GetDisplayName 0x64, GetName 0x74,
	GetRegionModule 0x78, GetSceneRoot 0xA0, GetEffectRoot 0xA4,
	GetBackdropRoot 0xA8, GetForegroundRoot 0xAC, IsGlowEnabled the static
	0x97E998, GetNebula 0xEC, GetProximityManager 0xF4, SetGlowIntensity
	0x104, IsRendered 0x10D, Get/SetSplitLargeZRenders the static
	0x8D8B30. The size, 0x13C, is the pool block SetClass_Create allocates.
	The arrays at 0x3C-0x5C are TGSortedLists like the one at 0x30: the
	objects added while the set steps its objects (0x40E530 moves them
	into 0x30), the cameras (AddCameraToSet 0x4128B0 inserts by ID) and
	the lights. The star sphere at 0xE8 is the backdrop AddBackdropToSet
	finds with StarSphere::Cast. The other members from 0xB0 on are
	placeholders.

===============================================================================
*/

#ifndef __SETCLASS_H__
#define __SETCLASS_H__

#include "TGEventHandlerObject.h"
#include "SetObjectTable.h"
#include "TGSortedList.h"
#include "TGString.h"
#include "TGPoint3.h"
#include "NiNode.h"
#include "NiPointer.h"
#include "NiTStringMap.h"
#include "NiWireframeProperty.h"
#include "NiFogProperty.h"
#include "NiColor.h"
#include "NiPick.h"

class Backdrop;
class BaseObjectClass;
class CameraObjectClass;
class DistanceModifier;
class GlowRenderer;
class LightObjectClass;
class NiCamera;
class NiRender;
class Nebula;
class ProximityManager;
class StarSphere;
class ObjectClass;
class ShipClass;
class TGEventHandlerTable;
class TGObject;
class TGStream;

// GetObjType's value for a SetClass.
#define CT_SET		0x80D1

// Event types, as the SWIG constants of the App module give them.
#define ET_TORPEDO_ENTERED_SET	0x80005C	// a torpedo entered a set
#define ET_ENTERED_SET		0x80005D		// an object entered a set
#define ET_TORPEDO_EXITED_SET	0x80005E	// a torpedo left a set
#define ET_EXITED_SET		0x80005F		// an object left a set

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x0040dbd0 ??_GSetClass@@UAEPAXI@Z @game/SetClass
class SetClass : public TGEventHandlerObject {
public:
	// A sound the set plays for one of the objects nearest the active
	// camera; 0x413CB0 stops them (invented names).
	struct ObjectSound {
		long			objectID;		// 0x00 the ID of the object the sound follows
		long			soundID;		// 0x04 the sound manager's ID
	};

	virtual			~SetClass( void );

	// TGObject
	// FUNCTION: STBC 0x0040d970 ?GetObjType@SetClass@@UAEHXZ @game/SetClass
	virtual int		GetObjType( void ) { return CT_SET; }
	// FUNCTION: STBC 0x0040d980 ?IsTypeOf@SetClass@@UAE_NH@Z @game/SetClass
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SET ) {
			return true;
		}
		return TGEventHandlerObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x0040d9c0 ?GetClassNameA@SetClass@@UAEPADXZ @game/SetClass
	virtual char *	GetClassName( void ) { return "SetClass"; }
	// FUNCTION: STBC 0x0040d9d0 ?GetSwigTypeName@SetClass@@UAEPADXZ @game/SetClass
	virtual char *	GetSwigTypeName( void ) { return "_p_SetClass"; }
	// FUNCTION: STBC 0x0040d9e0 ?GetPythonClassName@SetClass@@UAEPADXZ @game/SetClass
	virtual char *	GetPythonClassName( void ) { return "SetClassPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x0040d9f0 ?GetClassHandlers@SetClass@@UAEPAVTGEventHandlerTable@@XZ @game/SetClass
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	virtual bool	AddObjectToSet( ObjectClass *object, char *name_ );
	virtual ObjectClass *	RemoveObjectFromSet( long id );
	virtual void	DeleteObjectFromSet( long id );
	virtual void	Update( float time );
	// Renders the set through the camera; through its active camera (names
	// invented: SetManager calls RenderActiveCamera for the rendered set each
	// frame, and the view screen Render with its camera).
	virtual void	Render( NiCamera *camera, bool clearBackBuffer, bool swapBuffers, bool drawIcons );
	virtual void	RenderActiveCamera( void );
	// The order of the sets by name (TGSortedList's Compare; invented name),
	// against another set and against a name: zero when the set has the name;
	// positive when the name sorts after the set's, negative when before. One
	// overloaded name: retail's copies stand in this order, their slots (27,
	// 28) in the reverse of it.
	// FUNCTION: STBC 0x0040da00 ?Compare@SetClass@@UAEHPAV1@@Z @game/SetClass
	virtual int		Compare( SetClass *other ) { return Compare( other->GetName() ); }
	// FUNCTION: STBC 0x0040da10 ?Compare@SetClass@@UAEHPAD@Z @game/SetClass
	virtual int		Compare( char *name_ ) { return strcmp( name_, name ); }
	// Reads the background model's texture replacements that
	// ObjectClass's slot 64 wrote (name invented: Restore hands them to
	// ReplaceTexture).
	virtual bool	ReadTextureReplacements( TGStream *stream );
	// After a load: sets the active camera named at 0x7C, re-attaches the
	// objects and reloads the background model (name invented, after
	// SetManager::RestoreSets, its caller).
	virtual void	Restore( void );

	static SetClass *	Cast( TGObject *object );
	static bool	CanGlowBeEnabled( void );
	void	SetProximityManagerActive( bool active );
	void	SetRegionModule( char *module );
	void	CalcIsRendered( void );
	bool	AddBackdropToSet( Backdrop *backdrop, char *name_ );
	bool	RemoveBackdropFromSet( Backdrop *backdrop );
	// The backdrop's node changes places with the one before or after it
	// among the backdrop root's children (0x40E6A0, 0x40E810; names
	// invented, after their callers Backdrop::MoveForward and MoveBack)
	void	MoveBackdropForward( Backdrop *backdrop );
	void	MoveBackdropBack( Backdrop *backdrop );
	bool	SetBackgroundModel( char *file, float x, float y, float z );
	bool	RemoveBackgroundModel( void );
	ObjectClass *	RemoveObjectFromSet( char * );
	void	DeleteObjectFromSet( char * );
	ObjectClass *	GetObject( char *name_ );
	ObjectClass *	GetObjectByID( long id );
	// Turns the active camera to the object, from the object's world
	// translation and bound (name invented; CharacterClass's menu handler
	// calls it for the character's look-at target)
	void			LookAtObject( ObjectClass *object );
	// Plays the engine sound of each of the four ships nearest the active
	// camera (the proximity manager's ships within 35 of it with an impulse
	// engine), and stops them when the set is not the rendered one
	// (0x413CB0; name invented); the destructor and Update call it
	void			UpdateEngineSounds( void );
	// Moves an object's entry in the name map from oldName to newName
	// (0x4145E0; name invented: BaseObjectClass::SetName calls it)
	void			RenameObject( char *oldName, char *newName );
	// Centres the backdrops and the foreground on the camera (no caller
	// in retail; 0x410390; name invented).
	void			CenterBackdrops( NiCamera *camera );
	// Gives the set and everything in it a random last update time up to
	// a second before the time, so their steps don't fall together
	// (0x410460; name invented; SetManager passes the time to every set)
	void			StaggerUpdateTimes( float time );
	// Clears 0x25 of every object, camera and light before Update steps
	// them (0x413C60; name invented)
	void			ClearUpdatedFlags( void );
	// whether nothing that collides lies within the radius of the location
	// (name invented, after the SWIG wrapper's IsLocationEmptyTG)
	bool	IsLocationEmpty( NiPoint3 *location, float radius, bool ignoreNebulas );
	// the scripts' form
	bool	IsLocationEmptyTG( TGPoint3 *location, float radius, bool ignoreNebulas ) { return IsLocationEmpty( location, radius, ignoreNebulas ); }
	void	SetName( char *name_ );
	ObjectClass *	GetFirstObject( void );
	// A new array of the set's targetable objects, and their count:
	// with targeter, those it can target; with aliveOnly, none that is
	// dead or dying (invented name; STTargetMenu::UpdateTargets calls it).
	ObjectClass **	GetTargetableObjects( int *count, ShipClass *targeter, bool aliveOnly );
	ObjectClass *	GetNextObject( long id );
	ObjectClass *	GetPreviousObject( long id );
	bool	CreateCamera( float x, float y, float z, float angle, float directionX, float directionY, float directionZ, char *name_ );
	bool	AddCameraToSet( CameraObjectClass *camera, char *name_ );
	CameraObjectClass *	GetCamera( char *name_ );
	void	RemoveCameraFromSet( char *name_ );
	void	DeleteCameraFromSet( char * );
	bool	SetActiveCamera( char * );
	CameraObjectClass *	GetActiveCamera( void );
	// The NetImmerse camera of the active camera; NULL when there is none
	// (0x413010; invented name).
	NiCamera *		GetActiveNiCamera( void );
	bool	CreateAmbientLight( float red, float green, float blue, float dimmer, char *name_ );
	bool	CreateDirectionalLight( float red, float green, float blue, float dimmer, float directionX, float directionY, float directionZ,
								char *name_ );
	// A point light and a spot light at the location, like the two above;
	// nothing in retail calls them (0x413200 and 0x4132A0; invented names).
	bool	CreatePointLight( float x, float y, float z, float red, float green, float blue, float dimmer, float linearAttenuation,
							  char *name_ );
	bool	CreateSpotLight( float x, float y, float z, float red, float green, float blue, float dimmer, float directionX,
							 float directionY, float directionZ, float angle, float exponent, char *name_ );
	// Names the light and adds it to the set (0x413030; invented name).
	bool	AddLightToSet( LightObjectClass *light, char *name_ );
	LightObjectClass *	GetLight( char *name_ );
	LightObjectClass *	GetLightByID( long id );		// invented name
	void	DeleteLightFromSet( char *name_ );
	// DeleteLightFromSet for the light with the ID (0x413710; invented name)
	void	DeleteLightByID( long id );
	void	StartPick( float, float, bool );
	ObjectClass *	GetPickedObject( void );
	// The pick along the ray, and the next object it hit with its record
	// (0x4138E0, 0x413B80; the overloads StartPick( float, float, bool )
	// and GetPickedObject( void ) call them).
	void	StartPick( NiPoint3 *origin, NiPoint3 *direction, bool boundsOnly );
	ObjectClass *	GetPickedObject( NiPick::Record **record );
	float	GetDotProductToObject( ObjectClass * );
	float	GetDotProductToVector( TGPoint3 vector );
	// The distance between the points, as the set's distance modifiers
	// change it (0x410570; invented name).
	float	GetDistance( NiPoint3 *from, NiPoint3 *to );
	// Adds a modifier to those GetDistance applies (0x4106C0; invented name).
	void	AddDistanceModifier( DistanceModifier *modifier );

	// The wireframe and fog properties of the scene (invented names).
	void			SetWireframe( bool wireframe_ );
	bool			GetWireframe( void );
	void			SetFog( bool fog_ );
	// The colour of the fog, kept in the set and passed to the fog property (0x415C80; invented name)
	void			SetFogColor( NiColor *color );

	// While the objects are locked (Update steps them), the objects added
	// wait in pendingObjects; unlocking moves them in (invented names).
	void			LockObjects( void );
	void			UnlockObjects( void );

	// The set's object of the class type with the ID or name; NULL when there is none.
	BaseObjectClass *	GetClassObject( int type, long id );		// invented name
	BaseObjectClass *	GetClassObject( int type, char *name_ );	// invented name

	NiNode *		GetSceneRoot( void ) { return sceneRoot; }
	NiNode *		GetEffectRoot( void ) { return effectRoot; }
	NiNode *		GetBackdropRoot( void ) { return backdropRoot; }
	NiNode *		GetForegroundRoot( void ) { return foregroundRoot; }
	char *			GetName( void ) { return name; }
	void			GetDisplayName( TGString *string ) { *string = displayName; }
	char *			GetRegionModule( void ) { return regionModule; }
	static bool		IsGlowEnabled( void ) { return glowEnabled; }
	static void		SetGlowEnabled( bool enabled );
	// Releases the glow renderer and forgets whether the card can glow;
	// given a renderer, glow that is enabled is made again for it
	// (invented name; called with each new renderer, 0x42C210).
	static void		ResetGlow( NiRender *renderer );
	// ResetGlow( NULL ), at shutdown (invented name).
	static void		ShutdownGlow( void );
	static SetClass *	GetNull( void ) { return NULL; }
	static TGString	MakeDisplayName( char *name_ );		// the display name for a set name
	void			SetGlowIntensity( float intensity ) { glowIntensity = intensity; }
	static void		SetSplitLargeZRenders( bool split ) { splitLargeZRenders = split; }
	static bool		GetSplitLargeZRenders( void ) { return splitLargeZRenders; }
	bool			IsRendered( void ) { return rendered; }
	Nebula *		GetNebula( void ) { return nebula; }
	ProximityManager *	GetProximityManager( void ) { return proximityManager; }
	// Marks the scene graph changed (invented name; ExplodeParticleController::
	// AttachEffect calls it after attaching an effect to the effect root).
	void			SetSceneChanged( bool changed ) { sceneChanged = changed; }

	SetObjectTable	objectTable;		// 0x14 the objects by class type and ID
	bool			objectsLocked;		// 0x2C objects added meanwhile wait in pendingObjects (invented name)
	TGSortedList<ObjectClass, long>	objects;	// 0x30 the objects by ID
	TGSortedList<ObjectClass, long>	pendingObjects;	// 0x3C added while objectsLocked (invented name)
	TGSortedList<CameraObjectClass, long>	cameras;	// 0x48 by ID
	TGSortedList<LightObjectClass, long>	lights;		// 0x54 by ID
	bool			sceneUpdatePending;	// 0x60 true at first and after a load: Render updates the scene root to the game time and clears it (name invented)
	TGString		displayName;		// 0x64
	char *			name;				// 0x74 owned (SetName 0x40DF80)
	char *			regionModule;		// 0x78
	char *			activeCameraName;	// 0x7C owned; the camera Restore makes active (invented name)
	NiTStringMap<long>	objectIDs;		// 0x80 the IDs of the objects by name (invented name)
	float			updateInterval;		// 0x90 0.001 at first: Update steps the set at most once per interval (name invented)
	float			lastUpdateTime;		// 0x94 a random fraction at first; Update moves it on by whole intervals (name invented)
	NiPointer<NiNode>	rootNode;		// 0x98 the nodes at 0xA0-0xAC are attached under it; the cameras' scene (name invented)
	NiPointer<NiNode>	unknown9C;		// 0x9C a node the constructor makes and the destructor releases; nothing else reads it
	NiNode *		sceneRoot;			// 0xA0 the objects' nodes are attached under it
	NiNode *		effectRoot;			// 0xA4
	NiNode *		backdropRoot;		// 0xA8
	NiNode *		foregroundRoot;		// 0xAC
	NiPointer<NiWireframeProperty>	wireframe;	// 0xB0 attached to the scene root (invented name)
	NiPointer<NiFogProperty>	fog;		// 0xB4 attached to the scene root (invented name)
	NiPick *		pick;				// 0xB8 (invented name)
	NiPoint3		pickOrigin;			// 0xBC the ray StartPick was given (invented name)
	NiPoint3		pickDirection;		// 0xC8 (invented name)
	int				pickIndex;			// 0xD4 the next result GetPickedObject returns (invented name)
	bool			picking;			// 0xD8 StartPick sets it; GetPickedObject returns nothing without it and clears it when no object is left (name invented; GetDotProductToVector also clears it as a byte)
	NiColor			fogColor;			// 0xDC copied to the fog property (invented name)
	StarSphere *	starSphere;			// 0xE8 the star sphere among the backdrops (invented name)
	Nebula *		nebula;				// 0xEC
	bool			sceneChanged;		// 0xF0 set when the scene graph changes: a backdrop or light added or removed, an effect attached (invented name)
	bool			updateEnabled;		// 0xF1 Update steps the objects only when set; true at first (name invented)
	ProximityManager *	proximityManager;	// 0xF4
	int				numDistanceModifiers;	// 0xF8 (invented name)
	DistanceModifier **	distanceModifiers;	// 0xFC heap block of numDistanceModifiers (invented name)
	char *			backgroundModel;	// 0x100 owned; the model file SetBackgroundModel loaded (invented name)
	float			glowIntensity;		// 0x104
	float			minSplitDepth;		// 0x108 200 at first: Render splits a large-Z render only beyond it (name invented)
	bool			splitAllowed;		// 0x10C true at first; a background model and BridgeSet clear it, and Render then never splits (name invented)
	bool			rendered;			// 0x10D
	int				numSounds;			// 0x110 the entries of sounds in use (invented name)
	ObjectSound		sounds[4];			// 0x114 the sounds playing for the nearest objects (invented name)
	int				numTextureReplacements;	// 0x134 the number of strings at 0x138 (name invented)
	char **			textureReplacements;	// 0x138 each a texture name and, after its end, its replacement; ReadTextureReplacements reads them, Restore applies and frees them (name invented)

	static TGEventHandlerTable	classHandlers;		// invented name
	static bool		glowChecked;		// CanGlowBeEnabled has run since the last ResetGlow
	static bool		glowSupported;		// CanGlowBeEnabled's answer, once glowChecked
	static bool		glowEnabled;
	static bool		splitLargeZRenders;

	// Declared for the SWIG wrappers that call them.
public:
					SetClass( long id = 0 );
	static SetClass *	Create( void ) { return new SetClass; }	// the SWIG wrapper SetClass_Create expands it
};

// The Python methods SetClass.GetTargetableObjects, GetClassObjectList and
// GetNavPoints (UtopiaModule::Initialize adds them to the class).
PyObject *	SetClass_GetTargetableObjects( PyObject *self, PyObject *args );
PyObject *	SetClass_GetClassObjectList( PyObject *self, PyObject *args );
PyObject *	SetClass_GetNavPoints( PyObject *self, PyObject *args );

#endif /* !__SETCLASS_H__ */
