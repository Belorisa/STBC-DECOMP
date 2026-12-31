/*
===============================================================================

	NiTList.h

	NetImmerse's doubly linked list of pointers. Each list draws its items
	from blocks it allocates itself and recycles removed items through a
	free list; the destructor frees the blocks without visiting the items.

	Names: NiTList and NiTListIterator are the binary's own (the SWIG type
	strings "NiTList<ShipSubsystem *>" and "NiTListIterator"). AllocNode and
	FreeNode are DamageTool.exe's (?AllocNode@?$NiTList@PAVMetaVolume@@...,
	whose body is retail's 0x4BB410), as are the nested NiTList<T>::Node
	and NiTList<T>::Block (??0Block@?$NiTList@URLEData@@@@QAE@I@Z,
	?AllocNode@...@IAEXAAPAVNode@1@@Z). AnimOnly.exe's asserts agree: the
	block's constructor asserts m_pNodes (NiTList.h line 105), AllocNode
	pBlock and pNode (NiTList.inl). The other member names follow the
	Gamebryo lineage (NiTPointerList and its block allocator), whose list
	behaves the same way.

	Evidence: a list is 0x18 bytes without a vtable: the count, the head,
	the tail, the free list, the blocks and the items per block (a static
	list at 0x9A11E8 is built with 2). An item is the element, the next and
	the previous item. AllocNode (0x486BE0) takes an item from the free list,
	first allocating a block when it is empty: an 8-byte header holding the
	next block and an array of items chained through their next links.
	FreeNode (0x486CA0) clears the element and pushes the item on the free
	list. The destructor (0x7C4C40) deletes the blocks and clears the list.
	ShipClass::AddSubsystem (0x5B3E50) and RepairSubsystem (0x565520,
	0x565B50) inline AddTail, GetHeadPos, GetNext, FindPos and RemovePos;
	0x565B50 also inlines AddHead. AllocNode stays out of line (it holds an EH
	state); its copies are per element type: 0x486BE0 (ShipSubsystem *),
	0x4292B0 (the TGObject lists of the save and load code) and 0x6F1B60
	(the load's fix-up records).

===============================================================================
*/

#ifndef __NITLIST_H__
#define __NITLIST_H__

#include <assert.h>
#include "NiSystem.h"

// a position in a list: the item to return next, or NULL at the end
typedef void *			NiTListIterator;

template <class T> class NiTList {
public:
	// an item of the list: the element and its links
	// FUNCTION: STBC 0x78EE00 ??0Node@?$NiTList@V?$NiPointer@VNiSource@@@@@@QAE@XZ @netimmerse/NiSoundSystem
	// FUNCTION: STBC 0x78EE10 ??0Node@?$NiTList@V?$NiPointer@VNiProvider_Info@@@@@@QAE@XZ @netimmerse/NiSoundSystem
	// FUNCTION: STBC 0x78EC20 ??1Node@?$NiTList@V?$NiPointer@VNiSource@@@@@@QAE@XZ @netimmerse/NiSoundSystem
	// FUNCTION: STBC 0x78EC40 ??1Node@?$NiTList@V?$NiPointer@VNiProvider_Info@@@@@@QAE@XZ @netimmerse/NiSoundSystem
	// FUNCTION: STBC 0x78EB60 ??_ENode@?$NiTList@V?$NiPointer@VNiSource@@@@@@QAEPAXI@Z @netimmerse/NiSoundSystem
	// FUNCTION: STBC 0x78EBC0 ??_ENode@?$NiTList@V?$NiPointer@VNiProvider_Info@@@@@@QAEPAXI@Z @netimmerse/NiSoundSystem
	// FUNCTION: STBC 0x665BB0 ??0Node@?$NiTList@V?$NiPointer@VNiLight@@@@@@QAE@XZ @game/BridgeObjectClass
	// FUNCTION: STBC 0x417DC0 ??0Node@?$NiTList@V?$NiPointer@VNiAVObject@@@@@@QAE@XZ @game/SetClass
	// FUNCTION: STBC 0x665C40 ??0Node@?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QAE@XZ @game/BridgeObjectClass
	// FUNCTION: STBC 0x665BC0 ??1Node@?$NiTList@V?$NiPointer@VNiLight@@@@@@QAE@XZ @game/BridgeObjectClass
	// FUNCTION: STBC 0x417DD0 ??1Node@?$NiTList@V?$NiPointer@VNiAVObject@@@@@@QAE@XZ @game/SetClass
	// FUNCTION: STBC 0x665C50 ??1Node@?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QAE@XZ @game/BridgeObjectClass
	// FUNCTION: STBC 0x665B50 ??_ENode@?$NiTList@V?$NiPointer@VNiLight@@@@@@QAEPAXI@Z @game/BridgeObjectClass
	// FUNCTION: STBC 0x417D60 ??_ENode@?$NiTList@V?$NiPointer@VNiAVObject@@@@@@QAEPAXI@Z @game/SetClass
	// FUNCTION: STBC 0x665BE0 ??_ENode@?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QAEPAXI@Z @game/BridgeObjectClass
	// FUNCTION: STBC 0x4E9710 ??0Node@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAE@XZ @game/PulsingLight
	// FUNCTION: STBC 0x4E91D0 ??1Node@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAE@XZ @game/PulsingLight
	// FUNCTION: STBC 0x4E9170 ??_ENode@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAEPAXI@Z @game/PulsingLight
	class Node {
	public:
		T					element;
		Node *				next;
		Node *				prev;
	};

	/*
	================
	NiTList::Block

	A block of nodes; the nodes are free until AllocNode hands them out.
	The constructor's statements are the debug copy's (AnimOnly.exe 0x410A10:
	the next block cleared, the nodes allocated and asserted, each node
	linked to &nodes[i + 1], the last one's next cleared), so the base/index
	order its expansions take in some callers is theirs, not this text's.
	================
	*/
	// FUNCTION: STBC 0x417CE0 ??_GBlock@?$NiTList@PAVObjectClass@@@@QAEPAXI@Z @game/SetClass
	// FUNCTION: STBC 0x596370 ??_GBlock@?$NiTList@PAVDamageVoxelGrid@@@@QAEPAXI@Z @game/DamageableObject
	// FUNCTION: STBC 0x42E690 ??_GBlock@?$NiTList@PAVCameraMode@@@@QAEPAXI@Z @game/CameraObjectClass
	// FUNCTION: STBC 0x478630 ??_GBlock@?$NiTList@J@@QAEPAXI@Z @game/BuilderAI
	// FUNCTION: STBC 0x4817F0 ??_GBlock@?$NiTList@PAUAvoidanceCandidate@@@@QAEPAXI@Z @game/OptimizedAvoidObstacles
	// FUNCTION: STBC 0x47AC80 ??_GBlock@?$NiTList@PAU_object@@@@QAEPAXI@Z @game/ConditionalAI
	// FUNCTION: STBC 0x4BB9C0 ??_GBlock@?$NiTList@PAVTriShapeInfo@MetaSurfacePolygonizer@@@@QAEPAXI@Z @game/VisibleDamageBuilder
	// FUNCTION: STBC 0x502250 ??_GBlock@?$NiTList@PAVShipClass@@@@QAEPAXI@Z @game/MapWindow
	// FUNCTION: STBC 0x665B10 ??_GBlock@?$NiTList@V?$NiPointer@VNiLight@@@@@@QAEPAXI@Z @game/BridgeObjectClass
	// FUNCTION: STBC 0x55BDC0 ??_GBlock@?$NiTList@PAUBoundKey@@@@QAEPAXI@Z @game/KeyboardBinding
	// FUNCTION: STBC 0x486CF0 ??_GBlock@?$NiTList@H@@QAEPAXI@Z @game/OptimizedFireScript
	// FUNCTION: STBC 0x486790 ??_GBlock@?$NiTList@PAVWeaponSystem@@@@QAEPAXI@Z @game/OptimizedFireScript
	// FUNCTION: STBC 0x486D20 ??_GBlock@?$NiTList@PAVShipSubsystem@@@@QAEPAXI@Z @game/OptimizedFireScript
	// FUNCTION: STBC 0x7311C0 ??_GBlock@?$NiTList@PAVTGUIObject@@@@QAEPAXI@Z @game/TGUIObject
	// FUNCTION: STBC 0x4C45F0 ??_GBlock@?$NiTList@_J@@QAEPAXI@Z @game/DamagePolygonizer
	class Block {
	public:
		// allocates the nodes and chains them through their next links
		// FUNCTION: STBC 0x7C9530 ??0Block@?$NiTList@PBVNi3DDeviceDesc@@@@QAE@I@Z @netimmerse/renderer/DDDevice
		// FUNCTION: STBC 0x417D10 ??0Block@?$NiTList@PAU_object@@@@QAE@I@Z @game/SetClass
		// FUNCTION: STBC 0x434A00 ??0Block@?$NiTList@J@@QAE@I@Z @game/LightObjectClass
		// FUNCTION: STBC 0x41bb20 ??0Block@?$NiTList@PAVShipClass@@@@QAE@I@Z @game/AsteroidField
		// FUNCTION: STBC 0x46F010 ??0Block@?$NiTList@PAVNiTriShape@@@@QAE@I@Z @game/ModelMerge
		// FUNCTION: STBC 0x735BA0 ??0Block@?$NiTList@PAVTGFontGroup@@@@QAE@I@Z @game/TGFontManager
		// FUNCTION: STBC 0x478660 ??0Block@?$NiTList@PAD@@QAE@I@Z @game/BuilderAI
		// FUNCTION: STBC 0x5B3BD0 ??0Block@?$NiTList@PAVTractorBeamProjector@@@@QAE@I@Z @game/ShipClass
		// FUNCTION: STBC 0x566AD0 ??0Block@?$NiTList@PAVShipSubsystem@@@@QAE@I@Z @game/RepairSubsystem
		// FUNCTION: STBC 0x586BB0 ??0Block@?$NiTList@PAVObjectClass@@@@QAE@I@Z @game/WeaponSystem
		// FUNCTION: STBC 0x586C00 ??0Block@?$NiTList@PAUWeaponSystemTarget@@@@QAE@I@Z @game/WeaponSystem
		// FUNCTION: STBC 0x59C6B0 ??0Block@?$NiTList@PAUDistanceSphere@@@@QAE@I@Z @game/Nebula
		// FUNCTION: STBC 0x586C50 ??0Block@?$NiTList@PAVWeapon@@@@QAE@I@Z @game/WeaponSystem
		// FUNCTION: STBC 0x564E90 ??0Block@?$NiTList@PAVPoweredSubsystem@@@@QAE@I@Z @game/PowerSubsystem
		// FUNCTION: STBC 0x6B8C60 ??0Block@?$NiTList@PAVTGMessage@@@@QAE@I@Z @game/TGMessage
		// FUNCTION: STBC 0x712100 ??0Block@?$NiTList@PAX@@QAE@I@Z @game/TGSoundManager
		// FUNCTION: STBC 0x729030 ??0Block@?$NiTList@PAVTGUIObject@@@@QAE@I@Z @game/TGRootPane
		// FUNCTION: STBC 0x6E7C50 ??0Block@?$NiTList@H@@QAE@I@Z @game/TGInputManager
		// FUNCTION: STBC 0x6E7CA0 ??0Block@?$NiTList@PAVTGUnicodeKeyList@@@@QAE@I@Z @game/TGInputManager
		// FUNCTION: STBC 0x66F7C0 ??0Block@?$NiTList@H@@QAE@I@Z @game/CharacterClass
		// FUNCTION: STBC 0x71A030 ??0Block@?$NiTList@M@@QAE@I@Z @game/TGProfilingInfo
		// FUNCTION: STBC 0x71A080 ??0Block@?$NiTList@K@@QAE@I@Z @game/TGProfilingInfo
		// FUNCTION: STBC 0x55C300 ??0Block@?$NiTList@PAUBoundKey@@@@QAE@I@Z @game/KeyboardBinding
		// FUNCTION: STBC 0x486D50 ??0Block@?$NiTList@PAVWeaponSystem@@@@QAE@I@Z @game/OptimizedFireScript
		// FUNCTION: STBC 0x486DA0 ??0Block@?$NiTList@PAUFireTorpRating@@@@QAE@I@Z @game/OptimizedFireScript
		// FUNCTION: STBC 0x6B03F0 ??0Block@?$NiTList@PAVTGAction@@@@QAE@I@Z @game/TGMovieManager
		// FUNCTION: STBC 0x458710 ??0Block@?$NiTList@URLEData@@@@QAE@I@Z @game/TGOverlayController
		// (0x458710: RLEData's constructor makes the new item block NULL-tested, nodes = p ? p : 0)
		// FUNCTION: STBC 0x70D580 ??0Block@?$NiTList@PAUTGFadePoint@@@@QAE@I@Z @game/TGSound
		// (0x70D580: our TGSound::TGSound( TGSound * ) still inlines it, so game/TGSound emits no copy yet)
		Block( unsigned int size ) {
			next = 0;
			nodes = new Node[size];
			assert( nodes );
			for ( unsigned int i = 0; i < size - 1; i++ ) {
				nodes[i].next = &nodes[i + 1];
			}
			nodes[size - 1].next = 0;
		}
		~Block() { delete [] nodes; }

		Block *			next;		// the next block of the same list
		Node *				nodes;		// heap block of size nodes
	};

						NiTList( unsigned int blockSize_ );
						~NiTList();

	unsigned int		GetSize() const { return count; }
	bool				IsEmpty() const { return count == 0; }

	void				AddHead( T element );
	void				AddTail( T element );
	T					RemoveHead();
	T					RemoveTail();
	T					RemovePos( NiTListIterator &pos );
	T					Remove( T element );
	// frees every item at once (Gamebryo lineage name)
	void				RemoveAll();

	// walking the list
	NiTListIterator		GetHeadPos() const { return head; }
	NiTListIterator		GetTailPos() const { return tail; }
	NiTListIterator		GetNextPos( NiTListIterator pos ) const { return pos ? ( (Node *)pos )->next : 0; }
	NiTListIterator		GetPrevPos( NiTListIterator pos ) const { return pos ? ( (Node *)pos )->prev : 0; }
	T					GetHead() const;	// the list must not be empty
	T					GetTail() const { return tail->element; }	// the list must not be empty
	// the element at pos; an empty element at the end. Unlike Gamebryo
	// 1.1.2's Get (an assert only), BC's tests pos like GetNextPos: retail
	// reads the element and the next position under one test and zeroes both
	// on NULL, element first, even inside a while ( pos ) walk
	// (FocusManager::Tab 0x44D650, ShipSubsystems' slot 3 0x5B7160,
	// TriShapeInfo 0x4B3D70). T() rather than 0: the list also holds
	// structs (TGImageOverlay::Build's runs).
	T					Get( NiTListIterator pos ) const { return pos ? ( (Node *)pos )->element : T(); }
	T					GetNext( NiTListIterator &pos ) const;
	T					GetPrev( NiTListIterator &pos ) const;
	NiTListIterator		FindPos( T element, NiTListIterator start = 0 ) const;

	NiTListIterator		InsertBefore( NiTListIterator pos, T element );
	NiTListIterator		InsertAfter( NiTListIterator pos, T element );

protected:
	void				AllocNode( Node *&item );
	void				FreeNode( Node *item );

	unsigned int		count;		// items in the list
	Node *	head;
	Node *	tail;
	Node *	freeList;	// unused items, chained through their next links
	Block *	blocks;		// every block allocated, newest first
	unsigned int		blockSize;	// items per block
};

