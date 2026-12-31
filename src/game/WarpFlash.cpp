/*
===============================================================================

	WarpFlash.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "WarpFlash.h"
#include <stdio.h>
#include "SetClass.h"
#include "UtopiaModule.h"
#include "NiAlphaProperty.h"
#include "NiBillboardNode.h"
#include "NiTextureModeProperty.h"
#include "NiTextureProperty.h"
#include "NiTriShape.h"
#include "NiVertexColorProperty.h"
#include "NiZBufferProperty.h"
#include "NiAnimation.h"
#include "NiFlipController.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004d5900 _$E761
// FUNCTION: STBC 0x004d5920 _$E760

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004d4450 _$E36
// FUNCTION: STBC 0x004d4460 _$E33
// FUNCTION: STBC 0x004d4470 _$E35
// FUNCTION: STBC 0x004d4480 _$E34
// FUNCTION: STBC 0x004d4490 _$E42
// FUNCTION: STBC 0x004d44a0 _$E39
// FUNCTION: STBC 0x004d44b0 _$E41
// FUNCTION: STBC 0x004d44c0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004d4130 _$E562
// FUNCTION: STBC 0x004d4140 _$E561
// FUNCTION: STBC 0x004d4150 _$E566
// FUNCTION: STBC 0x004d4160 _$E565
// FUNCTION: STBC 0x004d4170 _$E570
// FUNCTION: STBC 0x004d4180 _$E569
// FUNCTION: STBC 0x004d4190 _$E574
// FUNCTION: STBC 0x004d41a0 _$E573
// FUNCTION: STBC 0x004d41b0 _$E583
// FUNCTION: STBC 0x004d41c0 _$E582
// FUNCTION: STBC 0x004d41d0 _$E597
// FUNCTION: STBC 0x004d41e0 _$E596
// FUNCTION: STBC 0x004d41f0 _$E601
// FUNCTION: STBC 0x004d4200 _$E600
// FUNCTION: STBC 0x004d4210 _$E605
// FUNCTION: STBC 0x004d4220 _$E604
// FUNCTION: STBC 0x004d4230 _$E608
// FUNCTION: STBC 0x004d4240 _$E607
// FUNCTION: STBC 0x004d4250 _$E611
// FUNCTION: STBC 0x004d4260 _$E610
// FUNCTION: STBC 0x004d4270 _$E615
// FUNCTION: STBC 0x004d4280 _$E614
// FUNCTION: STBC 0x004d4290 _$E619
// FUNCTION: STBC 0x004d42a0 _$E618
// FUNCTION: STBC 0x004d42b0 _$E623
// FUNCTION: STBC 0x004d42c0 _$E622
// FUNCTION: STBC 0x004d42d0 _$E626
// FUNCTION: STBC 0x004d42e0 _$E625
// FUNCTION: STBC 0x004d42f0 _$E629
// FUNCTION: STBC 0x004d4300 _$E628
// FUNCTION: STBC 0x004d4310 _$E632
// FUNCTION: STBC 0x004d4320 _$E631
// FUNCTION: STBC 0x004d4330 _$E635
// FUNCTION: STBC 0x004d4340 _$E634
// FUNCTION: STBC 0x004d4350 _$E638
// FUNCTION: STBC 0x004d4360 _$E637
// FUNCTION: STBC 0x004d4370 _$E641
// FUNCTION: STBC 0x004d4380 _$E640
// FUNCTION: STBC 0x004d4390 _$E649
// FUNCTION: STBC 0x004d43a0 _$E648
// FUNCTION: STBC 0x004d43b0 _$E653
// FUNCTION: STBC 0x004d43c0 _$E652
// FUNCTION: STBC 0x004d43d0 _$E656
// FUNCTION: STBC 0x004d43e0 _$E655
// FUNCTION: STBC 0x004d43f0 _$E660
// FUNCTION: STBC 0x004d4400 _$E659
// FUNCTION: STBC 0x004d4410 _$E664
// FUNCTION: STBC 0x004d4420 _$E663
// FUNCTION: STBC 0x004d4430 _$E668
// FUNCTION: STBC 0x004d4440 _$E667
// FUNCTION: STBC 0x004d44d0 _$E672
// FUNCTION: STBC 0x004d44e0 _$E671
// FUNCTION: STBC 0x004d44f0 _$E676
// FUNCTION: STBC 0x004d4500 _$E675
// FUNCTION: STBC 0x004d4510 _$E680
// FUNCTION: STBC 0x004d4520 _$E679
// FUNCTION: STBC 0x004d4530 _$E684
// FUNCTION: STBC 0x004d4540 _$E683
// FUNCTION: STBC 0x004d4550 _$E87
// FUNCTION: STBC 0x004d4560 _$E86
// FUNCTION: STBC 0x004d4570 _$E688
// FUNCTION: STBC 0x004d4580 _$E687
// FUNCTION: STBC 0x004d4590 _$E91
// FUNCTION: STBC 0x004d45a0 _$E90
// FUNCTION: STBC 0x004d45b0 _$E692
// FUNCTION: STBC 0x004d45c0 _$E691
// FUNCTION: STBC 0x004d45d0 _$E695
// FUNCTION: STBC 0x004d45e0 _$E694
// FUNCTION: STBC 0x004d45f0 _$E698
// FUNCTION: STBC 0x004d4600 _$E697
// FUNCTION: STBC 0x004d4610 _$E702
// FUNCTION: STBC 0x004d4620 _$E701
// FUNCTION: STBC 0x004d4630 _$E706
// FUNCTION: STBC 0x004d4640 _$E705
// FUNCTION: STBC 0x004d4650 _$E710
// FUNCTION: STBC 0x004d4660 _$E709
// FUNCTION: STBC 0x004d4670 _$E714
// FUNCTION: STBC 0x004d4680 _$E713
// FUNCTION: STBC 0x004d4690 _$E718
// FUNCTION: STBC 0x004d46a0 _$E717
// FUNCTION: STBC 0x004d46b0 _$E111
// FUNCTION: STBC 0x004d46c0 _$E110
// FUNCTION: STBC 0x004d46d0 _$E722
// FUNCTION: STBC 0x004d46e0 _$E721
// FUNCTION: STBC 0x004d46f0 _$E115
// FUNCTION: STBC 0x004d4700 _$E114
// FUNCTION: STBC 0x004d4710 _$E119
// FUNCTION: STBC 0x004d4720 _$E118
// FUNCTION: STBC 0x004d4730 _$E727
// FUNCTION: STBC 0x004d4740 _$E726
// FUNCTION: STBC 0x004d4750 _$E123
// FUNCTION: STBC 0x004d4760 _$E122
// FUNCTION: STBC 0x004d4770 _$E129
// FUNCTION: STBC 0x004d4780 _$E128
// FUNCTION: STBC 0x004d4790 _$E731
// FUNCTION: STBC 0x004d47a0 _$E730
// FUNCTION: STBC 0x004d47b0 _$E735
// FUNCTION: STBC 0x004d47c0 _$E734
// FUNCTION: STBC 0x004d47d0 _$E738
// FUNCTION: STBC 0x004d47e0 _$E737
// FUNCTION: STBC 0x004d47f0 _$E741
// FUNCTION: STBC 0x004d4800 _$E740
// FUNCTION: STBC 0x004d4810 _$E745
// FUNCTION: STBC 0x004d4820 _$E744
// FUNCTION: STBC 0x004d4830 _$E749
// FUNCTION: STBC 0x004d4840 _$E748
// FUNCTION: STBC 0x004d50d0 _$E140
// FUNCTION: STBC 0x004d50e0 _$E139
// FUNCTION: STBC 0x004d50f0 _$E154
// FUNCTION: STBC 0x004d5100 _$E153
// FUNCTION: STBC 0x004d5110 _$E159
// FUNCTION: STBC 0x004d5120 _$E158
// FUNCTION: STBC 0x004d5130 _$E168
// FUNCTION: STBC 0x004d5140 _$E167
// FUNCTION: STBC 0x004d5150 _$E172
// FUNCTION: STBC 0x004d5160 _$E171
// FUNCTION: STBC 0x004d5180 _$E179
// FUNCTION: STBC 0x004d5190 _$E178
// FUNCTION: STBC 0x004d51a0 _$E186
// FUNCTION: STBC 0x004d51b0 _$E185
// FUNCTION: STBC 0x004d51c0 _$E196
// FUNCTION: STBC 0x004d51d0 _$E195
// FUNCTION: STBC 0x004d51e0 _$E200
// FUNCTION: STBC 0x004d51f0 _$E199
// FUNCTION: STBC 0x004d5200 _$E205
// FUNCTION: STBC 0x004d5210 _$E204
// FUNCTION: STBC 0x004d5220 _$E210
// FUNCTION: STBC 0x004d5230 _$E209
// FUNCTION: STBC 0x004d5240 _$E219
// FUNCTION: STBC 0x004d5250 _$E218
// FUNCTION: STBC 0x004d5260 _$E223
// FUNCTION: STBC 0x004d5270 _$E222
// FUNCTION: STBC 0x004d5280 _$E230
// FUNCTION: STBC 0x004d5290 _$E229
// FUNCTION: STBC 0x004d52a0 _$E234
// FUNCTION: STBC 0x004d52b0 _$E233
// FUNCTION: STBC 0x004d52c0 _$E240
// FUNCTION: STBC 0x004d52d0 _$E239
// FUNCTION: STBC 0x004d52e0 _$E244
// FUNCTION: STBC 0x004d52f0 _$E243
// FUNCTION: STBC 0x004d5300 _$E248
// FUNCTION: STBC 0x004d5310 _$E247
// FUNCTION: STBC 0x004d5320 _$E252
// FUNCTION: STBC 0x004d5330 _$E251
// FUNCTION: STBC 0x004d5340 _$E256
// FUNCTION: STBC 0x004d5350 _$E255
// FUNCTION: STBC 0x004d5360 _$E260
// FUNCTION: STBC 0x004d5370 _$E259
// FUNCTION: STBC 0x004d5380 _$E264
// FUNCTION: STBC 0x004d5390 _$E263
// FUNCTION: STBC 0x004d53e0 _$E268
// FUNCTION: STBC 0x004d53f0 _$E267
// FUNCTION: STBC 0x004d5400 _$E272
// FUNCTION: STBC 0x004d5410 _$E271
// FUNCTION: STBC 0x004d5420 _$E276
// FUNCTION: STBC 0x004d5430 _$E275
// FUNCTION: STBC 0x004d5440 _$E281
// FUNCTION: STBC 0x004d5450 _$E280
// FUNCTION: STBC 0x004d5460 _$E286
// FUNCTION: STBC 0x004d5470 _$E285
// FUNCTION: STBC 0x004d5480 _$E290
// FUNCTION: STBC 0x004d5490 _$E289
// FUNCTION: STBC 0x004d54a0 _$E295
// FUNCTION: STBC 0x004d54b0 _$E294
// FUNCTION: STBC 0x004d54c0 _$E299
// FUNCTION: STBC 0x004d54d0 _$E298
// FUNCTION: STBC 0x004d54e0 _$E303
// FUNCTION: STBC 0x004d54f0 _$E302
// FUNCTION: STBC 0x004d5500 _$E307
// FUNCTION: STBC 0x004d5510 _$E306
// FUNCTION: STBC 0x004d5520 _$E311
// FUNCTION: STBC 0x004d5530 _$E310
// FUNCTION: STBC 0x004d5540 _$E316
// FUNCTION: STBC 0x004d5550 _$E315
// FUNCTION: STBC 0x004d5560 _$E320
// FUNCTION: STBC 0x004d5570 _$E319
// FUNCTION: STBC 0x004d5580 _$E324
// FUNCTION: STBC 0x004d5590 _$E323
// FUNCTION: STBC 0x004d55a0 _$E328
// FUNCTION: STBC 0x004d55b0 _$E327
// FUNCTION: STBC 0x004d55c0 _$E334
// FUNCTION: STBC 0x004d55d0 _$E333
// FUNCTION: STBC 0x004d55e0 _$E339
// FUNCTION: STBC 0x004d55f0 _$E338
// FUNCTION: STBC 0x004d5600 _$E344
// FUNCTION: STBC 0x004d5610 _$E343
// FUNCTION: STBC 0x004d5620 _$E348
// FUNCTION: STBC 0x004d5630 _$E347
// FUNCTION: STBC 0x004d5640 _$E353
// FUNCTION: STBC 0x004d5650 _$E352
// FUNCTION: STBC 0x004d5660 _$E357
// FUNCTION: STBC 0x004d5670 _$E356
// FUNCTION: STBC 0x004d5680 _$E361
// FUNCTION: STBC 0x004d5690 _$E360
// FUNCTION: STBC 0x004d56a0 _$E366
// FUNCTION: STBC 0x004d56b0 _$E365
// FUNCTION: STBC 0x004d56c0 _$E370
// FUNCTION: STBC 0x004d56d0 _$E369
// FUNCTION: STBC 0x004d56e0 _$E375
// FUNCTION: STBC 0x004d56f0 _$E374
// FUNCTION: STBC 0x004d5700 _$E379
// FUNCTION: STBC 0x004d5710 _$E378
// FUNCTION: STBC 0x004d5720 _$E383
// FUNCTION: STBC 0x004d5730 _$E382
// FUNCTION: STBC 0x004d5740 _$E388
// FUNCTION: STBC 0x004d5750 _$E387
// FUNCTION: STBC 0x004d5760 _$E393
// FUNCTION: STBC 0x004d5770 _$E392
// FUNCTION: STBC 0x004d5780 _$E397
// FUNCTION: STBC 0x004d5790 _$E396
// FUNCTION: STBC 0x004d57a0 _$E401
// FUNCTION: STBC 0x004d57b0 _$E400
// FUNCTION: STBC 0x004d57c0 _$E406
// FUNCTION: STBC 0x004d57d0 _$E405
// FUNCTION: STBC 0x004d57e0 _$E410
// FUNCTION: STBC 0x004d57f0 _$E409
// FUNCTION: STBC 0x004d5800 _$E414
// FUNCTION: STBC 0x004d5810 _$E413
// FUNCTION: STBC 0x004d5820 _$E418
// FUNCTION: STBC 0x004d5830 _$E417
// FUNCTION: STBC 0x004d5840 _$E422
// FUNCTION: STBC 0x004d5850 _$E421
// FUNCTION: STBC 0x004d5860 _$E431
// FUNCTION: STBC 0x004d5870 _$E430
// FUNCTION: STBC 0x004d5880 _$E436
// FUNCTION: STBC 0x004d5890 _$E435
// FUNCTION: STBC 0x004d58a0 _$E440
// FUNCTION: STBC 0x004d58b0 _$E439
// FUNCTION: STBC 0x004d58c0 _$E445
// FUNCTION: STBC 0x004d58d0 _$E444
// FUNCTION: STBC 0x004d58e0 _$E450
// FUNCTION: STBC 0x004d58f0 _$E449
// FUNCTION: STBC 0x004d5930 _$E520
// FUNCTION: STBC 0x004d5940 _$E519
// FUNCTION: STBC 0x004d5950 _$E525
// FUNCTION: STBC 0x004d5960 _$E524
// FUNCTION: STBC 0x004d5970 _$E529
// FUNCTION: STBC 0x004d5980 _$E528

// The number of the next flash's name, "Warp Flash %d" (invented name).
// DATA: STBC 0x009856fc
int WarpFlash::flashCount;

/*
================
WarpFlash::WarpFlash

At the ship: in its set, at its location and rotation, as large as its
node's bound.
================
*/
// FUNCTION: STBC 0x004d4850 ??0WarpFlash@@QAE@PAVBaseObjectClass@@M@Z
WarpFlash::WarpFlash( BaseObjectClass *ship, float time ) {
	SetClass *set = ship->GetContainingSet();
	float radius = ship->GetNode()->GetWorldBound().GetRadius();
	Init( set, &ship->GetWorldLocation(), &ship->GetWorldRotation(), radius, time );
}

