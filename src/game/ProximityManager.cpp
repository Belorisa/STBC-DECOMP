/*
===============================================================================

	ProximityManager.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ProximityManager.h"
#include "ProximityCheck.h"
#include <string.h>
#include "ObjectClass.h"
#include "Torpedo.h"
#include "DamageableObject.h"
#include "CollisionRecorder.h"
#include "ShipClass.h"
#include "MultiplayerGame.h"
#include "UtopiaModule.h"
#include "Planet.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x005a7380 _$E87
// FUNCTION: STBC 0x005a7390 _$E86
// FUNCTION: STBC 0x005a73a0 _$E91
// FUNCTION: STBC 0x005a73b0 _$E90
// FUNCTION: STBC 0x005a73c0 _$E111
// FUNCTION: STBC 0x005a73d0 _$E110
// FUNCTION: STBC 0x005a73e0 _$E115
// FUNCTION: STBC 0x005a73f0 _$E114
// FUNCTION: STBC 0x005a7400 _$E119
// FUNCTION: STBC 0x005a7410 _$E118
// FUNCTION: STBC 0x005a7530 _$E123
// FUNCTION: STBC 0x005a7540 _$E122
// FUNCTION: STBC 0x005a78c0 _$E129
// FUNCTION: STBC 0x005a78d0 _$E128
// FUNCTION: STBC 0x005a94b0 _$E140
// FUNCTION: STBC 0x005a94c0 _$E139
// FUNCTION: STBC 0x005a9700 _$E154
// FUNCTION: STBC 0x005a9710 _$E153
// FUNCTION: STBC 0x005a99f0 _$E159
// FUNCTION: STBC 0x005a9a00 _$E158
// FUNCTION: STBC 0x005a9ac0 _$E168
// FUNCTION: STBC 0x005a9ad0 _$E167
// FUNCTION: STBC 0x005a9ae0 _$E172
// FUNCTION: STBC 0x005a9af0 _$E171
// FUNCTION: STBC 0x005a9b00 _$E179
// FUNCTION: STBC 0x005a9b10 _$E178
// FUNCTION: STBC 0x005a9b20 _$E186
// FUNCTION: STBC 0x005a9b30 _$E185
// FUNCTION: STBC 0x005a9bb0 _$E196
// FUNCTION: STBC 0x005a9bc0 _$E195
// FUNCTION: STBC 0x005a9bd0 _$E200
// FUNCTION: STBC 0x005a9be0 _$E199
// FUNCTION: STBC 0x005a9bf0 _$E205
// FUNCTION: STBC 0x005a9c00 _$E204
// FUNCTION: STBC 0x005a9c10 _$E210
// FUNCTION: STBC 0x005a9c20 _$E209
// FUNCTION: STBC 0x005a9c30 _$E219
// FUNCTION: STBC 0x005a9c40 _$E218
// FUNCTION: STBC 0x005a9c50 _$E223
// FUNCTION: STBC 0x005a9c60 _$E222
// FUNCTION: STBC 0x005a9c70 _$E230
// FUNCTION: STBC 0x005a9c80 _$E229
// FUNCTION: STBC 0x005a9ce0 _$E234
// FUNCTION: STBC 0x005a9cf0 _$E233
// FUNCTION: STBC 0x005a9d30 _$E240
// FUNCTION: STBC 0x005a9d40 _$E239
// FUNCTION: STBC 0x005a9d50 _$E244
// FUNCTION: STBC 0x005a9d60 _$E243
// FUNCTION: STBC 0x005a9d70 _$E248
// FUNCTION: STBC 0x005a9d80 _$E247
// FUNCTION: STBC 0x005a9d90 _$E252
// FUNCTION: STBC 0x005a9da0 _$E251
// FUNCTION: STBC 0x005a9db0 _$E256
// FUNCTION: STBC 0x005a9dc0 _$E255
// FUNCTION: STBC 0x005a9dd0 _$E260
// FUNCTION: STBC 0x005a9de0 _$E259
// FUNCTION: STBC 0x005a9df0 _$E264
// FUNCTION: STBC 0x005a9e00 _$E263
// FUNCTION: STBC 0x005a9e10 _$E268
// FUNCTION: STBC 0x005a9e20 _$E267
// FUNCTION: STBC 0x005a9e30 _$E272
// FUNCTION: STBC 0x005a9e40 _$E271
// FUNCTION: STBC 0x005a9eb0 _$E276
// FUNCTION: STBC 0x005a9ec0 _$E275
// FUNCTION: STBC 0x005a9ed0 _$E281
// FUNCTION: STBC 0x005a9ee0 _$E280
// FUNCTION: STBC 0x005a9ef0 _$E286
// FUNCTION: STBC 0x005a9f00 _$E285
// FUNCTION: STBC 0x005a9f10 _$E290
// FUNCTION: STBC 0x005a9f20 _$E289
// FUNCTION: STBC 0x005a9f30 _$E295
// FUNCTION: STBC 0x005a9f40 _$E294
// FUNCTION: STBC 0x005a9f50 _$E299
// FUNCTION: STBC 0x005a9f60 _$E298
// FUNCTION: STBC 0x005a9f70 _$E303
// FUNCTION: STBC 0x005a9f80 _$E302
// FUNCTION: STBC 0x005a9f90 _$E307
// FUNCTION: STBC 0x005a9fa0 _$E306
// FUNCTION: STBC 0x005a9fb0 _$E311
// FUNCTION: STBC 0x005a9fc0 _$E310
// FUNCTION: STBC 0x005a9fd0 _$E316
// FUNCTION: STBC 0x005a9fe0 _$E315
// FUNCTION: STBC 0x005a9ff0 _$E320
// FUNCTION: STBC 0x005aa000 _$E319
// FUNCTION: STBC 0x005aa010 _$E324
// FUNCTION: STBC 0x005aa020 _$E323
// FUNCTION: STBC 0x005aa030 _$E328
// FUNCTION: STBC 0x005aa040 _$E327
// FUNCTION: STBC 0x005aa050 _$E334
// FUNCTION: STBC 0x005aa060 _$E333
// FUNCTION: STBC 0x005aa070 _$E339
// FUNCTION: STBC 0x005aa080 _$E338
// FUNCTION: STBC 0x005aa090 _$E344
// FUNCTION: STBC 0x005aa0a0 _$E343
// FUNCTION: STBC 0x005aa0b0 _$E348
// FUNCTION: STBC 0x005aa0c0 _$E347
// FUNCTION: STBC 0x005aa0d0 _$E353
// FUNCTION: STBC 0x005aa0e0 _$E352
// FUNCTION: STBC 0x005aa0f0 _$E357
// FUNCTION: STBC 0x005aa100 _$E356
// FUNCTION: STBC 0x005aa110 _$E361
// FUNCTION: STBC 0x005aa120 _$E360
// FUNCTION: STBC 0x005aa130 _$E366
// FUNCTION: STBC 0x005aa140 _$E365
// FUNCTION: STBC 0x005aa150 _$E370
// FUNCTION: STBC 0x005aa160 _$E369
// FUNCTION: STBC 0x005aa170 _$E375
// FUNCTION: STBC 0x005aa180 _$E374
// FUNCTION: STBC 0x005aa190 _$E379
// FUNCTION: STBC 0x005aa1a0 _$E378
// FUNCTION: STBC 0x005aa1b0 _$E383
// FUNCTION: STBC 0x005aa1c0 _$E382
// FUNCTION: STBC 0x005aa1d0 _$E388
// FUNCTION: STBC 0x005aa1e0 _$E387
// FUNCTION: STBC 0x005aa1f0 _$E393
// FUNCTION: STBC 0x005aa200 _$E392
// FUNCTION: STBC 0x005aa210 _$E397
// FUNCTION: STBC 0x005aa220 _$E396
// FUNCTION: STBC 0x005aa230 _$E401
// FUNCTION: STBC 0x005aa240 _$E400
// FUNCTION: STBC 0x005aa250 _$E406
// FUNCTION: STBC 0x005aa260 _$E405
// FUNCTION: STBC 0x005aa270 _$E410
// FUNCTION: STBC 0x005aa280 _$E409
// FUNCTION: STBC 0x005aa290 _$E414
// FUNCTION: STBC 0x005aa2a0 _$E413
// FUNCTION: STBC 0x005aa2f0 _$E418
// FUNCTION: STBC 0x005aa300 _$E417
// FUNCTION: STBC 0x005aa310 _$E422
// FUNCTION: STBC 0x005aa320 _$E421
// FUNCTION: STBC 0x005aa330 _$E431
// FUNCTION: STBC 0x005aa340 _$E430
// FUNCTION: STBC 0x005aa350 _$E436
// FUNCTION: STBC 0x005aa360 _$E435
// FUNCTION: STBC 0x005aa370 _$E440
// FUNCTION: STBC 0x005aa380 _$E439
// FUNCTION: STBC 0x005aa390 _$E445
// FUNCTION: STBC 0x005aa3a0 _$E444
// FUNCTION: STBC 0x005aa3b0 _$E450
// FUNCTION: STBC 0x005aa3c0 _$E449
// FUNCTION: STBC 0x005aa500 _$E520
// FUNCTION: STBC 0x005aa510 _$E519
// FUNCTION: STBC 0x005aa520 _$E525
// FUNCTION: STBC 0x005aa530 _$E524
// FUNCTION: STBC 0x005aa540 _$E529
// FUNCTION: STBC 0x005aa550 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x005a7300 _$E36
// FUNCTION: STBC 0x005a7310 _$E33
// FUNCTION: STBC 0x005a7320 _$E35
// FUNCTION: STBC 0x005a7330 _$E34
// FUNCTION: STBC 0x005a7340 _$E42
// FUNCTION: STBC 0x005a7350 _$E39
// FUNCTION: STBC 0x005a7360 _$E41
// FUNCTION: STBC 0x005a7370 _$E40

// The <vector> and <list> instances retail kept from this unit (ObjectIterator's
// push_back, the touching list's destructor and erase (SortAxis calls it), and the node and element copies of
// its push_back).
// FUNCTION: STBC 0x005a9b40 ?size@?$vector@PAVObjectClass@@V?$allocator@PAVObjectClass@@@std@@@std@@QBEIXZ
// FUNCTION: STBC 0x005a9b60 ??1?$list@UProximityPair@@V?$allocator@UProximityPair@@@std@@@std@@QAE@XZ
// FUNCTION: STBC 0x005a9c90 ?_Destroy@?$vector@PAVObjectClass@@V?$allocator@PAVObjectClass@@@std@@@std@@IAEXPAPAVObjectClass@@0@Z
// FUNCTION: STBC 0x005a9ca0 ?erase@?$list@UProximityPair@@V?$allocator@UProximityPair@@@std@@@std@@QAE?AViterator@12@V312@@Z
// FUNCTION: STBC 0x005a9d00 ?_Buynode@?$list@UProximityPair@@V?$allocator@UProximityPair@@@std@@@std@@IAEPAU_Node@12@PAU312@0@Z
// FUNCTION: STBC 0x005a9e50 ?_Ucopy@?$vector@PAVObjectClass@@V?$allocator@PAVObjectClass@@@std@@@std@@IAEPAPAVObjectClass@@PBQAV3@0PAPAV3@@Z
// FUNCTION: STBC 0x005a9e80 ?_Ufill@?$vector@PAVObjectClass@@V?$allocator@PAVObjectClass@@@std@@@std@@IAEXPAPAVObjectClass@@IABQAV3@@Z
// FUNCTION: STBC 0x005aa3d0 ?_Construct@std@@YAXPAUProximityPair@@ABU2@@Z
// FUNCTION: STBC 0x005aa3f0 ?_Construct@std@@YAXPAPAVObjectClass@@ABQAV2@@Z

// A static of an included header: its initialiser with a guard byte, and the exit-time registration.
// FUNCTION: STBC 0x005aa4d0 _$E592
// FUNCTION: STBC 0x005aa4f0 _$E591

// DATA: STBC 0x008942c4
const int ProximityAxis::INITIAL_ENDPOINTS = 256;
// DATA: STBC 0x008942c8
const int ProximityAxis::ENDPOINT_GROWTH = 64;

// DATA: STBC 0x008e5f58
bool ProximityManager::playerCollisionsEnabled = true;

// DATA: STBC 0x008e5f59
bool ProximityManager::multiplayerPlayerCollisionsEnabled = true;

/*
================
ProximityManager::ProximityManager
================
*/
// FUNCTION: STBC 0x005a7420
ProximityManager::ProximityManager( void ) : set( NULL ), pairCounts( 0x80 ) {
	axes[0].Reserve( ProximityAxis::INITIAL_ENDPOINTS );
	axes[1].Reserve( ProximityAxis::INITIAL_ENDPOINTS );
	axes[2].Reserve( ProximityAxis::INITIAL_ENDPOINTS );
	axes[0].SetAxis( 0 );
	axes[1].SetAxis( 1 );
	axes[2].SetAxis( 2 );
	axes[0].SetOwner( this );
	axes[1].SetOwner( this );
	axes[2].SetOwner( this );
}

