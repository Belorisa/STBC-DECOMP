/*
===============================================================================

	NiSkinController.h

	The abstract base of the skinning controllers: it binds the vertices of
	its target to a set of bones, each bone moving its vertices by a weight.
	The derived classes say what the target is (NiTriShapeSkinController,
	NiBezierSkinController).

	Evidence: the NiRTTI (0x9A2320, built at 0x804810) is named
	"NiSkinController" with NiTimeController's as its base; the vtable at
	0x899FBC has NiTimeController's 20 slots and adds 4, two of them
	_purecall (as Update and TargetIsRequiredType are); the creation
	function the stream registers (0x805320) does nothing, the class being
	abstract. The destructor (0x8049F0) frees the bone array (0x30), the
	bone bound array (0x34, an NiBound array new), the vertex count array
	(0x3C) and the two per-bone arrays of arrays (0x40, 0x44), all
	boneCount (0x38) long. LoadBinary (0x805330) reads, per bone and vertex,
	a float weight, an unsigned short vertex index and a point.

===============================================================================
*/

#ifndef __NISKINCONTROLLER_H__
#define __NISKINCONTROLLER_H__

#include "NiTimeController.h"
// not NiBound.h: DamageTool.exe's initialiser numbers count NiPoint3.h's five static members
// ahead of NiSkinController's registration, in its three objects that read this header first
#include "NiPoint3.h"
#include "NiStreamMacros.h"

class NiBone;
class NiBound;

// FUNCTION: STBC 0x00805970 ??_GNiSkinController@@UAEPAXI@Z @netimmerse/NiSkinController
class NiSkinController : public NiTimeController {
public:
	/*
	================
	NiSkinController::BoneVertex

	A vertex as one bone moves it: the vertex in the bone's space and the
	bone's weight in the vertex's position. The struct name is invented.
	================
	*/
	struct BoneVertex {
		// the SDK's debug NetImmerse 3.1 reads them through these
		// (AnimOnly.exe 0x44A3D0 and 0x44A390; names invented)
		NiPoint3			GetOffset() const { return offset; }
		float				GetWeight() const { return weight; }
		// (AnimOnly.exe 0x44A3B0 and 0x44A370; names invented)
		void				SetOffset( const NiPoint3 &offset_ ) { offset = offset_; }
		void				SetWeight( float weight_ ) { weight = weight_; }

		NiPoint3			offset;
		float				weight;
	};

	// FUNCTION: STBC 0x00805960 ?GetRTTI@NiSkinController@@UBEPBVNiRTTI@@XZ @netimmerse/NiSkinController
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiSkinController );
public:

	/*
	================
	NiSkinController::LinkRecord

	NiTimeController's link IDs and an array of the bones' link IDs, which
	LinkObject frees. The class name is DamageTool.exe's convention (no build shows this one); only the derived classes
	create records.
	================
	*/
	class LinkRecord : public NiTimeController::LinkRecord {
	public:
								LinkRecord() { boneLinkIDs = 0; }

		NiBone **				boneLinkIDs;	// heap array of boneCount link IDs
	};

protected:
	virtual void			ProcessClone( NiObject *clone );
public:

	// streaming
	virtual void			LoadBinary( NiStream &stream );
	virtual void			LinkObject( NiStream &stream );
	virtual bool			RegisterStreamables( NiStream &stream );
	virtual void			SaveBinary( NiStream &stream );
	virtual bool			IsEqual( NiObject *object );

	virtual					~NiSkinController();

	// a bone's target vertex index (AnimOnly.exe 0x44A350; name invented)
	unsigned short			GetVertexIndex( unsigned int bone, unsigned int vertex ) const { return vertexIndices[bone][vertex]; }

	// moves the vertex arrays to a new vertex numbering (newIndices maps
	// each old vertex to its new index, negative when dropped) when the
	// target's vertex count changes; the second argument is unused
	// (DamageTool.exe 0x45CCC0 names slots 20 to 23; its second parameter
	// there is an int *)
	virtual void			Collapse( unsigned short oldVertexCount, int *unknown, unsigned short newVertexCount, int *newIndices );

