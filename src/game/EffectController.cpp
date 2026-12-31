/*
===============================================================================

	EffectController.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "EffectController.h"
#include "NiAlphaProperty.h"
#include "NiMath.h"
#include "NiNode.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004cb350 _$E765
// FUNCTION: STBC 0x004cb370 _$E764

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004c9870 _$E36
// FUNCTION: STBC 0x004c9880 _$E33
// FUNCTION: STBC 0x004c9890 _$E35
// FUNCTION: STBC 0x004c98a0 _$E34
// FUNCTION: STBC 0x004c98b0 _$E42
// FUNCTION: STBC 0x004c98c0 _$E39
// FUNCTION: STBC 0x004c98d0 _$E41
// FUNCTION: STBC 0x004c98e0 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004c9490 _$E550
// FUNCTION: STBC 0x004c94a0 _$E549
// FUNCTION: STBC 0x004c94b0 _$E554
// FUNCTION: STBC 0x004c94c0 _$E553
// FUNCTION: STBC 0x004c94d0 _$E558
// FUNCTION: STBC 0x004c94e0 _$E557
// FUNCTION: STBC 0x004c94f0 _$E562
// FUNCTION: STBC 0x004c9500 _$E561
// FUNCTION: STBC 0x004c9510 _$E571
// FUNCTION: STBC 0x004c9520 _$E570
// FUNCTION: STBC 0x004c9530 _$E585
// FUNCTION: STBC 0x004c9540 _$E584
// FUNCTION: STBC 0x004c9550 _$E589
// FUNCTION: STBC 0x004c9560 _$E588
// FUNCTION: STBC 0x004c9570 _$E593
// FUNCTION: STBC 0x004c9580 _$E592
// FUNCTION: STBC 0x004c9590 _$E596
// FUNCTION: STBC 0x004c95a0 _$E595
// FUNCTION: STBC 0x004c95b0 _$E599
// FUNCTION: STBC 0x004c95c0 _$E598
// FUNCTION: STBC 0x004c95d0 _$E603
// FUNCTION: STBC 0x004c95e0 _$E602
// FUNCTION: STBC 0x004c95f0 _$E607
// FUNCTION: STBC 0x004c9600 _$E606
// FUNCTION: STBC 0x004c9610 _$E611
// FUNCTION: STBC 0x004c9620 _$E610
// FUNCTION: STBC 0x004c9630 _$E614
// FUNCTION: STBC 0x004c9640 _$E613
// FUNCTION: STBC 0x004c9650 _$E617
// FUNCTION: STBC 0x004c9660 _$E616
// FUNCTION: STBC 0x004c9670 _$E620
// FUNCTION: STBC 0x004c9680 _$E619
// FUNCTION: STBC 0x004c9690 _$E623
// FUNCTION: STBC 0x004c96a0 _$E622
// FUNCTION: STBC 0x004c96b0 _$E626
// FUNCTION: STBC 0x004c96c0 _$E625
// FUNCTION: STBC 0x004c96d0 _$E629
// FUNCTION: STBC 0x004c96e0 _$E628
// FUNCTION: STBC 0x004c96f0 _$E637
// FUNCTION: STBC 0x004c9700 _$E636
// FUNCTION: STBC 0x004c9710 _$E641
// FUNCTION: STBC 0x004c9720 _$E640
// FUNCTION: STBC 0x004c9730 _$E644
// FUNCTION: STBC 0x004c9740 _$E643
// FUNCTION: STBC 0x004c9750 _$E648
// FUNCTION: STBC 0x004c9760 _$E647
// FUNCTION: STBC 0x004c9770 _$E652
// FUNCTION: STBC 0x004c9780 _$E651
// FUNCTION: STBC 0x004c9790 _$E656
// FUNCTION: STBC 0x004c97a0 _$E655
// FUNCTION: STBC 0x004c97b0 _$E660
// FUNCTION: STBC 0x004c97c0 _$E659
// FUNCTION: STBC 0x004c97d0 _$E664
// FUNCTION: STBC 0x004c97e0 _$E663
// FUNCTION: STBC 0x004c97f0 _$E668
// FUNCTION: STBC 0x004c9800 _$E667
// FUNCTION: STBC 0x004c9810 _$E672
// FUNCTION: STBC 0x004c9820 _$E671
// FUNCTION: STBC 0x004c9830 _$E676
// FUNCTION: STBC 0x004c9840 _$E675
// FUNCTION: STBC 0x004c9850 _$E680
// FUNCTION: STBC 0x004c9860 _$E679
// FUNCTION: STBC 0x004c98f0 _$E683
// FUNCTION: STBC 0x004c9900 _$E682
// FUNCTION: STBC 0x004c9910 _$E686
// FUNCTION: STBC 0x004c9920 _$E685
// FUNCTION: STBC 0x004c9930 _$E690
// FUNCTION: STBC 0x004c9940 _$E689
// FUNCTION: STBC 0x004c9950 _$E694
// FUNCTION: STBC 0x004c9960 _$E693
// FUNCTION: STBC 0x004c9970 _$E698
// FUNCTION: STBC 0x004c9980 _$E697
// FUNCTION: STBC 0x004c9990 _$E702
// FUNCTION: STBC 0x004c99a0 _$E701
// FUNCTION: STBC 0x004c99b0 _$E87
// FUNCTION: STBC 0x004c99c0 _$E86
// FUNCTION: STBC 0x004c99d0 _$E706
// FUNCTION: STBC 0x004c99e0 _$E705
// FUNCTION: STBC 0x004c99f0 _$E91
// FUNCTION: STBC 0x004c9a00 _$E90
// FUNCTION: STBC 0x004c9a10 _$E710
// FUNCTION: STBC 0x004c9a20 _$E709
// FUNCTION: STBC 0x004c9a30 _$E715
// FUNCTION: STBC 0x004c9a40 _$E714
// FUNCTION: STBC 0x004c9a50 _$E719
// FUNCTION: STBC 0x004c9a60 _$E718
// FUNCTION: STBC 0x004c9a70 _$E111
// FUNCTION: STBC 0x004c9a80 _$E110
// FUNCTION: STBC 0x004c9a90 _$E723
// FUNCTION: STBC 0x004c9aa0 _$E722
// FUNCTION: STBC 0x004c9ab0 _$E726
// FUNCTION: STBC 0x004c9ac0 _$E725
// FUNCTION: STBC 0x004c9ad0 _$E115
// FUNCTION: STBC 0x004c9ae0 _$E114
// FUNCTION: STBC 0x004c9af0 _$E729
// FUNCTION: STBC 0x004c9b00 _$E728
// FUNCTION: STBC 0x004c9b10 _$E733
// FUNCTION: STBC 0x004c9b20 _$E732
// FUNCTION: STBC 0x004c9b30 _$E119
// FUNCTION: STBC 0x004c9b40 _$E118
// FUNCTION: STBC 0x004c9b50 _$E737
// FUNCTION: STBC 0x004c9b60 _$E736
// FUNCTION: STBC 0x004c9b70 _$E123
// FUNCTION: STBC 0x004c9b80 _$E122
// FUNCTION: STBC 0x004c9ec0 _$E129
// FUNCTION: STBC 0x004c9ed0 _$E128
// FUNCTION: STBC 0x004ca8c0 _$E140
// FUNCTION: STBC 0x004ca8d0 _$E139
// FUNCTION: STBC 0x004ca8e0 _$E154
// FUNCTION: STBC 0x004ca8f0 _$E153
// FUNCTION: STBC 0x004ca960 _$E159
// FUNCTION: STBC 0x004ca970 _$E158
// FUNCTION: STBC 0x004caae0 _$E168
// FUNCTION: STBC 0x004caaf0 _$E167
// FUNCTION: STBC 0x004cab00 _$E172
// FUNCTION: STBC 0x004cab10 _$E171
// FUNCTION: STBC 0x004cab20 _$E179
// FUNCTION: STBC 0x004cab30 _$E178
// FUNCTION: STBC 0x004cab40 _$E186
// FUNCTION: STBC 0x004cab50 _$E185
// FUNCTION: STBC 0x004cab60 _$E196
// FUNCTION: STBC 0x004cab70 _$E195
// FUNCTION: STBC 0x004cab80 _$E200
// FUNCTION: STBC 0x004cab90 _$E199
// FUNCTION: STBC 0x004caba0 _$E205
// FUNCTION: STBC 0x004cabb0 _$E204
// FUNCTION: STBC 0x004cabc0 _$E210
// FUNCTION: STBC 0x004cabd0 _$E209
// FUNCTION: STBC 0x004cabe0 _$E219
// FUNCTION: STBC 0x004cabf0 _$E218
// FUNCTION: STBC 0x004cac00 _$E223
// FUNCTION: STBC 0x004cac10 _$E222
// FUNCTION: STBC 0x004cac20 _$E230
// FUNCTION: STBC 0x004cac30 _$E229
// FUNCTION: STBC 0x004cac40 _$E234
// FUNCTION: STBC 0x004cac50 _$E233
// FUNCTION: STBC 0x004cac60 _$E240
// FUNCTION: STBC 0x004cac70 _$E239
// FUNCTION: STBC 0x004cac80 _$E244
// FUNCTION: STBC 0x004cac90 _$E243
// FUNCTION: STBC 0x004caca0 _$E248
// FUNCTION: STBC 0x004cacb0 _$E247
// FUNCTION: STBC 0x004cacc0 _$E252
// FUNCTION: STBC 0x004cacd0 _$E251
// FUNCTION: STBC 0x004cace0 _$E256
// FUNCTION: STBC 0x004cacf0 _$E255
// FUNCTION: STBC 0x004cad00 _$E260
// FUNCTION: STBC 0x004cad10 _$E259
// FUNCTION: STBC 0x004cad20 _$E264
// FUNCTION: STBC 0x004cad30 _$E263
// FUNCTION: STBC 0x004cad40 _$E268
// FUNCTION: STBC 0x004cad50 _$E267
// FUNCTION: STBC 0x004cad60 _$E272
// FUNCTION: STBC 0x004cad70 _$E271
// FUNCTION: STBC 0x004cad80 _$E276
// FUNCTION: STBC 0x004cad90 _$E275
// FUNCTION: STBC 0x004cada0 _$E281
// FUNCTION: STBC 0x004cadb0 _$E280
// FUNCTION: STBC 0x004cadc0 _$E286
// FUNCTION: STBC 0x004cadd0 _$E285
// FUNCTION: STBC 0x004cade0 _$E290
// FUNCTION: STBC 0x004cadf0 _$E289
// FUNCTION: STBC 0x004cae00 _$E295
// FUNCTION: STBC 0x004cae10 _$E294
// FUNCTION: STBC 0x004cae20 _$E299
// FUNCTION: STBC 0x004cae30 _$E298
// FUNCTION: STBC 0x004cae40 _$E303
// FUNCTION: STBC 0x004cae50 _$E302
// FUNCTION: STBC 0x004cae60 _$E307
// FUNCTION: STBC 0x004cae70 _$E306
// FUNCTION: STBC 0x004cae80 _$E311
// FUNCTION: STBC 0x004cae90 _$E310
// FUNCTION: STBC 0x004caea0 _$E316
// FUNCTION: STBC 0x004caeb0 _$E315
// FUNCTION: STBC 0x004caec0 _$E320
// FUNCTION: STBC 0x004caed0 _$E319
// FUNCTION: STBC 0x004caee0 _$E324
// FUNCTION: STBC 0x004caef0 _$E323
// FUNCTION: STBC 0x004caf00 _$E328
// FUNCTION: STBC 0x004caf10 _$E327
// FUNCTION: STBC 0x004caf20 _$E334
// FUNCTION: STBC 0x004caf30 _$E333
// FUNCTION: STBC 0x004caf40 _$E339
// FUNCTION: STBC 0x004caf50 _$E338
// FUNCTION: STBC 0x004caf60 _$E344
// FUNCTION: STBC 0x004caf70 _$E343
// FUNCTION: STBC 0x004caf80 _$E348
// FUNCTION: STBC 0x004caf90 _$E347
// FUNCTION: STBC 0x004cafa0 _$E353
// FUNCTION: STBC 0x004cafb0 _$E352
// FUNCTION: STBC 0x004cafc0 _$E357
// FUNCTION: STBC 0x004cafd0 _$E356
// FUNCTION: STBC 0x004cafe0 _$E361
// FUNCTION: STBC 0x004caff0 _$E360
// FUNCTION: STBC 0x004cb000 _$E366
// FUNCTION: STBC 0x004cb010 _$E365
// FUNCTION: STBC 0x004cb020 _$E370
// FUNCTION: STBC 0x004cb030 _$E369
// FUNCTION: STBC 0x004cb040 _$E375
// FUNCTION: STBC 0x004cb050 _$E374
// FUNCTION: STBC 0x004cb060 _$E379
// FUNCTION: STBC 0x004cb070 _$E378
// FUNCTION: STBC 0x004cb080 _$E383
// FUNCTION: STBC 0x004cb090 _$E382
// FUNCTION: STBC 0x004cb0a0 _$E388
// FUNCTION: STBC 0x004cb0b0 _$E387
// FUNCTION: STBC 0x004cb0c0 _$E393
// FUNCTION: STBC 0x004cb0d0 _$E392
// FUNCTION: STBC 0x004cb0e0 _$E397
// FUNCTION: STBC 0x004cb0f0 _$E396
// FUNCTION: STBC 0x004cb100 _$E401
// FUNCTION: STBC 0x004cb110 _$E400
// FUNCTION: STBC 0x004cb120 _$E406
// FUNCTION: STBC 0x004cb130 _$E405
// FUNCTION: STBC 0x004cb140 _$E410
// FUNCTION: STBC 0x004cb150 _$E409
// FUNCTION: STBC 0x004cb160 _$E414
// FUNCTION: STBC 0x004cb170 _$E413
// FUNCTION: STBC 0x004cb180 _$E418
// FUNCTION: STBC 0x004cb190 _$E417
// FUNCTION: STBC 0x004cb1a0 _$E422
// FUNCTION: STBC 0x004cb1b0 _$E421
// FUNCTION: STBC 0x004cb1c0 _$E431
// FUNCTION: STBC 0x004cb1d0 _$E430
// FUNCTION: STBC 0x004cb1e0 _$E436
// FUNCTION: STBC 0x004cb1f0 _$E435
// FUNCTION: STBC 0x004cb200 _$E440
// FUNCTION: STBC 0x004cb210 _$E439
// FUNCTION: STBC 0x004cb220 _$E445
// FUNCTION: STBC 0x004cb230 _$E444
// FUNCTION: STBC 0x004cb240 _$E450
// FUNCTION: STBC 0x004cb250 _$E449
// FUNCTION: STBC 0x004cb380 _$E520
// FUNCTION: STBC 0x004cb390 _$E519
// FUNCTION: STBC 0x004cb3a0 _$E525
// FUNCTION: STBC 0x004cb3b0 _$E524
// FUNCTION: STBC 0x004cb3c0 _$E529
// FUNCTION: STBC 0x004cb3d0 _$E528

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004c9b90 _$E746
// FUNCTION: STBC 0x004c9ba0 _$E742
// FUNCTION: STBC 0x004c9bc0 _$E745
// FUNCTION: STBC 0x004c9bd0 _$E743
// DATA: STBC 0x984A18 ?rtti@EffectControllerData@@2VNiRTTI@@B
const NiRTTI EffectControllerData::rtti( "EffectControllerData", &NiObject::rtti );

// Its initialisers, as EffectControllerData's (the second bit of the same guard byte).
// FUNCTION: STBC 0x004c9bf0 _$E751
// FUNCTION: STBC 0x004c9c00 _$E748
// FUNCTION: STBC 0x004c9c20 _$E750
// FUNCTION: STBC 0x004c9c30 _$E749
// DATA: STBC 0x9849D8 ?rtti@EffectController@@2VNiRTTI@@B
const NiRTTI EffectController::rtti( "EffectController", &NiTimeController::rtti );

// DATA: STBC 0x8E0D14 ?effectLevel@EffectController@@1HA
int EffectController::effectLevel = EffectController::HIGH;

/*
================
EffectController::FindController
================
*/
// FUNCTION: STBC 0x4C9C50
EffectController *EffectController::FindController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		EffectController *effectController = NiDynamicCast( EffectController, controller );
		if ( effectController ) {
			return effectController;
		}
	}
	return 0;
}

