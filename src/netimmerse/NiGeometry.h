/*
===============================================================================

	NiGeometry.h

	A scene graph leaf drawn from shareable model data: it holds the model
	data, the property and effect states gathered for it, and world-space
	copies of the model vertices and normals made on demand.

	Evidence: the vtable at 0x899164 (46 slots: NiAVObject's 39, then 7
	new); the constructors (0x7EDCC0, 0x7EDD10) call NiAVObject's and
	clear the property state (0xC8), the effect state (0xCC), the world
	vertices (0xD4) and normals (0xD8) and their two update flags (0xDC,
	0xDD), the first taking the model data (0xD0); the destructor
	(0x7EDD50) releases the model data, frees both world copies, then
	destroys the three smart pointers; the NiRTTI (0x9A1A98) is named
	"NiGeometry" with NiAVObject's as its base; LoadBinary (0x7EE6C0) reads
	the model data's link ID into the load record at 0x28. Slots 39-42
	return the model data's arrays, 43 replaces the model data, 44 returns
	it. The member and method names follow the Gamebryo lineage
	(m_spModelData, m_spPropertyState, m_spEffectState, SetModelData and
	the like), which keeps this layout; the two update flags have invented
	names.

===============================================================================
*/

#ifndef __NIGEOMETRY_H__
#define __NIGEOMETRY_H__

#include "NiAVObject.h"
#include "NiDynamicEffectState.h"
#include "NiGeometryData.h"
// NiProcessor.h in Gamebryo 1.1.2 and 1.2.2, included here there too;
// DamageTool.exe's initialiser numbers count its five static members between
// NiGeometryData's registration and this class's
#include "NiProcessorSpecificCode.h"
#include "NiPropertyState.h"
#include "NiStreamMacros.h"

// FUNCTION: STBC 0x007EEAB0 ??_GNiGeometry@@UAEPAXI@Z @netimmerse/NiGeometry
class NiGeometry : public NiAVObject {
public:
	// FUNCTION: STBC 0x007EEAA0 ?GetRTTI@NiGeometry@@UBEPBVNiRTTI@@XZ @netimmerse/NiGeometry
	virtual const NiRTTI *	GetRTTI() const { return &rtti; }

	NiDeclareClone( NiGeometry );
public:

	/*
	================
	NiGeometry::LinkRecord

	The link ID of the model data, read by LoadBinary and resolved by
	LinkObject. The class name follows DamageTool.exe's records (no build shows this one).
	================
	*/
	class LinkRecord : public NiAVObject::LinkRecord {
	public:
								LinkRecord() { modelDataLinkID = 0; }

		NiGeometryData *		modelDataLinkID;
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
	virtual void			GetViewerStrings( NiTArray<char *> *strings );

	virtual					~NiGeometry();

	virtual void			ApplyTransform( const NiMatrix3 &rotate, const NiPoint3 &translate, bool onLeft );
	virtual void			CreateWorldVertices();
	virtual void			UpdateWorldVertices();
	virtual void			DestroyWorldVertices();
	virtual void			CreateWorldNormals();
	virtual void			UpdateWorldNormals();
	virtual void			DestroyWorldNormals();
	virtual void			UpdatePropertiesDownward( NiPropertyState *parentState );
	virtual void			UpdateEffectsDownward( NiDynamicEffectState *parentState );
	virtual NiPointer<NiPropertyState>	GetPropertyState();
	virtual NiPointer<NiDynamicEffectState>	GetEffectState();
protected:
	// hands the camera's renderer the property and effect states
	// (DamageTool.exe's name)
	virtual void			OnPreDisplay( NiCamera *camera );
	virtual void			UpdateWorldData();
	virtual void			UpdateWorldBound();
public:

	// the model data's arrays, virtual (DamageTool.exe's symbols name them
	// GetPacked*)
	virtual NiPoint3 *		GetPackedVertices() const;
	virtual NiPoint3 *		GetPackedNormals() const;
	virtual NiColorA *		GetPackedColors() const;
	virtual NiPoint2 *		GetPackedTextures() const;

