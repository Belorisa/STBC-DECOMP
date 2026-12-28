/*
===============================================================================

	NiVisibilityMatrix.h

	Puts a set of items in an order that respects a pairwise comparison:
	each pair the comparison orders becomes an edge, and the items are
	taken off the graph one without incoming edges at a time. A cycle is
	broken at the item with the fewest incoming and most outgoing edges.
	The class and method names, the item type and the comparison's are
	DamageTool.exe's (NiVisibilityMatrix's constructor 0x475A30, SortItems,
	ComputeMatrix and TraverseMatrix take NiBoxSortableItem **, the
	comparison NiBoxSortableItem *, NiBoxSortableItem *, void *). The
	members at 0x8-0x14 are named by AnimOnly.exe's asserts in
	NiMain\NiVisibilityMatrix.cpp (the constructor 0x466AD0: m_pMatrix,
	m_pNumBehind, m_pNumDepend and m_pUnsorted at 0x466B12-0x466BC0; the
	resize 0x466C3E); the file name is AnimOnly's too. maxItems, maxEdges
	and the typedef are invented.

	Evidence: NiClusterSorter builds one at 0x1C for 0x10 items (0x8257F0:
	the size, its square, and four heap blocks: the square edge matrix and
	three arrays of the size) and destroys it (0x825840). Its cluster order
	(0x822BD0) calls 0x825870 with a cluster's entries, their count, the
	depth comparison (0x822C60) and the camera's eye. 0x825870 grows the
	blocks, then builds the graph (0x825910) and orders the items
	(0x825A70), which returns whether it had to break a cycle.

===============================================================================
*/

#ifndef __NIVISIBILITYMATRIX_H__
#define __NIVISIBILITYMATRIX_H__

class NiBoxSortableItem;

// orders a and b: negative when a goes first, positive when b does, zero
// when either order will do
typedef int ( *NiTopologicalCompare )( NiBoxSortableItem *a, NiBoxSortableItem *b, void *data );

class NiVisibilityMatrix {
public:
							NiVisibilityMatrix( int maxItems_ );
							~NiVisibilityMatrix();

	// reorders the items in place; true when a cycle had to be broken
	bool					SortItems( NiBoxSortableItem **items, int count, NiTopologicalCompare compare, void *data );

protected:
	void					ComputeMatrix( NiBoxSortableItem **items, int count, NiTopologicalCompare compare, void *data );
	bool					TraverseMatrix( NiBoxSortableItem **items, int count );

	int						maxItems;		// the arrays' size
	int						maxEdges;		// maxItems squared, the matrix's size
	char *					matrix;			// count by count: matrix[from * count + to], 1 for an edge
	int *					numBehind;		// per item, the edges into it; -1 once taken
	int *					numDepend;		// per item, the edges out of it
	NiBoxSortableItem **	unsorted;		// the items while they are ordered
};

#endif /* !__NIVISIBILITYMATRIX_H__ */
