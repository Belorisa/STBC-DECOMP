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
	and 117 in 0x4DA1D0, retail's Reset). The other member names
	follow NiTSimpleArray's; Reset's is invented.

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
							NiTSimpleMultArray( unsigned int setCount_, unsigned int maxSize_, unsigned int growBy_ );
	virtual					~NiTSimpleMultArray();

	// where the array starts (AnimOnly.exe 0x4D4CC0, called by
	// NiBezierPatch::Tessellate with 0; name after NiTSimpleArray's)
	T *						GetBase( unsigned int set ) const { return &base[set * maxSize]; }
	// the element at the index of the array
	// (out of line at 0x83A520, the NiBezierTriangle2 unit's copy)
	// FUNCTION: STBC 0x83A520 ?GetAt@?$NiTSimpleMultArray@VNiPoint2@@@@QBE?AVNiPoint2@@II@Z @netimmerse/NiBezierTriangle2
	T						GetAt( unsigned int set, unsigned int index ) const { return base[set * maxSize + index]; }
	// appends the element to the array and returns its index there
	unsigned int			Add( unsigned int set, T item );
	// moves the arrays into blocks of newMaxSize (Gamebryo lineage name)
	void					Realloc( unsigned int newMaxSize );
	// takes setCount_ arrays (keeping the count when it is 0) and allocates
	// every array anew, empty (name invented)
	void					Reset( unsigned int setCount_ );

protected:
	T *						base;			// setCount blocks of maxSize elements
	unsigned int			setCount;
	unsigned int			maxSize;		// elements each array has room for
	unsigned int *			sizes;			// the used elements per array
	unsigned int			growBy;			// 2, as NiTSimpleArray's
};

/*
================
NiTSimpleMultArray::NiTSimpleMultArray

As its debug copy (AnimOnly.exe 0x4D4D80), whose asserts are lines 21, 27 and
31 of NiTSimpleMultArray.inl: a member written behind the class.
================
*/
template <class T> inline NiTSimpleMultArray<T>::NiTSimpleMultArray( unsigned int setCount_, unsigned int maxSize_, unsigned int growBy_ ) {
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

/*
================
NiTSimpleMultArray::~NiTSimpleMultArray

Behind the class, as NiTSimpleArray's: retail has the deleting destructor
(0x834B60) after ~NiPointer<NiTriShapeData> (0x834B40).
================
*/
template <class T> inline NiTSimpleMultArray<T>::~NiTSimpleMultArray() {
	delete [] sizes;
	delete [] base;
}

/*
================
NiTSimpleMultArray::Add
================
*/
// FUNCTION: STBC 0x850D50 ?Add@?$NiTSimpleMultArray@VNiPoint2@@@@QAEIIVNiPoint2@@@Z @netimmerse/NiBezierCylinder
template <class T> inline unsigned int NiTSimpleMultArray<T>::Add( unsigned int set, T item ) {
	while ( sizes[set] >= maxSize )
		Realloc( sizes[set] * growBy );
	base[sizes[set] + maxSize * set] = item;
	return sizes[set]++;
}

/*
================
NiTSimpleMultArray::Realloc

Moves each array into a block of newMaxSize elements, unless that is the
current size or would not hold the first array. The statements are the debug
copy's (AnimOnly.exe 0x4F6D90).
================
*/
// FUNCTION: STBC 0x850EC0 ?Realloc@?$NiTSimpleMultArray@VNiPoint2@@@@QAEXI@Z @netimmerse/NiBezierCylinder
template <class T> inline void NiTSimpleMultArray<T>::Realloc( unsigned int newMaxSize ) {
	assert( newMaxSize > 0 );
	if ( newMaxSize == maxSize )
		return;
	// BUG: only the first array's count is checked; a newMaxSize below a
	// later array's count overruns that array's new block in the copy
	if ( newMaxSize < sizes[0] )
		return;
	unsigned int oldMaxSize = maxSize;
	maxSize = newMaxSize;
	T *oldBase = base;
	base = new T[maxSize * setCount];
	assert( base );
	for ( unsigned int i = 0; i < setCount; i++ ) {
		memcpy( &base[i * maxSize], &oldBase[i * oldMaxSize], sizes[i] * sizeof( T ) );
	}
	delete [] oldBase;
}

/*
================
NiTSimpleMultArray::Reset

Its debug copy's asserts (AnimOnly.exe 0x4DA1D0) are lines 114 and 117 of
NiTSimpleMultArray.inl, behind Realloc's (62 and 77).
================
*/
// (out of line at 0x83A680, the NiBezierTriangle2 unit's copy)
// FUNCTION: STBC 0x83A680 ?Reset@?$NiTSimpleMultArray@VNiPoint2@@@@QAEXI@Z @netimmerse/NiBezierTriangle2
template <class T> inline void NiTSimpleMultArray<T>::Reset( unsigned int setCount_ ) {
	if ( setCount_ )
		setCount = setCount_;
	delete [] base;
	base = new T[maxSize * setCount];
	assert( base );
	delete [] sizes;
	sizes = new unsigned int[setCount];
	assert( sizes );
	memset( sizes, 0, setCount * sizeof( unsigned int ) );
}

#endif /* !__NITSIMPLEMULTARRAY_H__ */
