/*
===============================================================================

	BoneStateController.cpp

===============================================================================
*/

#include <iostream>
#include "BoneStateController.h"
#include "NiMain.h"
#include "NiAVObject.h"
#include "UtopiaApp.h"
#include "NiBone.h"
// retail's run registers NiLinRotKey (0x6605F0)
#include "NiLinRotKey.h"
#include "NiKeyframeController.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0065fd40 _$E517
// FUNCTION: STBC 0x0065fd60 _$E516

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006605f0 _$E470
// FUNCTION: STBC 0x00660600 _$E469

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0065fcb0 _$E75
// FUNCTION: STBC 0x0065fcc0 _$E74
// FUNCTION: STBC 0x0065fcd0 _$E79
// FUNCTION: STBC 0x0065fce0 _$E78
// FUNCTION: STBC 0x0065fd20 _$E97
// FUNCTION: STBC 0x0065fd30 _$E96
// FUNCTION: STBC 0x0065fd70 _$E102
// FUNCTION: STBC 0x0065fd80 _$E101
// FUNCTION: STBC 0x0065fd90 _$E115
// FUNCTION: STBC 0x0065fda0 _$E114
// FUNCTION: STBC 0x0065fdb0 _$E119
// FUNCTION: STBC 0x0065fdc0 _$E118
// FUNCTION: STBC 0x0065fdd0 _$E123
// FUNCTION: STBC 0x0065fde0 _$E122
// FUNCTION: STBC 0x0065fdf0 _$E127
// FUNCTION: STBC 0x0065fe00 _$E126
// FUNCTION: STBC 0x0065fe10 _$E138
// FUNCTION: STBC 0x0065fe20 _$E137
// FUNCTION: STBC 0x0065fe30 _$E152
// FUNCTION: STBC 0x0065fe40 _$E151
// FUNCTION: STBC 0x0065fe50 _$E157
// FUNCTION: STBC 0x0065fe60 _$E156
// FUNCTION: STBC 0x0065fe70 _$E166
// FUNCTION: STBC 0x0065fe80 _$E165
// FUNCTION: STBC 0x0065fe90 _$E170
// FUNCTION: STBC 0x0065fea0 _$E169
// FUNCTION: STBC 0x0065feb0 _$E177
// FUNCTION: STBC 0x0065fec0 _$E176
// FUNCTION: STBC 0x0065fed0 _$E184
// FUNCTION: STBC 0x0065fee0 _$E183
// FUNCTION: STBC 0x0065fef0 _$E194
// FUNCTION: STBC 0x0065ff00 _$E193
// FUNCTION: STBC 0x0065ff10 _$E198
// FUNCTION: STBC 0x0065ff20 _$E197
// FUNCTION: STBC 0x0065ff30 _$E203
// FUNCTION: STBC 0x0065ff40 _$E202
// FUNCTION: STBC 0x0065ff50 _$E208
// FUNCTION: STBC 0x0065ff60 _$E207
// FUNCTION: STBC 0x0065ff70 _$E217
// FUNCTION: STBC 0x0065ff80 _$E216
// FUNCTION: STBC 0x0065ff90 _$E221
// FUNCTION: STBC 0x0065ffa0 _$E220
// FUNCTION: STBC 0x0065ffb0 _$E228
// FUNCTION: STBC 0x0065ffc0 _$E227
// FUNCTION: STBC 0x0065ffd0 _$E232
// FUNCTION: STBC 0x0065ffe0 _$E231
// FUNCTION: STBC 0x0065fff0 _$E238
// FUNCTION: STBC 0x00660000 _$E237
// FUNCTION: STBC 0x00660010 _$E242
// FUNCTION: STBC 0x00660020 _$E241
// FUNCTION: STBC 0x00660030 _$E246
// FUNCTION: STBC 0x00660040 _$E245
// FUNCTION: STBC 0x00660050 _$E250
// FUNCTION: STBC 0x00660060 _$E249
// FUNCTION: STBC 0x00660070 _$E254
// FUNCTION: STBC 0x00660080 _$E253
// FUNCTION: STBC 0x00660090 _$E258
// FUNCTION: STBC 0x006600a0 _$E257
// FUNCTION: STBC 0x006600b0 _$E262
// FUNCTION: STBC 0x006600c0 _$E261
// FUNCTION: STBC 0x006600d0 _$E266
// FUNCTION: STBC 0x006600e0 _$E265
// FUNCTION: STBC 0x006600f0 _$E270
// FUNCTION: STBC 0x00660100 _$E269
// FUNCTION: STBC 0x00660110 _$E274
// FUNCTION: STBC 0x00660120 _$E273
// FUNCTION: STBC 0x00660130 _$E279
// FUNCTION: STBC 0x00660140 _$E278
// FUNCTION: STBC 0x00660150 _$E284
// FUNCTION: STBC 0x00660160 _$E283
// FUNCTION: STBC 0x00660170 _$E288
// FUNCTION: STBC 0x00660180 _$E287
// FUNCTION: STBC 0x00660190 _$E293
// FUNCTION: STBC 0x006601a0 _$E292
// FUNCTION: STBC 0x006601b0 _$E297
// FUNCTION: STBC 0x006601c0 _$E296
// FUNCTION: STBC 0x006601d0 _$E301
// FUNCTION: STBC 0x006601e0 _$E300
// FUNCTION: STBC 0x006601f0 _$E305
// FUNCTION: STBC 0x00660200 _$E304
// FUNCTION: STBC 0x00660210 _$E309
// FUNCTION: STBC 0x00660220 _$E308
// FUNCTION: STBC 0x00660230 _$E314
// FUNCTION: STBC 0x00660240 _$E313
// FUNCTION: STBC 0x00660250 _$E318
// FUNCTION: STBC 0x00660260 _$E317
// FUNCTION: STBC 0x00660270 _$E322
// FUNCTION: STBC 0x00660280 _$E321
// FUNCTION: STBC 0x00660290 _$E326
// FUNCTION: STBC 0x006602a0 _$E325
// FUNCTION: STBC 0x006602b0 _$E332
// FUNCTION: STBC 0x006602c0 _$E331
// FUNCTION: STBC 0x006602d0 _$E337
// FUNCTION: STBC 0x006602e0 _$E336
// FUNCTION: STBC 0x006602f0 _$E342
// FUNCTION: STBC 0x00660300 _$E341
// FUNCTION: STBC 0x00660310 _$E346
// FUNCTION: STBC 0x00660320 _$E345
// FUNCTION: STBC 0x00660330 _$E351
// FUNCTION: STBC 0x00660340 _$E350
// FUNCTION: STBC 0x00660350 _$E355
// FUNCTION: STBC 0x00660360 _$E354
// FUNCTION: STBC 0x00660370 _$E359
// FUNCTION: STBC 0x00660380 _$E358
// FUNCTION: STBC 0x00660390 _$E364
// FUNCTION: STBC 0x006603a0 _$E363
// FUNCTION: STBC 0x006603b0 _$E368
// FUNCTION: STBC 0x006603c0 _$E367
// FUNCTION: STBC 0x006603d0 _$E373
// FUNCTION: STBC 0x006603e0 _$E372
// FUNCTION: STBC 0x006603f0 _$E377
// FUNCTION: STBC 0x00660400 _$E376
// FUNCTION: STBC 0x00660410 _$E381
// FUNCTION: STBC 0x00660420 _$E380
// FUNCTION: STBC 0x00660430 _$E386
// FUNCTION: STBC 0x00660440 _$E385
// FUNCTION: STBC 0x00660450 _$E391
// FUNCTION: STBC 0x00660460 _$E390
// FUNCTION: STBC 0x00660470 _$E395
// FUNCTION: STBC 0x00660480 _$E394
// FUNCTION: STBC 0x00660490 _$E399
// FUNCTION: STBC 0x006604a0 _$E398
// FUNCTION: STBC 0x006604b0 _$E404
// FUNCTION: STBC 0x006604c0 _$E403
// FUNCTION: STBC 0x006604d0 _$E408
// FUNCTION: STBC 0x006604e0 _$E407
// FUNCTION: STBC 0x006604f0 _$E412
// FUNCTION: STBC 0x00660500 _$E411
// FUNCTION: STBC 0x00660510 _$E416
// FUNCTION: STBC 0x00660520 _$E415
// FUNCTION: STBC 0x00660530 _$E420
// FUNCTION: STBC 0x00660540 _$E419
// FUNCTION: STBC 0x00660550 _$E429
// FUNCTION: STBC 0x00660560 _$E428
// FUNCTION: STBC 0x00660570 _$E434
// FUNCTION: STBC 0x00660580 _$E433
// FUNCTION: STBC 0x00660590 _$E438
// FUNCTION: STBC 0x006605a0 _$E437
// FUNCTION: STBC 0x006605b0 _$E443
// FUNCTION: STBC 0x006605c0 _$E442
// FUNCTION: STBC 0x006605d0 _$E448
// FUNCTION: STBC 0x006605e0 _$E447
// FUNCTION: STBC 0x00660610 _$E484
// FUNCTION: STBC 0x00660620 _$E483
// FUNCTION: STBC 0x00660630 _$E493
// FUNCTION: STBC 0x00660640 _$E492
// FUNCTION: STBC 0x00660650 _$E497
// FUNCTION: STBC 0x00660660 _$E496
// FUNCTION: STBC 0x00660670 _$E501
// FUNCTION: STBC 0x00660680 _$E500

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0065fc30 _$E36
// FUNCTION: STBC 0x0065fc40 _$E33
// FUNCTION: STBC 0x0065fc50 _$E35
// FUNCTION: STBC 0x0065fc60 _$E34
// FUNCTION: STBC 0x0065fc70 _$E42
// FUNCTION: STBC 0x0065fc80 _$E39
// FUNCTION: STBC 0x0065fc90 _$E41
// FUNCTION: STBC 0x0065fca0 _$E40

