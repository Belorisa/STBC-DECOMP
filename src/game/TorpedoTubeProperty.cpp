/*
===============================================================================

	TorpedoTubeProperty.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include <stdio.h>

#include "TorpedoTubeProperty.h"
#include "DisplayModelExtraData.h"
#include "ModelPropertyViewer.h"
#include "NiNode.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00695ce0 _$E36
// FUNCTION: STBC 0x00695cf0 _$E33
// FUNCTION: STBC 0x00695d00 _$E35
// FUNCTION: STBC 0x00695d10 _$E34
// FUNCTION: STBC 0x00695d20 _$E42
// FUNCTION: STBC 0x00695d30 _$E39
// FUNCTION: STBC 0x00695d40 _$E41
// FUNCTION: STBC 0x00695d50 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00695d60 _$E87
// FUNCTION: STBC 0x00695d70 _$E86
// FUNCTION: STBC 0x00695d80 _$E91
// FUNCTION: STBC 0x00695d90 _$E90
// FUNCTION: STBC 0x00695da0 _$E111
// FUNCTION: STBC 0x00695db0 _$E110
// FUNCTION: STBC 0x00695dc0 _$E115
// FUNCTION: STBC 0x00695dd0 _$E114
// FUNCTION: STBC 0x00695de0 _$E119
// FUNCTION: STBC 0x00695df0 _$E118
// FUNCTION: STBC 0x00695e00 _$E123
// FUNCTION: STBC 0x00695e10 _$E122
// FUNCTION: STBC 0x00695e20 _$E129
// FUNCTION: STBC 0x00695e30 _$E128
// FUNCTION: STBC 0x00695e40 _$E140
// FUNCTION: STBC 0x00695e50 _$E139
// FUNCTION: STBC 0x00695e60 _$E154
// FUNCTION: STBC 0x00695e70 _$E153
// FUNCTION: STBC 0x00695e80 _$E159
// FUNCTION: STBC 0x00695e90 _$E158
// FUNCTION: STBC 0x00695ea0 _$E168
// FUNCTION: STBC 0x00695eb0 _$E167
// FUNCTION: STBC 0x00695ec0 _$E172
// FUNCTION: STBC 0x00695ed0 _$E171
// FUNCTION: STBC 0x00695ee0 _$E179
// FUNCTION: STBC 0x00695ef0 _$E178
// FUNCTION: STBC 0x00695f00 _$E186
// FUNCTION: STBC 0x00695f10 _$E185
// FUNCTION: STBC 0x00695f20 _$E196
// FUNCTION: STBC 0x00695f30 _$E195
// FUNCTION: STBC 0x00695f40 _$E200
// FUNCTION: STBC 0x00695f50 _$E199
// FUNCTION: STBC 0x00695f60 _$E205
// FUNCTION: STBC 0x00695f70 _$E204
// FUNCTION: STBC 0x00695f80 _$E210
// FUNCTION: STBC 0x00695f90 _$E209
// FUNCTION: STBC 0x00695fa0 _$E219
// FUNCTION: STBC 0x00695fb0 _$E218
// FUNCTION: STBC 0x00695fc0 _$E223
// FUNCTION: STBC 0x00695fd0 _$E222
// FUNCTION: STBC 0x00695fe0 _$E230
// FUNCTION: STBC 0x00695ff0 _$E229
// FUNCTION: STBC 0x00696000 _$E234
// FUNCTION: STBC 0x00696010 _$E233
// FUNCTION: STBC 0x00696020 _$E240
// FUNCTION: STBC 0x00696030 _$E239
// FUNCTION: STBC 0x00696040 _$E244
// FUNCTION: STBC 0x00696050 _$E243
// FUNCTION: STBC 0x00696060 _$E248
// FUNCTION: STBC 0x00696070 _$E247
// FUNCTION: STBC 0x00696080 _$E252
// FUNCTION: STBC 0x00696090 _$E251
// FUNCTION: STBC 0x006960a0 _$E256
// FUNCTION: STBC 0x006960b0 _$E255
// FUNCTION: STBC 0x006960c0 _$E260
// FUNCTION: STBC 0x006960d0 _$E259
// FUNCTION: STBC 0x006960e0 _$E264
// FUNCTION: STBC 0x006960f0 _$E263
// FUNCTION: STBC 0x00696100 _$E268
// FUNCTION: STBC 0x00696110 _$E267
// FUNCTION: STBC 0x00696120 _$E272
// FUNCTION: STBC 0x00696130 _$E271
// FUNCTION: STBC 0x00696140 _$E276
// FUNCTION: STBC 0x00696150 _$E275
// FUNCTION: STBC 0x00696160 _$E281
// FUNCTION: STBC 0x00696170 _$E280
// FUNCTION: STBC 0x00696180 _$E286
// FUNCTION: STBC 0x00696190 _$E285
// FUNCTION: STBC 0x006961a0 _$E290
// FUNCTION: STBC 0x006961b0 _$E289
// FUNCTION: STBC 0x006961c0 _$E295
// FUNCTION: STBC 0x006961d0 _$E294
// FUNCTION: STBC 0x006961e0 _$E299
// FUNCTION: STBC 0x006961f0 _$E298
// FUNCTION: STBC 0x00696200 _$E303
// FUNCTION: STBC 0x00696210 _$E302
// FUNCTION: STBC 0x00696250 _$E307
// FUNCTION: STBC 0x00696260 _$E306
// FUNCTION: STBC 0x00696270 _$E311
// FUNCTION: STBC 0x00696280 _$E310
// FUNCTION: STBC 0x00696290 _$E316
// FUNCTION: STBC 0x006962a0 _$E315
// FUNCTION: STBC 0x006962b0 _$E320
// FUNCTION: STBC 0x006962c0 _$E319
// FUNCTION: STBC 0x006962d0 _$E324
// FUNCTION: STBC 0x006962e0 _$E323
// FUNCTION: STBC 0x006962f0 _$E328
// FUNCTION: STBC 0x00696300 _$E327
// FUNCTION: STBC 0x00696310 _$E334
// FUNCTION: STBC 0x00696320 _$E333
// FUNCTION: STBC 0x00696330 _$E339
// FUNCTION: STBC 0x00696340 _$E338
// FUNCTION: STBC 0x00696350 _$E344
// FUNCTION: STBC 0x00696360 _$E343
// FUNCTION: STBC 0x00696370 _$E348
// FUNCTION: STBC 0x00696380 _$E347
// FUNCTION: STBC 0x00696390 _$E353
// FUNCTION: STBC 0x006963a0 _$E352
// FUNCTION: STBC 0x006963b0 _$E357
// FUNCTION: STBC 0x006963c0 _$E356
// FUNCTION: STBC 0x006963d0 _$E361
// FUNCTION: STBC 0x006963e0 _$E360
// FUNCTION: STBC 0x006963f0 _$E366
// FUNCTION: STBC 0x00696400 _$E365
// FUNCTION: STBC 0x00696410 _$E370
// FUNCTION: STBC 0x00696420 _$E369
// FUNCTION: STBC 0x00696430 _$E375
// FUNCTION: STBC 0x00696440 _$E374
// FUNCTION: STBC 0x00696450 _$E379
// FUNCTION: STBC 0x00696460 _$E378
// FUNCTION: STBC 0x00696470 _$E383
// FUNCTION: STBC 0x00696480 _$E382
// FUNCTION: STBC 0x00696490 _$E388
// FUNCTION: STBC 0x006964a0 _$E387
// FUNCTION: STBC 0x006964b0 _$E393
// FUNCTION: STBC 0x006964c0 _$E392
// FUNCTION: STBC 0x006964d0 _$E397
// FUNCTION: STBC 0x006964e0 _$E396
// FUNCTION: STBC 0x006964f0 _$E401
// FUNCTION: STBC 0x00696500 _$E400
// FUNCTION: STBC 0x00696510 _$E406
// FUNCTION: STBC 0x00696520 _$E405
// FUNCTION: STBC 0x00696530 _$E410
// FUNCTION: STBC 0x00696540 _$E409
// FUNCTION: STBC 0x00696550 _$E414
// FUNCTION: STBC 0x00696560 _$E413
// FUNCTION: STBC 0x00696570 _$E418
// FUNCTION: STBC 0x00696580 _$E417
// FUNCTION: STBC 0x00696590 _$E422
// FUNCTION: STBC 0x006965a0 _$E421
// FUNCTION: STBC 0x006965b0 _$E431
// FUNCTION: STBC 0x006965c0 _$E430
// FUNCTION: STBC 0x006965d0 _$E436
// FUNCTION: STBC 0x006965e0 _$E435
// FUNCTION: STBC 0x006965f0 _$E440
// FUNCTION: STBC 0x00696600 _$E439
// FUNCTION: STBC 0x00696610 _$E445
// FUNCTION: STBC 0x00696620 _$E444
// FUNCTION: STBC 0x00696630 _$E450
// FUNCTION: STBC 0x00696640 _$E449
// FUNCTION: STBC 0x00696650 _$E520
// FUNCTION: STBC 0x00696660 _$E519
// FUNCTION: STBC 0x00696670 _$E525
// FUNCTION: STBC 0x00696680 _$E524
// FUNCTION: STBC 0x00696690 _$E529
// FUNCTION: STBC 0x006966a0 _$E528

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00696220 _$E553
// FUNCTION: STBC 0x00696240 _$E552

/*
================
TorpedoTubeProperty::Cast

The property as a TorpedoTubeProperty; NULL when it is none.
================
*/
// FUNCTION: STBC 0x00694fe0 ?Cast@TorpedoTubeProperty@@SAPAV1@PAVTGModelProperty@@@Z
TorpedoTubeProperty *TorpedoTubeProperty::Cast( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( CT_TORPEDO_TUBE_PROPERTY ) ) {
		return (TorpedoTubeProperty *)property;
	}
	return NULL;
}