/*
================
NiTList::NiTList
================
*/
// FUNCTION: STBC 0x462920 ??0?$NiTList@PBVDisplayMode@Ni3DDeviceDesc@@@@QAE@I@Z @game/GraphicsModeInfo
// FUNCTION: STBC 0x7C7330 ??0?$NiTList@PAVNiDDImageSurface@@@@QAE@I@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x477C90 ??0?$NiTList@PAD@@QAE@I@Z @game/BuilderAI
// FUNCTION: STBC 0x711D10 ??0?$NiTList@PAX@@QAE@I@Z @game/TGSoundManager
// FUNCTION: STBC 0x665010 ??0?$NiTList@PAVTGNamedModelPropertyList@@@@QAE@I@Z @game/BridgeObjectClass
// FUNCTION: STBC 0x66F4B0 ??0?$NiTList@PAUQueuedSound@@@@QAE@I@Z @game/CharacterClass
// FUNCTION: STBC 0x4C41F0 ??0?$NiTList@PAVDamageVoxelGrid@@@@QAE@I@Z @game/DamagePolygonizer
template <class T> inline NiTList<T>::NiTList( unsigned int blockSize_ ) {
	count = 0;
	head = 0;
	tail = 0;
	freeList = 0;
	blocks = 0;
	// a block holds at least two items (the out-of-line constructor
	// 0x7C7330 clamps its argument)
	blockSize = ( blockSize_ > 2 ) ? blockSize_ : 2;
}