/*
================
EffectController::EffectController

A controller with keys of its own.
================
*/
// FUNCTION: STBC 0x4C9CA0 ??0EffectController@@QAE@M@Z
EffectController::EffectController( float lifeTime_ ) : lifeTime( lifeTime_ ), data( new EffectControllerData ) {
	SetField( STATE_NEW, STATE_MASK, STATE_POS );
}

/*
================
EffectController::EffectController

A controller sharing another's keys, with no end.
================
*/
// FUNCTION: STBC 0x4C9EE0 ??0EffectController@@QAE@PAVEffectControllerData@@@Z
EffectController::EffectController( EffectControllerData *data_ ) : lifeTime( NI_INFINITY ), data( data_ ) {
	SetField( STATE_NEW, STATE_MASK, STATE_POS );
}

/*
================
EffectController::~EffectController
================
*/
// FUNCTION: STBC 0x4C9F10
EffectController::~EffectController() {
}

/*
================
EffectController::CreateClone

An effect controller is not cloned.
================
*/
// FUNCTION: STBC 0x4C9F80
NiObject *EffectController::CreateClone() {
	return NULL;
}

/*
================
EffectController::CopyMembers
================
*/
// FUNCTION: STBC 0x4C9F90
void EffectController::CopyMembers( EffectController *dest ) {
	NiTimeController::CopyMembers( dest );
	dest->lifeTime = lifeTime;
	dest->data = data;
}

