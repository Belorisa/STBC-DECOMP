/*
===============================================================================

	SubsystemProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "SubsystemProperty.h"
#include "NiNode.h"
#include "DisplayModelExtraData.h"
#include "ModelPropertyViewer.h"
#include "NiVertexColorProperty.h"
#include "NiAlphaProperty.h"

#include <stdio.h>

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00693500 _$E36
// FUNCTION: STBC 0x00693510 _$E33
// FUNCTION: STBC 0x00693520 _$E35
// FUNCTION: STBC 0x00693530 _$E34
// FUNCTION: STBC 0x00693540 _$E42
// FUNCTION: STBC 0x00693550 _$E39
// FUNCTION: STBC 0x00693560 _$E41
// FUNCTION: STBC 0x00693570 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00693580 _$E87
// FUNCTION: STBC 0x00693590 _$E86
// FUNCTION: STBC 0x006935a0 _$E91
// FUNCTION: STBC 0x006935b0 _$E90
// FUNCTION: STBC 0x006935c0 _$E111
// FUNCTION: STBC 0x006935d0 _$E110
// FUNCTION: STBC 0x006935e0 _$E115
// FUNCTION: STBC 0x006935f0 _$E114
// FUNCTION: STBC 0x00693600 _$E119
// FUNCTION: STBC 0x00693610 _$E118
// FUNCTION: STBC 0x00693620 _$E123
// FUNCTION: STBC 0x00693630 _$E122
// FUNCTION: STBC 0x00693640 _$E129
// FUNCTION: STBC 0x00693650 _$E128
// FUNCTION: STBC 0x00693660 _$E140
// FUNCTION: STBC 0x00693670 _$E139
// FUNCTION: STBC 0x00693680 _$E154
// FUNCTION: STBC 0x00693690 _$E153
// FUNCTION: STBC 0x006936a0 _$E159
// FUNCTION: STBC 0x006936b0 _$E158
// FUNCTION: STBC 0x006936c0 _$E168
// FUNCTION: STBC 0x006936d0 _$E167
// FUNCTION: STBC 0x006936e0 _$E172
// FUNCTION: STBC 0x006936f0 _$E171
// FUNCTION: STBC 0x00693700 _$E179
// FUNCTION: STBC 0x00693710 _$E178
// FUNCTION: STBC 0x00693720 _$E186
// FUNCTION: STBC 0x00693730 _$E185
// FUNCTION: STBC 0x00693740 _$E196
// FUNCTION: STBC 0x00693750 _$E195
// FUNCTION: STBC 0x00693760 _$E200
// FUNCTION: STBC 0x00693770 _$E199
// FUNCTION: STBC 0x00693780 _$E205
// FUNCTION: STBC 0x00693790 _$E204
// FUNCTION: STBC 0x006937a0 _$E210
// FUNCTION: STBC 0x006937b0 _$E209
// FUNCTION: STBC 0x006937c0 _$E219
// FUNCTION: STBC 0x006937d0 _$E218
// FUNCTION: STBC 0x006937e0 _$E223
// FUNCTION: STBC 0x006937f0 _$E222
// FUNCTION: STBC 0x00693800 _$E230
// FUNCTION: STBC 0x00693810 _$E229
// FUNCTION: STBC 0x00693820 _$E234
// FUNCTION: STBC 0x00693830 _$E233
// FUNCTION: STBC 0x00693840 _$E240
// FUNCTION: STBC 0x00693850 _$E239
// FUNCTION: STBC 0x00693860 _$E244
// FUNCTION: STBC 0x00693870 _$E243
// FUNCTION: STBC 0x00693880 _$E248
// FUNCTION: STBC 0x00693890 _$E247
// FUNCTION: STBC 0x006938a0 _$E252
// FUNCTION: STBC 0x006938b0 _$E251
// FUNCTION: STBC 0x006938c0 _$E256
// FUNCTION: STBC 0x006938d0 _$E255
// FUNCTION: STBC 0x006938e0 _$E260
// FUNCTION: STBC 0x006938f0 _$E259
// FUNCTION: STBC 0x00693900 _$E264
// FUNCTION: STBC 0x00693910 _$E263
// FUNCTION: STBC 0x00693920 _$E268
// FUNCTION: STBC 0x00693930 _$E267
// FUNCTION: STBC 0x00693940 _$E272
// FUNCTION: STBC 0x00693950 _$E271
// FUNCTION: STBC 0x00693960 _$E276
// FUNCTION: STBC 0x00693970 _$E275
// FUNCTION: STBC 0x00693980 _$E281
// FUNCTION: STBC 0x00693990 _$E280
// FUNCTION: STBC 0x006939a0 _$E286
// FUNCTION: STBC 0x006939b0 _$E285
// FUNCTION: STBC 0x006939f0 _$E290
// FUNCTION: STBC 0x00693a00 _$E289
// FUNCTION: STBC 0x00693a10 _$E295
// FUNCTION: STBC 0x00693a20 _$E294
// FUNCTION: STBC 0x00693a30 _$E299
// FUNCTION: STBC 0x00693a40 _$E298
// FUNCTION: STBC 0x00693a50 _$E303
// FUNCTION: STBC 0x00693a60 _$E302
// FUNCTION: STBC 0x00693a70 _$E307
// FUNCTION: STBC 0x00693a80 _$E306
// FUNCTION: STBC 0x00693a90 _$E311
// FUNCTION: STBC 0x00693aa0 _$E310
// FUNCTION: STBC 0x00693ab0 _$E316
// FUNCTION: STBC 0x00693ac0 _$E315
// FUNCTION: STBC 0x00693ad0 _$E320
// FUNCTION: STBC 0x00693ae0 _$E319
// FUNCTION: STBC 0x00693af0 _$E324
// FUNCTION: STBC 0x00693b00 _$E323
// FUNCTION: STBC 0x00693b10 _$E328
// FUNCTION: STBC 0x00693b20 _$E327
// FUNCTION: STBC 0x00693b30 _$E334
// FUNCTION: STBC 0x00693b40 _$E333
// FUNCTION: STBC 0x00693b50 _$E339
// FUNCTION: STBC 0x00693b60 _$E338
// FUNCTION: STBC 0x00693b70 _$E344
// FUNCTION: STBC 0x00693b80 _$E343
// FUNCTION: STBC 0x00693b90 _$E348
// FUNCTION: STBC 0x00693ba0 _$E347
// FUNCTION: STBC 0x00693bb0 _$E353
// FUNCTION: STBC 0x00693bc0 _$E352
// FUNCTION: STBC 0x00693bd0 _$E357
// FUNCTION: STBC 0x00693be0 _$E356
// FUNCTION: STBC 0x00693bf0 _$E361
// FUNCTION: STBC 0x00693c00 _$E360
// FUNCTION: STBC 0x00693c10 _$E366
// FUNCTION: STBC 0x00693c20 _$E365
// FUNCTION: STBC 0x00693c30 _$E370
// FUNCTION: STBC 0x00693c40 _$E369
// FUNCTION: STBC 0x00693c50 _$E375
// FUNCTION: STBC 0x00693c60 _$E374
// FUNCTION: STBC 0x00693c70 _$E379
// FUNCTION: STBC 0x00693c80 _$E378
// FUNCTION: STBC 0x00693c90 _$E383
// FUNCTION: STBC 0x00693ca0 _$E382
// FUNCTION: STBC 0x00693cb0 _$E388
// FUNCTION: STBC 0x00693cc0 _$E387
// FUNCTION: STBC 0x00693cd0 _$E393
// FUNCTION: STBC 0x00693ce0 _$E392
// FUNCTION: STBC 0x00693cf0 _$E397
// FUNCTION: STBC 0x00693d00 _$E396
// FUNCTION: STBC 0x00693d10 _$E401
// FUNCTION: STBC 0x00693d20 _$E400
// FUNCTION: STBC 0x00693d30 _$E406
// FUNCTION: STBC 0x00693d40 _$E405
// FUNCTION: STBC 0x00693d50 _$E410
// FUNCTION: STBC 0x00693d60 _$E409
// FUNCTION: STBC 0x00693d70 _$E414
// FUNCTION: STBC 0x00693d80 _$E413
// FUNCTION: STBC 0x00693d90 _$E418
// FUNCTION: STBC 0x00693da0 _$E417
// FUNCTION: STBC 0x00693db0 _$E422
// FUNCTION: STBC 0x00693dc0 _$E421
// FUNCTION: STBC 0x00693dd0 _$E431
// FUNCTION: STBC 0x00693de0 _$E430
// FUNCTION: STBC 0x00693df0 _$E436
// FUNCTION: STBC 0x00693e00 _$E435
// FUNCTION: STBC 0x00693e10 _$E440
// FUNCTION: STBC 0x00693e20 _$E439
// FUNCTION: STBC 0x00693e30 _$E445
// FUNCTION: STBC 0x00693e40 _$E444
// FUNCTION: STBC 0x00693e50 _$E450
// FUNCTION: STBC 0x00693e60 _$E449
// FUNCTION: STBC 0x00693e70 _$E520
// FUNCTION: STBC 0x00693e80 _$E519
// FUNCTION: STBC 0x00693e90 _$E525
// FUNCTION: STBC 0x00693ea0 _$E524
// FUNCTION: STBC 0x00693eb0 _$E529
// FUNCTION: STBC 0x00693ec0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006939c0 _$E553
// FUNCTION: STBC 0x006939e0 _$E552

/*
================
SubsystemProperty::Cast

The property as a SubsystemProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006923f0 ?Cast@SubsystemProperty@@SAPAV1@PAVTGModelProperty@@@Z
SubsystemProperty *SubsystemProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_SUBSYSTEM_PROPERTY ) ) {
		return (SubsystemProperty *)property;
	}
	return NULL;
}

/*
================
SubsystemProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00692420
SubsystemProperty *SubsystemProperty::Create( char *name ) {
	SubsystemProperty *property = new SubsystemProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
SubsystemProperty::SubsystemProperty
================
*/
// FUNCTION: STBC 0x00692470
SubsystemProperty::SubsystemProperty( long id ) : TGModelProperty( id ) {
	maxCondition = 200.0f;
	critical = false;
	targetable = true;
	primary = true;
	position = NiPoint3::ZERO;
	position2D = NiPoint2::ZERO;
	debugNode = NULL;
	repairComplexity = 1.0f;
	disabledPercentage = 0.5f;
	radius = 0.25f;
}