/*
================
NiTList::~NiTList
================
*/
// FUNCTION: STBC 0x59C380 ??1?$NiTList@PAUDistanceSphere@@@@QAE@XZ @game/Nebula
// FUNCTION: STBC 0x6FB8B0 ??1?$NiTList@PAUPyGetStateFunction@@@@QAE@XZ @game/PyEmbed
// FUNCTION: STBC 0x6FB8F0 ??1?$NiTList@PAUPySetStateFunction@@@@QAE@XZ @game/PyEmbed
// FUNCTION: STBC 0x409BE0 ??1?$NiTList@PAUPrecreatedShip@@@@QAE@XZ @game/Mission
// FUNCTION: STBC 0x428780 ??1?$NiTList@PAVCameraLagTracker@@@@QAE@XZ @game/CameraMode
// FUNCTION: STBC 0x428640 ??1?$NiTList@PAVTGObject@@@@QAE@XZ @game/CameraMode
// FUNCTION: STBC 0x7D1DB0 ??1?$NiTList@PAVNiLight@@@@QAE@XZ @netimmerse/renderer/D3DLightState
// FUNCTION: STBC 0x46EDE0 ??1?$NiTList@PAVNiTriShape@@@@QAE@XZ @game/ModelMerge
// FUNCTION: STBC 0x46EE20 ??1?$NiTList@PAV?$NiTList@PAVNiTriShape@@@@@@QAE@XZ @game/ModelMerge
// FUNCTION: STBC 0x46D6A0 ??1?$NiTList@PAUDistanceRange@@@@QAE@XZ @game/DistanceModifier
// FUNCTION: STBC 0x545370 ??1?$NiTList@PAURadarBracket@@@@QAE@XZ @game/RadarScope
// FUNCTION: STBC 0x541E80 ??1?$NiTList@PAVDamageIcon@@@@QAE@XZ @game/DamageDisplay
// FUNCTION: STBC 0x4EFC40 ??1?$NiTList@PAX@@QAE@XZ @game/SpecularPass
// FUNCTION: STBC 0x66F380 ??1?$NiTList@PAUCharacterAnimation@@@@QAE@XZ @game/CharacterClass
// FUNCTION: STBC 0x7C7360 ??1?$NiTList@PAVNiDDImageSurface@@@@QAE@XZ @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x42DC40 ??1?$NiTList@PAVCameraMode@@@@QAE@XZ @game/CameraObjectClass
// FUNCTION: STBC 0x7C4AD0 ??1?$NiTList@PBVNi3DDeviceDesc@@@@QAE@XZ @netimmerse/renderer/NiDirect3D
// FUNCTION: STBC 0x462BA0 ??_G?$NiTList@PBVDisplayMode@Ni3DDeviceDesc@@@@QAEPAXI@Z @game/GraphicsModeInfo
// FUNCTION: STBC 0x70A760 ??1?$NiTList@PAUTGProviderReserve@@@@QAE@XZ @game/TGSoundModule
// FUNCTION: STBC 0x70A7A0 ??1?$NiTList@PAVTGSound@@@@QAE@XZ @game/TGSoundModule
// FUNCTION: STBC 0x477CC0 ??1?$NiTList@PAD@@QAE@XZ @game/BuilderAI
// FUNCTION: STBC 0x434410 ??1?$NiTList@J@@QAE@XZ @game/LightObjectClass
// FUNCTION: STBC 0x471BB0 ??1?$NiTList@PAVArtificialIntelligence@@@@QAE@XZ @game/ArtificialIntelligence
// FUNCTION: STBC 0x48AF30 ??1?$NiTList@PAJ@@QAE@XZ @game/OptimizedSelectTarget
// FUNCTION: STBC 0x487C80 ??1?$NiTList@PAUPowerShare@@@@QAE@XZ @game/OptimizedManagePower
// FUNCTION: STBC 0x417530 ??1?$NiTList@PAVObjectClass@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x4177F0 ??1?$NiTList@PAVShipClass@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x4178B0 ??1?$NiTList@PAU_object@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x4813C0 ??1?$NiTList@PAUAvoidedObstacle@@@@QAE@XZ @game/OptimizedAvoidObstacles
// FUNCTION: STBC 0x481480 ??1?$NiTList@PAUAvoidanceCandidate@@@@QAE@XZ @game/OptimizedAvoidObstacles
// FUNCTION: STBC 0x54F660 ??1?$NiTList@PAVPoweredSubsystem@@@@QAE@XZ @game/EngPowerCtrl
// FUNCTION: STBC 0x6B8B90 ??1?$NiTList@PAVTGMessage@@@@QAE@XZ @game/TGMessage
// FUNCTION: STBC 0x70AB10 ??1?$NiTList@PAUTGMusicFade@@@@QAE@XZ @game/TGSoundModule
// FUNCTION: STBC 0x70CF70 ??1?$NiTList@PAUTGFadePoint@@@@QAE@XZ @game/TGSound
// FUNCTION: STBC 0x728E50 ??1?$NiTList@PAVTGUIObject@@@@QAE@XZ @game/TGRootPane
// FUNCTION: STBC 0x4C4220 ??1?$NiTList@PAVDamageVoxelGrid@@@@QAE@XZ @game/DamagePolygonizer
// FUNCTION: STBC 0x4C4190 ??1?$NiTList@UDamageCell@@@@QAE@XZ @game/DamagePolygonizer
// FUNCTION: STBC 0x4BB000 ??1?$NiTList@PAVMetaVolume@@@@QAE@XZ @game/VisibleDamageBuilder
// FUNCTION: STBC 0x4BB040 ??1?$NiTList@PAVTriShapeInfo@MetaSurfacePolygonizer@@@@QAE@XZ @game/VisibleDamageBuilder
// FUNCTION: STBC 0x4C4300 ??1?$NiTList@PAVClipedPoly@VoxelBsp@@@@QAE@XZ @game/DamagePolygonizer
// FUNCTION: STBC 0x4C4340 ??1?$NiTList@_J@@QAE@XZ @game/DamagePolygonizer
// FUNCTION: STBC 0x5B39E0 ??1?$NiTList@PAVTractorBeamProjector@@@@QAE@XZ @game/ShipClass
// FUNCTION: STBC 0x4E37D0 ??1?$NiTList@PAULensFlareImage@@@@QAE@XZ @game/LensFlare
// FUNCTION: STBC 0x665040 ??1?$NiTList@V?$NiPointer@VNiLight@@@@@@QAE@XZ @game/BridgeObjectClass
// FUNCTION: STBC 0x417570 ??1?$NiTList@V?$NiPointer@VNiAVObject@@@@@@QAE@XZ @game/SetClass
// FUNCTION: STBC 0x6652A0 ??1?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QAE@XZ @game/BridgeObjectClass
// FUNCTION: STBC 0x446C60 ??1?$NiTList@PAVMainWindow@@@@QAE@XZ @game/UtopiaModule
// FUNCTION: STBC 0x446C20 ??1?$NiTList@PAUQueuedSound@@@@QAE@XZ @game/UtopiaModule
// FUNCTION: STBC 0x4752C0 ??1?$NiTList@PAUAILogScope@@@@QAE@XZ @game/AILog
// FUNCTION: STBC 0x475320 ??1?$NiTList@PAUAILogTiming@@@@QAE@XZ @game/AILog
// FUNCTION: STBC 0x4584E0 ??1?$NiTList@URLEData@@@@QAE@XZ @game/TGOverlayController
// FUNCTION: STBC 0x6E7620 ??1?$NiTList@PAVTGUnicodeKeyList@@@@QAE@XZ @game/TGInputManager
// FUNCTION: STBC 0x5020A0 ??1?$NiTList@PAUMapStalk@@@@QAE@XZ @game/MapWindow
// FUNCTION: STBC 0x7359F0 ??1?$NiTList@PAVTGFontRegistration@@@@QAE@XZ @game/TGFontManager
// FUNCTION: STBC 0x735A30 ??1?$NiTList@PAVTGFontGroup@@@@QAE@XZ @game/TGFontManager
// FUNCTION: STBC 0x735A70 ??1?$NiTList@PAVTGFontFamily@@@@QAE@XZ @game/TGFontManager
// FUNCTION: STBC 0x72AD90 ??1?$NiTList@PAVTGIconGroup@@@@QAE@XZ @game/TGIconManager
// FUNCTION: STBC 0x72ADD0 ??1?$NiTList@PAVTGIconPoly@@@@QAE@XZ @game/TGIconManager
// FUNCTION: STBC 0x4E8CC0 ??1?$NiTList@V?$NiPointer@VNiNode@@@@@@QAE@XZ @game/PulsingLight
// FUNCTION: STBC 0x54CCA0 ??1?$NiTList@PAUWeaponChargeChecks@@@@QAE@XZ @game/WeaponsDisplay
// FUNCTION: STBC 0x55BB00 ??1?$NiTList@PAUBoundKey@@@@QAE@XZ @game/KeyboardBinding
// FUNCTION: STBC 0x569B30 ??1?$NiTList@PAUSensorIdentification@@@@QAE@XZ @game/SensorSubsystem
// FUNCTION: STBC 0x586840 ??1?$NiTList@PAUWeaponSystemTarget@@@@QAE@XZ @game/WeaponSystem
// FUNCTION: STBC 0x5868C0 ??1?$NiTList@PAVFiringChain@@@@QAE@XZ @game/WeaponSystem
// FUNCTION: STBC 0x586980 ??1?$NiTList@PAVWeapon@@@@QAE@XZ @game/WeaponSystem
// FUNCTION: STBC 0x4863A0 ??1?$NiTList@H@@QAE@XZ @game/OptimizedFireScript
// FUNCTION: STBC 0x486430 ??1?$NiTList@PAUFireTargetSubsystem@@@@QAE@XZ @game/OptimizedFireScript
// FUNCTION: STBC 0x486470 ??1?$NiTList@PAVWeaponSystem@@@@QAE@XZ @game/OptimizedFireScript
// 0x4866D0 is reached by the point lists (CheckGoodShot's directions, DamageableObject::ApplyCollision's points),
// 0x486710 by the subsystem lists (ShipSubsystems, RepairSubsystem, ShipClass) and 0x486750 by ChooseTorpType's
// ratings.
// FUNCTION: STBC 0x4866D0 ??1?$NiTList@PAVNiPoint3@@@@QAE@XZ @game/OptimizedFireScript
// FUNCTION: STBC 0x486710 ??1?$NiTList@PAVShipSubsystem@@@@QAE@XZ @game/OptimizedFireScript
// FUNCTION: STBC 0x486750 ??1?$NiTList@PAUFireTorpRating@@@@QAE@XZ @game/OptimizedFireScript
// FUNCTION: STBC 0x6B0380 ??1?$NiTList@PAVTGAction@@@@QAE@XZ @game/TGMovieManager
// FUNCTION: STBC 0x6C4520 ??1?$NiTList@PAVTGModelContainer@@@@QAE@XZ @game/TGModelManager
template <class T> inline NiTList<T>::~NiTList() {
	RemoveAll();
}