/*
================
EffectController::GetTargetCast
================
*/
// FUNCTION: STBC 0x4C9FE0
NiAVObject *EffectController::GetTargetCast() {
	return NiDynamicCast( NiAVObject, target );
}

/*
================
EffectController::SetTargetAlphaBlendModes
================
*/
// FUNCTION: STBC 0x4CA020
void EffectController::SetTargetAlphaBlendModes( int srcMode, int destMode ) {
	NiAVObject *effect = GetTargetCast();
	if ( effect ) {
		NiAlphaProperty *alpha = NiDynamicCast( NiAlphaProperty, effect->GetProperty( NiAlphaProperty::ALPHA ) );
		if ( alpha ) {
			alpha->SetSrcBlendMode( (NiAlphaProperty::AlphaFunction)srcMode );
			alpha->SetDestBlendMode( (NiAlphaProperty::AlphaFunction)destMode );
		}
	}
}

/*
================
EffectController::AttachEffect
================
*/
// FUNCTION: STBC 0x4CA150
void EffectController::AttachEffect( NiNode *parent ) {
	NiAVObject *effect = GetTargetCast();
	if ( parent && effect ) {
		parent->AttachChild( effect, false );
	}
}

/*
================
EffectController::DetachEffect
================
*/
// FUNCTION: STBC 0x4CA170
void EffectController::DetachEffect() {
	NiAVObject *effect = GetTargetCast();
	if ( effect && effect->GetParent() ) {
		effect->GetParent()->DetachChild( effect );
	}
}

