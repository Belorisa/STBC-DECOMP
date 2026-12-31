/*
===============================================================================

	OptimizedSelectTarget.h

	The optimized version of the script preprocessor SelectTarget
	(AI.Preprocessors): it picks the ship's target from a target group,
	rating each candidate by the script's factors, and calls the SetTarget
	functions of the AI trees under it when the target changes. Its event
	handler, an OSTEventHandler, forwards the group, set, cloak and damage
	events it listens for.

	0xE0 bytes: the create functions (0x488F60, 0x48A8B0) allocate that
	much. Evidence: the static initialiser 0x488320 files "SelectTarget"
	with 0x488F60 in PreprocessingAI's list of optimized versions; the
	constructors (0x4888A0, 0x48A340) store the vtable 0x88BFB0
	(PreprocessingAI's 23 slots; 0, 15, 16, 17, 18, 19, 20, 21 and 22 are
	overridden). The constructor reads the script attributes into the
	members after their names ("pTargetGroup", "sCurrentTarget",
	"lAdditionalSetTargetAITrees", "fUpdateTime", "bSetShipTarget", ...,
	"sReplacementSetTargetFunction"). AddSetTargetTree is the SWIG
	wrapper's. Slot 19 returns 10.

	OSTEventHandler: "OSTEventHandler", "_p_OSTEventHandler" and
	"OSTEventHandlerPtr" (slots 9 to 11 of the vtable 0x88BF5C, 21 slots),
	GetObjType 0x803A, 0x18 bytes from the object pool; its handler
	methods are registered under "OSTEventHandler::TargetListChanged" and
	the rest. Its module (0x9825F8, vtable 0x88BF3C, priority 0x20000000)
	files its creator and its handler table and registers the names at
	startup. The module's name is invented.

===============================================================================
*/

#ifndef __OPTIMIZEDSELECTTARGET_H__
#define __OPTIMIZEDSELECTTARGET_H__

#include "PreprocessingAI.h"
#include "PyEmbed.h"
#include "TGEventHandlerObject.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGModule.h"
#include "NiTArray.h"
#include "NiTList.h"
#include "NiTMap.h"

class ArtificialIntelligence;
class ObjectClass;
class ObjectGroup;
class OSTEventHandler;
class TGEvent;
class WeaponHitEvent;

// The AI type of the class (slot 19).
#define AI_TYPE_OPTIMIZED_SELECT_TARGET		10