/*
================
NiTList::RemoveAll

Frees the blocks, and with them every item, without visiting the items.

Evidence: WeaponSystem::DeleteFiringChains (0x585200) ends with this
body inline, outside a destructor.
================
*/
// FUNCTION: STBC 0x731150 ?RemoveAll@?$NiTList@PAVTGUIObject@@@@QAEXXZ @game/TGUIObject
// FUNCTION: STBC 0x473600 ?RemoveAll@?$NiTList@PAVArtificialIntelligence@@@@QAEXXZ @game/AIManager
// FUNCTION: STBC 0x478480 ?RemoveAll@?$NiTList@PAD@@QAEXXZ @game/BuilderAI
// FUNCTION: STBC 0x7C4C40 ?RemoveAll@?$NiTList@PBVNi3DDeviceDesc@@@@QAEXXZ @netimmerse/renderer/NiDirect3D
// FUNCTION: STBC 0x46D7E0 ?RemoveAll@?$NiTList@PAUDistanceRange@@@@QAEXXZ @game/DistanceModifier
// FUNCTION: STBC 0x4F0240 ?RemoveAll@?$NiTList@PAX@@QAEXXZ @game/SpecularPass
// FUNCTION: STBC 0x5B3B60 ?RemoveAll@?$NiTList@PAVPoweredSubsystem@@@@QAEXXZ @game/ShipClass
// FUNCTION: STBC 0x47AB30 ?RemoveAll@?$NiTList@PAU_object@@@@QAEXXZ @game/ConditionalAI
// FUNCTION: STBC 0x66F6F0 ?RemoveAll@?$NiTList@PAUCharacterAnimation@@@@QAEXXZ @game/CharacterClass
// FUNCTION: STBC 0x66F670 ?RemoveAll@?$NiTList@J@@QAEXXZ @game/CharacterClass
// FUNCTION: STBC 0x66F6B0 ?RemoveAll@?$NiTList@H@@QAEXXZ @game/CharacterClass
// FUNCTION: STBC 0x486840 ?RemoveAll@?$NiTList@H@@QAEXXZ @game/OptimizedFireScript
// FUNCTION: STBC 0x5021E0 ?RemoveAll@?$NiTList@PAVShipClass@@@@QAEXXZ @game/MapWindow
// FUNCTION: STBC 0x5020E0 ?RemoveAll@?$NiTList@PAUMapStalk@@@@QAEXXZ @game/MapWindow
// FUNCTION: STBC 0x665940 ?RemoveAll@?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QAEXXZ @game/BridgeObjectClass
// FUNCTION: STBC 0x596430 ?RemoveAll@?$NiTList@PAVNiPoint3@@@@QAEXXZ @game/DamageableObject
// FUNCTION: STBC 0x48B3B0 ?RemoveAll@?$NiTList@PAVObjectClass@@@@QAEXXZ @game/OptimizedSelectTarget
// FUNCTION: STBC 0x55BB40 ?RemoveAll@?$NiTList@PAUBoundKey@@@@QAEXXZ @game/KeyboardBinding
// FUNCTION: STBC 0x55BBC0 ?RemoveAll@?$NiTList@PAUKeyBind@@@@QAEXXZ @game/KeyboardBinding
// FUNCTION: STBC 0x486BA0 ?RemoveAll@?$NiTList@PAVShipSubsystem@@@@QAEXXZ @game/OptimizedFireScript
// FUNCTION: STBC 0x554FD0 ?RemoveAll@?$NiTList@PBVDisplayMode@Ni3DDeviceDesc@@@@QAEXXZ @game/GraphicsMenu
// FUNCTION: STBC 0x4C4A90 ?RemoveAll@?$NiTList@PAVClipedPoly@VoxelBsp@@@@QAEXXZ @game/DamagePolygonizer
// FUNCTION: STBC 0x4C4380 ?RemoveAll@?$NiTList@_J@@QAEXXZ @game/DamagePolygonizer
// FUNCTION: STBC 0x4C4260 ?RemoveAll@?$NiTList@PAVDamageVoxelGrid@@@@QAEXXZ @game/DamagePolygonizer
// FUNCTION: STBC 0x4C4780 ?RemoveAll@?$NiTList@UDamageCell@@@@QAEXXZ @game/DamagePolygonizer
// FUNCTION: STBC 0x4C4620 ?RemoveAll@?$NiTList@PAVMetaVolume@@@@QAEXXZ @game/DamagePolygonizer
// FUNCTION: STBC 0x42E410 ?RemoveAll@?$NiTList@PAVCameraMode@@@@QAEXXZ @game/CameraObjectClass
template <class T> inline void NiTList<T>::RemoveAll() {
	Block *block = blocks;
	while ( block ) {
		Block *save = block;
		block = block->next;
		delete save;
	}
	count = 0;
	head = 0;
	tail = 0;
	freeList = 0;
	blocks = 0;
}

