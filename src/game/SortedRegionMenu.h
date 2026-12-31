/*
===============================================================================

	SortedRegionMenu.h

	The members of SortedRegionMenu that the SWIG wrappers SortedRegionMenu_* call. Only what the
	wrappers prove is declared: no data members and no virtual functions yet.

===============================================================================
*/

#ifndef __SORTEDREGIONMENU_H__
#define __SORTEDREGIONMENU_H__

#include "STCharacterMenu.h"

class STWarpButton;
class TGIcon;
class TGUIObject;
class TGEvent;
class TGObjPtrEvent;
class SetClass;
class TGObject;

// GetObjType's value for a SortedRegionMenu (the type its Cast checks).
#define CT_SORTED_REGION_MENU		0x80FC

// The event that the activation sends to the Helm's menu (the App module's SWIG constant; the bridge's Helm character is looked up by name).
#define ET_SET_COURSE	0x80002F

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class TGString;
// FUNCTION: STBC 0x00516fa0 ??_GSortedRegionMenu@@UAEPAXI@Z @game/SortedRegionMenu
class SortedRegionMenu : public STCharacterMenu {
public:
	// The stream loader's: the stream fills the members (InterfaceModule's creator).
	// FUNCTION: STBC 0x005581f0 ??0SortedRegionMenu@@QAE@J@Z @game/InterfaceModule
					SortedRegionMenu( long id ) : STCharacterMenu( id ) {}
	// The class's handler table, for the module that links the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	virtual			~SortedRegionMenu( void );

	// TGObject
	// FUNCTION: STBC 0x00516ed0 ?GetObjType@SortedRegionMenu@@UAEHXZ @game/SortedRegionMenu
	virtual int		GetObjType( void ) { return CT_SORTED_REGION_MENU; }
	// FUNCTION: STBC 0x00516ee0 ?IsTypeOf@SortedRegionMenu@@UAE_NH@Z @game/SortedRegionMenu
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SORTED_REGION_MENU ) {
			return true;
		}
		return STCharacterMenu::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00516f60 ?GetClassNameA@SortedRegionMenu@@UAEPADXZ @game/SortedRegionMenu
	virtual char *	GetClassName( void ) { return "SortedRegionMenu"; }
	// FUNCTION: STBC 0x00516f70 ?GetSwigTypeName@SortedRegionMenu@@UAEPADXZ @game/SortedRegionMenu
	virtual char *	GetSwigTypeName( void ) { return "_p_SortedRegionMenu"; }
	// FUNCTION: STBC 0x00516f80 ?GetPythonClassName@SortedRegionMenu@@UAEPADXZ @game/SortedRegionMenu
	virtual char *	GetPythonClassName( void ) { return "SortedRegionMenuPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00516f90 ?GetClassHandlers@SortedRegionMenu@@UAEPAVTGEventHandlerTable@@XZ @game/SortedRegionMenu
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }

	// TGPane
	virtual void	InsertChild( int index, TGUIObject *child, float x = 0.0f, float y = 0.0f, bool layout = true );

	// STMenu
	virtual void	SendActivationEvent( void );
	virtual void	Open( bool layout = true );
	virtual void	CloseParentRegions( void );		// 0x517710: takes the separators out, then closes the ancestors that are SortedRegionMenus (invented name)

	static SortedRegionMenu *	Cast( TGObject * );
	char *	GetRegionName( void ) { return regionName; }
	char *	GetMissionName( void ) { return missionName; }
	char *	GetEpisodeName( void ) { return episodeName; }
	char *	GetPlacementName( void ) { return placementName; }
	static void	SetWarpButton( STWarpButton * );
	// The warp button and the set course menu in a saved game, as their IDs
	// until PostFixUpMenus (invented names).
	static bool	WriteMenus( TGStream *stream );
	static bool	ReadMenus( TGStream *stream );
	static bool	FixUpMenus( void );
	static void	PostFixUpMenus( void );
	static STWarpButton *	GetWarpButton( void ) { return warpButton; }
	static SortedRegionMenu *	GetRoot( void ) { return setCourseMenu; }
	static SortedRegionMenu *	CreateNull( void ) { return NULL; }
	void	SetUseLargeLoadingScreen( bool use ) { useLargeLoadingScreen = use; }
	static void	SetPauseSorting( bool pause ) {}
	static bool	IsSortingPaused( void ) { return true; }
	void	SetWarpToHere( void );
	void	ArrangeChildren( void );		// invented name: puts the children in order (see its banner)
	void	ClearInfo( void );
	static void	ClearSetCourseMenu( void );
	SetClass *	InitializeAllSets( void );
	static void	RegisterHandlerNames( void );		// invented name

protected:
	void	SetPlayerHandler( TGEvent *event );		// registered under its name (0x517DF0)
	void	PlayerShipMovedHandler( TGEvent *event );		// registered under its name (0x517DF0)
	bool	BringSetToFront( char *setName );		// invented name: moves the region that holds the set to the front
	void	RemoveSeparators( void );		// invented name: takes the two separator icons out of the menu
	int		Compare( SortedRegionMenu *other );		// invented name: the order InsertChild keeps
	// Three owned strings the menu keeps, set to a copy of the string (NULL for none); ClearInfo clears them on each menu
	// (invented names). The first two then put the menu back in its parent's parent, to be sorted again.

	char *			regionName;				// 0x5C owned
	char *			episodeName;				// 0x60 owned
	char *			missionName;				// 0x64 owned
	char *			placementName;				// 0x68 owned
	bool			useLargeLoadingScreen;	// 0x6C
	// (names invented)
	bool			holdsPlayerSet;			// 0x6D the region holds the player's set (BringSetToFront); sorts first
	TGIcon *		topSeparator;			// 0x70 the separator after the first child, one of the two children ClearSetCourseMenu removes
	TGIcon *		missionSeparator;		// 0x74 the separator before the first region without a mission

	// The menu ClearSetCourseMenu empties (identity unproven: it is read only through the members above).
	static TGEventHandlerTable	classHandlers;	// invented name
	static SortedRegionMenu *	setCourseMenu;		// invented name
	// The warp button SetWarpButton is given.
	static STWarpButton *	warpButton;				// invented name

	// Declared for the SWIG wrappers that call them.
public:
	// The four setters below: the SWIG wrappers SortedRegionMenu_Set<Region|Episode|Mission|Placement>Name call them.
	void	SetEpisodeName( char *string );
	void	SetMissionName( char *string );
	void	SetPlacementName( char *string );
	void	SetRegionName( char *string );		// sets the string at 0x5C, with no re-sorting
					SortedRegionMenu( char *name, char *region, char *placement );
	static SortedRegionMenu *	Create( char *name, char *region, char *placement ) { return new SortedRegionMenu( name, region, placement ); }	// the SWIG wrapper SortedRegionMenu_Create expands it
					SortedRegionMenu( TGString *name, char *region, char *placement );
	static SortedRegionMenu *	CreateW( TGString *name, char *region, char *placement ) { return new SortedRegionMenu( name, region, placement ); }	// the SWIG wrapper SortedRegionMenu_CreateW expands it
};

#endif /* !__SORTEDREGIONMENU_H__ */