// GetObjType's value for an OSTEventHandler (the SWIG constant).
#define CT_OST_EVENT_HANDLER		0x803A

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class OptimizedSelectTarget : public PreprocessingAI {
public:
	// Takes over the scripted AI's contained AI and its settings.
							OptimizedSelectTarget( PreprocessingAI *ai );
							OptimizedSelectTarget( TGStream *stream, bool *ok );
	virtual					~OptimizedSelectTarget( void );

	// ArtificialIntelligence
	// PreprocessingAI's, declared here as retail's copy stands. The optimized
	// version has no script instance: it hands out a new shadow instance of
	// itself.
	// FUNCTION: STBC 0x00488d30 ?GetPreprocessingInstance@OptimizedSelectTarget@@UAEPAU_object@@XZ @game/OptimizedSelectTarget
	virtual PyObject *		GetPreprocessingInstance( void ) { return CreatePythonInstance(); }
	// FUNCTION: STBC 0x00488d40 ?CreatePythonInstance@OptimizedSelectTarget@@UAEPAU_object@@XZ @game/OptimizedSelectTarget
	virtual PyObject *		CreatePythonInstance( void ) { return PyEmbed::NewShadowInstance( this, "OptimizedSelectTarget" ); }
	virtual bool			Serialize( TGStream *stream );
	virtual bool			FixUpPointers( void );
	virtual void			PostFixUp( void );
	// FUNCTION: STBC 0x00488d50 ?GetAIType@OptimizedSelectTarget@@UAEHXZ @game/OptimizedSelectTarget
	virtual int				GetAIType( void ) { return AI_TYPE_OPTIMIZED_SELECT_TARGET; }
	// FUNCTION: STBC 0x00488d60 ?IsAIType@OptimizedSelectTarget@@UAE_NH@Z @game/OptimizedSelectTarget
	virtual bool			IsAIType( int type ) {
		if ( type == AI_TYPE_OPTIMIZED_SELECT_TARGET ) {
			return true;
		}
		return PreprocessingAI::IsAIType( type );
	}

	// PreprocessingAI
	virtual int				CallPreprocessingMethod( double time );

	// Adds an AI tree whose SetTarget functions are called too.
	void					AddSetTargetTree( ArtificialIntelligence *ai );

	// The event handler's calls (the script's method names).
	void					ForceTargetUpdate( void ) { forceUpdate = true; }		// name invented: the script's handlers call pCodeAI.ForceUpdate here
	void					ObjectDecloaked( TGEvent *event );
	void					DamageEvent( WeaponHitEvent *event );

	// The optimized version of the scripted AI, which is deleted (invented
	// name).
	static ArtificialIntelligence *	CreateFromScript( PreprocessingAI *ai );
	// The stream constructor, for CreateFromStream.
	static ArtificialIntelligence *	Create( TGStream *stream );

protected:
	// The script's methods of the same names.
	// The handlers the script's __init__ and CodeAISet add (both commented
	// out there as work for this optimized version), and its
	// bUpdateInfoOnCodeAISet update; the constructor calls it.
	void					CodeAISet( void );
	void					UpdateTargetInfo( double endTime );
	void					RemoveOldTargetHandlers( void );
	void					CallSetTargetFunctions( double endTime );
	// The best rated object of the group, by name; NULL for none.
	char *					FindGoodTarget( void );
	// The script's GetTargetRating: how good a target the object is for the
	// ship, from the rating factors (0x489BD0).
	float					GetTargetRating( ShipClass *ship, ObjectClass *target );

	ObjectGroup *			targetGroup;				// 0x4C the script's pTargetGroup
	PyObject *				targetGroupInstance;		// 0x50 its shadow instance; a reference held
	char *					currentTarget;				// 0x54 a new[] copy (sCurrentTarget)
	long					currentTargetID;			// 0x58 the target the handlers watch
	NiTArray<long *>		setTargetTrees;				// 0x5C the IDs of the added AI trees, owned (lAdditionalSetTargetAITrees)
	NiTList<long *>			aiUpdateIDs;				// 0x74 the script's lAIUpdateIDs: the IDs of the AIs whose SetTarget is still to be called, owned
	float					updateTime;					// 0x8C fUpdateTime
	bool					setShipTarget;				// 0x90 bSetShipTarget
	bool					callSetTargetFuncsWithNoTarget;	// 0x91
	bool					callSetTargetFunctions;		// 0x92
	bool					updateInfoOnCodeAISet;		// 0x93
	bool					updatingTargetInfo;			// 0x94
	bool					ignoreSensors;				// 0x95
	int						noTargetPreprocessStatus;	// 0x98 a preprocessStatus_t
	int						noTargetNoShipTargetPreprocessStatus;	// 0x9C
	float					distanceFactor;				// 0xA0 the rating's factors
	float					inFrontFactor;				// 0xA4
	float					isTargetFactor;				// 0xA8
	float					shieldFactor;				// 0xAC
	float					weaponsFactor;				// 0xB0
	float					hullFactor;					// 0xB4
	float					damageFactor;				// 0xB8
	float					priorityFactor;				// 0xBC
	float					popularityFactor;			// 0xC0
	char *					replacementSetTargetModule;		// 0xC4 a new[] copy, or NULL
	char *					replacementSetTargetFunction;	// 0xC8 a new[] copy, or NULL
	NiTMap<long, float>		damageReceived;				// 0xCC the script's dDamageReceived: by attacker ID, the hull fraction it took
	OSTEventHandler *		eventHandler;				// 0xDC owned
};

/*
================
OSTEventHandler

Hands the events of an OptimizedSelectTarget to it.
================
*/
// FUNCTION: STBC 0x00488760 ??_GOSTEventHandler@@UAEPAXI@Z @game/OptimizedSelectTarget
// FUNCTION: STBC 0x00488790 ??1OSTEventHandler@@UAE@XZ @game/OptimizedSelectTarget
class OSTEventHandler : public TGEventHandlerObject {
public:
	// The class owns its creator, not the module (name invented): retail keeps the copy
	// ahead of the constructor, and no form with a creator of the module gives that order.
	// FUNCTION: STBC 0x00488620 ?CreateOSTEventHandler@OSTEventHandler@@SAPAVTGObject@@J@Z @game/OptimizedSelectTarget
	static TGObject *	CreateOSTEventHandler( long id ) { return new OSTEventHandler( id ); }

					// FUNCTION: STBC 0x00488650 ??0OSTEventHandler@@QAE@J@Z @game/OptimizedSelectTarget
					OSTEventHandler( long id = 0 ) : TGEventHandlerObject( id ) {}
					OSTEventHandler( OptimizedSelectTarget *ai_ ) { ai = ai_; }