/*
================
NiTList::AllocNode

Takes an item from the free list, allocating a block first when the free
list is empty.
================
*/
// FUNCTION: STBC 0x59C5C0 ?AllocNode@?$NiTList@PAUDistanceSphere@@@@IAEXAAPAVNode@1@@Z @game/Nebula
// FUNCTION: STBC 0x4293B0 ?AllocNode@?$NiTList@PAUCameraLagSample@@@@IAEXAAPAVNode@1@@Z @game/CameraMode
// FUNCTION: STBC 0x672F40 ?AllocNode@?$NiTList@PAUQueuedSound@@@@IAEXAAPAVNode@1@@Z @game/CharacterSpeakingQueue
// FUNCTION: STBC 0x6D07A0 ?AllocNode@?$NiTList@PAUTGLocalizationEntry@@@@IAEXAAPAVNode@1@@Z @game/TGLocalizationManager
// FUNCTION: STBC 0x707F10 ?AllocNode@?$NiTList@PAUTGPhonemeEntry@@@@IAEXAAPAVNode@1@@Z @game/TGPhoneme
// FUNCTION: STBC 0x70D430 ?AllocNode@?$NiTList@PAUTGFadePoint@@@@IAEXAAPAVNode@1@@Z @game/TGSound
// FUNCTION: STBC 0x4292B0 ?AllocNode@?$NiTList@PAVTGObject@@@@IAEXAAPAVNode@1@@Z @game/CameraMode
// FUNCTION: STBC 0x6EBCA0 ?AllocNode@?$NiTList@PAVTGNamedModelPropertyList@@@@IAEXAAPAVNode@1@@Z @game/TGModelPropertySet
// FUNCTION: STBC 0x6C4640 ?AllocNode@?$NiTList@PAVTGModelContainer@@@@IAEXAAPAVNode@1@@Z @game/TGModelManager
// FUNCTION: STBC 0x735AB0 ?AllocNode@?$NiTList@PAVTGFontGroup@@@@IAEXAAPAVNode@1@@Z @game/TGFontManager
// FUNCTION: STBC 0x6EA5B0 ?AllocNode@?$NiTList@PAUTGModelPropertyFilterRecord@@@@IAEXAAPAVNode@1@@Z @game/TGModelPropertyManager
// FUNCTION: STBC 0x6EA670 ?AllocNode@?$NiTList@P6A_NPAVTGModelProperty@@@Z@@IAEXAAPAVNode@1@@Z @game/TGModelPropertyManager
// FUNCTION: STBC 0x6EA750 ?AllocNode@?$NiTList@PAVTGModelProperty@@@@IAEXAAPAVNode@1@@Z @game/TGModelPropertyManager
// FUNCTION: STBC 0x4BB410 ?AllocNode@?$NiTList@PAVMetaVolume@@@@IAEXAAPAVNode@1@@Z @game/VisibleDamageBuilder
// FUNCTION: STBC 0x4BB870 ?AllocNode@?$NiTList@PAVTriShapeInfo@MetaSurfacePolygonizer@@@@IAEXAAPAVNode@1@@Z @game/VisibleDamageBuilder
// FUNCTION: STBC 0x417BF0 ?AllocNode@?$NiTList@PAVShipClass@@@@IAEXAAPAVNode@1@@Z @game/SetClass
// FUNCTION: STBC 0x54CCE0 ?AllocNode@?$NiTList@PAUWeaponChargeChecks@@@@IAEXAAPAVNode@1@@Z @game/WeaponsDisplay
// FUNCTION: STBC 0x6DFFB0 ?AllocNode@?$NiTList@PAUPyStreamCallback@@@@IAEXAAPAVNode@1@@Z @game/TGPythonInstanceWrapper
// FUNCTION: STBC 0x46EE60 ?AllocNode@?$NiTList@PAVNiTriShape@@@@IAEXAAPAVNode@1@@Z @game/ModelMerge
// FUNCTION: STBC 0x46EF20 ?AllocNode@?$NiTList@PAV?$NiTList@PAVNiTriShape@@@@@@IAEXAAPAVNode@1@@Z @game/ModelMerge
// FUNCTION: STBC 0x46D820 ?AllocNode@?$NiTList@PAUDistanceRange@@@@IAEXAAPAVNode@1@@Z @game/DistanceModifier
// FUNCTION: STBC 0x5454B0 ?AllocNode@?$NiTList@PAURadarBracket@@@@IAEXAAPAVNode@1@@Z @game/RadarScope
// FUNCTION: STBC 0x4F0280 ?AllocNode@?$NiTList@PAX@@IAEXAAPAVNode@1@@Z @game/SpecularPass
// FUNCTION: STBC 0x4AC660 ?AllocNode@?$NiTList@PAVClipedPoly@VoxelBsp@@@@IAEXAAPAVNode@1@@Z @game/NiBinaryVoxelData
// FUNCTION: STBC 0x417B30 ?AllocNode@?$NiTList@PAVObjectClass@@@@IAEXAAPAVNode@1@@Z @game/SetClass
// FUNCTION: STBC 0x7C9440 ?AllocNode@?$NiTList@PAVDDDeviceObject@@@@IAEXAAPAVNode@1@@Z @netimmerse/renderer/DDDevice
// FUNCTION: STBC 0x7C79C0 ?AllocNode@?$NiTList@PAVNiDDImage@@@@IAEXAAPAVNode@1@@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x7C7690 ?AllocNode@?$NiTList@PAVNiDDImageSurface@@@@IAEXAAPAVNode@1@@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x7D79B0 ?AllocNode@?$NiTList@PAU_DPSetupTexture@D3DTextureManager@@@@IAEXAAPAVNode@1@@Z @netimmerse/renderer/D3DTextureManager
// FUNCTION: STBC 0x462C40 ?AllocNode@?$NiTList@PBVDisplayMode@Ni3DDeviceDesc@@@@IAEXAAPAVNode@1@@Z @game/GraphicsModeInfo
// FUNCTION: STBC 0x7E1E80 ?AllocNode@?$NiTList@PAVNiRender@@@@IAEXAAPAVNode@1@@Z @netimmerse/renderer/NiImage
// FUNCTION: STBC 0x54F720 ?AllocNode@?$NiTList@PAVPoweredSubsystem@@@@IAEXAAPAVNode@1@@Z @game/EngPowerCtrl
// FUNCTION: STBC 0x5420C0 ?AllocNode@?$NiTList@PAVDamageIcon@@@@IAEXAAPAVNode@1@@Z @game/DamageDisplay
// FUNCTION: STBC 0x728EA0 ?AllocNode@?$NiTList@PAVTGUIObject@@@@IAEXAAPAVNode@1@@Z @game/TGRootPane
// FUNCTION: STBC 0x502120 ?AllocNode@?$NiTList@PAUMapStalk@@@@IAEXAAPAVNode@1@@Z @game/MapWindow
// FUNCTION: STBC 0x72AFF0 ?AllocNode@?$NiTList@PAVTGIconGroup@@@@IAEXAAPAVNode@1@@Z @game/TGIconManager
// FUNCTION: STBC 0x70EB40 ?AllocNode@?$NiTList@PAVTGSound@@@@IAEXAAPAVNode@1@@Z @game/TGSoundRegion
// FUNCTION: STBC 0x711FB0 ?AllocNode@?$NiTList@PAUTGProviderReserve@@@@IAEXAAPAVNode@1@@Z @game/TGSoundManager
// FUNCTION: STBC 0x4784C0 ?AllocNode@?$NiTList@PAD@@IAEXAAPAVNode@1@@Z @game/BuilderAI
// FUNCTION: STBC 0x47AB90 ?AllocNode@?$NiTList@PAVArtificialIntelligence@@@@IAEXAAPAVNode@1@@Z @game/ConditionalAI
// FUNCTION: STBC 0x523960 ?AllocNode@?$NiTList@PAVSTFillGauge@@@@IAEXAAPAVNode@1@@Z @game/STFillGauge
// FUNCTION: STBC 0x42E450 ?AllocNode@?$NiTList@PAVCameraMode@@@@IAEXAAPAVNode@1@@Z @game/CameraObjectClass
// FUNCTION: STBC 0x6FBA70 ?AllocNode@?$NiTList@PAUPyMethodDef@@@@IAEXAAPAVNode@1@@Z @game/PyEmbed
// FUNCTION: STBC 0x447250 ?AllocNode@?$NiTList@PAVMainWindow@@@@IAEXAAPAVNode@1@@Z @game/UtopiaModule
// FUNCTION: STBC 0x446F40 ?AllocNode@?$NiTList@PAUPyGetStateFunction@@@@IAEXAAPAVNode@1@@Z @game/UtopiaModule
// FUNCTION: STBC 0x447000 ?AllocNode@?$NiTList@PAUPySetStateFunction@@@@IAEXAAPAVNode@1@@Z @game/UtopiaModule
// FUNCTION: STBC 0x7153D0 ?AllocNode@?$NiTList@PAUTGMusicFade@@@@IAEXAAPAVNode@1@@Z @game/TGMusic
// FUNCTION: STBC 0x434810 ?AllocNode@?$NiTList@J@@IAEXAAPAVNode@1@@Z @game/LightObjectClass
// FUNCTION: STBC 0x569DB0 ?AllocNode@?$NiTList@PAUSensorIdentification@@@@IAEXAAPAVNode@1@@Z @game/SensorSubsystem
// FUNCTION: STBC 0x486880 ?AllocNode@?$NiTList@H@@IAEXAAPAVNode@1@@Z @game/OptimizedFireScript
// FUNCTION: STBC 0x719E80 ?AllocNode@?$NiTList@M@@IAEXAAPAVNode@1@@Z @game/TGProfilingInfo
// FUNCTION: STBC 0x719F40 ?AllocNode@?$NiTList@K@@IAEXAAPAVNode@1@@Z @game/TGProfilingInfo
// FUNCTION: STBC 0x6F1B60 ?AllocNode@?$NiTList@PAUTGFixUpCallback@@@@IAEXAAPAVNode@1@@Z @game/TGObject
// FUNCTION: STBC 0x486BE0 ?AllocNode@?$NiTList@PAVShipSubsystem@@@@IAEXAAPAVNode@1@@Z @game/OptimizedFireScript
// FUNCTION: STBC 0x487F00 ?AllocNode@?$NiTList@PAUPowerShare@@@@IAEXAAPAVNode@1@@Z @game/OptimizedManagePower
// FUNCTION: STBC 0x48B2F0 ?AllocNode@?$NiTList@PAJ@@IAEXAAPAVNode@1@@Z @game/OptimizedSelectTarget
// FUNCTION: STBC 0x58AA40 ?AllocNode@?$NiTList@PAVCollisionRecord@@@@IAEXAAPAVNode@1@@Z @game/CollisionRecorder
// FUNCTION: STBC 0x486A60 ?AllocNode@?$NiTList@PAVNiPoint3@@@@IAEXAAPAVNode@1@@Z @game/OptimizedFireScript
// FUNCTION: STBC 0x5B3AA0 ?AllocNode@?$NiTList@PAVTractorBeamProjector@@@@IAEXAAPAVNode@1@@Z @game/ShipClass
// FUNCTION: STBC 0x439720 ?AllocNode@?$NiTList@PAVNiDrawableItem@@@@IAEXAAPAVNode@1@@Z @game/UtopiaApp
// FUNCTION: STBC 0x475980 ?AllocNode@?$NiTList@PAUAILogTiming@@@@IAEXAAPAVNode@1@@Z @game/AILog
// FUNCTION: STBC 0x481640 ?AllocNode@?$NiTList@PAUAvoidedObstacle@@@@IAEXAAPAVNode@1@@Z @game/OptimizedAvoidObstacles
// FUNCTION: STBC 0x481700 ?AllocNode@?$NiTList@PAUAvoidanceCandidate@@@@IAEXAAPAVNode@1@@Z @game/OptimizedAvoidObstacles
// FUNCTION: STBC 0x6E7B60 ?AllocNode@?$NiTList@PAVTGUnicodeKeyList@@@@IAEXAAPAVNode@1@@Z @game/TGInputManager
// FUNCTION: STBC 0x55C030 ?AllocNode@?$NiTList@PAUBoundKey@@@@IAEXAAPAVNode@1@@Z @game/KeyboardBinding
// FUNCTION: STBC 0x4C47C0 ?AllocNode@?$NiTList@UDamageCell@@@@IAEXAAPAVNode@1@@Z @game/DamagePolygonizer
// FUNCTION: STBC 0x4C4AD0 ?AllocNode@?$NiTList@_J@@IAEXAAPAVNode@1@@Z @game/DamagePolygonizer
// FUNCTION: STBC 0x55C210 ?AllocNode@?$NiTList@PAUKeyBind@@@@IAEXAAPAVNode@1@@Z @game/KeyboardBinding
// FUNCTION: STBC 0x4869A0 ?AllocNode@?$NiTList@PAVWeaponSystem@@@@IAEXAAPAVNode@1@@Z @game/OptimizedFireScript
// FUNCTION: STBC 0x709580 ?AllocNode@?$NiTList@PAVTGPhonemeSequence@@@@IAEXAAPAVNode@1@@Z @game/TGPhonemeSequence
template <class T> inline void NiTList<T>::AllocNode( Node *&item ) {
	if ( !freeList ) {
		Block *block = new Block( blockSize );
		assert( block );
		block->next = blocks;
		blocks = block;
		freeList = block->nodes;
	}
	item = freeList;
	freeList = freeList->next;
}