/*
================
EffectController::AddDefaultKeys
================
*/
// FUNCTION: STBC 0x4CA1C0
void EffectController::AddDefaultKeys() {
	if ( data->colorKeys.count == 0 ) {
		AddColorKey( 0.0f, 1.0f, 1.0f, 1.0f );
	}
	if ( data->alphaKeys.count == 0 ) {
		AddAlphaKey( 0.0f, 1.0f );
	}
	if ( data->sizeKeys.count == 0 ) {
		AddSizeKey( 0.0f, 1.0f );
	}
}

/*
================
EffectController::Start

Starts the effect at the time, or at the game time for -NI_INFINITY. A
running effect is not restarted.
================
*/
// FUNCTION: STBC 0x4CA220
void EffectController::Start( float time ) {
	if ( GetField( STATE_MASK, STATE_POS ) == STATE_RUNNING ) {
		return;
	}
	if ( time == -NI_INFINITY ) {
		time = UtopiaApp::GetApp()->GetGameTime();
	}
	NiTimeController::Start( time );
	AddDefaultKeys();
	SetField( STATE_RUNNING, STATE_MASK, STATE_POS );
	startTime = time;
	lastTime = time;
}

/*
================
EffectController::Stop
================
*/
// FUNCTION: STBC 0x4CA290
void EffectController::Stop() {
	SetField( STATE_STOPPED, STATE_MASK, STATE_POS );
	NiTimeController::Stop();
}