// The NiRTTI's static initialiser, its exit-time thunk, the exit-time
// destructor and the guarded destructor.
// FUNCTION: STBC 0x0065f8f0 _$E507
// FUNCTION: STBC 0x0065f900 _$E503
// FUNCTION: STBC 0x0065f920 _$E506
// FUNCTION: STBC 0x0065f930 _$E504
// DATA: STBC 0x9916E0 ?rtti@BoneStateController@@2VNiRTTI@@B
const NiRTTI BoneStateController::rtti( "BoneStateController", &NiTimeController::rtti );

/*
================
BoneStateController::GetTargetType
================
*/
// FUNCTION: STBC 0x65F950
const NiRTTI *BoneStateController::GetTargetType() {
	return &NiAVObject::rtti;
}

/*
================
BoneStateController::BoneStateController
================
*/
// FUNCTION: STBC 0x65F960
BoneStateController::BoneStateController() {
	ClearStarted();
}

/*
================
BoneStateController::~BoneStateController
================
*/
// FUNCTION: STBC 0x65F9B0
BoneStateController::~BoneStateController() {
	if ( state != NULL ) {
		delete state;
	}
}

/*
================
BoneStateController::Update
================
*/
// FUNCTION: STBC 0x65FA20
void BoneStateController::Update( float time ) {
	if ( started && state != NULL ) {
		float delta = time - lastUpdate;
		lastUpdate = time;
		state->Update( delta );
	}
}

