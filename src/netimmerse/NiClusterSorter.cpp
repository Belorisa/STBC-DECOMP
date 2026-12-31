// NiClusterSorter.cpp -- the cluster sort behind NiClusterAccumulator

#include "NiRTLib.h"
#include <assert.h>
#include <stdlib.h>

#include "NiCamera.h"
#include "NiClusterSorter.h"
#include "NiSortedObject.h"
#include "NiNode.h"
#include "NiDynamicEffect.h"

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x00822e30 _$E170
// FUNCTION: STBC 0x00822dd0 _$E17
// FUNCTION: STBC 0x00822df0 _$E15
// FUNCTION: STBC 0x00822e00 _$E23
// FUNCTION: STBC 0x00822e20 _$E21

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00822e50 _$E72
// FUNCTION: STBC 0x00822e60 _$E76
// FUNCTION: STBC 0x00822e70 _$E80
// FUNCTION: STBC 0x00822e80 _$E84
// FUNCTION: STBC 0x00822e90 _$E88
// FUNCTION: STBC 0x00822ea0 _$E94
// FUNCTION: STBC 0x00822eb0 _$E98
// FUNCTION: STBC 0x00822ec0 _$E109
// FUNCTION: STBC 0x00822ed0 _$E123
// FUNCTION: STBC 0x00822ee0 _$E128
// FUNCTION: STBC 0x00822ef0 _$E137
// FUNCTION: STBC 0x00822f00 _$E141
// FUNCTION: STBC 0x00822f10 _$E148
// FUNCTION: STBC 0x00822f20 _$E155

/*
================
NiClusterSorter::NiClusterSorter
================
*/
// FUNCTION: STBC 0x822580
NiClusterSorter::NiClusterSorter( NiCamera *camera_ ) : camera( camera_ ), clusterOrder( 16 ) {
	entryCount = 0;
	entryMax = 0;
	items = 0;
	flags = 0;
}

/*
================
NiClusterSorter::~NiClusterSorter
================
*/
// FUNCTION: STBC 0x822610
NiClusterSorter::~NiClusterSorter() {
	delete [] items;
	delete [] flags;
}

/*
================
NiClusterSorter::SortNewList

Boxes the objects in the camera's view and orders them. The whole list
starts as one cluster; each axis in turn sorts the clusters and splits them
where the boxes stop overlapping, and each final cluster is put in drawing
order.
================
*/
// FUNCTION: STBC 0x822690
void NiClusterSorter::SortNewList( NiTList<NiDrawableItem *> *objects ) {
	entryCount = objects->GetSize();
	if ( !entryCount ) {
		return;
	}

	if ( entryCount > entryMax ) {
		delete [] items;
		delete [] flags;
		entryMax = entryCount;
		items = new NiBoxSortableItem *[entryMax];
		assert( items );
		flags = new int[entryMax];
		assert( flags );
	}

	NiTListIterator pos = objects->GetHeadPos();
	for ( int i = 0; i < entryCount; i++ ) {
		NiDrawableItem *object = objects->GetNext( pos );
		NiBoxSortableItem *entry = new( "UNKNOWN", 0 ) NiBoxSortableItem;
		assert( entry );
		entry->unknown20 = false;
		entry->object = object;
		camera->ScreenSpaceBoundDrawable( object, entry->min, entry->max );
		items[i] = entry;
		flags[i] = 0;
	}
	flags[0] = entryCount;

	SortClustersZ();
	ClusterZ();
	SortClustersY();
	ClusterY();
	SortClustersX();
	ClusterX();
	SortClustersTiebreaker();
}

/*
================
NiClusterSorter::BrowseSortedDrawables
================
*/
// FUNCTION: STBC 0x822830
void NiClusterSorter::BrowseSortedDrawables() {
	iterator = entryCount;
}

/*
================
NiClusterSorter::GetNextDrawable

The objects from the last entry to the first; NULL after the first.
================
*/
// FUNCTION: STBC 0x822840
NiDrawableItem *NiClusterSorter::GetNextDrawable() {
	return iterator ? items[--iterator]->object : 0;
}