/*
================
EffectController::GetColor
================
*/
// FUNCTION: STBC 0x4CA2A0
void EffectController::GetColor( float time, float &r, float &g, float &b ) {
	if ( data->colorKeys.count == 0 ) {
		return;
	}
	NiLinColorKey *key = data->colorKeys.GetKeys();
	int i;
	for ( i = 0; i < data->colorKeys.count; i++ ) {
		if ( key[i].GetTime() > time ) {
			if ( i == 0 ) {
				r = key[0].color.r;
				g = key[0].color.g;
				b = key[0].color.b;
				return;
			}
			NiColorKey::InterpFunction interp = NiColorKey::interpFunctions[NiColorKey::LINKEY];
			NiLinColorKey *key0 = &key[i - 1];
			NiLinColorKey *key1 = &key[i];
			float time0 = key0->GetTime();
			float time1 = key1->GetTime();
			NiColorA color = interp( ( time - time0 ) / ( time1 - time0 ), key0, key1 );
			r = color.r;
			g = color.g;
			b = color.b;
			return;
		}
	}
	NiColorA &last = key[data->colorKeys.count - 1].color;
	r = last.r;
	g = last.g;
	b = last.b;
}

/*
================
EffectController::GetFloatValue
================
*/
// FUNCTION: STBC 0x4CA390
void EffectController::GetFloatValue( KeyArray<NiLinFloatKey> &keys, float time, float &value ) {
	if ( keys.count == 0 ) {
		return;
	}
	NiLinFloatKey *key = keys.GetKeys();
	int i;
	for ( i = 0; i < keys.count; i++ ) {
		if ( key[i].GetTime() > time ) {
			if ( i == 0 ) {
				value = key[0].GetValue();
				return;
			}
			NiFloatKey::InterpFunction interp = NiFloatKey::interpFunctions[NiFloatKey::LINKEY];
			NiLinFloatKey *key0 = &key[i - 1];
			NiLinFloatKey *key1 = &key[i];
			float time0 = key0->GetTime();
			float time1 = key1->GetTime();
			value = interp( ( time - time0 ) / ( time1 - time0 ), key0, key1 );
			return;
		}
	}
	value = key[keys.count - 1].GetValue();
}