/*
================
WarpFlash::WarpFlash
================
*/
// FUNCTION: STBC 0x004d48e0 ??0WarpFlash@@QAE@PAVSetClass@@PAVTGPoint3@@PAVTGMatrix3@@MM@Z
WarpFlash::WarpFlash( SetClass *set, TGPoint3 *location, TGMatrix3 *rotation, float radius, float time ) {
	Init( set, location, rotation, radius, time );
}

/*
================
WarpFlash::Init
================
*/
// FUNCTION: STBC 0x004d4950
void WarpFlash::Init( SetClass *set, const TGPoint3 *location, const TGMatrix3 *rotation, float radius, float time ) {
	startTime = g_kUtopiaModule.GetGameTime();
	endTime = startTime + time;
	flashSize = radius * 5.0f;
	NiBillboardNode *flash = CreateFlash( time );
	SetNiObject( flash );
	SetTranslate( location );

	char name[128];
	sprintf( name, "Warp Flash %d", flashCount++ );
	set->AddObjectToSet( this, name );

	TGSoundRegion *region = TGSoundRegion::GetRegion( set->GetName() );
	if ( region != NULL ) {
		TGSound *sound = g_kSoundManager.GetSound( "Warp Flash" );
		if ( sound != NULL ) {
			sound->AttachToNode( node );
			region->AddSound( sound );
			sound->Play( true );
		}
	}
}

