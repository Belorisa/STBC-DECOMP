/*
===============================================================================

	Backdrop.h

	The members of Backdrop that the SWIG wrappers Backdrop_* call. Only what the
	wrappers prove is declared: no data members and no virtual functions yet.

===============================================================================
*/

#ifndef __BACKDROP_H__
#define __BACKDROP_H__

#include <stdio.h>
#include "ObjectClass.h"
#include "NiTArray.h"
#include "NiTStringMap.h"

class SetClass;
class TGObject;

// GetObjType's value for a Backdrop (the type its Cast checks).
#define CT_BACKDROP		0x800B

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x0058b5a0 ??_GBackdrop@@UAEPAXI@Z @game/Backdrop
class Backdrop : public ObjectClass {
public:
					Backdrop( long id = 0 );
	virtual			~Backdrop( void );

	static Backdrop *	Create( void );
	static Backdrop *	Cast( TGObject * );
	void	SetModelName( char * );
	char *	GetModelName( void ) { return modelName; }
	static Backdrop *	GetObject( SetClass *, char * );
	static int	GetNumClassObjects( SetClass * );
	static Backdrop *	GetObjectByID( SetClass *set, long id );			// invented name
	static Backdrop **	GetClassObjects( SetClass *set, int *count );		// invented name

	// TGObject
	// FUNCTION: STBC 0x0058b4f0 ?GetObjType@Backdrop@@UAEHXZ @game/Backdrop
	virtual int		GetObjType( void ) { return CT_BACKDROP; }
	// FUNCTION: STBC 0x0058b500 ?IsTypeOf@Backdrop@@UAE_NH@Z @game/Backdrop
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_BACKDROP ) {
			return true;
		}
		return ObjectClass::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x0058b560 ?GetClassNameA@Backdrop@@UAEPADXZ @game/Backdrop
	virtual char *	GetClassName( void ) { return "Backdrop"; }
	// FUNCTION: STBC 0x0058b570 ?GetSwigTypeName@Backdrop@@UAEPADXZ @game/Backdrop
	virtual char *	GetSwigTypeName( void ) { return "_p_Backdrop"; }
	// FUNCTION: STBC 0x0058b580 ?GetPythonClassName@Backdrop@@UAEPADXZ @game/Backdrop
	virtual char *	GetPythonClassName( void ) { return "BackdropPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x0058b590 ?GetClassHandlers@Backdrop@@UAEPAVTGEventHandlerTable@@XZ @game/Backdrop
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// BaseObjectClass
	virtual void	SetContainingSet( SetClass *set );
	virtual void	SetName( char *name );
	virtual void	AddToSet( SetClass *set );
	virtual void	RemoveFromSet( SetClass *set );

	// Backdrop's own slots (invented names, after the lines each writes):
	// SaveToFile calls them in turn with the file,
	// each writing part of the backdrop's script lines.
	virtual bool	WriteScriptCreate( FILE *file );
	virtual bool	WriteScriptProperties( FILE *file );
	virtual bool	WriteScriptEnd( FILE *file );

	// The backdrop of the name, through the class's map of every backdrop
	// by name (0x58C2E0; invented name).
	static Backdrop *	GetByName( char *name );
	// Every backdrop, in drawing order, with their number, and each alone
	// (invented names).
	static Backdrop **	GetBackdrops( int *count );
	static Backdrop **	GetBackdropList( void );
	static int	GetNumBackdrops( void );
	// Takes every backdrop out of its set and deletes it (invented name;
	// the game's end, Game::ReallyTerminate, calls it).
	static void	DeleteAll( void );

	// The backdrop's lines of a LoadBackdrops script: its slots 67 to 69 in
	// turn, while each succeeds (0x58BF10; invented name).
	bool	SaveToFile( FILE *file );
	// Writes a LoadBackdrops script of every backdrop, or of the set's, to
	// the file (0x58C1C0, 0x58C230; invented names).
	static bool	SaveAll( FILE *file );
	static bool	SaveSet( SetClass *set, FILE *file );

	// Register the class's handler methods by name, and add them to its
	// table; a backdrop has none, and nothing in retail calls them (invented
	// names). They are empty: what names them is the pair, side by side as in
	// nearly every class of the game with a handler table (PhaserBank's and
	// TorpedoTube's are empty too).
	static void		RegisterHandlerNames( void );
	static void		RegisterHandlers( void );

	// The background editor's "Move Frwd" and "Move Back": the backdrop
	// changes places with the one before or after it, in its set's scene
	// and in the drawing order (0x58BCF0, 0x58BDF0; invented names).
	void	MoveForward( void );
	void	MoveBack( void );

protected:
	// Takes the backdrop out of the by-name map and the array of every
	// backdrop (0x58B990; the destructor calls it; invented name).
	void	RemoveFromLists( void );
	// Sets the no-sorter flag of the alpha properties of the object (the
	// backdrop's own when it is NULL) and of the objects under it (0x58B7E0;
	// invented name).
	void	SetNoSorterOnTree( NiAVObject *object = NULL );
	// Takes every backdrop out of its set (invented name; 0x58C150).
	static void	RemoveAllFromSets( void );
	// Moves every backdrop into the set, out of any other set that holds it
	// (invented name; 0x58C100, which nothing calls).
	static void	MoveAllToSet( SetClass *set );

	// Every backdrop there is, in drawing order (invented name; 0x98D8D8,
	// built by the unit's static initializer 0x58B280 with NiTArray's
	// defaults): the constructor adds to the array, DeleteAll walks it.
	static NiTArray<Backdrop *>	backdrops;
	// Every backdrop by name (invented name; 0x98D868, 37 buckets, built by
	// the unit's static initializer 0x58B310).
	static NiTStringMap<Backdrop *>	backdropsByName;
	static TGEventHandlerTable	classHandlers;		// invented name; 0x98D7E8

	// Evidence: the constructor 0x58B380 clears the word at 0x68, after
	// ObjectClass's 0x68 bytes; the subclass constructor 0x58D2A0 starts at 0x6C.
	char *			modelName;			// 0x68
};

#endif /* !__BACKDROP_H__ */