/*
================
SubsystemProperty::~SubsystemProperty

Detaches the debug node from its parent.
================
*/
// FUNCTION: STBC 0x00692680
SubsystemProperty::~SubsystemProperty( void ) {
	if ( debugNode != NULL ) {
		debugNode->GetParent()->DetachChild( debugNode );
		debugNode = NULL;
	}
}

/*
================
SubsystemProperty::Copy
================
*/
// FUNCTION: STBC 0x00692710
bool SubsystemProperty::Copy( TGModelProperty *property ) {
	SubsystemProperty *subsystem = Cast( property );
	bool copied = TGModelProperty::Copy( property );
	if ( copied == true ) {
		SetMaxCondition( subsystem->GetMaxCondition() );
		SetCritical( subsystem->IsCritical() );
		SetTargetable( subsystem->IsTargetable() );
		SetPrimary( subsystem->IsPrimary() );
		SetPosition( subsystem->GetPosition() );
		SetPosition2D( subsystem->GetPosition2D() );
		SetRepairComplexity( subsystem->GetRepairComplexity() );
		SetDisabledPercentage( subsystem->GetDisabledPercentage() );
		SetRadius( subsystem->GetRadius() );
	}
	return copied;
}

/*
================
SubsystemProperty::WriteInit
================
*/
// FUNCTION: STBC 0x006927e0
void SubsystemProperty::WriteInit( TGStream *stream, char *variableName ) {
	char *line = new char[2048];
	NiPoint3 position = GetPosition();
	NiPoint2 position2D = GetPosition2D();

	sprintf( line, "%s.SetMaxCondition(%f)\n", variableName, GetMaxCondition() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetCritical(%d)\n", variableName, IsCritical() == true );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetTargetable(%d)\n", variableName, IsTargetable() == true );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPrimary(%d)\n", variableName, IsPrimary() == true );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPosition(%f, %f, %f)\n", variableName, position.x, position.y, position.z );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetPosition2D(%f, %f)\n", variableName, position2D.x, position2D.y );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetRepairComplexity(%f)\n", variableName, GetRepairComplexity() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetDisabledPercentage(%f)\n", variableName, GetDisabledPercentage() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetRadius(%f)\n", variableName, GetRadius() );
	stream->WriteCLine( line );

	delete line;
}