/*
================
ProximityAxis::ProximityAxis
================
*/
// FUNCTION: STBC 0x005a7510
ProximityAxis::ProximityAxis( void ) {
	endpoints = NULL;
	numEndpoints = 0;
	capacity = 0;
}

/*
================
ProximityAxis::~ProximityAxis
================
*/
// FUNCTION: STBC 0x005a7520
ProximityAxis::~ProximityAxis( void ) {
	delete endpoints;
}

/*
================
ProximityManager::~ProximityManager

Removes the objects the table holds.
================
*/
// FUNCTION: STBC 0x005a7550
ProximityManager::~ProximityManager( void ) {
	for ( int i = 0; i < objectInfoList.GetSize(); i++ ) {
		ProximityEntry *entry = &objectInfoList.entries[i];
		if ( entry->object != NULL ) {
			RemoveObject( entry->object );
		}
	}
}

/*
================
ProximityManager::AddObject

An object that is in the manager (its collision flags say so) and not yet in
the table gets an entry and its two endpoints on each axis. A proximity check
learns its manager.
================
*/
// FUNCTION: STBC 0x005a7640
void ProximityManager::AddObject( ObjectClass *object ) {
	// the lower and the upper end, as a table entry keeps them per axis
	ProximityEndpoint endpoints[2];
	NiPoint3 minimum, maximum;
	if ( ( object->GetCollisionFlags() & ObjectClass::CFB_IN_PROXIMITY_MANAGER ) && objectInfoList.FindIndex( object ) == -1 ) {
		int index = objectInfoList.Add( object );
		if ( index >= pairCounts.numEntries ) {
			pairCounts.Resize( pairCounts.numEntries + 0x20 );
		}
		object->GetExtents( &minimum, &maximum );
		for ( int i = 0; i < 3; i++ ) {
			endpoints[0].boundValue = minimum[i];
			endpoints[0].isMin = true;
			endpoints[0].owner = index;
			endpoints[1].boundValue = maximum[i];
			endpoints[1].isMin = false;
			endpoints[1].owner = index;
			axes[i].AddExtent( endpoints[0], endpoints[1], &pairCounts, &objectInfoList, &touching );
		}
		if ( object->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
			( (ProximityCheck *)object )->SetManager( this );
		}
	}
}

