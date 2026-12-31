/*
===============================================================================

	LightPlacement.h

	A placement that stands for a light of its set: the editor configures it
	as an ambient or a directional light, and the saved script recreates it
	with LightPlacement_Create and ConfigAmbientLight or
	ConfigDirectionalLight.

	0x74 bytes. Evidence: the constructor (0x49A180) runs PlacementObject's,
	clears 0x70 and stores the vtable 0x88A920 (71 slots, PlacementObject's
	with 13 replaced); the deleting destructor (0x441090) frees 0x74 bytes
	to the pool. 0x70 is the ID of the LightObjectClass the placement made:
	the Config functions store the new light's ID there and look the light
	up by it in the containing set, and the stream functions write and read
	it as an ID. The type functions (slots 1, 2, 9 to 11 and 19) are inline
	copies kept beside the class factories (0x440FE0 to 0x441090).

===============================================================================
*/

#ifndef __LIGHTPLACEMENT_H__
#define __LIGHTPLACEMENT_H__

#include "PlacementObject.h"

class LightObjectClass;
class TGObject;
class TGEventHandlerTable;

// GetObjType's value for a LightPlacement (the type Cast checks, 0x49A150).
#define CT_LIGHT_PLACEMENT		0x80E1

// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
// The kinds of light GetLightType tells apart (invented names).
enum lightPlacementType_t {
	LIGHT_TYPE_NONE,
	LIGHT_TYPE_AMBIENT,
	LIGHT_TYPE_DIRECTIONAL,
	LIGHT_TYPE_POINT,
	LIGHT_TYPE_SPOT
};

// FUNCTION: STBC 0x00441090 ??_GLightPlacement@@UAEPAXI@Z @game/UtopiaModule
class LightPlacement : public PlacementObject {
public:
	// FUNCTION: STBC 0x00440fc0 ??0LightPlacement@@QAE@J@Z @game/UtopiaModule
					LightPlacement( long id ) : PlacementObject( id ) {}	// the loader's: the stream fills the members
					LightPlacement( char *name, char *setName, char *modelName );
	static LightPlacement *	Create( char *name, char *setName, char *modelName ) { return new LightPlacement( name, setName, modelName ); }	// the SWIG wrapper LightPlacement_Create expands it
	virtual			~LightPlacement( void );

	// TGObject
	// FUNCTION: STBC 0x00440fe0 ?GetObjType@LightPlacement@@UAEHXZ @game/UtopiaModule
	virtual int		GetObjType( void ) { return CT_LIGHT_PLACEMENT; }
	// FUNCTION: STBC 0x00440ff0 ?IsTypeOf@LightPlacement@@UAE_NH@Z @game/UtopiaModule
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_LIGHT_PLACEMENT ) {
			return true;
		}
		return PlacementObject::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00441050 ?GetClassNameA@LightPlacement@@UAEPADXZ @game/UtopiaModule
	virtual char *	GetClassName( void ) { return "LightPlacement"; }
	// FUNCTION: STBC 0x00441060 ?GetSwigTypeName@LightPlacement@@UAEPADXZ @game/UtopiaModule
	virtual char *	GetSwigTypeName( void ) { return "_p_LightPlacement"; }
	// FUNCTION: STBC 0x00441070 ?GetPythonClassName@LightPlacement@@UAEPADXZ @game/UtopiaModule
	virtual char *	GetPythonClassName( void ) { return "LightPlacementPtr"; }

	// TGEventHandlerObject
	// FUNCTION: STBC 0x00441080 ?GetClassHandlers@LightPlacement@@UAEPAVTGEventHandlerTable@@XZ @game/UtopiaModule
	virtual TGEventHandlerTable *	GetClassHandlers( void ) { return &classHandlers; }
	// The class's handler table, for the modules that link the tables (invented name).
	static TGEventHandlerTable *	GetClassTable( void ) { return &classHandlers; }

	// ObjectClass
	virtual void	Update( float time );

	// PlacementObject
	virtual bool	WriteScriptCreate( FILE *file, char *setName );
	virtual bool	WriteScriptProperties( FILE *file );

	static LightPlacement *	Cast( TGObject * );
	void	ConfigAmbientLight( float, float, float, float );
	void	ConfigDirectionalLight( float, float, float, float );
	void	ConfigPointLight( float, float, float, float, float );
	void	ConfigSpotLight( float, float, float, float, float, float, float, float );

	// the kind of the light the placement made (invented name)
	int				GetLightType( void );
	// the light the placement made, from its containing set (invented name)
	LightObjectClass *	GetLight( void );

protected:

	long			lightID;			// 0x70 the LightObjectClass's ID (invented name)

	static TGEventHandlerTable	classHandlers;		// invented name
};

#endif /* !__LIGHTPLACEMENT_H__ */