protected:
	// writes the skinned vertices, the weighted sum of each bone's world
	// transform of its offsets (defined at 0x8239D0, outside
	// this unit)
	virtual void			Deform( NiPoint3 *vertices );
public:

	// the target's vertex count
	virtual unsigned short	GetMaxVertexCount() const = 0;

	// a new default object of the derived class, for CreateClone to fill
	virtual NiSkinController *	AllocateClone() = 0;

							NiSkinController() {
								bones = 0;
								boneBounds = 0;
								boneCount = 0;
								vertexCounts = 0;
								boneVertices = 0;
								vertexIndices = 0;
							}

	// the bones and their count (Gamebryo lineage names)
	NiBone **				GetBones() const { return bones; }
	void					SetBones( NiBone **bones_ ) { bones = bones_; }	// AnimOnly.exe 0x44A2A0
	unsigned int			GetBoneCount() const { return boneCount; }

	// each bone's vertex count, and each bone's vertices (names invented, after
	// their setters). Retail has no caller; the SDK's STBCExporter.dlu reads
	// both (0x1002020A, 0x10020211)
	unsigned int *			GetVertexCounts() const;
	BoneVertex **			GetBoneVertices() const;

	// flags, past NiTimeController's
	enum {
		UPDATE_NORMALS_POS	= 4		// NiTriShapeSkinController::OnPreDisplay recomputes the target's normals, when it has some (name invented)
	};

	// (names invented; the getter is AnimOnly.exe's 0x452270.) Retail doesn't
	// call the setter; STBCExporter.dlu expands it for a triangle shape's
	// controller and for a Bezier mesh's (0x10046CC6, 0x1004847A), so it is the
	// base's
	void					SetUpdateNormals( bool updateNormals );
	bool					GetUpdateNormals() const { return GetBit( UPDATE_NORMALS_POS ); }

	// set an array and rebuild the bone bounds, as the SDK's debug
	// NetImmerse 3.1 compiles CopyMembers (AnimOnly.exe 0x44A2C0, 0x44A300
	// and 0x44A320; names invented). STBCExporter.dlu expands the three, one
	// after the other, in its own code (0x10046C91 to 0x10046CC1)
	void					SetBoneCount( unsigned int count ) { boneCount = count; ComputeBoneBounds(); }
	void					SetVertexCounts( unsigned int *counts ) { vertexCounts = counts; ComputeBoneBounds(); }
	void					SetBoneVertices( BoneVertex **vertices, unsigned short **indices ) {
								vertexIndices = indices;
								boneVertices = vertices;
								ComputeBoneBounds();
							}

protected:
	// the bound of the bones' vertices, by the bones' transforms (DamageTool.exe's
	// name)
	void					ComputeSkinBound( NiBound &bound );
public:

	// the first NiSkinController of the target's list (name invented;
	// nothing calls it)
	static NiSkinController *	GetController( NiObjectNET *target );

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;

protected:
	// builds the bone bounds once every array is there (name invented)
	void					ComputeBoneBounds();

	NiBone **				bones;			// heap array of boneCount bones, not referenced
	NiBound *				boneBounds;		// array new of boneCount bounds of each bone's vertices
	unsigned int			boneCount;
	unsigned int *			vertexCounts;	// heap array: each bone's vertex count
	BoneVertex **			boneVertices;	// heap array of each bone's heap array of vertices
	unsigned short **		vertexIndices;	// heap array of each bone's heap array of target vertex indices
};

NiRegisterStream( NiSkinController );

/*
================
NiSkinController::GetVertexCounts
================
*/
inline unsigned int *NiSkinController::GetVertexCounts() const {
	return vertexCounts;
}

/*
================
NiSkinController::GetBoneVertices
================
*/
inline NiSkinController::BoneVertex **NiSkinController::GetBoneVertices() const {
	return boneVertices;
}

/*
================
NiSkinController::SetUpdateNormals
================
*/
inline void NiSkinController::SetUpdateNormals( bool updateNormals ) {
	SetBit( updateNormals, UPDATE_NORMALS_POS );
}

#endif /* !__NISKINCONTROLLER_H__ */
