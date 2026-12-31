/*
===============================================================================

	SubsystemProperty.h

	The property a ship subsystem is built from: its condition, position,
	radius and repair figures, as the hardpoint scripts set them.

	0x48 bytes. Evidence: the constructor (0x692470) calls
	TGModelProperty's, stores the vtable 0x895384 and sets max condition
	0x20 (200), critical 0x24, targetable 0x25, 0x26, the position 0x28
	(NiPoint3::ZERO), 0x34 (NiPoint2::ZERO), repair complexity 0x3C (1),
	disabled percentage 0x40 (0.5) and radius 0x44 (0.25). ShipSubsystem's
	accessors of the same names (GetMaxCondition, IsCritical,
	IsTargetable, GetRepairComplexity, GetDisabledPercentage, GetRadius)
	read them. Slot 15 builds a node at 0x1C that shows the subsystem on
	the model; the destructor detaches it. 

===============================================================================
*/

#ifndef __SUBSYSTEMPROPERTY_H__
#define __SUBSYSTEMPROPERTY_H__

#include "TGModelProperty.h"
#include "NiPoint2.h"
#include "TGPoint3.h"
#include "TGStream.h"

class NiAVObject;
class NiNode;

// The type SubsystemProperty::Cast (0x6923F0) checks.
#define CT_SUBSYSTEM_PROPERTY		0x812B

// FUNCTION: STBC 0x00692650 ??_GSubsystemProperty@@UAEPAXI@Z @game/SubsystemProperty
// The bases are the ones the SWIG interface declares (the shadow classes in App.pyc).
class SubsystemProperty : public TGModelProperty {
public:
					SubsystemProperty( long id = 0 );
	virtual			~SubsystemProperty( void );

	// TGObject
	// FUNCTION: STBC 0x006924e0 ?GetObjType@SubsystemProperty@@UAEHXZ @game/SubsystemProperty
	virtual int		GetObjType( void ) { return CT_SUBSYSTEM_PROPERTY; }
	// FUNCTION: STBC 0x006924f0 ?IsTypeOf@SubsystemProperty@@UAE_NH@Z @game/SubsystemProperty
	virtual bool	IsTypeOf( int type ) {
		if ( type == CT_SUBSYSTEM_PROPERTY ) {
			return true;
		}
		return TGModelProperty::IsTypeOf( type );
	}
	virtual bool	Serialize( TGStream *stream );
	virtual bool	UnSerialize( TGStream *stream );
	// FUNCTION: STBC 0x00692520 ?GetClassNameA@SubsystemProperty@@UAEPADXZ @game/SubsystemProperty
	virtual char *	GetClassName( void ) { return "SubsystemProperty"; }
	// FUNCTION: STBC 0x00692530 ?GetSwigTypeName@SubsystemProperty@@UAEPADXZ @game/SubsystemProperty
	virtual char *	GetSwigTypeName( void ) { return "_p_SubsystemProperty"; }
	// FUNCTION: STBC 0x00692540 ?GetPythonClassName@SubsystemProperty@@UAEPADXZ @game/SubsystemProperty
	virtual char *	GetPythonClassName( void ) { return "SubsystemPropertyPtr"; }

	// TGModelProperty
	// Writes "<variable> = App.SubsystemProperty_Create("<name>")", the variable being the
	// name without its spaces, then the lines of WriteInit.
	// FUNCTION: STBC 0x00692550 ?WriteScript@SubsystemProperty@@UAEXPAVTGStream@@@Z @game/SubsystemProperty
	virtual void	WriteScript( TGStream *stream ) {
		char *propertyName = name.GetCString();
		TGString variable( propertyName );
		int space;
		while ( ( space = variable.FindC( " " ) ) != -1 ) {
			variable.Remove( space, 1 );
		}
		char *variableName = variable.GetCString();

		stream->WriteCLine( variableName );
		stream->WriteCLine( " = App.SubsystemProperty_Create(" );
		stream->WriteCLine( "\"" );
		stream->WriteCLine( propertyName );
		stream->WriteCLine( "\")\n\n" );
		WriteInit( stream, variableName );

		delete[] variableName;
		delete[] propertyName;
	}
	virtual void	WriteInit( TGStream *stream, char *variableName );
	virtual void	ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent );
	virtual bool	Copy( TGModelProperty *property );

	static SubsystemProperty *	Cast( TGModelProperty * );
	static SubsystemProperty *	Create( char * );

	float			GetMaxCondition( void ) { return maxCondition; }
	void			SetMaxCondition( float condition ) { maxCondition = condition; }
	bool			IsCritical( void ) { return critical; }
	void			SetCritical( bool critical_ ) { critical = critical_; }
	bool			IsTargetable( void ) { return targetable; }
	void			SetTargetable( bool targetable_ ) { targetable = targetable_; }
	bool			IsPrimary( void ) { return primary; }
	void			SetPrimary( bool primary_ ) { primary = primary_; }
	NiPoint3		GetPosition( void ) { return position; }
	// FUNCTION: STBC 0x0063ae20 ?GetPositionTG@SubsystemProperty@@QAE?AVTGPoint3@@XZ @game/AppWrap
	TGPoint3		GetPositionTG( void ) { return position; }
	// The copy kept out of line in the class's unit (Copy calls it).
	// FUNCTION: STBC 0x006927a0 ?SetPosition@SubsystemProperty@@QAEXVNiPoint3@@@Z @game/SubsystemProperty
	void			SetPosition( NiPoint3 position_ ) { position = position_; }
	NiPoint2		GetPosition2D( void ) { return position2D; }
	void			GetPosition2D( float *x, float *y ) { *x = position2D.x; *y = position2D.y; }
	void			SetPosition( float x, float y, float z ) { position = NiPoint3( x, y, z ); }
	void			SetPosition2D( float x, float y ) { position2D = NiPoint2( x, y ); }
	// FUNCTION: STBC 0x006927c0 ?SetPosition2D@SubsystemProperty@@QAEXVNiPoint2@@@Z @game/SubsystemProperty
	void			SetPosition2D( NiPoint2 position ) { position2D = position; }
	float			GetRepairComplexity( void ) { return repairComplexity; }
	void			SetRepairComplexity( float complexity ) { repairComplexity = complexity; }
	float			GetDisabledPercentage( void ) { return disabledPercentage; }
	void			SetDisabledPercentage( float percentage ) { disabledPercentage = percentage; }
	// The parentheses are (invented): retail copies the radius through fld/fstp in the four UpdateDisplayModel.
	float			GetRadius( void ) { return ( radius ); }
	void			SetRadius( float radius_ ) { radius = radius_; }

protected:
	// Builds the display model's geometry under the root node (invented name, as PhaserProperty's).
	void			UpdateDisplayModel( NiNode *root );
	// The display model's geometry for the radius (invented name, as PhaserProperty's).
	NiAVObject *	CreateAxisLines( float radius );
	// Resizes the display model's geometry (invented name, as PhaserProperty's).
	void			UpdateAxisLines( float radius );

	NiNode *		debugNode;			// 0x1C built by slot 15; NULL until then (invented name)
	float			maxCondition;		// 0x20
	bool			critical;			// 0x24
	bool			targetable;			// 0x25
	bool			primary;			// 0x26 true at first
	NiPoint3		position;			// 0x28 in the model's frame
	NiPoint2		position2D;			// 0x34
	float			repairComplexity;	// 0x3C
	float			disabledPercentage;	// 0x40 the condition percentage below which the subsystem is disabled
	float			radius;				// 0x44
};

#endif /* !__SUBSYSTEMPROPERTY_H__ */