/*
================
ProximityManager::RemoveObject

Takes the object's endpoints out of the axes, forgets the pairs it was in, and
empties its entry.
================
*/
// FUNCTION: STBC 0x005a7720
void ProximityManager::RemoveObject( ObjectClass *object ) {
	if ( !( object->GetCollisionFlags() & ObjectClass::CFB_IN_PROXIMITY_MANAGER ) ) {
		return;
	}
	int index = objectInfoList.FindIndex( object );
	if ( index == -1 ) {
		return;
	}
	ProximityEntry entry = objectInfoList.entries[index];
	for ( int axisIndex = 0; axisIndex < 3; axisIndex++ ) {
		axes[axisIndex].Remove( entry.endpoints[axisIndex][0], entry.endpoints[axisIndex][1], &objectInfoList );
	}
	for ( int i = 0; i < pairCounts.numEntries; i++ ) {
		if ( index != i ) {
			if ( pairCounts.GetCount( index, i ) == 3 ) {
				ObjectClass *other = objectInfoList.entries[i].object;
				if ( ObjectsInteract( object, other ) ) {
					touching.remove( ProximityPair( object, other ) );
				}
			}
			pairCounts.ClearCount( index, i );
		}
	}
	objectInfoList.Remove( index, this );
}

/*
================
ProximityManager::ObjectsInteract

Whether either object's collision groups include the other's.
================
*/
// FUNCTION: STBC 0x005a7890
bool ProximityManager::ObjectsInteract( ObjectClass *a, ObjectClass *b ) {
	unsigned char flagsB = b->GetCollisionFlags();
	unsigned char flagsA = a->GetCollisionFlags();
	if ( ( flagsB >> 1 ) & flagsA & ObjectClass::CFB_MEMBER_MASK ) {
		return true;
	}
	if ( ( flagsA >> 1 ) & flagsB & ObjectClass::CFB_MEMBER_MASK ) {
		return true;
	}
	return false;
}

/*
================
ProximityManager::GetNearObjects

Each axis's lower ends counts the objects whose extent along it comes within
radius of the point (a planet's atmosphere widens it when includeAtmospheres
is set); those near on all three axes are then measured by their bounds.
ProximityChecks are left out.
================
*/
// FUNCTION: STBC 0x005a78e0
ProximityManager::ObjectIterator *ProximityManager::GetNearObjects( const NiPoint3 &center, float radius, bool includeAtmospheres ) {
	ObjectIterator *iterator = new ObjectIterator;
	ProximityCandidate *candidates = new ProximityCandidate[axes[0].numEndpoints];
	int numCandidates = 0;

	for ( int axisIndex = 0; axisIndex < 3; axisIndex++ ) {
		ProximityAxis &axis = axes[axisIndex];
		float coordinate = center[axisIndex];
		for ( int i = 0; i < axis.numEndpoints; i++ ) {
			ProximityEndpoint endpoint = axis.endpoints[i];
			if ( objectInfoList.entries[endpoint.owner].object->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
				continue;
			}
			float atmosphere = 0.0f;
			if ( includeAtmospheres ) {
				Planet *planet = Planet::Cast( objectInfoList.entries[endpoint.owner].object );
				if ( planet != NULL ) {
					atmosphere = planet->GetAtmosphereRadius();
				}
			}
			if ( !endpoint.isMin ) {
				continue;
			}
			float upper = axes[axisIndex].endpoints[objectInfoList.entries[endpoint.owner].endpoints[axisIndex][1]].boundValue;
			float distance = 0.0f;
			if ( coordinate < endpoint.boundValue ) {
				distance = endpoint.boundValue - coordinate;
			} else if ( coordinate > upper ) {
				distance = coordinate - upper;
			}
			if ( distance < atmosphere + radius ) {
				AddCandidate( candidates, &numCandidates, objectInfoList.entries[endpoint.owner].object );
			}
		}
	}

	for ( int i = 0; i < numCandidates; i++ ) {
		if ( candidates[i].count != 3 ) {
			continue;
		}
		float distance = ( candidates[i].object->GetWorldLocation() - center ).Length();
		ObjectClass *object = candidates[i].object;
		float atmosphere = 0.0f;
		if ( includeAtmospheres ) {
			Planet *planet = Planet::Cast( object );
			if ( planet != NULL ) {
				atmosphere = planet->GetAtmosphereRadius();
			}
		}
		if ( distance - object->GetRadius() <= atmosphere + radius ) {
			iterator->objects.push_back( candidates[i].object );
		}
	}

	iterator->index = 0;
	delete candidates;
	return iterator;
}

