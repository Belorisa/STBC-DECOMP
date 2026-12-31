/*
===============================================================================

	NiTSimpleArray.h

	NiSurface's growable array of plain elements: a heap block, its size,
	the used count and a grow-by step, behind a vtable whose one slot is the
	scalar deleting destructor.

	Names: NiTSimpleArray and its member base are the SDK's debug build's
	(AnimOnly.exe asserts uiMaxSize > 0 and m_pBase at
	NiSurface\NiTSimpleArray.inl lines 21 and 28 in the constructors of the
	NiPoint3, NiColorA and unsigned short instances, 0x4D4F40, 0x4D50B0 and
	0x4D5200, and at lines 58 and 72 in the unsigned short Realloc,
	0x4DA040). It is NiSurface's own template, apart from NiMain's NiTArray
	(NiMain\NiTArray.inl) and from the Gamebryo lineage's NiTSet, whose
	block, size and used count it shares without the vtable and the grow-by
	step. The other member names follow the lineage's NiTSet.

	Evidence: NiBezierPatch's buffer allocation (0x832C30) builds 0x14-byte
	sets of vertex positions (vtable 0x89A95C), colors (0x89A954) and
	triangle indices (0x89A890), storing the size at 0x08, the grow-by step
	2 at 0x10, a zero used count at 0x0C and then a heap block of size
	elements at 0x04; NiBezierMesh's LoadBinary (0x831730) builds the
	index set for its edges. The destructors (0x834BA0, 0x834BD0, 0x831FC0)
	free the block.

===============================================================================
*/

#ifndef __NITSIMPLEARRAY_H__
#define __NITSIMPLEARRAY_H__

// FUNCTION: STBC 0x834BA0 ??_G?$NiTSimpleArray@VNiPoint3@@@@UAEPAXI@Z @netimmerse/NiBezierPatch
// FUNCTION: STBC 0x834BD0 ??_G?$NiTSimpleArray@VNiColorA@@@@UAEPAXI@Z @netimmerse/NiBezierPatch
// FUNCTION: STBC 0x831FC0 ??_G?$NiTSimpleArray@G@@UAEPAXI@Z @netimmerse/NiBezierMesh
template <class T> class NiTSimpleArray {
public:
					NiTSimpleArray( unsigned int maxSize_, unsigned int growBy_ );
	virtual			~NiTSimpleArray();

	unsigned int	GetSize() const { return size; }
	unsigned int	GetMaxSize() const { return maxSize; }
	// FUNCTION: STBC 0x8541A0 ?GetAt@?$NiTSimpleArray@VNiPoint3@@@@QBE?AVNiPoint3@@I@Z @netimmerse/NiBezierPatchEvaluate
	// FUNCTION: STBC 0x83A550 ?GetAt@?$NiTSimpleArray@VNiColorA@@@@QBE?AVNiColorA@@I@Z @netimmerse/NiBezierTriangle2
	T				GetAt( unsigned int index ) const { return base[index]; }
	T *				GetBase() const { return base; }
	unsigned int	Add( T item );	// returns the element's index
	void			RemoveAll() { size = 0; }
	void			Realloc( unsigned int newMaxSize );

protected:
	T *				base;		// heap block of maxSize elements
	unsigned int	maxSize;	// allocated elements
	unsigned int	size;		// used elements
	unsigned int	growBy;		// elements added when full
};

/*
================
NiTSimpleArray::NiTSimpleArray
================
*/
template <class T> inline NiTSimpleArray<T>::NiTSimpleArray( unsigned int maxSize_, unsigned int growBy_ ) {
	assert( maxSize_ > 0 );
	maxSize = maxSize_;
	growBy = growBy_;
	size = 0;
	base = new T[maxSize];
	assert( base );
}

/*
================
NiTSimpleArray::~NiTSimpleArray

Behind the class, as NiTArray's: retail has its deleting destructors behind
the first template copies (0x834BA0 and 0x834BD0 after ~NiPointer<
NiTriShapeData>, 0x834B40; 0x831FC0 after ~NiPointer<NiBezierTriangle>,
0x831F80), and a body inside the class puts them before.
================
*/
template <class T> inline NiTSimpleArray<T>::~NiTSimpleArray() {
	delete [] base;
}

/*
================
NiTSimpleArray::Realloc

Moves the elements into a block of newMaxSize, unless that is the current
size or would not hold them (Gamebryo lineage name). The statements are the
debug copies' (AnimOnly.exe 0x4DA040, 0x4F6F30, 0x4F7080); the one-statement
tests are unbraced as in NiTArray and NiTList.
================
*/
// (retail keeps the NiBezierCylinder unit's copies of the NiPoint3 and
// NiColorA instances; NiBezierPatch's evaluators emit the same bodies)
// FUNCTION: STBC 0x850F70 ?Realloc@?$NiTSimpleArray@VNiPoint3@@@@QAEXI@Z @netimmerse/NiBezierCylinder
// FUNCTION: STBC 0x850FE0 ?Realloc@?$NiTSimpleArray@VNiColorA@@@@QAEXI@Z @netimmerse/NiBezierCylinder
// FUNCTION: STBC 0x838CC0 ?Realloc@?$NiTSimpleArray@G@@QAEXI@Z @netimmerse/NiBezierTriangle
template <class T> inline void NiTSimpleArray<T>::Realloc( unsigned int newMaxSize ) {
	assert( newMaxSize > 0 );
	if ( newMaxSize == maxSize )
		return;
	if ( newMaxSize < size )
		return;
	maxSize = newMaxSize;
	T *oldBase = base;
	base = new T[maxSize];
	assert( base );
	memcpy( base, oldBase, size * sizeof( T ) );
	delete [] oldBase;
}

/*
================
NiTSimpleArray::Add

Appends the element, growing the block first when it is full, and
returns its index.
================
*/
// FUNCTION: STBC 0x850DC0 ?Add@?$NiTSimpleArray@VNiPoint3@@@@QAEIVNiPoint3@@@Z @netimmerse/NiBezierCylinder
// FUNCTION: STBC 0x850E20 ?Add@?$NiTSimpleArray@VNiColorA@@@@QAEIVNiColorA@@@Z @netimmerse/NiBezierCylinder
// FUNCTION: STBC 0x838C10 ?Add@?$NiTSimpleArray@G@@QAEIG@Z @netimmerse/NiBezierTriangle
template <class T> inline unsigned int NiTSimpleArray<T>::Add( T item ) {
	while ( size >= maxSize )
		Realloc( size * growBy );
	base[size] = item;
	return size++;
}

#endif /* !__NITSIMPLEARRAY_H__ */