/*
================
SubsystemProperty::ShowDisplayModel

Shows the subsystem's display model under the viewer's root node, building
it the first time, or hides it.
================
*/
// FUNCTION: STBC 0x006929a0
void SubsystemProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
	if ( !show ) {
		if ( debugNode != NULL ) {
			debugNode->SetAppCulled( true );
		}
		return;
	}
	if ( debugNode == NULL ) {
		debugNode = new NiNode;
		debugNode->PrependExtraData( new DisplayModelExtraData );
		viewer->GetRootNode()->AttachChild( debugNode, false );
	}
	debugNode->SetAppCulled( false );
	if ( debugNode->GetParent() != parent ) {
		debugNode->IncRefCount();
		debugNode->GetParent()->DetachChild( debugNode );
		viewer->GetRootNode()->AttachChild( debugNode, false );
		debugNode->DecRefCount();
	}
	UpdateDisplayModel( viewer->GetRootNode() );
}

/*
================
SubsystemProperty::UpdateDisplayModel

Builds the display model the first time: an unlit, opaque copy of the
geometry CreateAxisLines makes for the subsystem's radius; later calls resize
it with UpdateAxisLines. The root node goes unused.
================
*/
// FUNCTION: STBC 0x00692b10
void SubsystemProperty::UpdateDisplayModel( NiNode *root ) {
	float radius = GetRadius();
	if ( debugNode->GetChildCount() == 0 ) {
		NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
		debugNode->AttachProperty( vertexColor );

		NiAlphaProperty *alpha = new NiAlphaProperty;
		alpha->SetAlphaBlending( false );
		debugNode->AttachProperty( alpha );

		debugNode->AttachChild( CreateAxisLines( radius ), false );
		debugNode->Update( 0.0f );
		debugNode->UpdateProperties();
	} else {
		UpdateAxisLines( radius );
		debugNode->Update( 0.0f );
	}
}

