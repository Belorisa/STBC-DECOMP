/*
===============================================================================

	LightObjectClass.h

	The members of LightObjectClass that the SWIG wrappers LightObjectClass_* call. Only what the
	wrappers prove is declared: no data members yet.

	Evidence: the vtable 0x8897D0 adds five slots after BaseObjectClass's
	50: slot 50 (0x433E90, not decoded), then the four the SWIG wrappers
	LightObjectClass_AddIlluminatedObject, RemoveIlluminatedObject,
	IlluminateEntireSet and UnilluminateEntireSet call (0xCC, 0xD0, 0xD4,
	0xD8).

===============================================================================
*/

#ifndef __LIGHTOBJECTCLASS_H__
#define __LIGHTOBJECTCLASS_H__

#include "BaseObjectClass.h"
#include "NiTList.h"

// IsTypeOf's value for a light object.
#define CT_LIGHT_OBJECT		0x80BC

class NiLight;
class TGStream;
class SetClass;
class TGObject;

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// FUNCTION: STBC 0x00432ce0 ??_GLightObjectClass@@UAEPAXI@Z @game/LightObjectClass
class LightObjectClass : public BaseObjectClass {
public:
					LightObjectClass( long id = 0 );
	virtual			~LightObjectClass( void );

	// TGObject
	// FUNCTION: STBC 0x00432c40 ?GetObjType@LightObjectClass@@UAEHXZ @game/LightObjectClass
	virtual int		GetObjType( void ) { return CT_LIGHT_OBJECT; }
	// Inline: PulsingLight's IsTypeOf (0x4416B0) expands it.
	// FUNCTION: STBC 0x00432c50 ?IsTypeOf@LightObjectClass@@UAE_NH@Z @game/LightObjectClass
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_LIGHT_OBJECT ) {
			return true;
		}
		return BaseObjectClass::IsTypeOf( type );
	}
	// FUNCTION: STBC 0x00432ca0 ?GetClassNameA@LightObjectClass@@UAEPADXZ @game/LightObjectClass
	virtual char *	GetClassName( void ) { return "LightObjectClass"; }
	// FUNCTION: STBC 0x00432cb0 ?GetSwigTypeName@LightObjectClass@@UAEPADXZ @game/LightObjectClass
	virtual char *	GetSwigTypeName( void ) { return "_p_LightObjectClass"; }
	// FUNCTION: STBC 0x00432cc0 ?GetPythonClassName@LightObjectClass@@UAEPADXZ @game/LightObjectClass
	virtual char *	GetPythonClassName( void ) { return "LightObjectClassPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00432cd0 ?GetClassHandlers@LightObjectClass@@UAEPAVTGEventHandlerTable@@XZ @game/LightObjectClass
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );

	// BaseObjectClass
	virtual void	Update( float time );
	virtual void	SetContainingSet( SetClass *set );
	virtual void	AddToSet( SetClass *set );
	virtual void	RemoveFromSet( SetClass *set );

	// LightObjectClass
	// Lights the objects of the ID list UnSerialize loaded afresh; SetClass's
	// load calls it once the objects exist (name invented)
	virtual void	FixUpIlluminatedObjects( void );
	virtual void	AddIlluminatedObject( BaseObjectClass *object );
	virtual void	RemoveIlluminatedObject( BaseObjectClass *object );
	virtual void	IlluminateEntireSet( void );
	virtual void	UnilluminateEntireSet( void );

	static LightObjectClass *	Cast( TGObject * );
	// The light object for the NetImmerse light (0x432D60; invented name).
	static LightObjectClass *	Create( NiLight *light );
	// The NetImmerse lights SetClass's CreateAmbientLight and
	// CreateDirectionalLight make, named (0x433220 and 0x4332F0; invented
	// names).
	static NiLight *	CreateNiAmbientLight( float red, float green, float blue, float dimmer, char *name );
	static NiLight *	CreateNiDirectionalLight( float red, float green, float blue, float dimmer, float directionX, float directionY,
											 float directionZ, char *name );
	// The point and spot lights UnSerialize makes (0x432DC0 and 0x432F90; invented names).
	static NiLight *	CreateNiPointLight( float red, float green, float blue, float dimmer, float linearAttenuation, char *name );
	static NiLight *	CreateNiSpotLight( float red, float green, float blue, float dimmer, float directionX, float directionY,
										  float directionZ, float angle, char *name );
	void	SetIntensity( float );
	float	GetIntensity( void );
	static LightObjectClass *	GetObject( SetClass *, char * );
	// the light object with the ID in the set, or in the light table when
	// the set is NULL (0x432B00; invented name, after
	// ObjectClass::GetObjectByID)
	static LightObjectClass *	GetObjectByID( SetClass *set, long id );
	static int	GetNumClassObjects( SetClass * );
	// the set's light objects and their number (invented name, as
	// Backdrop::GetClassObjects)
	static LightObjectClass **	GetClassObjects( SetClass *set, int *count );

protected:
	// The IDs of the objects the light shines on alone; empty when it shines on the
	// whole set (invented name).
	NiTList<long>	illuminatedObjects;		// 0x3c

	// The light placements of the editor configure the NetImmerse light.
	friend class LightPlacement;

	static TGEventHandlerTable	classHandlers;		// invented name

public:
	// The NetImmerse light the object shows; NULL when it shows another kind
	// of object (0x433520; invented name). The light placements and the
	// placement editor's light dialog read it.
	NiLight *	GetNiLight( void );
};

#endif /* !__LIGHTOBJECTCLASS_H__ */