// GetLineIntersectObjects's per-entry counts, kept between queries and grown
// to the table's size (invented names). Not static: retail reloads the
// counts after growing them instead of keeping the new block.
char *			lineCounts = NULL;
int				lineCountsSize = 0;

// Larger than any extent of the box a segment spans (name invented).
#define LARGE_EXTENT	1e20f

/*
================
ProximityManager::GetLineIntersectObjects

Along the axis on which the segment's box is thinnest, counts the objects
whose extent overlaps the box (lower ends below its top add one, upper ends
below its bottom take one off); those left are measured by their bounds
against the closest point of the segment. ProximityChecks are left out.

Secret Weapons Over Normandy's Placement Tool build has the same function
(Tesla_pt.exe 0xADFE40), whose debug code shows the box and its extent as
plain float arrays (no NiPoint3 constructor or operator[] call), the axis
variable set to the thinnest axis for the second loop, the table's size
read through an accessor, and the object's radius in a local of its own.
================
*/
// FUNCTION: STBC 0x005a7cf0
ProximityManager::ObjectIterator *ProximityManager::GetLineIntersectObjects( const NiPoint3 &start, const NiPoint3 &end, float radius, bool includeAtmospheres ) {
	if ( lineCountsSize < objectInfoList.GetSize() ) {
		if ( lineCounts != NULL ) {
			delete lineCounts;
		}
		lineCounts = new char[objectInfoList.GetSize()];
		lineCountsSize = objectInfoList.GetSize();
	}
	char *counts = lineCounts;
	memset( counts, 0, objectInfoList.GetSize() );

	ObjectIterator *iterator = new ObjectIterator;

	float minimum[3], maximum[3];
	GetSegmentBounds( start, end, minimum, maximum );
	float extent[3];
	extent[0] = maximum[0] - minimum[0];
	extent[1] = maximum[1] - minimum[1];
	extent[2] = maximum[2] - minimum[2];
	int thinnest = 0;
	int axisIndex;
	float least = LARGE_EXTENT;
	for ( axisIndex = 0; axisIndex < 3; axisIndex++ ) {
		if ( extent[axisIndex] < least ) {
			least = extent[axisIndex];
			thinnest = axisIndex;
		}
	}

	axisIndex = thinnest;
	for ( int i = 0; i < axes[axisIndex].numEndpoints; i++ ) {
		ProximityEndpoint &endpoint = axes[axisIndex].endpoints[i];
		ObjectClass *object = objectInfoList.entries[endpoint.owner].object;
		float atmosphere = 0.0f;
		if ( includeAtmospheres ) {
			Planet *planet = Planet::Cast( object );
			if ( planet != NULL ) {
				atmosphere = planet->GetAtmosphereRadius();
			}
		}
		if ( endpoint.isMin ) {
			if ( endpoint.boundValue - atmosphere <= maximum[axisIndex] && !object->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
				counts[endpoint.owner]++;
			}
		} else {
			if ( atmosphere + endpoint.boundValue < minimum[axisIndex] && !object->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
				counts[endpoint.owner]--;
			}
		}
	}

	NiPoint3 direction = end - start;
	float length = direction.Unitize();

	for ( int entry = 0; entry < objectInfoList.GetSize(); entry++ ) {
		if ( counts[entry] == 0 ) {
			continue;
		}
		ObjectClass *object = objectInfoList.entries[entry].object;
		float atmosphere = 0.0f;
		if ( includeAtmospheres ) {
			Planet *planet = Planet::Cast( object );
			if ( planet != NULL ) {
				atmosphere = planet->GetAtmosphereRadius();
			}
		}
		NiBound &bound = object->GetWorldBound();
		float along = direction * ( bound.GetCenter() - start );
		NiPoint3 closest;
		if ( along >= 0.0f ) {
			if ( along <= length ) {
				closest = direction * along + start;
			} else {
				closest = end;
			}
		} else {
			closest = start;
		}
		float objectRadius = bound.GetRadius();
		float reach = objectRadius + atmosphere + radius;
		if ( ( bound.GetCenter() - closest ).SqrLength() <= reach * reach ) {
			iterator->objects.push_back( object );
		}
	}

	iterator->index = 0;
	return iterator;
}

/*
================
ProximityManager::GetSegmentBounds
================
*/
// FUNCTION: STBC 0x005a8290
void ProximityManager::GetSegmentBounds( const NiPoint3 &start, const NiPoint3 &end, float *minimum, float *maximum ) {
	if ( start.x <= end.x ) {
		minimum[0] = start.x;
		maximum[0] = end.x;
	} else {
		minimum[0] = end.x;
		maximum[0] = start.x;
	}
	if ( start.y <= end.y ) {
		minimum[1] = start.y;
		maximum[1] = end.y;
	} else {
		minimum[1] = end.y;
		maximum[1] = start.y;
	}
	if ( start.z <= end.z ) {
		minimum[2] = start.z;
		maximum[2] = end.z;
	} else {
		minimum[2] = end.z;
		maximum[2] = start.z;
	}
}

/*
================
ProximityManager::GetNextObject

The next object of the query's result; NULL after the last.
================
*/
// FUNCTION: STBC 0x005a8320
ObjectClass *ProximityManager::GetNextObject( ObjectIterator *iterator ) {
	ObjectClass *object = NULL;
	if ( iterator->index < iterator->objects.size() ) {
		object = iterator->objects[iterator->index++];
	}
	return object;
}

/*
================
ProximityManager::EndObjectIteration
================
*/
// FUNCTION: STBC 0x005a8350
void ProximityManager::EndObjectIteration( ObjectIterator *iterator ) {
	delete iterator;
}