/*
================
TorpedoTubeProperty::Create

A new property of the name.
================
*/
// FUNCTION: STBC 0x00695010
TorpedoTubeProperty *TorpedoTubeProperty::Create( char *name ) {
	TorpedoTubeProperty *property = new TorpedoTubeProperty;
	property->SetName( TGString( name ) );
	return property;
}

/*
================
TorpedoTubeProperty::TorpedoTubeProperty
================
*/
// FUNCTION: STBC 0x00695070
TorpedoTubeProperty::TorpedoTubeProperty( long id ) : WeaponProperty( id ) {
	direction = NiPoint3::UNIT_Y;
	right = NiPoint3::UNIT_X;
	immediateDelay = 0.25f;
	reloadDelay = 5.0f;
	maxReady = 3;
	debugNode = NULL;
	SetDamageRadiusFactor( 0.6f );
	SetDumbfire( true );
}

/*
================
TorpedoTubeProperty::~TorpedoTubeProperty
================
*/
// FUNCTION: STBC 0x006952c0
TorpedoTubeProperty::~TorpedoTubeProperty( void ) {
	if ( debugNode != NULL ) {
		debugNode->GetParent()->DetachChild( debugNode );
		debugNode = NULL;
	}
}

/*
================
TorpedoTubeProperty::Copy
================
*/
// FUNCTION: STBC 0x00695350
bool TorpedoTubeProperty::Copy( TGModelProperty *property ) {
	TorpedoTubeProperty *torpedoTube = Cast( property );
	bool copied = WeaponProperty::Copy( property );
	if ( copied == true ) {
		SetImmediateDelay( torpedoTube->GetImmediateDelay() );
		SetReloadDelay( torpedoTube->GetReloadDelay() );
		SetMaxReady( torpedoTube->GetMaxReady() );
		direction = torpedoTube->GetDirection();
		right = torpedoTube->GetRight();
	}
	return copied;
}

