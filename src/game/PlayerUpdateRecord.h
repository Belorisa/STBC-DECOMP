/*
===============================================================================

	PlayerUpdateRecord.h

	The values of PhysicsObjectClass's map at 0x68, one per player the
	object's state goes to: PhysicsObjectClass::IsUpdateDue (0x5A22A0)
	creates the player's record on first use and keeps in its first member
	the game time it last let an update through; the two CreateUpdateMessage
	functions (PhysicsObjectClass's, ShipClass's) keep the rest. Nothing
	names the class.

	0x50 bytes, no vtable. Evidence: the constructor (0x6A8C50) builds a
	NiTMap of 0x25 buckets at 0x40 (vtable 0x895660) and clears the
	members from 0x00 to 0x3C except 0x08; the destructor (0x6A8CE0)
	deletes the map's values with operator delete (no destructor runs) and
	then destroys the map. The unit holds only the two and the map's COMDAT
	copies.

===============================================================================
*/

#ifndef __PLAYERUPDATERECORD_H__
#define __PLAYERUPDATERECORD_H__

#include "NiTMap.h"
#include "NiTList.h"

// The values of PlayerUpdateRecord's powerRecords, one per powered
// subsystem: the power percentage ShipClass::CreateUpdateMessage last sent
// for it (1 byte; it creates them with 0xCC and compares the byte). Deleted
// without a destructor. The name is invented.
struct PowerUpdateRecord {
	unsigned char	percentage;			// 0x00 the percentage, scaled to 0-255 (name invented)

					PowerUpdateRecord( void ) : percentage( 0xCC ) {}
};

// What one player was last sent of one object's state, so that the next
// update sends only what changed. The class and member names are invented
// from IsUpdateDue and the two CreateUpdateMessage functions.
class PlayerUpdateRecord {
public:
					PlayerUpdateRecord( void );
					~PlayerUpdateRecord( void );

	float			lastUpdateTime;		// 0x00 game time of the last update let through to the player
	float			lastFullUpdateTime;	// 0x04 game time of the last update that sent every part (PhysicsObjectClass::CreateUpdateMessage)
	int				unknown08;			// 0x08 not set by the constructor
	float			sentSpeed;			// 0x0C the speed last sent (compared by CreateUpdateMessage)
	float			sentPositionX;		// 0x10 the position last sent whole: x
	float			sentPositionY;		// 0x14 y
	float			sentPositionZ;		// 0x18 z
	float			sentOffsetLength;	// 0x1C the packed length of the offset from it last sent
	char			sentOffsetX;		// 0x20 the packed direction of that offset
	char			sentOffsetY;		// 0x21
	char			sentOffsetZ;		// 0x22
	float			positionSentTime;	// 0x24 game time the position was last sent whole
	char			sentForwardX;		// 0x28 the packed forward axis last sent
	char			sentForwardY;		// 0x29
	char			sentForwardZ;		// 0x2A
	char			sentUpX;			// 0x2B the packed up axis last sent
	char			sentUpY;			// 0x2C
	char			sentUpZ;			// 0x2D
	unsigned char	sentCloakOn;		// 0x2E whether the cloak was on, as ShipClass::CreateUpdateMessage last sent it
	NiTListIterator	nextStateSubsystem;	// 0x30 ShipClass::CreateUpdateMessage: the next of the ship's subsystems whose state it sends
	int				nextStateIndex;		// 0x34 that subsystem's index in the ship's list
	NiTListIterator	nextPowerSubsystem;	// 0x38 the next subsystem whose power it sends
	int				nextPowerIndex;		// 0x3C that subsystem's index
	NiTMap<unsigned int, PowerUpdateRecord *>	powerRecords;	// 0x40 owns its values; the key type is unproven
};

#endif /* !__PLAYERUPDATERECORD_H__ */