/*
================
ProximityManager::Update

Moves every object's endpoints, sorts the axes, and lets the pairs that touch collide.
================
*/
// FUNCTION: STBC 0x005a83a0
void ProximityManager::Update( void ) {
	for ( int i = 0; i < objectInfoList.GetSize(); i++ ) {
		ProximityEntry *entry = &objectInfoList.entries[i];
		if ( entry->object != NULL ) {
			ObjectClass *object = entry->object;
			if ( object->IsTypeOf( CT_PROXIMITY_CHECK ) && object->GetContainingSet() == NULL ) {
				object->UpdateNodeOnly();
			}
			UpdateEntryBounds( i );
		}
	}
	SortAxis( 0 );
	SortAxis( 1 );
	SortAxis( 2 );
	CollideTouching();
}

/*
================
ProximityManager::UpdateObject

Moves one object's endpoints to where its extents now are, then sorts the axes.
================
*/
// FUNCTION: STBC 0x005a8420
void ProximityManager::UpdateObject( ObjectClass *object ) {
	for ( int i = 0; i < objectInfoList.GetSize(); i++ ) {
		if ( objectInfoList.entries[i].object == object ) {
			UpdateEntryBounds( i );
			break;
		}
	}
	SortAxis( 0 );
	SortAxis( 1 );
	SortAxis( 2 );
}

/*
================
ProximityManager::UpdateEntryBounds

Moves the object's endpoints on each axis to where its extents now are; an
endpoint index out of range aborts. The later TG build's copy (Tesla_pt.exe
0xAE0C70) checks each index in the loop the same way (0xAE1173-0xAE1231 and
0xAE137C-0xAE1465, after a trace), with axes[i] at each use, as retail at
0x5A84A7-0x5A84B0 and 0x5A84BE-0x5A84CB.
================
*/
// FUNCTION: STBC 0x005a8470
void ProximityManager::UpdateEntryBounds( int index ) {
	NiPoint3 minimum, maximum;
	ProximityEntry *entry = &objectInfoList.entries[index];
	entry->object->GetExtents( &minimum, &maximum );
	for ( int i = 0; i < 3; i++ ) {
		int lower = entry->endpoints[i][0];
		if ( lower < 0 || lower >= axes[i].numEndpoints ) {
			abort();
		}
		axes[i].endpoints[lower].boundValue = minimum[i];
		int upper = entry->endpoints[i][1];
		if ( upper < 0 || upper >= axes[i].numEndpoints ) {
			abort();
		}
		axes[i].endpoints[upper].boundValue = maximum[i];
	}
}

/*
================
ProximityManager::RemoveTouchingPair

Takes the two entries' pair off the touching list when their objects can meet.
================
*/
inline void ProximityManager::RemoveTouchingPair( int indexA, int indexB ) {
	ObjectClass *a = objectInfoList.GetObject( indexA );
	ObjectClass *b = objectInfoList.GetObject( indexB );
	if ( ObjectsInteract( a, b ) ) {
		touching.remove( ProximityPair( a, b ) );
	}
}

/*
================
ProximityManager::SortAxis

Bubbles the axis's endpoints into order. When an upper endpoint passes a lower
one the two objects begin to overlap on that axis; when a lower endpoint passes
an upper one they stop. A pair that overlaps on all three axes and can collide
goes on the list of touching pairs, and comes off it when the overlap ends.
================
*/
// FUNCTION: STBC 0x005a8500
void ProximityManager::SortAxis( int axisIndex ) {
	ProximityAxis &axis = axes[axisIndex];
	int restart = 0;
	bool swapped;
	do {
		swapped = false;
		int i = restart;
		restart = axis.numEndpoints;
		for ( ; i + 1 < axis.numEndpoints; i++ ) {
			if ( axis.endpoints[i].boundValue > axis.endpoints[i + 1].boundValue ) {
				axis.Swap( i, i + 1, &objectInfoList );
				swapped = true;
				if ( axis.endpoints[i + 1].isMin ) {
					if ( !axis.endpoints[i].isMin && axis.endpoints[i].owner != axis.endpoints[i + 1].owner
						&& pairCounts.Decrement( axis.endpoints[i].owner, axis.endpoints[i + 1].owner ) == 2 ) {
						RemoveTouchingPair( axis.endpoints[i].owner, axis.endpoints[i + 1].owner );
					}
				} else if ( axis.endpoints[i].isMin && axis.endpoints[i].owner != axis.endpoints[i + 1].owner
					&& pairCounts.Increment( axis.endpoints[i].owner, axis.endpoints[i + 1].owner ) == 3 ) {
					ObjectClass *a = objectInfoList.GetObject( axis.endpoints[i].owner );
					ObjectClass *b = objectInfoList.GetObject( axis.endpoints[i + 1].owner );
					if ( ObjectsInteract( a, b ) ) {
						touching.push_front( ProximityPair( a, b ) );
					}
				}
				if ( i < restart ) {
					restart = i;
				}
			}
		}
		if ( restart > 0 ) {
			restart--;
		}
	} while ( swapped );
}

/*
================
ProximityManager::CollideTouching
================
*/
// FUNCTION: STBC 0x005a8740
void ProximityManager::CollideTouching( void ) {
	for ( std::list<ProximityPair>::iterator it = touching.begin(); it != touching.end(); ++it ) {
		CollidePair( it->first, it->second );
	}
}

/*
================
ProximityManager::DumpCollisions

Traces each pair of objects in contact; the trace is compiled out of the
release build, leaving the walk.
================
*/
// FUNCTION: STBC 0x005a8770
void ProximityManager::DumpCollisions( void ) {
	std::list<ProximityPair>::iterator it;
	for ( it = touching.begin(); it != touching.end(); ++it ) {
		TGTRACE( ( TGTRACE_TYPE_DEBUG, "%s touching %s\n", ( *it ).first->GetName(), ( *it ).second->GetName() ) );
	}
}

/*
================
ProximityManager::AddCandidate

A binary search by object ID.
================
*/
// FUNCTION: STBC 0x005a8780
void ProximityManager::AddCandidate( ProximityCandidate *candidates, int *numCandidates, ObjectClass *object ) {
	int low = 0;
	int high = *numCandidates;
	while ( low != high ) {
		int middle = ( low + high ) / 2;
		long middleID = candidates[middle].object->GetObjID();
		if ( object->GetObjID() > middleID ) {
			low = middle + 1;
		} else if ( object->GetObjID() < middleID ) {
			high = middle;
		} else {
			candidates[middle].count++;
			break;
		}
	}
	if ( low == high ) {
		memmove( &candidates[low + 1], &candidates[low], ( *numCandidates - low ) * sizeof( ProximityCandidate ) );
		candidates[low].object = object;
		candidates[low].count = 1;
		( *numCandidates )++;
	}
}

