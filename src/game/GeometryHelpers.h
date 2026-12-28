/*
===============================================================================

	GeometryHelpers.h

	The game's inline for a changed geometry, used by WarpTrail's constructor
	and TorpedoTubeProperty (the file name is invented). It is apart from
	ModelHelpers.h because it needs NiGeometry's class: retail's .CRT$XCU run
	of TGModelManager (0x8CF190-0x8CF1C4), which uses the model helpers,
	registers no geometry class.

===============================================================================
*/

#ifndef __GEOMETRYHELPERS_H__
#define __GEOMETRYHELPERS_H__

#include "NiGeometry.h"

// Marks a geometry's model data changed, so the renderer reads it again
// (invented, name included): an inline between its callers and IncRevisionID.
// TorpedoTubeProperty::UpdateDisplayModel (0x695560) calls IncRevisionID out
// of line (0x4D9050) and then expands the lines' smart pointer release, which
// costs the same: no inline budget gives both at one level.
inline void	MarkModelDataChanged( NiGeometry *geometry ) {
	geometry->GetModelDataPointer()->IncRevisionID();
}

#endif /* !__GEOMETRYHELPERS_H__ */