/*
================
EffectController::GetAlpha
================
*/
// FUNCTION: STBC 0x4CA420
void EffectController::GetAlpha( float time, float &alpha ) {
	GetFloatValue( data->alphaKeys, time, alpha );
}

/*
================
EffectController::GetSize
================
*/
// FUNCTION: STBC 0x4CA440
void EffectController::GetSize( float time, float &size ) {
	GetFloatValue( data->sizeKeys, time, size );
}

/*
================
EffectController::AddColorKey

Replaces the colour of a key at the same time, or inserts a key.

The colour is built once, for either path: retail stores it at the
replacement straight from the parameters, and its inline decisions in
Insert (SetSize out of line, NiColorKey::operator= expanded) need the one
colour site after the insertion, not a second temporary. The search loop
jumps straight to the replacement, without testing the index again.
================
*/
// FUNCTION: STBC 0x4CA460
void EffectController::AddColorKey( float time, float r, float g, float b ) {
	NiColorA color( r, g, b );
	int count = data->colorKeys.count;
	NiLinColorKey *key = data->colorKeys.GetKeys();
	int i;
	for ( i = 0; i < count; i++ ) {
		if ( key[i].time == time ) {
			goto found;
		}
	}
	data->colorKeys.Insert( NiLinColorKey( time, color ) );
	return;
found:
	key[i].color = color;
}

