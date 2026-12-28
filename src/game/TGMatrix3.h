/*
===============================================================================

	TGMatrix3.h

	The game's 3x3 matrix: NiMatrix3 with the game's own copies of its
	methods, plus the eigen solver and Congruence. The SWIG wrappers TGMatrix3_*
	name the methods; the row and column accessors are inline (their wrappers
	call nothing). No data members of its own and no virtual functions.

===============================================================================
*/

#ifndef __TGMATRIX3_H__
#define __TGMATRIX3_H__

#include "NiMatrix3.h"
#include "TGPoint3.h"

// The SWIG interface derives TGMatrix3 from NiMatrix3. Its methods are its
// own, not NiMatrix3's.
class TGMatrix3 : public NiMatrix3 {
public:
			TGMatrix3( void ) {}
			TGMatrix3( const TGPoint3 &col0, const TGPoint3 &col1, const TGPoint3 &col2 );
			TGMatrix3( const NiMatrix3 &mat );
	// FUNCTION: STBC 0x00429670 ??1TGMatrix3@@QAE@XZ @game/CameraMode
			~TGMatrix3( void ) {}

	void	GetRow( int row, TGPoint3 *pt ) const { pt->x = entry[row][0]; pt->y = entry[row][1]; pt->z = entry[row][2]; }
	void	SetRow( int row, TGPoint3 *pt ) { entry[row][0] = pt->x; entry[row][1] = pt->y; entry[row][2] = pt->z; }
	void	GetCol( int col, TGPoint3 *pt ) const { pt->x = entry[0][col]; pt->y = entry[1][col]; pt->z = entry[2][col]; }
	void	SetCol( int col, TGPoint3 *pt ) { entry[0][col] = pt->x; entry[1][col] = pt->y; entry[2][col] = pt->z; }
	float	GetEntry( int row, int col ) const { return entry[row][col]; }
	void	SetEntry( int row, int col, float value ) { entry[row][col] = value; }

	void	MakeZero( void );
	void	MakeIdentity( void );
	void	MakeDiagonal( float d0, float d1, float d2 );
	void	MakeXRotation( float angle );
	void	MakeYRotation( float angle );
	void	MakeZRotation( float angle );
	void	MakeRotation( float angle, float x, float y, float z );
	void	MakeRotation( float angle, TGPoint3 *axis );
	int		operator==( const TGMatrix3 &matrix ) const;
	TGMatrix3	operator+( const TGMatrix3 &mat ) const;
	TGMatrix3	operator-( const TGMatrix3 &mat ) const;
	TGMatrix3	operator*( const TGMatrix3 &matrix ) const;
	TGMatrix3	operator*( float scalar ) const;
	TGPoint3	operator*( const TGPoint3 &pt ) const;
	friend TGPoint3	operator*( const TGPoint3 &pt, const TGMatrix3 &mat );
	bool	Inverse( TGMatrix3 &inv ) const;
	TGMatrix3	Inverse( void ) const;
	TGMatrix3	Transpose( void ) const;
	TGMatrix3	TransposeTimes( const TGMatrix3 &mat ) const;
	// The products with another matrix on the right and on the left (the
	// SWIG wrappers TGMatrix3_MultMatrix and TGMatrix3_MultMatrixLeft).
	// FUNCTION: STBC 0x005ec3b0 ?MultMatrix@TGMatrix3@@QBE?AV1@ABV1@@Z @game/AppWrap
	TGMatrix3	MultMatrix( const TGMatrix3 &matrix ) const { return *this * matrix; }
	// FUNCTION: STBC 0x005ec4a0 ?MultMatrixLeft@TGMatrix3@@QBE?AV1@ABV1@@Z @game/AppWrap
	TGMatrix3	MultMatrixLeft( const TGMatrix3 &matrix ) const { return matrix * *this; }
	TGMatrix3 &	operator=( const TGMatrix3 &matrix );
	void	Set( TGMatrix3 *matrix ) { *this = *matrix; }
	void	ExtractAngleAndAxis( float *angle, float *x, float *y, float *z );
	bool	ToEulerAnglesXYZ( float *xAngle, float *yAngle, float *zAngle );
	bool	ToEulerAnglesXZY( float *xAngle, float *zAngle, float *yAngle );
	bool	ToEulerAnglesYXZ( float *yAngle, float *xAngle, float *zAngle );
	bool	ToEulerAnglesYZX( float *yAngle, float *zAngle, float *xAngle );
	bool	ToEulerAnglesZXY( float *zAngle, float *xAngle, float *yAngle );
	bool	ToEulerAnglesZYX( float *zAngle, float *yAngle, float *xAngle );
	void	FromEulerAnglesXYZ( float xAngle, float yAngle, float zAngle );
	void	FromEulerAnglesXZY( float xAngle, float zAngle, float yAngle );
	void	FromEulerAnglesYXZ( float yAngle, float xAngle, float zAngle );
	void	FromEulerAnglesYZX( float yAngle, float zAngle, float xAngle );
	void	FromEulerAnglesZXY( float zAngle, float xAngle, float yAngle );
	void	FromEulerAnglesZYX( float zAngle, float yAngle, float xAngle );
	bool	Reorthogonalize( void );
	static void	TransformVertices( TGMatrix3 *rot, TGPoint3 *trans, unsigned int count, TGPoint3 *in, TGPoint3 *out );
	static void	TransformNormals( TGMatrix3 *rot, unsigned int count, TGPoint3 *in, TGPoint3 *out );
	static void	TransformVerticesAndNormals( TGMatrix3 *rot, TGPoint3 *trans, unsigned int count, TGPoint3 *inVertices, TGPoint3 *outVertices, TGPoint3 *inNormals, TGPoint3 *outNormals );
	TGMatrix3	Congruence( const TGMatrix3 &mat ) const;
	void	EigenSolveSymmetric( float *eigenvalues, TGPoint3 *eigenvectors );

private:
	// Lineage: the Householder reduction and the QL iteration of David
	// Eberly's Magic Software Matrix3 (EigenSolveSymmetric's helpers), the
	// same algorithms under the same names; no string in the binary names them.
	void	Tridiagonal( float *diag, float *subDiag );
	int		QLAlgorithm( float *diag, float *subDiag );
};

#endif /* !__TGMATRIX3_H__ */