/*
================
NiClusterSorter::FinishedWithList
================
*/
// FUNCTION: STBC 0x822860
void NiClusterSorter::FinishedWithList() {
	NiBoxSortableItem **entry = items;
	for ( int i = 0; i < entryCount; i++ ) {
		delete *entry;
		*entry++ = 0;
	}
}

/*
================
NiClusterSorter::ClusterX

Within each cluster, sorted by the box minimum's x, a new cluster starts at
the first box that lies wholly to the right of the boxes before it.
================
*/
// FUNCTION: STBC 0x8228A0
void NiClusterSorter::ClusterX() {
	int clusterEnd = flags[0];
	int start = 0;
	while ( start < entryCount ) {
		float maxX = items[start]->max.x;
		int i;
		for ( i = start + 1; i < clusterEnd; i++ ) {
			if ( items[i]->min.x <= maxX ) {
				float boxMax = items[i]->max.x;
				if ( boxMax > maxX ) {
					maxX = boxMax;
				}
			} else {
				break;
			}
		}
		flags[start] = i - start;
		start = i;
		if ( entryCount == start ) {
			break;
		}
		if ( clusterEnd == start ) {
			clusterEnd = start + flags[start];
		}
	}
}

/*
================
NiClusterSorter::ClusterY
================
*/
// FUNCTION: STBC 0x822930
void NiClusterSorter::ClusterY() {
	int clusterEnd = flags[0];
	int start = 0;
	while ( start < entryCount ) {
		float maxY = items[start]->max.y;
		int i;
		for ( i = start + 1; i < clusterEnd; i++ ) {
			if ( items[i]->min.y <= maxY ) {
				float boxMax = items[i]->max.y;
				if ( boxMax > maxY ) {
					maxY = boxMax;
				}
			} else {
				break;
			}
		}
		flags[start] = i - start;
		start = i;
		if ( entryCount == start ) {
			break;
		}
		if ( clusterEnd == start ) {
			clusterEnd = start + flags[start];
		}
	}
}

/*
================
NiClusterSorter::ClusterZ
================
*/
// FUNCTION: STBC 0x8229C0
void NiClusterSorter::ClusterZ() {
	int clusterEnd = flags[0];
	int start = 0;
	while ( start < entryCount ) {
		float maxZ = items[start]->max.z;
		int i;
		for ( i = start + 1; i < clusterEnd; i++ ) {
			if ( items[i]->min.z <= maxZ ) {
				float boxMax = items[i]->max.z;
				if ( boxMax > maxZ ) {
					maxZ = boxMax;
				}
			} else {
				break;
			}
		}
		flags[start] = i - start;
		start = i;
		if ( entryCount == start ) {
			break;
		}
		if ( clusterEnd == start ) {
			clusterEnd = start + flags[start];
		}
	}
}

/*
================
NiClusterSorter::XMinCompare

The qsort comparison of two entries by their box minimum's x.
================
*/
// FUNCTION: STBC 0x822A50
int NiClusterSorter::XMinCompare( const void *a, const void *b ) {
	float xA = ( *(NiBoxSortableItem **)a )->min.x;
	float xB = ( *(NiBoxSortableItem **)b )->min.x;
	return ( xA < xB ) ? -1 : ( ( xA > xB ) ? 1 : 0 );
}

/*
================
NiClusterSorter::YMinCompare
================
*/
// FUNCTION: STBC 0x822A90
int NiClusterSorter::YMinCompare( const void *a, const void *b ) {
	float yA = ( *(NiBoxSortableItem **)a )->min.y;
	float yB = ( *(NiBoxSortableItem **)b )->min.y;
	return ( yA < yB ) ? -1 : ( ( yA > yB ) ? 1 : 0 );
}