/*
================
ProximityManager::CollidePair

The two objects' extents overlap on all three axes: a proximity check looks at
the other object, a torpedo checks whether it hit it, and two damageable objects
collide.
================
*/
// FUNCTION: STBC 0x005a8810
void ProximityManager::CollidePair( ObjectClass *a, ObjectClass *b ) {
	if ( a->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
		( (ProximityCheck *)a )->CheckProximity( b );
		return;
	}
	if ( b->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
		( (ProximityCheck *)b )->CheckProximity( a );
		return;
	}
	if ( a->IsTypeOf( CT_TORPEDO ) || b->IsTypeOf( CT_TORPEDO ) ) {
		Torpedo *torpedo;
		ObjectClass *target;
		if ( a->IsTypeOf( CT_TORPEDO ) ) {
			torpedo = (Torpedo *)a;
			target = b;
		} else {
			torpedo = (Torpedo *)b;
			target = a;
		}
		torpedo->DetectCollision( target );
		return;
	}
	if ( a->IsTypeOf( CT_DAMAGEABLE_OBJECT ) && b->IsTypeOf( CT_DAMAGEABLE_OBJECT ) ) {
		CollideDamageables( (DamageableObject *)a, (DamageableObject *)b );
	}
}

// The squared speed at or below which CollideDamageables counts an object as
// at rest (invented name). A literal, not a const object: retail reads the
// shared 1e-7f constant (0x8942DC) that NiTriShape::NonDegenerateTriangle's
// literal reads too.
#define RESTING_SPEED	1.0e-7f

/*
================
ProximityManager::CollideDamageables

Two damageable objects touch: unless player collisions are off and one is a
player's ship, or neither moves and they didn't touch before, each tests its
model against the other's, and when they hit each takes the collision with
both objects' motion recorded.
================
*/
// FUNCTION: STBC 0x005a88e0
void ProximityManager::CollideDamageables( DamageableObject *a, DamageableObject *b ) {
	if ( !a->CanCollide( b ) ) {
		return;
	}
	bool collisionsEnabled;
	if ( g_kUtopiaModule.IsMultiplayer() ) {
		collisionsEnabled = multiplayerPlayerCollisionsEnabled;
	} else {
		collisionsEnabled = playerCollisionsEnabled;
	}
	if ( !collisionsEnabled ) {
		ShipClass *ship = ShipClass::Cast( a );
		if ( ship != NULL && ship->IsPlayerShip() ) {
			return;
		}
		ship = ShipClass::Cast( b );
		if ( ship != NULL && ship->IsPlayerShip() ) {
			return;
		}
	}
	if ( a->GetVelocity().SqrLength() <= RESTING_SPEED && b->GetVelocity().SqrLength() <= RESTING_SPEED ) {
		if ( a->GetAngularVelocity().SqrLength() <= RESTING_SPEED ) {
			if ( b->GetAngularVelocity().SqrLength() <= RESTING_SPEED && !a->WasTouching( b ) ) {
				return;
			}
		}
	}

	CollisionRecorder recorder;
	if ( a->TestCollision( b, &recorder ) ) {
		CollisionState state;
		state.mass = a->GetMass();
		state.velocity = a->GetVelocity();
		a->SetAngularDirectionType( 1 );
		state.angularVelocity = a->GetAngularVelocity();
		recorder.SetState( 0, state );

		state.mass = b->GetMass();
		state.velocity = b->GetVelocity();
		b->SetAngularDirectionType( 1 );
		state.angularVelocity = b->GetAngularVelocity();
		recorder.SetState( 1, state );

		a->ApplyCollision( &recorder, b, 0 );
		b->ApplyCollision( &recorder, a, 1 );
	}
}

/*
================
ProximityAxis::AddExtent

Puts an object's two endpoints in their places on the axis. The objects
whose extents are open at the lower endpoint, and those whose lower
endpoints fall between the two, now overlap the object on this axis: each
pair's count goes up, and a pair that now overlaps on all three axes and
can collide goes on the touching list.
================
*/
// FUNCTION: STBC 0x005a8cc0
void ProximityAxis::AddExtent( const ProximityEndpoint &lower, const ProximityEndpoint &upper, ProximityPairCounts *counts, ProximityObjectTable *table, std::list<ProximityPair> *touching ) {
	if ( numEndpoints + 2 > capacity )
		Reserve( capacity + ENDPOINT_GROWTH );

	int low = 0;
	int high = numEndpoints;
	while ( low != high ) {
		int middle = ( low + high ) / 2;
		if ( lower.boundValue > endpoints[middle].boundValue )
			low = middle + 1;
		else if ( lower.boundValue < endpoints[middle].boundValue )
			high = middle;
		else {
			low = middle;
			break;
		}
	}
	int lowerIndex = low;
	Insert( lowerIndex, lower, table );

	low = lowerIndex + 1;
	high = numEndpoints;
	while ( low != high ) {
		int middle = ( low + high ) / 2;
		if ( upper.boundValue > endpoints[middle].boundValue )
			low = middle + 1;
		else if ( upper.boundValue < endpoints[middle].boundValue )
			high = middle;
		else {
			low = middle;
			break;
		}
	}
	int upperIndex = low;
	Insert( upperIndex, upper, table );

	// the objects whose extents are open at the lower endpoint
	NiTList<int> open( 2 );
	int i;
	for ( i = 0; i < lowerIndex; i++ ) {
		ProximityEndpoint &endpoint = endpoints[i];
		if ( endpoint.isMin )
			open.AddHead( endpoint.owner );
		else
			open.Remove( endpoint.owner );
	}

	int entry = lower.owner;
	for ( NiTListIterator pos = open.GetHeadPos(); pos != 0; pos = open.GetNextPos( pos ) ) {
		int other = open.Get( pos );
		if ( counts->Increment( other, entry ) == 3 ) {
			ObjectClass *a = table->GetObject( entry );
			ObjectClass *b = table->GetObject( other );
			if ( ProximityManager::ObjectsInteract( a, b ) )
				touching->push_front( ProximityPair( a, b ) );
		}
	}

	// the objects whose lower endpoints fall inside the extent
	if ( upperIndex - lowerIndex - 1 > 0 ) {
		for ( i = lowerIndex + 1; i < upperIndex; i++ ) {
			if ( endpoints[i].isMin ) {
				int other = endpoints[i].owner;
				if ( counts->Increment( entry, other ) == 3 ) {
					ObjectClass *a = table->GetObject( entry );
					ObjectClass *b = table->GetObject( other );
					if ( ProximityManager::ObjectsInteract( a, b ) )
						touching->push_front( ProximityPair( a, b ) );
				}
			}
		}
	}
}