/*
================
NiTList::FreeNode

Returns an item to the free list.
================
*/
// FUNCTION: STBC 0x6EA8A0 ?FreeNode@?$NiTList@PAVTGModelProperty@@@@IAEXPAVNode@1@@Z @game/TGModelPropertyManager
// FUNCTION: STBC 0x429470 ?FreeNode@?$NiTList@PAUCameraLagSample@@@@IAEXPAVNode@1@@Z @game/CameraMode
// FUNCTION: STBC 0x711F10 ?FreeNode@?$NiTList@PAX@@IAEXPAVNode@1@@Z @game/TGSoundManager
// FUNCTION: STBC 0x712090 ?FreeNode@?$NiTList@PAVTGSound@@@@IAEXPAVNode@1@@Z @game/TGSoundManager
// FUNCTION: STBC 0x72F200 ?FreeNode@?$NiTList@PAVTGUIObject@@@@IAEXPAVNode@1@@Z @game/TGPane
// FUNCTION: STBC 0x475A40 ?FreeNode@?$NiTList@PAUAILogTiming@@@@IAEXPAVNode@1@@Z @game/AILog
// FUNCTION: STBC 0x6F1B40 ?FreeNode@?$NiTList@PAVTGObject@@@@IAEXPAVNode@1@@Z @game/TGObject
// FUNCTION: STBC 0x7154B0 ?FreeNode@?$NiTList@PAUTGMusicFade@@@@IAEXPAVNode@1@@Z @game/TGMusic
// FUNCTION: STBC 0x7C9610 ?FreeNode@?$NiTList@PAVDDDeviceObject@@@@IAEXPAVNode@1@@Z @netimmerse/renderer/DDDevice
// FUNCTION: STBC 0x7C7750 ?FreeNode@?$NiTList@PAVNiDDImageSurface@@@@IAEXPAVNode@1@@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x7C7B20 ?FreeNode@?$NiTList@PAVNiDDImage@@@@IAEXPAVNode@1@@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x7C4C80 ?FreeNode@?$NiTList@PBVNi3DDeviceDesc@@@@IAEXPAVNode@1@@Z @netimmerse/renderer/NiDirect3D
// FUNCTION: STBC 0x7D1ED0 ?FreeNode@?$NiTList@PAVNiLight@@@@IAEXPAVNode@1@@Z @netimmerse/renderer/D3DLightState
// FUNCTION: STBC 0x47AB70 ?FreeNode@?$NiTList@PAU_object@@@@IAEXPAVNode@1@@Z @game/ConditionalAI
// FUNCTION: STBC 0x487FC0 ?FreeNode@?$NiTList@PAUPowerShare@@@@IAEXPAVNode@1@@Z @game/OptimizedManagePower
// FUNCTION: STBC 0x72B0B0 ?FreeNode@?$NiTList@PAVTGIconGroup@@@@IAEXPAVNode@1@@Z @game/TGIconManager
// FUNCTION: STBC 0x44DCA0 ?FreeNode@?$NiTList@J@@IAEXPAVNode@1@@Z @game/FocusManager
// FUNCTION: STBC 0x486CA0 ?FreeNode@?$NiTList@PAVShipSubsystem@@@@IAEXPAVNode@1@@Z @game/OptimizedFireScript
template <class T> inline void NiTList<T>::FreeNode( Node *item ) {
	item->element = 0;
	item->next = freeList;
	freeList = item;
}

/*
================
NiTList::AddHead

Evidence: the TGObject load (0x6F0C40) inlines it.
================
*/
template <class T> inline void NiTList<T>::AddHead( T element ) {
	Node *item;
	AllocNode( item );
	item->element = element;
	item->prev = 0;
	item->next = head;
	if ( head )
		head->prev = item;
	else
		tail = item;
	head = item;
	count++;
}

/*
================
NiTList::AddTail

The if and else are unbraced as in Gamebryo's AddNodeTail (AddHead's as in
AddNodeHead). ShipClass::SetAlertLevel (0x5B0110) expands its 13 AddTails
with one unit of its inline budget to spare.
================
*/
// FUNCTION: STBC 0x462950 ?AddTail@?$NiTList@PBVDisplayMode@Ni3DDeviceDesc@@@@QAEXPBVDisplayMode@Ni3DDeviceDesc@@@Z @game/GraphicsModeInfo
// FUNCTION: STBC 0x475360 ?AddTail@?$NiTList@PAUAILogTiming@@@@QAEXPAUAILogTiming@@@Z @game/AILog
// FUNCTION: STBC 0x7C73A0 ?AddTail@?$NiTList@PAVNiDDImage@@@@QAEXPAVNiDDImage@@@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x5B3A20 ?AddTail@?$NiTList@PAVPoweredSubsystem@@@@QAEXPAVPoweredSubsystem@@@Z @game/ShipClass
// FUNCTION: STBC 0x5699F0 ?AddTail@?$NiTList@J@@QAEXJ@Z @game/SensorSubsystem
// FUNCTION: STBC 0x6650A0 ?AddTail@?$NiTList@V?$NiPointer@VNiLight@@@@@@QAEXV?$NiPointer@VNiLight@@@@@Z @game/BridgeObjectClass
// FUNCTION: STBC 0x4175D0 ?AddTail@?$NiTList@V?$NiPointer@VNiAVObject@@@@@@QAEXV?$NiPointer@VNiAVObject@@@@@Z @game/SetClass
// FUNCTION: STBC 0x665300 ?AddTail@?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QAEXV?$NiPointer@VNiTimeController@@@@@Z @game/BridgeObjectClass
// FUNCTION: STBC 0x446890 ?AddTail@?$NiTList@PAUPySetStateFunction@@@@QAEXPAUPySetStateFunction@@@Z @game/UtopiaModule
// FUNCTION: STBC 0x446830 ?AddTail@?$NiTList@PAUPyGetStateFunction@@@@QAEXPAUPyGetStateFunction@@@Z @game/UtopiaModule
// FUNCTION: STBC 0x55B760 ?AddTail@?$NiTList@H@@QAEXH@Z @game/KeyboardBinding
// FUNCTION: STBC 0x4E8D20 ?AddTail@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAEXV?$NiPointer@VNiNode@@@@@Z @game/PulsingLight
template <class T> inline void NiTList<T>::AddTail( T element ) {
	Node *item;
	AllocNode( item );
	item->element = element;
	item->next = 0;
	item->prev = tail;
	if ( tail )
		tail->next = item;
	else
		head = item;
	tail = item;
	count++;
}

/*
================
NiTList::RemoveHead

Unlinks the first item and returns its element. The list must not be
empty.

Evidence: NiDDImage's slot 13 (0x7C51A0) and NiDDBufferImage's slot 13
(0x7C70F0) inline it.

The assert is NiTList.inl's (line 132, AnimOnly.exe 0x4101E0) and the if and
else are unbraced as in Gamebryo's NiTPointerListBase. ConditionalAI's
destructor (0x478B60) expands NiTMap::RemoveAll after its four RemoveHead
sites with one unit to spare.
================
*/
// FUNCTION: STBC 0x417830 ?RemoveHead@?$NiTList@PAVShipClass@@@@QAEPAVShipClass@@XZ @game/SetClass
// FUNCTION: STBC 0x428740 ?RemoveHead@?$NiTList@PAUCameraLagSample@@@@QAEPAUCameraLagSample@@XZ @game/CameraMode
// FUNCTION: STBC 0x6C4560 ?RemoveHead@?$NiTList@PAVTGModelContainer@@@@QAEPAVTGModelContainer@@XZ @game/TGModelManager
// FUNCTION: STBC 0x46D6E0 ?RemoveHead@?$NiTList@PAUDistanceRange@@@@QAEPAUDistanceRange@@XZ @game/DistanceModifier
// FUNCTION: STBC 0x569D70 ?RemoveHead@?$NiTList@J@@QAEJXZ @game/SensorSubsystem
// FUNCTION: STBC 0x7C7AA0 ?RemoveHead@?$NiTList@PAVNiDDImage@@@@QAEPAVNiDDImage@@XZ @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x7C9590 ?RemoveHead@?$NiTList@PAVDDDeviceObject@@@@QAEPAVDDDeviceObject@@XZ @netimmerse/renderer/DDDevice
// FUNCTION: STBC 0x4629B0 ?RemoveHead@?$NiTList@PBVDisplayMode@Ni3DDeviceDesc@@@@QAEPBVDisplayMode@Ni3DDeviceDesc@@XZ @game/GraphicsModeInfo
// FUNCTION: STBC 0x477D00 ?RemoveHead@?$NiTList@PAD@@QAEPADXZ @game/BuilderAI
// FUNCTION: STBC 0x78EE20 ?RemoveHead@?$NiTList@V?$NiPointer@VNiSource@@@@@@QAE?AV?$NiPointer@VNiSource@@@@XZ @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x6A75F0 ?RemoveHead@?$NiTList@PAVTGMessage@@@@QAEPAVTGMessage@@XZ @game/NetFile
// FUNCTION: STBC 0x4E9720 ?RemoveHead@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAE?AV?$NiPointer@VNiNode@@@@XZ @game/PulsingLight
// FUNCTION: STBC 0x486B20 ?RemoveHead@?$NiTList@PAVShipSubsystem@@@@QAEPAVShipSubsystem@@XZ @game/OptimizedFireScript
template <class T> inline T NiTList<T>::RemoveHead() {
	assert( head );
	Node *item = head;
	head = head->next;
	if ( head )
		head->prev = 0;
	else
		tail = 0;
	T element = item->element;
	FreeNode( item );
	count--;
	return element;
}