/*
================
TorpedoTubeProperty::ShowDisplayModel

Shows the tube's display model under the viewer's root node, building it the
first time, or hides it.
================
*/
// FUNCTION: STBC 0x006953f0
void TorpedoTubeProperty::ShowDisplayModel( bool show, ModelPropertyViewer *viewer, NiNode *parent ) {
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
TorpedoTubeProperty::UpdateDisplayModel

Builds the tube's display model the first time: a red line along the launch
direction, a third of the root node's bound long, and a green one along the
right axis, the subsystem's radius long, unlit and opaque. Later calls move
the two lines to the present values.
================
*/
// FUNCTION: STBC 0x00695560
void TorpedoTubeProperty::UpdateDisplayModel( NiNode *root ) {
	float length = root->GetWorldBound().GetRadius() * 0.33f;
	NiPoint3 origin = GetPosition();
	if ( debugNode->GetChildCount() == 0 ) {
		NiPoint3 *vertices = new NiPoint3[4];
		vertices[0] = origin;
		vertices[1] = length * direction + origin;
		vertices[2] = origin;
		vertices[3] = GetRadius() * right + origin;

		NiColorA *colors = new NiColorA[4];
		colors[0] = NiColorA( 1.0f, 0.0f, 0.0f, 1.0f );
		colors[1] = NiColorA( 1.0f, 0.0f, 0.0f, 1.0f );
		colors[2] = NiColorA( 0.0f, 1.0f, 0.0f, 1.0f );
		colors[3] = NiColorA( 0.0f, 1.0f, 0.0f, 1.0f );

		unsigned char *flags = new unsigned char[4];
		flags[0] = true;
		flags[1] = false;
		flags[2] = true;
		flags[3] = false;

		debugNode->AttachChild( new NiLines( 4, vertices, colors, NULL, flags ), false );

		NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
		vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
		vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
		debugNode->AttachProperty( vertexColor );

		NiAlphaProperty *alpha = new NiAlphaProperty;
		alpha->SetAlphaBlending( false );
		debugNode->AttachProperty( alpha );

		debugNode->Update( 0.0f );
		debugNode->UpdateProperties();
	} else {
		NiPointer<NiLines> lines = (NiLines *)debugNode->GetAt( 0 );
		NiPoint3 *vertices = lines->GetVertices();
		vertices[0] = origin;
		vertices[1] = length * direction + origin;
		vertices[2] = origin;
		vertices[3] = origin + right * GetRadius();
		NiBound &bound = lines->GetModelBound();
		bound.radius = length;
		bound.needUpdate = true;
		lines->MarkModelDataChanged();
		debugNode->Update( 0.0f );
	}
}

/*
================
TorpedoTubeProperty::WriteInit
================
*/
// FUNCTION: STBC 0x006959f0
void TorpedoTubeProperty::WriteInit( TGStream *stream, char *variableName ) {
	char line[2048];

	WeaponProperty::WriteInit( stream, variableName );

	sprintf( line, "%s.SetImmediateDelay(%f)\n", variableName, GetImmediateDelay() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetReloadDelay(%f)\n", variableName, GetReloadDelay() );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetMaxReady(%d)\n", variableName, GetMaxReady() );
	stream->WriteCLine( line );
	sprintf( line, "%sDirection = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sDirection.SetXYZ(%f, %f, %f)\n", variableName, direction.x, direction.y, direction.z );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetDirection(%sDirection)\n", variableName, variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sRight = App.TGPoint3()\n", variableName );
	stream->WriteCLine( line );
	sprintf( line, "%sRight.SetXYZ(%f, %f, %f)\n", variableName, right.x, right.y, right.z );
	stream->WriteCLine( line );
	sprintf( line, "%s.SetRight(%sRight)\n", variableName, variableName );
	stream->WriteCLine( line );
}

