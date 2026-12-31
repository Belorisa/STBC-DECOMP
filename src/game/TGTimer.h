/*
===============================================================================

	TGTimer.h

	Sends an event after a delay, and again every delay until its duration
	has passed (TGTimerManager drives it). A timer holds a reference to its
	event. Timers are registered by ID like objects, in a table of their
	own (GetTGTimerPtr).

	0x20 bytes, allocated from the pools (TGObject's TGPOOL_ALLOCATION).

	Evidence: the constructor (0x6DCF50) calls TGObject's and stores the
	vtable 0x8960C4 (12 slots); GetObjType returns 0x103. The member names
	are those of the SWIG accessors TGTimer_GetTimerStart, SetTimerStart,
	GetDelay, SetDelay, GetDuration, SetDuration and GetEvent, whose inline
	bodies read and write these offsets.

===============================================================================
*/

#ifndef __TGTIMER_H__
#define __TGTIMER_H__

#include "TGObject.h"

class TGEvent;

// GetObjType's value for a TGTimer.
#define CT_TGTIMER			0x103

// A duration that never runs out (-1). A variable, not a constant: its
// users load it from memory.
extern float	TIMER_FOREVER;			// invented name

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x006dd090 ??_GTGTimer@@UAEPAXI@Z @game/TGTimer
class TGTimer : public TGObject {
public:
					TGTimer( long id = 0 );
	virtual			~TGTimer( void );

	// TGObject
	// FUNCTION: STBC 0x006dd030 ?GetObjType@TGTimer@@UAEHXZ @game/TGTimer
	virtual int		GetObjType( void ) { return CT_TGTIMER; }
	// FUNCTION: STBC 0x006dd040 ?IsTypeOf@TGTimer@@UAE_NH@Z @game/TGTimer
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_TGTIMER ) {
			return true;
		}
		return TGObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	virtual bool	FixUpPointers( void );
	virtual void	PostFixUp( void );
	// FUNCTION: STBC 0x006dd060 ?GetClassNameA@TGTimer@@UAEPADXZ @game/TGTimer
	virtual char *	GetClassName( void ) { return "TGTimer"; }
	// FUNCTION: STBC 0x006dd070 ?GetSwigTypeName@TGTimer@@UAEPADXZ @game/TGTimer
	virtual char *	GetSwigTypeName( void ) { return "_p_TGTimer"; }
	// FUNCTION: STBC 0x006dd080 ?GetPythonClassName@TGTimer@@UAEPADXZ @game/TGTimer
	virtual char *	GetPythonClassName( void ) { return "TGTimerPtr"; }

	static TGTimer *	Create( void ) { return new TGTimer; }

	float			GetNextTime( void ) { return nextTime; }		// invented name
	float			GetTimerStart( void ) { return timerStart; }
	void			SetTimerStart( float start ) { timerStart = start; nextTime = start; }
	float			GetDelay( void ) { return delay; }
	void			SetDelay( float delay ) { this->delay = delay; }
	float			GetDuration( void ) { return duration; }
	void			SetDuration( float duration ) { this->duration = duration; }
	TGEvent *		GetEvent( void ) { return event; }
	// The next timer in the manager's list (the setter's name is invented,
	// after SWON's GetNextTimer). SWON's Placement Tool build has this setter
	// as a function of its own (Tesla_pt.exe 0xD3E1B0, storing the pointer its
	// GetNextTimer reads, named by TGTimerQueue.cpp's assert
	// "pTimer->GetNextTimer() == 0"), and its timer queue clears a timer's
	// link through it when the timer leaves the queue (0xD3D6C6:
	// SetNextTimer( 0 )), as TGTimerManager::ProcessTimers does here.
	void			SetNextTimer( TGTimer *timer ) { nextTimer = timer; }
	void			SetEvent( TGEvent *event );
	void			ReleaseEvent( void );						// invented name

	bool			Update( float time );						// invented name

	static TGTimer *	GetTGTimerPtr( long id );

	// SWON's name: Tesla_pt.exe 0xD37CBD (TGTimer.cpp) writes a true and the timer for
	// every registered timer whose event is saved, then a false, reporting
	// "TGTimer::SerializeCollection: ERROR: pTimer->Serialize returned FALSE.", as this does.
	static bool		SerializeCollection( TGStream *stream );
	// SWON's name: Tesla_pt.exe 0xD37EA6 (TGTimer.cpp) reads them back with the same statements, reporting
	// "TGTimer::UnSerializeCollection: ERROR: TGObject::UnSerializeObject returned NULL."
	static bool		UnSerializeCollection( TGStream *stream );
	static void		ReleaseTimerTable( void );					// invented name
	static void		RemoveAllTimers( void );					// invented name
	static void		DeleteAllTimers( void );					// invented name

protected:
	static bool		AddTGTimerPtr( TGTimer *timer );			// SWON's name (Tesla_pt.exe 0xD37A9B: files the timer in the table by ID)
	static bool		RemoveTimer( TGTimer *timer );				// invented name

	float			nextTime;				// 0x08 when the event is sent next
	float			delay;					// 0x0C between sends
	float			duration;				// 0x10 from timerStart; TIMER_FOREVER for no end
	float			timerStart;				// 0x14
	TGEvent *		event;					// 0x18 a reference held; an ID between UnSerialize and PostFixUp
	TGTimer *		nextTimer;				// 0x1C (SWON's m_pNextTimer: Tesla_pt.exe 0xD374CD, TGTimer.cpp) the next timer due in the manager's list; an ID between UnSerialize and PostFixUp

	friend class TGTimerQueue;
	friend class TGTimerManager;

	// Every live timer, by ID.
	static NiTMap<long, TGTimer *> *	timerTable;
	static bool		keepTimerTable;			// cleared at shutdown: the table is deleted once empty
};

#endif /* !__TGTIMER_H__ */