/*
================
BoneStateController::SetTarget

Moves each keyframe controller of the target to the head of its list.
================
*/
// FUNCTION: STBC 0x65FA60
void BoneStateController::SetTarget( NiObjectNET *target_ ) {
	NiTimeController::SetTarget( target_ );
	for ( NiTimeController *controller = target_->GetControllers(); controller != NULL; controller = controller->GetNext() ) {
		if ( NiIsKindOf( NiKeyframeController, controller ) ) {
			// keep the controller alive while it is out of the list
			controller->IncRefCount();
			target_->RemoveController( controller );
			target_->PrependController( controller );
			controller->DecRefCount();
		}
	}
}

/*
================
BoneStateController::CreateClone
================
*/
// FUNCTION: STBC 0x65FAD0
NiObject *BoneStateController::CreateClone() {
	BoneStateController *clone = new BoneStateController;
	CopyMembers( clone );
	return clone;
}

/*
================
BoneStateController::CopyMembers
================
*/
// FUNCTION: STBC 0x65FB30
void BoneStateController::CopyMembers( BoneStateController *dest ) {
	NiTimeController::CopyMembers( dest );
	dest->CopyFrom( this );
}

/*
================
BoneStateController::CopyFrom
================
*/
// FUNCTION: STBC 0x65FB50
void BoneStateController::CopyFrom( BoneStateController *source ) {
	if ( source->state != NULL ) {
		state = source->state->Clone();
	} else {
		state = NULL;
	}
	started = source->started;
	lastUpdate = source->lastUpdate;
}

/*
================
BoneStateController::Start
================
*/
// FUNCTION: STBC 0x65FB90
void BoneStateController::Start( float time ) {
	NiTimeController::Start( time );
	if ( state != NULL ) {
		state->Reset();
	}
	started = true;
	lastUpdate = time;
}

/*
================
BoneStateController::StartNow
================
*/
// FUNCTION: STBC 0x65FBC0
void BoneStateController::StartNow() {
	Start( UtopiaApp::GetApp()->GetGameTime() );
}

/*
================
BoneStateController::Stop
================
*/
// FUNCTION: STBC 0x65FBE0
void BoneStateController::Stop() {
	NiTimeController::Stop();
	started = false;
}

/*
================
BoneStateController::ClearStarted
================
*/
// FUNCTION: STBC 0x65FBF0
void BoneStateController::ClearStarted() {
	started = false;
}

/*
================
BoneStateController::TargetIsRequiredType
================
*/
// FUNCTION: STBC 0x65FC00
bool BoneStateController::TargetIsRequiredType() const {
	if ( !target ) {
		return false;
	}
	return target->IsKindOf( &NiAVObject::rtti );
}