/*
================
EffectController::AddFloatKey

Replaces the value of a key at the same time.
================
*/
// FUNCTION: STBC 0x4CA5B0
void EffectController::AddFloatKey( KeyArray<NiLinFloatKey> &keys, float time, float value ) {
	NiLinFloatKey *key = keys.GetKeys();
	for ( int i = 0; i < keys.count; i++ ) {
		if ( key[i].time == time ) {
			key[i].value = value;
			return;
		}
	}
	keys.Insert( NiLinFloatKey( time, value ) );
}

/*
================
EffectController::AddAlphaKey
================
*/
// FUNCTION: STBC 0x4CA740
void EffectController::AddAlphaKey( float time, float alpha ) {
	AddFloatKey( data->alphaKeys, time, alpha );
}

/*
================
EffectController::AddSizeKey
================
*/
// FUNCTION: STBC 0x4CA760
void EffectController::AddSizeKey( float time, float size ) {
	AddFloatKey( data->sizeKeys, time, size );
}

/*
================
EffectController::RemoveColorKey
================
*/
// FUNCTION: STBC 0x4CA780
void EffectController::RemoveColorKey( float time ) {
	NiLinColorKey *key = data->colorKeys.GetKeys();
	for ( int i = 0; i < data->colorKeys.count; i++ ) {
		if ( key[i].time == time ) {
			data->colorKeys.RemoveAt( i );
			return;
		}
	}
}

/*
================
EffectController::RemoveFloatKey
================
*/
// FUNCTION: STBC 0x4CA7F0
void EffectController::RemoveFloatKey( KeyArray<NiLinFloatKey> &keys, float time ) {
	NiLinFloatKey *key = keys.GetKeys();
	for ( int i = 0; i < keys.count; i++ ) {
		if ( key[i].time == time ) {
			keys.RemoveAt( i );
			return;
		}
	}
}

/*
================
EffectController::RemoveAlphaKey
================
*/
// FUNCTION: STBC 0x4CA850
void EffectController::RemoveAlphaKey( float time ) {
	RemoveFloatKey( data->alphaKeys, time );
}

/*
================
EffectController::RemoveSizeKey
================
*/
// FUNCTION: STBC 0x4CA870
void EffectController::RemoveSizeKey( float time ) {
	RemoveFloatKey( data->sizeKeys, time );
}

/*
================
EffectController::RemoveAllColorKeys
================
*/
// FUNCTION: STBC 0x4CA890
void EffectController::RemoveAllColorKeys() {
	data->colorKeys.RemoveAll();
}

/*
================
EffectController::RemoveAllAlphaKeys
================
*/
// FUNCTION: STBC 0x4CA8A0
void EffectController::RemoveAllAlphaKeys() {
	data->alphaKeys.RemoveAll();
}

/*
================
EffectController::RemoveAllSizeKeys
================
*/
// FUNCTION: STBC 0x4CA8B0
void EffectController::RemoveAllSizeKeys() {
	data->sizeKeys.RemoveAll();
}