/*
================
WarpFlash::~WarpFlash
================
*/
// FUNCTION: STBC 0x004d4a30
WarpFlash::~WarpFlash( void ) {
}

/*
================
WarpFlash::CreateFlash
================
*/
// FUNCTION: STBC 0x004d4a40
NiBillboardNode *WarpFlash::CreateFlash( float time ) {
	NiBillboardNode *node = new NiBillboardNode;

	NiPoint3 *vertices = new NiPoint3[4];
	vertices[0] = NiPoint3( -( flashSize * 0.5f ), -flashSize, 0.0f );
	vertices[1] = NiPoint3( flashSize * 0.5f, -flashSize, 0.0f );
	vertices[2] = NiPoint3( flashSize * 0.5f, flashSize, 0.0f );
	vertices[3] = NiPoint3( -( flashSize * 0.5f ), flashSize, 0.0f );

	NiPoint2 *textures = new NiPoint2[4];
	textures[0] = NiPoint2( 0.0f, 1.0f );
	textures[1] = NiPoint2( 1.0f, 1.0f );
	textures[2] = NiPoint2( 1.0f, 0.0f );
	textures[3] = NiPoint2( 0.0f, 0.0f );

	unsigned short *triangles = new unsigned short[6];
	triangles[0] = 0;
	triangles[1] = 1;
	triangles[2] = 2;
	triangles[3] = 0;
	triangles[4] = 2;
	triangles[5] = 3;

	NiTriShape *quad = new NiTriShape( 4, vertices, NULL, NULL, textures, 2, triangles );
	quad->CalculateNormals();

	NiAlphaProperty *alpha = new NiAlphaProperty;
	alpha->SetAlphaBlending( true );
	alpha->SetDestBlendMode( NiAlphaProperty::ALPHA_ONE );
	quad->AttachProperty( alpha );

	node->SetMode( NiBillboardNode::RIGID_FACE_CAMERA );
	node->AttachChild( quad, false );

	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	quad->AttachProperty( vertexColor );

	NiZBufferProperty *zBuffer = new NiZBufferProperty;
	zBuffer->SetZBufferTest( true );
	zBuffer->SetZBufferWrite( false );
	quad->AttachProperty( zBuffer );

	NiTextureModeProperty *textureMode = new NiTextureModeProperty;
	textureMode->SetApplyMode( NiTextureModeProperty::APPLY_MODULATE );
	textureMode->SetFilterMode( NiTextureModeProperty::FILTER_BILERP );
	textureMode->SetClampMode( NiTextureModeProperty::CLAMP_S_CLAMP_T );
	quad->AttachProperty( textureMode );

	NiTextureProperty *texture = new NiTextureProperty;
	quad->AttachProperty( texture );

	NiFlipController *controller = new NiFlipController;
	TGIconGroup *group = g_kIconManager.GetIconGroup( "WarpFlashTextures" );
	unsigned int count = group->GetTextures()->GetSize();
	unsigned int i;
	// MATCH-PENDING: R17, iconTexture is shown only by the registers (each loop takes one scratch
	// register more, 0x4D4E7F and 0x4D4EB5; with GetIconTexture's result used in place 94.2)
	for ( i = 0; i < count; i++ ) {
		NiTextureProperty *iconTexture = group->GetIconTexture( i );
		controller->AttachImage( iconTexture->GetImage(), i );
	}
	for ( i = 0; i < count; i++ ) {
		NiTextureProperty *iconTexture = group->GetIconTexture( count - i - 1 );
		controller->AttachImage( iconTexture->GetImage(), count + i );
	}
	controller->SetAnimType( NiTimeController::APP_INIT );
	controller->SetSecsPerFrame( time / (float)( count * 2 ) );
	controller->SetCycleType( NiTimeController::LOOP );
	controller->SetTarget( texture );
	controller->SetStartTime( startTime );
	controller->Start( startTime );
	controller->SetBeginKeyTime( 0.0f );
	controller->hiKeyTime = controller->GetSecondsPerFrame() * controller->GetImageCount();

	node->UpdateProperties();
	quad->GetShapeData()->IncRevisionID();
	return node;
}