/*
================
ProximityAxis::Insert

Puts the endpoint at index, moving the ones after it up.
================
*/
// FUNCTION: STBC 0x005a90a0
void ProximityAxis::Insert( int index, const ProximityEndpoint &endpoint, ProximityObjectTable *table ) {
	if ( index < numEndpoints ) {
		memmove( &endpoints[index + 1], &endpoints[index], ( numEndpoints - index ) * sizeof( ProximityEndpoint ) );
	}
	numEndpoints++;
	endpoints[index] = endpoint;
	for ( ; index < numEndpoints; index++ ) {
		UpdateEntry( index, table );
	}
}

/*
================
ProximityAxis::Remove

Takes out the endpoints at lower and upper (lower < upper), moving the ones after them down.
================
*/
// FUNCTION: STBC 0x005a9120
void ProximityAxis::Remove( int lower, int upper, ProximityObjectTable *table ) {
	if ( upper - lower - 1 > 0 ) {
		memmove( &endpoints[lower], &endpoints[lower + 1], ( upper - lower - 1 ) * sizeof( ProximityEndpoint ) );
	}
	memmove( &endpoints[upper - 1], &endpoints[upper + 1], ( numEndpoints - upper - 1 ) * sizeof( ProximityEndpoint ) );
	numEndpoints -= 2;
	for ( int i = lower; i < numEndpoints; i++ ) {
		UpdateEntry( i, table );
	}
}

/*
================
ProximityAxis::RemoveAt

Takes out the endpoint at index, moving the ones after it down (invented
name; nothing in retail calls it).
================
*/
// FUNCTION: STBC 0x005a91b0
void ProximityAxis::RemoveAt( int index ) {
	numEndpoints--;
	if ( index < numEndpoints ) {
		memmove( &endpoints[index], &endpoints[index + 1], ( numEndpoints - index ) * sizeof( ProximityEndpoint ) );
	}
}

/*
================
ProximityAxis::UpdateEntry

Tells the entry of the object whose endpoint is at index where the endpoint now is.
================
*/
// FUNCTION: STBC 0x005a91f0
void ProximityAxis::UpdateEntry( int index, ProximityObjectTable *table ) {
	if ( endpoints[index].isMin ) {
		table->entries[endpoints[index].owner].endpoints[axis][0] = index;
	} else {
		table->entries[endpoints[index].owner].endpoints[axis][1] = index;
	}
}

/*
================
ProximityAxis::Swap
================
*/
// FUNCTION: STBC 0x005a9250
void ProximityAxis::Swap( int a, int b, ProximityObjectTable *table ) {
	ProximityEndpoint temp = endpoints[a];
	endpoints[a] = endpoints[b];
	endpoints[b] = temp;
	UpdateEntry( a, table );
	UpdateEntry( b, table );
}

/*
================
ProximityAxis::Reserve

Makes room for capacity endpoints, keeping the ones it holds.
================
*/
// FUNCTION: STBC 0x005a92e0
void ProximityAxis::Reserve( int newCapacity ) {
	if ( capacity == 0 ) {
		endpoints = (ProximityEndpoint *)operator new( newCapacity * sizeof( ProximityEndpoint ) );
		capacity = newCapacity;
		return;
	}
	ProximityEndpoint *block = (ProximityEndpoint *)operator new( newCapacity * sizeof( ProximityEndpoint ) );
	memcpy( block, endpoints, numEndpoints * sizeof( ProximityEndpoint ) );
	delete endpoints;
	capacity = newCapacity;
	endpoints = block;
}

/*
================
ProximityPair::ProximityPair
================
*/
// FUNCTION: STBC 0x005a9360
ProximityPair::ProximityPair( ObjectClass *a, ObjectClass *b ) {
	if ( a->GetObjID() < b->GetObjID() ) {
		first = a;
		second = b;
	} else {
		first = b;
		second = a;
	}
}

/*
================
ProximityPair::operator==
================
*/
// FUNCTION: STBC 0x005a9390 ??8ProximityPair@@QBE_NABU0@@Z
bool ProximityPair::operator==( const ProximityPair &other ) const {
	return first->GetObjID() == other.first->GetObjID() && second->GetObjID() == other.second->GetObjID();
}

/*
================
ProximityPair::operator>

By the first objects' IDs, then the second ones' (nothing in retail calls
it, nor operator<).
================
*/
// FUNCTION: STBC 0x005a93d0 ??OProximityPair@@QBE_NABU0@@Z
bool ProximityPair::operator>( const ProximityPair &other ) const {
	if ( first->GetObjID() == other.first->GetObjID() && second->GetObjID() > other.second->GetObjID() ) {
		return true;
	}
	return first->GetObjID() > other.first->GetObjID();
}

/*
================
ProximityPair::operator<
================
*/
// FUNCTION: STBC 0x005a9410 ??MProximityPair@@QBE_NABU0@@Z
bool ProximityPair::operator<( const ProximityPair &other ) const {
	if ( first->GetObjID() == other.first->GetObjID() && second->GetObjID() < other.second->GetObjID() ) {
		return true;
	}
	return first->GetObjID() < other.first->GetObjID();
}

/*
================
ProximityObjectTable::ProximityObjectTable
================
*/
// FUNCTION: STBC 0x005a9450
ProximityObjectTable::ProximityObjectTable( void ) {
	numAllocated = 0x80;
	entries = new ProximityEntry[numAllocated];
	memset( entries, 0, numAllocated * sizeof( ProximityEntry ) );
}

/*
================
ProximityObjectTable::~ProximityObjectTable

A proximity check in the table is deleted with it.
================
*/
// FUNCTION: STBC 0x005a94d0
ProximityObjectTable::~ProximityObjectTable( void ) {
	for ( int i = 0; i < numAllocated; i++ ) {
		ProximityCheck *check = (ProximityCheck *)entries[i].object;
		if ( check != NULL && check->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
			check->SetManager( NULL );
			check->RemoveAndDelete();
		}
		entries[i].object = NULL;
	}
	delete entries;
}