	// TGObject
	// FUNCTION: STBC 0x00488670 ?GetObjType@OSTEventHandler@@UAEHXZ @game/OptimizedSelectTarget
	virtual int		GetObjType( void ) { return CT_OST_EVENT_HANDLER; }
	// FUNCTION: STBC 0x00488680 ?IsTypeOf@OSTEventHandler@@UAE_NH@Z @game/OptimizedSelectTarget
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_OST_EVENT_HANDLER ) {
			return true;
		}
		return TGEventHandlerObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x004886c0 ?GetClassNameA@OSTEventHandler@@UAEPADXZ @game/OptimizedSelectTarget
	virtual char *	GetClassName( void ) { return "OSTEventHandler"; }
	// FUNCTION: STBC 0x004886d0 ?GetSwigTypeName@OSTEventHandler@@UAEPADXZ @game/OptimizedSelectTarget
	virtual char *	GetSwigTypeName( void ) { return "_p_OSTEventHandler"; }
	// FUNCTION: STBC 0x004886e0 ?GetPythonClassName@OSTEventHandler@@UAEPADXZ @game/OptimizedSelectTarget
	virtual char *	GetPythonClassName( void ) { return "OSTEventHandlerPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x004886f0 ?GetClassHandlers@OSTEventHandler@@UAEPAVTGEventHandlerTable@@XZ @game/OptimizedSelectTarget
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// The handler methods.
	// FUNCTION: STBC 0x00488700 ?TargetListChanged@OSTEventHandler@@QAEXPAVTGEvent@@@Z @game/OptimizedSelectTarget
	void			TargetListChanged( TGEvent *event ) { ai->ForceTargetUpdate(); }
	// FUNCTION: STBC 0x00488710 ?TargetEnteredSet@OSTEventHandler@@QAEXPAVTGEvent@@@Z @game/OptimizedSelectTarget
	void			TargetEnteredSet( TGEvent *event ) { ai->ForceTargetUpdate(); }
	// FUNCTION: STBC 0x00488720 ?OurShipEnteredSet@OSTEventHandler@@QAEXPAVTGEvent@@@Z @game/OptimizedSelectTarget
	void			OurShipEnteredSet( TGEvent *event ) { ai->ForceTargetUpdate(); }
	// FUNCTION: STBC 0x00488730 ?TargetGone@OSTEventHandler@@QAEXPAVTGEvent@@@Z @game/OptimizedSelectTarget
	void			TargetGone( TGEvent *event ) { ai->ForceTargetUpdate(); }
	// FUNCTION: STBC 0x00488740 ?ObjectDecloaked@OSTEventHandler@@QAEXPAVTGEvent@@@Z @game/OptimizedSelectTarget
	void			ObjectDecloaked( TGEvent *event ) { ai->ObjectDecloaked( event ); }
	// FUNCTION: STBC 0x00488750 ?DamageEvent@OSTEventHandler@@QAEXPAVTGEvent@@@Z @game/OptimizedSelectTarget
	void			DamageEvent( TGEvent *event ) { ai->DamageEvent( (WeaponHitEvent *)event ); }

	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

protected:
	// The AI it works for; its ID between a load and the fix-up.
	OptimizedSelectTarget *		ai;			// 0x14

	static TGEventHandlerTable	classHandlers;		// invented name
};

/*
================
OSTEventHandlerModule

Files OSTEventHandler at startup. The name is invented.
================
*/
// FUNCTION: STBC 0x004887d0 ??1OSTEventHandlerModule@@QAE@XZ @game/OptimizedSelectTarget
class OSTEventHandlerModule : public TGModule {
public:
					// FUNCTION: STBC 0x00488450 ??0OSTEventHandlerModule@@QAE@XZ @game/OptimizedSelectTarget
					OSTEventHandlerModule( void ) : TGModule( 0x20000000 ) {}

	// TGModule
	// FUNCTION: STBC 0x00488470 ?Initialize@OSTEventHandlerModule@@UAEXXZ @game/OptimizedSelectTarget
	virtual void	Initialize( void ) {
		TGObject::RegisterCreator( CT_OST_EVENT_HANDLER, OSTEventHandler::CreateOSTEventHandler );
		OSTEventHandler::GetClassTable()->SetParent( TGEventHandlerObject::GetClassTable() );
		TGEventHandlerObject::classTables.Add( OSTEventHandler::GetClassTable() );

		g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OSTEventHandler::TargetListChanged, "OSTEventHandler::TargetListChanged" );
		g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OSTEventHandler::TargetEnteredSet, "OSTEventHandler::TargetEnteredSet" );
		g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OSTEventHandler::ObjectDecloaked, "OSTEventHandler::ObjectDecloaked" );
		g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OSTEventHandler::OurShipEnteredSet, "OSTEventHandler::OurShipEnteredSet" );
		g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OSTEventHandler::DamageEvent, "OSTEventHandler::DamageEvent" );
		g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&OSTEventHandler::TargetGone, "OSTEventHandler::TargetGone" );
	}
	// FUNCTION: STBC 0x004887a0 ?Terminate@OSTEventHandlerModule@@UAEXXZ @game/OptimizedSelectTarget
	virtual void	Terminate( void ) {}
};

#endif /* !__OPTIMIZEDSELECTTARGET_H__ */