	// the model data: a new one of another vertex count rebuilds the world
	// copies
	virtual void			SetModelData( NiGeometryData *data );
	virtual NiGeometryData *	GetPackedModelData() const;
	// the model data member as a pointer, called directly (name invented;
	// AnimOnly.exe 0x498040, from NiMorphController::Update and
	// NiMorpherController::OnPreDisplay)
	NiGeometryData *		GetModelDataPointer() const { return modelData; }
	// a new revision of the model data, so the renderer reads it again (name
	// invented): out of line in Dark Age of Camelot's game.dll, thirteen
	// callers (NetImmerse 3.1, 0x43948B)
	void					MarkModelDataChanged();
	// the model data's bound (Gamebryo lineage names; AnimOnly.exe 0x452290)
	void					SetModelBound( const NiBound &bound );
	NiBound &				GetModelBound() const;

	virtual void			CalculateNormals();

	// the model data's vertex count and arrays (Gamebryo lineage names;
	// AnimOnly.exe 0x432490, 0x4324B0, 0x4358D0)
	unsigned short			GetVertexCount() const;
	NiPoint3 *				GetVertices() const;
	NiPoint3 *				GetNormals() const;
	// (Gamebryo 1.1.2: NiGeometry.inl; AnimOnly.exe 0x435830, called by
	// NiTriShape::Display)
	unsigned short			GetActiveVertexCount() const;
	// (Gamebryo lineage names; AnimOnly.exe 0x4358F0, 0x435910, 0x435950)
	NiColorA *				GetColors() const;
	unsigned short			GetTextureSets() const;
	NiPoint2 *				GetTextures() const;
	// the world-space copies of the vertices: NULL until CreateWorldVertices,
	// current after UpdateWorldVertices (Gamebryo lineage name)
	NiPoint3 *				GetWorldVertices() const { return worldVertices; }
	NiPoint3 *				GetWorldNormals() const { return worldNormals; }		// ModelMerge_Merge (0x46DF8D) reads it beside the vertices

protected:
							NiGeometry( NiGeometryData *data );
							NiGeometry();
public:

	// stream registration
	static void				CreateFromStream( NiStream &stream, NiObject *&object );
	static int				RegisterLoader();

	static const NiRTTI		rtti;


protected:
	NiPointer<NiPropertyState>	propertyState;
	NiPointer<NiDynamicEffectState>	effectState;
	NiPointer<NiGeometryData>	modelData;
	NiPoint3 *				worldVertices;			// heap arrays of the model's vertex count, or NULL
	NiPoint3 *				worldNormals;
	bool					worldVerticesChanged;	// the world transform moved since the last update
	bool					worldNormalsChanged;
};

NiRegisterStream( NiGeometry );

/*
================
NiGeometry::MarkModelDataChanged
================
*/
inline void NiGeometry::MarkModelDataChanged() {
	modelData->IncRevisionID();
}

/*
================
NiGeometry::GetVertexCount
================
*/
inline unsigned short NiGeometry::GetVertexCount() const {
	return modelData->GetVertexCount();
}

/*
================
NiGeometry::GetActiveVertexCount
================
*/
inline unsigned short NiGeometry::GetActiveVertexCount() const {
	return modelData->GetActiveVertexCount();
}

/*
================
NiGeometry::GetVertices
================
*/
inline NiPoint3 *NiGeometry::GetVertices() const {
	return modelData->GetVertices();
}

/*
================
NiGeometry::GetNormals
================
*/
inline NiPoint3 *NiGeometry::GetNormals() const {
	return modelData->GetNormals();
}

/*
================
NiGeometry::GetColors
================
*/
inline NiColorA *NiGeometry::GetColors() const {
	return modelData->GetColors();
}

/*
================
NiGeometry::GetTextureSets
================
*/
inline unsigned short NiGeometry::GetTextureSets() const {
	return modelData->GetTextureSets();
}

/*
================
NiGeometry::GetTextures
================
*/
inline NiPoint2 *NiGeometry::GetTextures() const {
	return modelData->GetTextures();
}

/*
================
NiGeometry::SetModelBound
================
*/
inline void NiGeometry::SetModelBound( const NiBound &bound ) {
	modelData->SetBound( bound );
}

/*
================
NiGeometry::GetModelBound
================
*/
inline NiBound &NiGeometry::GetModelBound() const {
	return modelData->GetBound();
}

#endif /* !__NIGEOMETRY_H__ */