/*
================
NiClusterSorter::ZMinCompare
================
*/
// FUNCTION: STBC 0x822AD0
int NiClusterSorter::ZMinCompare( const void *a, const void *b ) {
	float zA = ( *(NiBoxSortableItem **)a )->min.z;
	float zB = ( *(NiBoxSortableItem **)b )->min.z;
	return ( zA < zB ) ? -1 : ( ( zA > zB ) ? 1 : 0 );
}

/*
================
NiClusterSorter::SortClustersX
================
*/
// FUNCTION: STBC 0x822B10
void NiClusterSorter::SortClustersX() {
	NiBoxSortableItem **cluster = items;
	int *size = flags;
	int *end = flags + entryCount;
	while ( size < end ) {
		int count = *size;
		qsort( cluster, count, sizeof( NiBoxSortableItem * ), XMinCompare );
		cluster += count;
		size += count;
	}
}

/*
================
NiClusterSorter::SortClustersY
================
*/
// FUNCTION: STBC 0x822B50
void NiClusterSorter::SortClustersY() {
	NiBoxSortableItem **cluster = items;
	int *size = flags;
	int *end = flags + entryCount;
	while ( size < end ) {
		int count = *size;
		qsort( cluster, count, sizeof( NiBoxSortableItem * ), YMinCompare );
		cluster += count;
		size += count;
	}
}

/*
================
NiClusterSorter::SortClustersZ
================
*/
// FUNCTION: STBC 0x822B90
void NiClusterSorter::SortClustersZ() {
	NiBoxSortableItem **cluster = items;
	int *size = flags;
	int *end = flags + entryCount;
	while ( size < end ) {
		int count = *size;
		qsort( cluster, count, sizeof( NiBoxSortableItem * ), ZMinCompare );
		cluster += count;
		size += count;
	}
}

/*
================
NiClusterSorter::SortClustersTiebreaker
================
*/
// FUNCTION: STBC 0x822BD0
void NiClusterSorter::SortClustersTiebreaker() {
	const NiPoint3 *eye = &camera->GetWorldLocation();
	for ( int start = 0; start < entryCount; ) {
		int size = flags[start];
		if ( size > 1 ) {
			if ( size == 2 ) {
				if ( Comparator( items[start], items[start + 1], (void *)eye ) == 1 ) {
					NiBoxSortableItem *entry = items[start];
					items[start] = items[start + 1];
					items[start + 1] = entry;
				}
			} else {
				clusterOrder.SortItems( &items[start], size, Comparator, (void *)eye );
			}
		}
		start += size;
	}
}

/*
================
NiClusterSorter::Comparator

Orders two entries for drawing, for the topological sort: zero when their
screen boxes do not overlap, negative when a is drawn after b. Boxes apart
in depth go by depth; otherwise the eye's side of the plane between the two
world bounds decides.
================
*/
// FUNCTION: STBC 0x822C60
int NiClusterSorter::Comparator( NiBoxSortableItem *entryA, NiBoxSortableItem *entryB, void *data ) {
	const NiPoint3 &eye = *(const NiPoint3 *)data;

	if ( entryA->max.x < entryB->min.x || entryB->max.x < entryA->min.x
		|| entryA->max.y < entryB->min.y || entryB->max.y < entryA->min.y ) {
		return 0;
	}
	if ( entryA->max.z < entryB->min.z ) {
		return -1;
	}
	if ( entryB->max.z < entryA->min.z ) {
		return 1;
	}

	const NiBound &boundA = entryA->object->GetGeometry()->GetWorldBound();
	const NiBound &boundB = entryB->object->GetGeometry()->GetWorldBound();
	float t;
	if ( boundA.GetRadius() == 0.0f && boundB.GetRadius() == 0.0f ) {
		t = 1.0f;
	} else {
		t = boundB.GetRadius() / ( boundA.GetRadius() + boundB.GetRadius() );
	}
	NiPoint3 diff = boundA.GetCenter() - boundB.GetCenter();
	NiPoint3 toEye = eye - t * diff - boundB.GetCenter();	// (name invented; a local in AnimOnly.exe 0x45CF57)
	return ( diff * toEye > 0.0f ) ? -1 : 1;
}
