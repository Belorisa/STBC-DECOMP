/*
===============================================================================

	NiTSimpleMultArray.h

	NiSurface's growable multiple array: setCount arrays of plain elements
	in one heap block, each with room for maxSize elements and its own used
	count, all growing together. NiBezierPatch keeps its tessellated texture
	coordinates in one, an array of NiPoint2 per texture set.

	Names: NiTSimpleMultArray and its members base and sizes are the SDK's
	debug build's (AnimOnly.exe asserts uiMaxSize > 0, m_auiSize and m_pBase
	at NiSurface\NiTSimpleMultArray.inl lines 21, 27 and 31 in the NiPoint2
	instance's constructor, 0x4D4D80, and m_pBase and m_auiSize at lines 114
	and 117 in 0x4DA1D0, retail's Unknown83A680). The other member names
	follow NiTSimpleArray's; Unknown83A680's is open.

	Evidence: NiBezierPatch's buffer allocation (0x832C30) builds the
	NiPoint2 instance (0x18 bytes, vtable 0x89A958) when the patch has
	texture coordinates; the destructor (0x834B60) frees the counts, then
	the elements. Add (0x850D50) appends to one array and Realloc (0x850EC0)
	moves every array into a larger block. Retail keeps the NiBezierCylinder
	unit's out-of-line copies (its slot 41 calls Add); the evaluators' unit
	emits the same bodies.

===============================================================================
*/

#ifndef __NITSIMPLEMULTARRAY_H__
#define __NITSIMPLEMULTARRAY_H__

#include <string.h>

// FUNCTION: STBC 0x834B60 ??_G?$NiTSimpleMultArray@VNiPoint2@@@@UAEPAXI@Z @netimmerse/NiBezierPatch
template <class T> class NiTSimpleMultArray {
public:
							// as its debug copy (AnimOnly.exe 0x4D4D80, NiTSimpleMultArray.inl)
							NiTSimpleMultArray( unsigned int setCount_, unsigned int maxSize_, unsigned int growBy_ ) {
								assert( maxSize_ > 0 );
								setCount = setCount_;
								maxSize = maxSize_;
								growBy = growBy_;
								sizes = new unsigned int[setCount];
								assert( sizes );
								memset( sizes, 0, setCount * sizeof( unsigned int ) );
								base = new T[maxSize * setCount];
								assert( base );
							}
	virtual					~NiTSimpleMultArray() { delete [] sizes; delete [] base; }

	T *						GetBase() const { return base; }
	// the element at the index of the array
	// (out of line at 0x83A520, the NiBezierTriangle2 unit's copy)
	// FUNCTION: STBC 0x83A520 ?GetAt@?$NiTSimpleMultArray@VNiPoint2@@@@QBE?AVNiPoint2@@II@Z @netimmerse/NiBezierTriangle2
	T						GetAt( unsigned int set, unsigned int index ) const { return base[set * maxSize + index]; }
	// appends the element to the array and returns its index there
	unsigned int			Add( unsigned int set, T item );
	// moves the arrays into blocks of newMaxSize (Gamebryo lineage name)
	void					Realloc( unsigned int newMaxSize );
	// TODO identity: takes setCount_ arrays (keeping the count when it is 0)
	// and allocates every array anew, empty
	// (out of line at 0x83A680, the NiBezierTriangle2 unit's copy)
	// FUNCTION: STBC 0x83A680 ?Unknown83A680@?$NiTSimpleMultArray@VNiPoint2@@@@QAEXI@Z @netimmerse/NiBezierTriangle2
	void					Unknown83A680( unsigned int setCount_ ) {
								if ( setCount_ ) {
									setCount = setCount_;
								}
								delete [] base;
								base = new T[setCount * maxSize];
								delete [] sizes;
								sizes = new unsigned int[setCount];
								memset( sizes, 0, setCount * sizeof( unsigned int ) );
							}

protected:
	T *						base;			// setCount blocks of maxSize elements
	unsigned int			setCount;
	unsigned int			maxSize;		// elements each array has room for
	unsigned int *			sizes;			// the used elements per array
	unsigned int			growBy;			// 2, as NiTSimpleArray's
};

/*
================
NiTSimpleMultArray::Add
================
*/
// FUNCTION: STBC 0x850D50 ?Add@?$NiTSimpleMultArray@VNiPoint2@@@@QAEIIVNiPoint2@@@Z @netimmerse/NiBezierCylinder
template <class T> inline unsigned int NiTSimpleMultArray<T>::Add( unsigned int set, T item ) {
	while ( sizes[set] >= maxSize ) {
		Realloc( sizes[set] * growBy );
	}
	base[set * maxSize + sizes[set]] = item;
	return sizes[set]++;
}

/*
================
NiTSimpleMultArray::Realloc

Moves each array into a block of newMaxSize elements, unless that is the
current size or would not hold the first array.
================
*/
// FUNCTION: STBC 0x850EC0 ?Realloc@?$NiTSimpleMultArray@VNiPoint2@@@@QAEXI@Z @netimmerse/NiBezierCylinder
template <class T> inline void NiTSimpleMultArray<T>::Realloc( unsigned int newMaxSize ) {
	// BUG: only the first array's count is checked; a newMaxSize below a
	// later array's count overruns that array's new block in the copy
	if ( newMaxSize != maxSize && newMaxSize >= sizes[0] ) {
		unsigned int oldMaxSize = maxSize;
		maxSize = newMaxSize;
		T *oldBase = base;
		base = new T[setCount * maxSize];
		for ( unsigned int i = 0; i < setCount; i++ ) {
			memcpy( base + i * maxSize, oldBase + i * oldMaxSize, sizes[i] * sizeof( T ) );
		}
		delete [] oldBase;
	}
}

#endif /* !__NITSIMPLEMULTARRAY_H__ */