/*
================
NiTList::RemoveTail

Unlinks the last item and returns its element. The list must not be
empty.
================
*/
// FUNCTION: STBC 0x417870 ?RemoveTail@?$NiTList@PAVShipClass@@@@QAEPAVShipClass@@XZ @game/SetClass
// FUNCTION: STBC 0x429370 ?RemoveTail@?$NiTList@PAUCameraLagSample@@@@QAEPAUCameraLagSample@@XZ @game/CameraMode
// FUNCTION: STBC 0x72F250 ?RemoveTail@?$NiTList@PAVTGUIObject@@@@QAEPAVTGUIObject@@XZ @game/TGPane
// FUNCTION: STBC 0x6C4600 ?RemoveTail@?$NiTList@PAVTGModelContainer@@@@QAEPAVTGModelContainer@@XZ @game/TGModelManager
// FUNCTION: STBC 0x6EA860 ?RemoveTail@?$NiTList@PAVTGModelProperty@@@@QAEPAVTGModelProperty@@XZ @game/TGModelPropertyManager
// FUNCTION: STBC 0x7C7AE0 ?RemoveTail@?$NiTList@PAVNiDDImage@@@@QAEPAVNiDDImage@@XZ @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x715390 ?RemoveTail@?$NiTList@PAUTGMusicFade@@@@QAEPAUTGMusicFade@@XZ @game/TGMusic
// FUNCTION: STBC 0x7C95D0 ?RemoveTail@?$NiTList@PAVDDDeviceObject@@@@QAEPAVDDDeviceObject@@XZ @netimmerse/renderer/DDDevice
// FUNCTION: STBC 0x47AAF0 ?RemoveTail@?$NiTList@PAU_object@@@@QAEPAU_object@@XZ @game/ConditionalAI
// FUNCTION: STBC 0x78EEF0 ?RemoveTail@?$NiTList@V?$NiPointer@VNiSource@@@@@@QAE?AV?$NiPointer@VNiSource@@@@XZ @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x487EC0 ?RemoveTail@?$NiTList@PAUPowerShare@@@@QAEPAUPowerShare@@XZ @game/OptimizedManagePower
// FUNCTION: STBC 0x6A71B0 ?RemoveTail@?$NiTList@PAVTGMessage@@@@QAEPAVTGMessage@@XZ @game/NetFile
// FUNCTION: STBC 0x44DC40 ?RemoveTail@?$NiTList@J@@QAEJXZ @game/FocusManager
// FUNCTION: STBC 0x4E97F0 ?RemoveTail@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAE?AV?$NiPointer@VNiNode@@@@XZ @game/PulsingLight
// FUNCTION: STBC 0x486B60 ?RemoveTail@?$NiTList@PAVShipSubsystem@@@@QAEPAVShipSubsystem@@XZ @game/OptimizedFireScript
template <class T> inline T NiTList<T>::RemoveTail() {
	assert( tail );
	Node *item = tail;
	tail = tail->prev;
	if ( tail )
		tail->next = 0;
	else
		head = 0;
	T element = item->element;
	FreeNode( item );
	count--;
	return element;
}


/*
================
NiTList::GetHead
================
*/
// FUNCTION: STBC 0x665470 ?GetHead@?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QBE?AV?$NiPointer@VNiTimeController@@@@XZ @game/BridgeObjectClass
template <class T> inline T NiTList<T>::GetHead() const {
	return head->element;
}
/*
================
NiTList::GetNext

Returns the element at pos and advances pos; NULL when pos is at the end.
T() rather than 0, as in Get: TGImageOverlay::Build (0x457680) walks its
list of runs, a struct, with it (the expanded copy keeps the run on a NULL
pos); the pointer instances compile alike either way. The braces are BC's own
statement, not Gamebryo's assert, and RepairSubsystem::
HandleRepairCannotBeCompleted (0x565A80) calls it only at their cost.
================
*/
// FUNCTION: STBC 0x4629F0 ?GetNext@?$NiTList@PBVDisplayMode@Ni3DDeviceDesc@@@@QBEPBVDisplayMode@Ni3DDeviceDesc@@AAPAX@Z @game/GraphicsModeInfo
// FUNCTION: STBC 0x428880 ?GetNext@?$NiTList@PAVCameraLagTracker@@@@QBEPAVCameraLagTracker@@AAPAX@Z @game/CameraMode
// FUNCTION: STBC 0x6A6B40 ?GetNext@?$NiTList@PAD@@QBEPADAAPAX@Z @game/NetFile
// FUNCTION: STBC 0x7C7400 ?GetNext@?$NiTList@PAVNiDDImage@@@@QBEPAVNiDDImage@@AAPAX@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x5B3A80 ?GetNext@?$NiTList@PAVPoweredSubsystem@@@@QBEPAVPoweredSubsystem@@AAPAX@Z @game/ShipClass
// FUNCTION: STBC 0x5667A0 ?GetNext@?$NiTList@PAVShipSubsystem@@@@QBEPAVShipSubsystem@@AAPAX@Z @game/RepairSubsystem
// FUNCTION: STBC 0x475300 ?GetNext@?$NiTList@PAUAILogScope@@@@QBEPAUAILogScope@@AAPAX@Z @game/AILog
// FUNCTION: STBC 0x78EAD0 ?GetNext@?$NiTList@V?$NiPointer@VNiProvider_Info@@@@@@QBE?AV?$NiPointer@VNiProvider_Info@@@@AAPAX@Z @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x78EA20 ?GetNext@?$NiTList@V?$NiPointer@VNiSource@@@@@@QBE?AV?$NiPointer@VNiSource@@@@AAPAX@Z @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x665210 ?GetNext@?$NiTList@V?$NiPointer@VNiLight@@@@@@QBE?AV?$NiPointer@VNiLight@@@@AAPAX@Z @game/BridgeObjectClass
// FUNCTION: STBC 0x417740 ?GetNext@?$NiTList@V?$NiPointer@VNiAVObject@@@@@@QBE?AV?$NiPointer@VNiAVObject@@@@AAPAX@Z @game/SetClass
// FUNCTION: STBC 0x665490 ?GetNext@?$NiTList@V?$NiPointer@VNiTimeController@@@@@@QBE?AV?$NiPointer@VNiTimeController@@@@AAPAX@Z @game/BridgeObjectClass
// FUNCTION: STBC 0x6D6F80 ?GetNext@?$NiTList@PAVTGEvent@@@@QBEPAVTGEvent@@AAPAX@Z @game/TGEvent
// FUNCTION: STBC 0x6E7660 ?GetNext@?$NiTList@PAVTGUnicodeKeyList@@@@QBEPAVTGUnicodeKeyList@@AAPAX@Z @game/TGInputManager
// FUNCTION: STBC 0x596130 ?GetNext@?$NiTList@J@@QBEJAAPAX@Z @game/DamageableObject
// FUNCTION: STBC 0x55BC00 ?GetNext@?$NiTList@PAUKeyBind@@@@QBEPAUKeyBind@@AAPAX@Z @game/KeyboardBinding
// FUNCTION: STBC 0x55B7C0 ?GetNext@?$NiTList@H@@QBEHAAPAX@Z @game/KeyboardBinding
// FUNCTION: STBC 0x55BBA0 ?GetNext@?$NiTList@PAUBoundKey@@@@QBEPAUBoundKey@@AAPAX@Z @game/KeyboardBinding
// FUNCTION: STBC 0x4E8FE0 ?GetNext@?$NiTList@V?$NiPointer@VNiNode@@@@@@QBE?AV?$NiPointer@VNiNode@@@@AAPAX@Z @game/PulsingLight
// FUNCTION: STBC 0x7094A0 ?GetNext@?$NiTList@PAVTGPhonemeSequence@@@@QBEPAVTGPhonemeSequence@@AAPAX@Z @game/TGPhonemeSequence
template <class T> inline T NiTList<T>::GetNext( NiTListIterator &pos ) const {
	if ( !pos ) {
		return T();
	}
	T element = ( (Node *)pos )->element;
	pos = ( (Node *)pos )->next;
	return element;
}

/*
================
NiTList::GetPrev

Returns the element at pos and moves pos back; NULL when pos is at the
start. The tail-side twin of GetNext (Gamebryo lineage name).
================
*/
template <class T> inline T NiTList<T>::GetPrev( NiTListIterator &pos ) const {
	if ( !pos ) {
		return 0;
	}
	T element = ( (Node *)pos )->element;
	pos = ( (Node *)pos )->prev;
	return element;
}

