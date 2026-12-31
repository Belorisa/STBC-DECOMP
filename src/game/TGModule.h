/*
===============================================================================

	TGModule.h

	A part of the program that takes part in its start, its frames and its
	end: every module joins one list, ordered by a priority given at
	construction (larger first), and the static calls run one of the
	module slots over the whole list, forward or backward. A module is a
	static object: it joins the list in its constructor and leaves it in
	its destructor. UtopiaModule and InterfaceModule (priority
	0x20000000), the TG interface's module (0x80000000) and the actions
	module (-2) are modules; eighteen constructors call the base's.

	0x14 bytes: InterfaceModule's own members start there.

	Evidence: the constructor (0x71E2B0) stores the vtable 0x896B6C (8
	slots; 0 and 5 are _purecall), clears the links and keeps the priority,
	then calls AddModule (0x71E2F0, which inserts it before the first
	module of a lower priority, compared unsigned, in the list 0x99C8A4 to
	0x99C8A8); the destructor (0x71E2E0, not virtual) calls RemoveModule
	(0x71E360). ForEach (0x71E3B0) and ForEachReverse (0x71E3D0) call a
	pointer to a member function on every module; 0x71E3F0 to 0x71E4C0
	pass them the vcall thunks of slots 0 to 7. Slots 1 to 4, 6 and 7 are
	empty inline functions in the base (0x4863E0, 0x4863F0, 0x486400,
	0x43AD60, 0x486410, 0x486420); slot 7 takes one argument.

	No string of BC's names the class or its slots. SWON's Placement Tool
	build (Tesla_pt.exe, the same framework a year later) names both: its
	TGModuleManager's messages name the class ("TGModuleManager::RegisterLoader:
	TGModule pointer passed as NULL", 0xCF9C80), and its modules' traces
	name four slots ("TGUserInterfaceModule::Initialize() called." and its
	Load, Unload and Terminate, 0xCB1810 to 0xCB1C10). SWON's module vtable
	(0x11593B0) has two more slots in front (setting and clearing a flag at
	0x04); after them it is ours slot for slot: Initialize (SWON's slot 2,
	our 0), Load (3, our 1), Unload (6, our 4) and Terminate (7, our 5).
	The callers agree: SWON's startup (0x89DC50) runs Initialize then Load
	forward, its shutdown (0x89DD20) runs slots 5 and 6 backward, then
	Terminate backward (0xCFA11A, 0xCFA0C3), as UtopiaApp's start, its
	Terminate (0x438E00) and TGModule's statics (0x71E3F0 to 0x71E430) do;
	and BC's Autoexec.py says its Terminate "is called on
	UtopiaModule::Terminate", the slot 5 that calls it. Slots 2 (each
	frame, from OnIdle), 3 (backward, before Unload), 6 and 7 (backward,
	around a change of renderer) have no name in either build. The statics'
	names are invented after the slots they run. The actions module fills
	Initialize with its setup, slot 2 with its per-frame update and
	Terminate with deleting the actions.

===============================================================================
*/

#ifndef __TGMODULE_H__
#define __TGMODULE_H__

class TGModule;

// A module slot, called on every module by ForEach and ForEachReverse.
typedef void ( TGModule::*moduleFunction_t )( void );
typedef void ( TGModule::*moduleFunctionWithArgument_t )( int argument );

// The compiler's vcall thunks for the slot pointers ForEach and its
// siblings take (one per slot, by its vtable offset).
// FUNCTION: STBC 0x0071e510 ??_9@$BBM@AE @game/TGModule
// FUNCTION: STBC 0x0071e520 ??_9@$BA@AE @game/TGModule
// FUNCTION: STBC 0x0071e530 ??_9@$B3AE @game/TGModule
// FUNCTION: STBC 0x0071e540 ??_9@$B7AE @game/TGModule
// FUNCTION: STBC 0x0071e550 ??_9@$BM@AE @game/TGModule
// FUNCTION: STBC 0x0071e560 ??_9@$BBA@AE @game/TGModule
// FUNCTION: STBC 0x0071e570 ??_9@$BBE@AE @game/TGModule
// FUNCTION: STBC 0x0071e580 ??_9@$BBI@AE @game/TGModule
class TGModule {
public:
					TGModule( unsigned int priority_ );
					~TGModule( void );

	virtual void	Initialize( void ) = 0;
	// FUNCTION: STBC 0x4863E0 ?Load@TGModule@@UAEXXZ @game/OptimizedFireScript
	virtual void	Load( void ) {}
	// Slots 2, 3, 6 and 7 (names invented): each frame; before Unload at the
	// shutdown; before the display mode changes, letting go of the renderer;
	// after it, with the new renderer.
	// FUNCTION: STBC 0x4863F0 ?Update@TGModule@@UAEXXZ @game/OptimizedFireScript
	virtual void	Update( void ) {}
	// FUNCTION: STBC 0x486400 ?PreUnload@TGModule@@UAEXXZ @game/OptimizedFireScript
	virtual void	PreUnload( void ) {}
	// FUNCTION: STBC 0x43AD60 ?Unload@TGModule@@UAEXXZ @game/UtopiaModule
	virtual void	Unload( void ) {}
	virtual void	Terminate( void ) = 0;
	// FUNCTION: STBC 0x486410 ?ReleaseRenderer@TGModule@@UAEXXZ @game/OptimizedFireScript
	virtual void	ReleaseRenderer( void ) {}
	// FUNCTION: STBC 0x486420 ?AttachRenderer@TGModule@@UAEXH@Z @game/OptimizedFireScript
	virtual void	AttachRenderer( int ) {}

	// Inserts the module before the first one of a lower priority; a
	// module already linked is left alone.
	static void		AddModule( TGModule *module );
	static void		RemoveModule( TGModule *module );

	// Calls the function on every module, from the highest priority down,
	// or the other way.
	static void		ForEach( moduleFunction_t function );
	static void		ForEachReverse( moduleFunction_t function );
	static void		ForEachWithArgument( moduleFunctionWithArgument_t function, int argument );
	static void		ForEachReverseWithArgument( moduleFunctionWithArgument_t function, int argument );

	// Each slot over every module, in the order the program uses.
	static void		CallInitialize( void );				// forward
	static void		CallTerminate( void );				// backward
	static void		CallLoad( void );					// forward
	static void		CallUpdate( void );			// forward
	static void		CallPreUnloadAndUnload( void );	// backward, PreUnload then Unload
	static void		CallReleaseRenderer( void );			// backward
	static void		CallAttachRenderer( int argument );	// backward

protected:
	int				unknown04;			// 0x04 not set by the base
	TGModule *		next;				// 0x08 the next module, of the same or a lower priority
	TGModule *		prev;				// 0x0C
	unsigned int	priority;			// 0x10

	static TGModule *	first;			// 0x99C8A4 the highest priority
	static TGModule *	last;			// 0x99C8A8
};

#endif /* !__TGMODULE_H__ */
