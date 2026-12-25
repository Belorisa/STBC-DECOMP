/*
===============================================================================

	NiBezierHash.h

	The Bezier tessellators' map from a point of the parameter grid to the
	index of the vertex made for it, so that the triangles meeting at a
	point share its vertex. An entry holds while its stamp is the hash's;
	NextStamp empties the whole table at once by moving to a new stamp,
	skipping 0.

	Names: NiBezierHash and its member hashTable are the SDK's debug build's
	(AnimOnly.exe 0x4D4A50, the constructor, asserts m_pHashTable at
	NiSurface\NiBezierHash.inl line 21). That constructor sets the stamp to
	1, allocates 0x40000 bytes (one 4-byte entry per unsigned short grid
	index) and zeroes them; retail never builds a hash (see
	NiBezierPatch.h), so it has no copy. The member functions' names, the
	stamp's and the entry's are invented.

	Evidence: the tessellators reach it through the static pointer at 0x9B2F80,
	bump the word at 0x04 (wrapping to 1) and store a value word and the
	stamp word into 4-byte entries; Get is out of line in the
	NiBezierTriangle unit (0x838D90) and Set in the NiBezierCylinder unit
	(0x850D20); the static destructor (0x8324D0) frees the table, then the
	hash.

===============================================================================
*/

#ifndef __NIBEZIERHASH_H__
#define __NIBEZIERHASH_H__

class NiBezierHash {
public:
							~NiBezierHash() { delete [] hashTable; }

	// the vertex cached for the grid point, when it was set under the
	// current stamp
	// index is const: converting the caller's grid point to it is the one step
	// that costs the callers' inline budgets a unit a call and leaves no
	// instruction, which NiBezierTriangle::Refine, NiBezierRectangle::Refine
	// and NiBezierCylinder::RefineStrip show; the points and the parameter are
	// unsigned short in the debug copies (AnimOnly.exe 0x4E92DD, 0x4F4301,
	// 0x4DFD51)
	// (out of line at 0x838D90, the NiBezierTriangle unit's copy)
	// FUNCTION: STBC 0x838D90 ?Get@NiBezierHash@@QAE_NGAAG@Z @netimmerse/NiBezierTriangle
	bool					Get( const unsigned short index, unsigned short &value ) {
								if ( hashTable[index].stamp != stamp ) {
									return false;
								}
								value = hashTable[index].value;
								return true;
							}
	// whether the grid point has a vertex under the current stamp
	bool					IsSet( unsigned short index ) const { return hashTable[index].stamp == stamp; }
	// (out of line at 0x850D20, the NiBezierCylinder unit's copy)
	// FUNCTION: STBC 0x850D20 ?Set@NiBezierHash@@QAEXGG@Z @netimmerse/NiBezierCylinder
	void					Set( unsigned short index, unsigned short value ) {
								hashTable[index].value = value;
								hashTable[index].stamp = stamp;
							}
	// empties the table
	void					NextStamp() {
								if ( ++stamp == 0 ) {
									stamp = 1;
								}
							}

protected:
	struct Entry {
		unsigned short		value;		// the vertex index
		unsigned short		stamp;		// the hash's stamp when it was set
	};

	Entry *					hashTable;	// one per grid point
	unsigned short			stamp;
};

#endif /* !__NIBEZIERHASH_H__ */