/*
================
NiTList::InsertBefore

Links a new item holding element in front of the item at pos, which must
be a valid position, and returns the new item's position (Gamebryo lineage
name).

Evidence: TGPane's insertion of a child at an index (0x72E400) walks to
the position and links the new item before it in this order.
================
*/
// RULE-EXCEPTION: R35, the one-statement tests have no braces, here and in
// AddHead, AddTail, InsertAfter, FindPos and RemovePos, as in Gamebryo 1.1.2's NiTListBase.inl and
// NiTPointerListBase.inl. The inline costs that leaves are retail's:
// TGIconManager::DeleteIconGroup (0x72A210) expands all of Remove with them, and
// with the asserts of RemoveHead and RemovePos it has no unit to spare.
template <class T> inline NiTListIterator NiTList<T>::InsertBefore( NiTListIterator pos, T element ) {
	Node *next = (Node *)pos;
	Node *item;
	AllocNode( item );
	item->element = element;
	item->next = next;
	item->prev = next->prev;
	if ( next->prev )
		next->prev->next = item;
	else
		head = item;
	next->prev = item;
	count++;
	return item;
}

/*
================
NiTList::InsertAfter
================
*/
template <class T> inline NiTListIterator NiTList<T>::InsertAfter( NiTListIterator pos, T element ) {
	Node *prev = (Node *)pos;
	Node *item;
	AllocNode( item );
	item->element = element;
	item->prev = prev;
	item->next = prev->next;
	if ( prev->next )
		prev->next->prev = item;
	else
		tail = item;
	prev->next = item;
	count++;
	return item;
}

/*
================
NiTList::FindPos

The position of the first item from start (the head by default) holding
element; NULL when there is none. The element is the left operand: retail
compares it first (0x7C7D90, 0x7D1B00). The out-of-line copy of
NiTList<long> (0x5AA2B0) tests start first (Gamebryo lineage).
================
*/
// FUNCTION: STBC 0x42E620 ?FindPos@?$NiTList@PAVCameraObjectClass@@@@QBEPAXPAVCameraObjectClass@@PAX@Z @game/CameraObjectClass
// FUNCTION: STBC 0x4E3BD0 ?FindPos@?$NiTList@PAVLensFlare@@@@QBEPAXPAVLensFlare@@PAX@Z @game/LensFlare
// FUNCTION: STBC 0x545470 ?FindPos@?$NiTList@PAURadarBracket@@@@QBEPAXPAURadarBracket@@PAX@Z @game/RadarScope
// FUNCTION: STBC 0x5AA2B0 ?FindPos@?$NiTList@J@@QBEPAXJPAX@Z @game/ProximityManager
// FUNCTION: STBC 0x55C1D0 ?FindPos@?$NiTList@PAUKeyBind@@@@QBEPAXPAUKeyBind@@PAX@Z @game/KeyboardBinding
// FUNCTION: STBC 0x4E95C0 ?FindPos@?$NiTList@V?$NiPointer@VNiNode@@@@@@QBEPAXV?$NiPointer@VNiNode@@@@PAX@Z @game/PulsingLight
template <class T> inline NiTListIterator NiTList<T>::FindPos( T element, NiTListIterator start ) const {
	if ( start == 0 )
		start = GetHeadPos();
	while ( start ) {
		NiTListIterator pos = start;
		if ( element == GetNext( start ) )
			return pos;
	}
	return 0;
}

/*
================
NiTList::RemovePos

Unlinks the item at pos, returns it to the free list and returns its
element; pos moves on to the next item.

Evidence: the out-of-line copy for TGEvent's lists (0x6D7100) advances
pos and returns the element, branching to RemoveHead and RemoveTail at the
ends. The TGObject fix-up pass (0x6F11B0) inlines RemoveHead's FreeNode
on the head branch but calls FreeNode out of line on the tail and middle
branches, so the head branch is a separate call site. The assert is
NiTList.inl's (line 175, AnimOnly.exe 0x410270): its two units and the
unbraced tests go together (MetaSurfacePolygonizer::RemovePiece 0x4B9760
needs the assert, DamageableObject::EnableCollisionsWith 0x5946F0 the tests).
================
*/
// FUNCTION: STBC 0x4BB6C0 ?RemovePos@?$NiTList@PAVTriShapeInfo@MetaSurfacePolygonizer@@@@QAEPAVTriShapeInfo@MetaSurfacePolygonizer@@AAPAX@Z @game/VisibleDamageBuilder
// FUNCTION: STBC 0x4287C0 ?RemovePos@?$NiTList@PAVCameraLagTracker@@@@QAEPAVCameraLagTracker@@AAPAX@Z @game/CameraMode
// FUNCTION: STBC 0x7C7770 ?RemovePos@?$NiTList@PAVNiDDImage@@@@QAEPAVNiDDImage@@AAPAX@Z @netimmerse/renderer/NiDDImage
// FUNCTION: STBC 0x7E33A0 ?RemovePos@?$NiTList@PAVNiRender@@@@QAEPAVNiRender@@AAPAX@Z @netimmerse/renderer/NiRender
// FUNCTION: STBC 0x46D720 ?RemovePos@?$NiTList@PAUDistanceRange@@@@QAEPAUDistanceRange@@AAPAX@Z @game/DistanceModifier
// FUNCTION: STBC 0x5453B0 ?RemovePos@?$NiTList@PAURadarBracket@@@@QAEPAURadarBracket@@AAPAX@Z @game/RadarScope
// FUNCTION: STBC 0x5A7130 ?RemovePos@?$NiTList@PAVProximityCheck@@@@QAEPAVProximityCheck@@AAPAX@Z @game/ProximityCheck
// FUNCTION: STBC 0x78EC80 ?RemovePos@?$NiTList@V?$NiPointer@VNiSource@@@@@@QAE?AV?$NiPointer@VNiSource@@@@AAPAX@Z @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x42E560 ?RemovePos@?$NiTList@PAVCameraObjectClass@@@@QAEPAVCameraObjectClass@@AAPAX@Z @game/CameraObjectClass
// FUNCTION: STBC 0x42E350 ?RemovePos@?$NiTList@PAVCameraMode@@@@QAEPAVCameraMode@@AAPAX@Z @game/CameraObjectClass
// FUNCTION: STBC 0x5666E0 ?RemovePos@?$NiTList@PAVShipSubsystem@@@@QAEPAVShipSubsystem@@AAPAX@Z @game/RepairSubsystem
// FUNCTION: STBC 0x6D7100 ?RemovePos@?$NiTList@PAVTGEvent@@@@QAEPAVTGEvent@@AAPAX@Z @game/TGEvent
// FUNCTION: STBC 0x7154D0 ?RemovePos@?$NiTList@J@@QAEJAAPAX@Z @game/TGMusic
// FUNCTION: STBC 0x4E3B10 ?RemovePos@?$NiTList@PAVLensFlare@@@@QAEPAVLensFlare@@AAPAX@Z @game/LensFlare
// FUNCTION: STBC 0x6E7AA0 ?RemovePos@?$NiTList@PAVTGUnicodeKeyList@@@@QAEPAVTGUnicodeKeyList@@AAPAX@Z @game/TGInputManager
// FUNCTION: STBC 0x5AA410 ?RemovePos@?$NiTList@H@@QAEHAAPAX@Z @game/ProximityManager
// FUNCTION: STBC 0x55C0F0 ?RemovePos@?$NiTList@PAUKeyBind@@@@QAEPAUKeyBind@@AAPAX@Z @game/KeyboardBinding
// FUNCTION: STBC 0x4E9470 ?RemovePos@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAE?AV?$NiPointer@VNiNode@@@@AAPAX@Z @game/PulsingLight
// FUNCTION: STBC 0x7094C0 ?RemovePos@?$NiTList@PAVTGPhonemeSequence@@@@QAEPAVTGPhonemeSequence@@AAPAX@Z @game/TGPhonemeSequence
template <class T> inline T NiTList<T>::RemovePos( NiTListIterator &pos ) {
	Node *item = (Node *)pos;
	assert( item );
	if ( item == head ) {
		pos = item->next;
		return RemoveHead();
	}
	if ( item == tail ) {
		pos = 0;
		return RemoveTail();
	}
	Node *prev = item->prev;
	Node *next = item->next;
	pos = next;
	if ( prev )
		prev->next = next;
	if ( next )
		next->prev = prev;
	T element = item->element;
	FreeNode( item );
	count--;
	return element;
}

/*
================
NiTList::Remove

Removes the first item holding element, if any, and returns the element.

Evidence: DDDeviceObject's destructor (0x7C7D90) and
D3DLightState::RemoveLight search and remove through it.
================
*/
// FUNCTION: STBC 0x78E8D0 ?Remove@?$NiTList@V?$NiPointer@VNiSource@@@@@@QAE?AV?$NiPointer@VNiSource@@@@V2@@Z @netimmerse/NiSoundSystem
// FUNCTION: STBC 0x4E8EB0 ?Remove@?$NiTList@V?$NiPointer@VNiNode@@@@@@QAE?AV?$NiPointer@VNiNode@@@@V2@@Z @game/PulsingLight
template <class T> inline T NiTList<T>::Remove( T element ) {
	NiTListIterator pos = FindPos( element );
	return pos ? RemovePos( pos ) : element;
}

#endif /* !__NITLIST_H__ */