/*
================
SubsystemProperty::CreateAxisLines

The display geometry: six white lines of the given length from the position,
along each axis both ways.
================
*/
// FUNCTION: STBC 0x00692cc0
NiAVObject *SubsystemProperty::CreateAxisLines( float radius ) {
	NiPoint3 *vertices = new NiPoint3[12];
	vertices[0] = position;
	vertices[1] = NiPoint3::UNIT_Y * radius + position;
	vertices[2] = position;
	vertices[3] = NiPoint3::UNIT_Z * radius + position;
	vertices[4] = position;
	vertices[5] = NiPoint3::UNIT_X * radius + position;
	vertices[6] = position;
	vertices[7] = position - NiPoint3::UNIT_Y * radius;
	vertices[8] = position;
	vertices[9] = position - NiPoint3::UNIT_Z * radius;
	vertices[10] = position;
	vertices[11] = position - NiPoint3::UNIT_X * radius;

	NiColorA *colors = new NiColorA[12];
	int i;
	for ( i = 0; i < 12; i++ ) {
		colors[i] = NiColorA( 1.0f, 1.0f, 1.0f, 1.0f );
	}

	// room for 24 flags; the lines use 12
	unsigned char *flags = new unsigned char[24];
	for ( i = 0; i < 12; i++ ) {
		if ( i % 2 == 0 ) {
			flags[i] = true;
		} else {
			flags[i] = false;
		}
	}

	NiLines *lines = new NiLines( 12, vertices, colors, NULL, flags );
	NiBound &bound = lines->GetLinesData()->GetBound();
	bound.radius = 2.0f;
	bound.needUpdate = true;
	return lines;
}

/*
================
SubsystemProperty::UpdateAxisLines

Moves the six lines of CreateAxisLines to the present position at the given
length.
================
*/
// FUNCTION: STBC 0x006930b0
void SubsystemProperty::UpdateAxisLines( float radius ) {
	NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 0 );
	NiPoint3 *vertices = lines->GetLinesData()->GetVertices();
	vertices[0] = position;
	vertices[1] = NiPoint3::UNIT_Y * radius + position;
	vertices[2] = position;
	vertices[3] = NiPoint3::UNIT_Z * radius + position;
	vertices[4] = position;
	vertices[5] = NiPoint3::UNIT_X * radius + position;
	vertices[6] = position;
	vertices[7] = position - NiPoint3::UNIT_Y * radius;
	vertices[8] = position;
	vertices[9] = position - NiPoint3::UNIT_Z * radius;
	vertices[10] = position;
	vertices[11] = position - NiPoint3::UNIT_X * radius;
	NiBound &bound = lines->GetLinesData()->GetBound();
	bound.radius = radius;
	bound.needUpdate = true;
	lines->GetLinesData()->IncRevisionID();
}

/*
================
SubsystemProperty::Serialize
================
*/
// FUNCTION: STBC 0x006933b0
bool SubsystemProperty::Serialize( TGStream *stream ) {
	if ( !TGModelProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( maxCondition );
	stream->WriteBool( critical );
	stream->WriteBool( targetable );
	stream->WriteBool( primary );
	stream->WriteFloat( position.x );
	stream->WriteFloat( position.y );
	stream->WriteFloat( position.z );
	stream->WriteFloat( position2D.x );
	stream->WriteFloat( position2D.y );
	stream->WriteFloat( repairComplexity );
	stream->WriteFloat( disabledPercentage );
	stream->WriteFloat( radius );
	return true;
}

/*
================
SubsystemProperty::UnSerialize
================
*/
// FUNCTION: STBC 0x00693460
bool SubsystemProperty::UnSerialize( TGStream *stream ) {
	if ( !TGModelProperty::UnSerialize( stream ) ) {
		return false;
	}
	maxCondition = stream->ReadFloat();
	critical = stream->ReadBool();
	targetable = stream->ReadBool();
	primary = stream->ReadBool();
	position.x = stream->ReadFloat();
	position.y = stream->ReadFloat();
	position.z = stream->ReadFloat();
	position2D.x = stream->ReadFloat();
	position2D.y = stream->ReadFloat();
	repairComplexity = stream->ReadFloat();
	disabledPercentage = stream->ReadFloat();
	radius = stream->ReadFloat();
	return true;
}