/*
================
TorpedoTubeProperty::Serialize
================
*/
// FUNCTION: STBC 0x00695b90
bool TorpedoTubeProperty::Serialize( TGStream *stream ) {
	if ( !WeaponProperty::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( direction.GetX() );
	stream->WriteFloat( direction.GetY() );
	stream->WriteFloat( direction.GetZ() );
	stream->WriteFloat( right.GetX() );
	stream->WriteFloat( right.GetY() );
	stream->WriteFloat( right.GetZ() );
	stream->WriteFloat( immediateDelay );
	stream->WriteFloat( reloadDelay );
	stream->WriteLong( maxReady );
	return true;
}

/*
================
TorpedoTubeProperty::UnSerialize

The display model is not streamed.
================
*/
// FUNCTION: STBC 0x00695c30
bool TorpedoTubeProperty::UnSerialize( TGStream *stream ) {
	if ( !WeaponProperty::UnSerialize( stream ) ) {
		return false;
	}
	debugNode = NULL;
	direction.SetXYZ( stream->ReadFloat(), stream->ReadFloat(), stream->ReadFloat() );
	right.SetXYZ( stream->ReadFloat(), stream->ReadFloat(), stream->ReadFloat() );
	immediateDelay = stream->ReadFloat();
	reloadDelay = stream->ReadFloat();
	maxReady = stream->ReadLong();
	return true;
}