/*
================
ProximityObjectTable::Add

Puts the object in the first free entry, growing the table by 0x20 entries
when there is none; returns the entry's index.
================
*/
// FUNCTION: STBC 0x005a9530
int ProximityObjectTable::Add( ObjectClass *object ) {
	int index;
	for ( index = 0; index < numAllocated; index++ ) {
		if ( entries[index].object == NULL ) {
			break;
		}
	}
	if ( index >= numAllocated ) {
		ProximityEntry *block = new ProximityEntry[numAllocated + 0x20];
		memcpy( block, entries, numAllocated * sizeof( ProximityEntry ) );
		memset( block + numAllocated, 0, 0x20 * sizeof( ProximityEntry ) );
		delete entries;
		entries = block;
		numAllocated += 0x20;
	}
	entries[index].object = object;
	return index;
}

/*
================
ProximityObjectTable::FindIndex

The index of the object's entry, or -1.
================
*/
// FUNCTION: STBC 0x005a9610
int ProximityObjectTable::FindIndex( ObjectClass *object ) {
	for ( int i = 0; i < numAllocated; i++ ) {
		if ( entries[i].object == object ) {
			return i;
		}
	}
	return -1;
}

/*
================
ProximityObjectTable::Remove

Empties the entry. The proximity checks attached to its object go too, and a
proximity check itself is deleted.
================
*/
// FUNCTION: STBC 0x005a9640
void ProximityObjectTable::Remove( int index, ProximityManager *manager ) {
	ObjectClass *object = entries[index].object;
	for ( int i = 0; i < numAllocated; i++ ) {
		ObjectClass *other = entries[i].object;
		if ( other != NULL && other->IsTypeOf( CT_PROXIMITY_CHECK ) && object->IsObjectAttached( other ) ) {
			manager->RemoveObject( other );
		}
	}
	if ( object->IsTypeOf( CT_PROXIMITY_CHECK ) ) {
		ProximityCheck *check = (ProximityCheck *)object;
		check->SetManager( NULL );
		check->RemoveAndDelete();
	}
	entries[index].object = NULL;
}

/*
================
ProximityPairCounts::ProximityPairCounts
================
*/
// FUNCTION: STBC 0x005a9720
ProximityPairCounts::ProximityPairCounts( int n ) {
	numEntries = n;
	numBytes = ( n - 1 ) * n / 2;
	counts = (char *)operator new( numBytes );
	memset( counts, 0, numBytes );
}

/*
================
ProximityPairCounts::~ProximityPairCounts
================
*/
// FUNCTION: STBC 0x005a9760
ProximityPairCounts::~ProximityPairCounts( void ) {
	delete counts;
}

/*
================
ProximityPairCounts::Resize

Makes room for the pairs of numEntries entries, keeping the counts.
================
*/
// FUNCTION: STBC 0x005a9770
void ProximityPairCounts::Resize( int newEntries ) {
	numEntries = newEntries;
	int newCounts = ( newEntries - 1 ) * newEntries / 2;
	char *block = counts;
	if ( numBytes < newCounts ) {
		block = (char *)operator new( newCounts );
		memcpy( block, counts, numBytes );
		memset( block + numBytes, 0, newCounts - numBytes );
	} else if ( newCounts < numBytes ) {
		block = (char *)operator new( newCounts );
		memcpy( block, counts, newCounts );
	}
	delete counts;
	numBytes = newCounts;
	counts = block;
}

/*
================
ProximityPairCounts::Decrement
================
*/
// FUNCTION: STBC 0x005a9820
int ProximityPairCounts::Decrement( int a, int b ) {
	int index = PairIndex( a, b );
	counts[index]--;
	return counts[index];
}

/*
================
ProximityPairCounts::Increment
================
*/
// FUNCTION: STBC 0x005a9850
int ProximityPairCounts::Increment( int a, int b ) {
	int index = PairIndex( a, b );
	counts[index]++;
	return counts[index];
}
/*
================
ProximityManager::SetMultiplayerPlayerCollisionsEnabled

The host sets whether the players' ships collide with each other and tells
the other players.
================
*/
// FUNCTION: STBC 0x005a9880
void ProximityManager::SetMultiplayerPlayerCollisionsEnabled( bool enabled ) {
	TGNetwork *network = g_kUtopiaModule.GetNetwork();
	if ( network != NULL && network->IsHost() ) {
		multiplayerPlayerCollisionsEnabled = enabled;

		TGMessage *message = new TGMessage;
		message->SetGuaranteed( true );

		TGBufferStream stream;
		char buffer[4];
		stream.AttachBuffer( buffer, sizeof( buffer ) );
		stream.WriteChar( COLLISION_ENABLED_MESSAGE );
		stream.WriteBool( enabled );
		message->SetData( buffer, stream.GetPos() );
		network->SendTGMessageToGroup( "NoMe", message );
	}
}

/*
================
ProximityPairCounts::PairIndex

The place of the pair a, b in the triangle of pairs.
================
*/
// FUNCTION: STBC 0x005a9970
int ProximityPairCounts::PairIndex( int a, int b ) {
	if ( a > b ) {
		return ( a - 1 ) * a / 2 + b;
	}
	return ( b - 1 ) * b / 2 + a;
}

/*
================
ProximityPairCounts::GetPair

The pair at the place in the triangle of pairs, PairIndex the other way
round: b the larger entry, a the smaller (invented name; nothing in retail
calls it).
================
*/
// FUNCTION: STBC 0x005a99a0
void ProximityPairCounts::GetPair( int index, int *a, int *b ) {
	*a = -1;
	*b = 1;
	for ( ;; ) {
		int rowStart = ( *b - 1 ) * *b / 2;
		if ( index >= rowStart && index <= rowStart + *b - 1 ) {
			*a = index - rowStart;
			return;
		}
		( *b )++;
	}
}

/*
================
ProximityManager::Serialize

Writes the proximity checks that are in no set to the stream, between two
markers; false when one fails.
================
*/
// FUNCTION: STBC 0x005a9a20
bool ProximityManager::Serialize( TGStream *stream ) {
	for ( int i = 0; i < objectInfoList.GetSize(); i++ ) {
		ProximityEntry entry = objectInfoList.entries[i];
		ObjectClass *object = entry.object;
		if ( object != NULL && object->IsTypeOf( CT_PROXIMITY_CHECK ) && object->GetContainingSet() == NULL ) {
			stream->WriteBool( true );
			if ( !object->Serialize( stream ) ) {
				return false;
			}
		}
	}
	stream->WriteBool( false );
	return true;
}
