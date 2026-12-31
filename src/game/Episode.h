/*
===============================================================================

	Episode.h

	The script object of an episode: it loads its missions one at a time,
	passes the stages on to the current one, and while idle picks the bridge
	character under the middle of the view for its tool tip. The wrapper
	Episode_GetCurrentMission reads the mission (0x3C) inline.

	0x44 bytes, allocated from the pools. The constructor (0x4040A0) calls
	ScriptObject's with the first event type 0x808001, stores the vtable
	0x888738 (28 slots: the destructor, GetObjType, IsTypeOf, the stream
	functions, the class strings, GetClassHandlers, OnIdle, Terminate and
	AddPersistentModule overridden) and clears 0x38-0x40; GetObjType returns
	0x80CF; the class strings are "Episode", "_p_Episode" and "EpisodePtr";
	Game::LoadEpisode makes the episodes. The stream functions log "Saving
	%s with init event ID %d" with the event at 0x40, which LoadMission
	holds a reference to.

===============================================================================
*/

#ifndef __EPISODE_H__
#define __EPISODE_H__

#include "ScriptObject.h"

class Mission;
class TGEvent;
class TGStream;

// GetObjType's value for an Episode.
#define CT_EPISODE				0x80CF

// Event types (the SWIG constants of the App module).
#define ET_LOAD_MISSION				0x80000D	// the episode loads a mission
#define ET_REPORT_GOAL_INFO			0x800100	// the goal report the episode answers
#define ET_MISSION_START			0x800015	// a loaded mission starts
#define ET_FIRST_EPISODE_SCRIPT_EVENT	0x808001	// the first type the episode hands its script

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x004041a0 ??_GEpisode@@UAEPAXI@Z @game/Episode
// FUNCTION: STBC 0x004041d0 ??1Episode@@UAE@XZ @game/Episode
class Episode : public ScriptObject {
public:
					Episode( char *script );
	// FUNCTION: STBC 0x0043d8b0 ??0Episode@@QAE@J@Z @game/UtopiaModule
					Episode( long id ) : ScriptObject( id ) {}	// the loader's: the stream fills the members

	// TGObject
	// FUNCTION: STBC 0x00404100 ?GetObjType@Episode@@UAEHXZ @game/Episode
	virtual int		GetObjType( void ) { return CT_EPISODE; }
	// FUNCTION: STBC 0x00404110 ?IsTypeOf@Episode@@UAE_NH@Z @game/Episode
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_EPISODE ) {
			return true;
		}
		return ScriptObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x00404160 ?GetClassNameA@Episode@@UAEPADXZ @game/Episode
	virtual char *	GetClassName( void ) { return "Episode"; }
	// FUNCTION: STBC 0x00404170 ?GetSwigTypeName@Episode@@UAEPADXZ @game/Episode
	virtual char *	GetSwigTypeName( void ) { return "_p_Episode"; }
	// FUNCTION: STBC 0x00404180 ?GetPythonClassName@Episode@@UAEPADXZ @game/Episode
	virtual char *	GetPythonClassName( void ) { return "EpisodePtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00404190 ?GetClassHandlers@Episode@@UAEPAVTGEventHandlerTable@@XZ @game/Episode
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// ScriptObject
	virtual void	OnIdle( void );
	virtual void	Terminate( TGEvent *event );
	virtual void	AddPersistentModule( char *module );

	static int	GetNextEventType( void );

	// Register the class's handler methods by name, and add them to its
	// table (invented names; Game's registration calls them).
	static void		RegisterHandlerNames( void );
	static void		RegisterHandlers( void );
	void	LoadMissionHandler( TGEvent *event );		// 0x4047B0
	void	ReportGoalInfoHandler( TGEvent *event );	// 0x404B60
	// Loads the mission module; the event is sent when it has loaded
	// (Episode_LoadMission's arguments).
	void	LoadMission( char *name, TGEvent *doneEvent );
	void	RegisterGoal( char * );
	void	RemoveGoal( char * );

	Mission *		GetCurrentMission( void ) { return currentMission; }

protected:
	float			toolTipPickTime;	// 0x38 the game time of OnIdle's last tool tip pick (invented name)
	Mission *		currentMission;		// 0x3C the mission being played
	TGEvent *		missionLoadedEvent;	// 0x40 a reference held: LoadMission's event, passed to the mission's Initialize (invented name)

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__EPISODE_H__ */