/*
================
WarpFlash::Update

Runs the base object's update, then ends the flash once the time runs past
its end time.
================
*/
// FUNCTION: STBC 0x004d4fc0
void WarpFlash::Update( float time ) {
	ObjectClass::Update( time );
	if ( time > endTime ) {
		SetDeleteMe( true );
	}
}

/*
================
WarpFlash::Serialize

Writes the base object's data, then the flash's start and end times and
unknown70.
================
*/
// FUNCTION: STBC 0x004d4ff0
bool WarpFlash::Serialize( TGStream *stream ) {
	if ( !ObjectClass::Serialize( stream ) ) {
		return false;
	}
	stream->WriteFloat( startTime );
	stream->WriteFloat( endTime );
	stream->WriteFloat( flashSize );
	return true;
}

/*
================
WarpFlash::UnSerialize

Reads the base object's data and the flash's times and unknown70, then
builds the flash again for the time that was left.
================
*/
// FUNCTION: STBC 0x004d5030
bool WarpFlash::UnSerialize( TGStream *stream ) {
	if ( !ObjectClass::UnSerialize( stream ) ) {
		return false;
	}
	startTime = stream->ReadFloat();
	endTime = stream->ReadFloat();
	flashSize = stream->ReadFloat();
	float timeLeft = endTime - startTime;
	NiBillboardNode *flash = CreateFlash( timeLeft );
	SetNiObject( flash );
	return true;
}

/*
================
WarpFlash::SaveStatics

Writes the flash count for the saved game. The name is invented, after
LensFlare::SaveStatics.
================
*/
// FUNCTION: STBC 0x004d5090
bool WarpFlash::SaveStatics( TGStream *stream ) {
	stream->WriteInt( flashCount );
	return true;
}

/*
================
WarpFlash::LoadStatics

Reads the flash count back. The name is invented, after
LensFlare::LoadStatics.
================
*/
// FUNCTION: STBC 0x004d50b0
bool WarpFlash::LoadStatics( TGStream *stream ) {
	flashCount = stream->ReadInt();
	return true;
}
