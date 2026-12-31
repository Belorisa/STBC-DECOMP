/*
===============================================================================

	TGAnimNode.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "TGAnimNode.h"
#include "TGAnimBlender.h"
#include "TGAnimationManagerClass.h"
#include "UtopiaModule.h"
#include "NiMain.h"
#include "NiKeyframeController.h"
#include "NiVisController.h"
#include "ModelHelpers.h"
#include "NiVertexColorProperty.h"
#include "NiMaterialProperty.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006c59d0 _$E529
// FUNCTION: STBC 0x006c59f0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006c5890 _$E36
// FUNCTION: STBC 0x006c58a0 _$E33
// FUNCTION: STBC 0x006c58b0 _$E35
// FUNCTION: STBC 0x006c58c0 _$E34
// FUNCTION: STBC 0x006c58d0 _$E42
// FUNCTION: STBC 0x006c58e0 _$E39
// FUNCTION: STBC 0x006c58f0 _$E41
// FUNCTION: STBC 0x006c5900 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006c5910 _$E91
// FUNCTION: STBC 0x006c5920 _$E90
// FUNCTION: STBC 0x006c5930 _$E95
// FUNCTION: STBC 0x006c5940 _$E94
// FUNCTION: STBC 0x006c5950 _$E99
// FUNCTION: STBC 0x006c5960 _$E98
// FUNCTION: STBC 0x006c5970 _$E103
// FUNCTION: STBC 0x006c5980 _$E102
// FUNCTION: STBC 0x006c5990 _$E107
// FUNCTION: STBC 0x006c59a0 _$E106
// FUNCTION: STBC 0x006c59b0 _$E113
// FUNCTION: STBC 0x006c59c0 _$E112
// FUNCTION: STBC 0x006c5a00 _$E118
// FUNCTION: STBC 0x006c5a10 _$E117
// FUNCTION: STBC 0x006c5a20 _$E122
// FUNCTION: STBC 0x006c5a30 _$E121
// FUNCTION: STBC 0x006c5a80 _$E132
// FUNCTION: STBC 0x006c5a90 _$E131
// FUNCTION: STBC 0x006c5aa0 _$E146
// FUNCTION: STBC 0x006c5ab0 _$E145
// FUNCTION: STBC 0x006c5ac0 _$E155
// FUNCTION: STBC 0x006c5ad0 _$E154
// FUNCTION: STBC 0x006c5ae0 _$E159
// FUNCTION: STBC 0x006c5af0 _$E158
// FUNCTION: STBC 0x006c5b00 _$E167
// FUNCTION: STBC 0x006c5b10 _$E166
// FUNCTION: STBC 0x006c5b20 _$E178
// FUNCTION: STBC 0x006c5b30 _$E177
// FUNCTION: STBC 0x006c5b40 _$E192
// FUNCTION: STBC 0x006c5b50 _$E191
// FUNCTION: STBC 0x006c5b60 _$E201
// FUNCTION: STBC 0x006c5b70 _$E200
// FUNCTION: STBC 0x006c5b80 _$E213
// FUNCTION: STBC 0x006c5b90 _$E212
// FUNCTION: STBC 0x006c5ba0 _$E220
// FUNCTION: STBC 0x006c5bb0 _$E219
// FUNCTION: STBC 0x006c5bc0 _$E230
// FUNCTION: STBC 0x006c5bd0 _$E229
// FUNCTION: STBC 0x006c5be0 _$E234
// FUNCTION: STBC 0x006c5bf0 _$E233
// FUNCTION: STBC 0x006c5c00 _$E239
// FUNCTION: STBC 0x006c5c10 _$E238
// FUNCTION: STBC 0x006c5c20 _$E244
// FUNCTION: STBC 0x006c5c30 _$E243
// FUNCTION: STBC 0x006c5c40 _$E253
// FUNCTION: STBC 0x006c5c50 _$E252
// FUNCTION: STBC 0x006c5c60 _$E257
// FUNCTION: STBC 0x006c5c70 _$E256
// FUNCTION: STBC 0x006c5c80 _$E264
// FUNCTION: STBC 0x006c5c90 _$E263
// FUNCTION: STBC 0x006c5ca0 _$E268
// FUNCTION: STBC 0x006c5cb0 _$E267
// FUNCTION: STBC 0x006c5cc0 _$E274
// FUNCTION: STBC 0x006c5cd0 _$E273
// FUNCTION: STBC 0x006c5ce0 _$E278
// FUNCTION: STBC 0x006c5cf0 _$E277
// FUNCTION: STBC 0x006c5d00 _$E282
// FUNCTION: STBC 0x006c5d10 _$E281
// FUNCTION: STBC 0x006c5d20 _$E286
// FUNCTION: STBC 0x006c5d30 _$E285
// FUNCTION: STBC 0x006c5d40 _$E290
// FUNCTION: STBC 0x006c5d50 _$E289
// FUNCTION: STBC 0x006c5d60 _$E294
// FUNCTION: STBC 0x006c5d70 _$E293
// FUNCTION: STBC 0x006c5d80 _$E298
// FUNCTION: STBC 0x006c5d90 _$E297
// FUNCTION: STBC 0x006c5da0 _$E302
// FUNCTION: STBC 0x006c5db0 _$E301
// FUNCTION: STBC 0x006c5dc0 _$E306
// FUNCTION: STBC 0x006c5dd0 _$E305
// FUNCTION: STBC 0x006c5de0 _$E310
// FUNCTION: STBC 0x006c5df0 _$E309
// FUNCTION: STBC 0x006c5e00 _$E315
// FUNCTION: STBC 0x006c5e10 _$E314
// FUNCTION: STBC 0x006c5e20 _$E320
// FUNCTION: STBC 0x006c5e30 _$E319
// FUNCTION: STBC 0x006c5e40 _$E324
// FUNCTION: STBC 0x006c5e50 _$E323
// FUNCTION: STBC 0x006c5e60 _$E329
// FUNCTION: STBC 0x006c5e70 _$E328
// FUNCTION: STBC 0x006c5e80 _$E333
// FUNCTION: STBC 0x006c5e90 _$E332
// FUNCTION: STBC 0x006c5ea0 _$E337
// FUNCTION: STBC 0x006c5eb0 _$E336
// FUNCTION: STBC 0x006c5ec0 _$E341
// FUNCTION: STBC 0x006c5ed0 _$E340
// FUNCTION: STBC 0x006c5ee0 _$E345
// FUNCTION: STBC 0x006c5ef0 _$E344
// FUNCTION: STBC 0x006c5f00 _$E350
// FUNCTION: STBC 0x006c5f10 _$E349
// FUNCTION: STBC 0x006c5f20 _$E354
// FUNCTION: STBC 0x006c5f30 _$E353
// FUNCTION: STBC 0x006c5f40 _$E358
// FUNCTION: STBC 0x006c5f50 _$E357
// FUNCTION: STBC 0x006c5f60 _$E362
// FUNCTION: STBC 0x006c5f70 _$E361
// FUNCTION: STBC 0x006c5f80 _$E368
// FUNCTION: STBC 0x006c5f90 _$E367
// FUNCTION: STBC 0x006c5fa0 _$E373
// FUNCTION: STBC 0x006c5fb0 _$E372
// FUNCTION: STBC 0x006c5fc0 _$E378
// FUNCTION: STBC 0x006c5fd0 _$E377
// FUNCTION: STBC 0x006c5fe0 _$E382
// FUNCTION: STBC 0x006c5ff0 _$E381
// FUNCTION: STBC 0x006c6000 _$E387
// FUNCTION: STBC 0x006c6010 _$E386
// FUNCTION: STBC 0x006c6020 _$E391
// FUNCTION: STBC 0x006c6030 _$E390
// FUNCTION: STBC 0x006c6040 _$E395
// FUNCTION: STBC 0x006c6050 _$E394
// FUNCTION: STBC 0x006c6060 _$E400
// FUNCTION: STBC 0x006c6070 _$E399
// FUNCTION: STBC 0x006c6080 _$E404
// FUNCTION: STBC 0x006c6090 _$E403
// FUNCTION: STBC 0x006c60a0 _$E409
// FUNCTION: STBC 0x006c60b0 _$E408
// FUNCTION: STBC 0x006c60c0 _$E413
// FUNCTION: STBC 0x006c60d0 _$E412
// FUNCTION: STBC 0x006c60e0 _$E417
// FUNCTION: STBC 0x006c60f0 _$E416
// FUNCTION: STBC 0x006c6100 _$E422
// FUNCTION: STBC 0x006c6110 _$E421
// FUNCTION: STBC 0x006c6120 _$E427
// FUNCTION: STBC 0x006c6130 _$E426
// FUNCTION: STBC 0x006c6140 _$E431
// FUNCTION: STBC 0x006c6150 _$E430
// FUNCTION: STBC 0x006c6160 _$E435
// FUNCTION: STBC 0x006c6170 _$E434
// FUNCTION: STBC 0x006c6180 _$E440
// FUNCTION: STBC 0x006c6190 _$E439
// FUNCTION: STBC 0x006c61a0 _$E444
// FUNCTION: STBC 0x006c61b0 _$E443
// FUNCTION: STBC 0x006c61c0 _$E448
// FUNCTION: STBC 0x006c61d0 _$E447
// FUNCTION: STBC 0x006c61e0 _$E452
// FUNCTION: STBC 0x006c61f0 _$E451
// FUNCTION: STBC 0x006c6200 _$E456
// FUNCTION: STBC 0x006c6210 _$E455
// FUNCTION: STBC 0x006c6220 _$E465
// FUNCTION: STBC 0x006c6230 _$E464
// FUNCTION: STBC 0x006c6240 _$E470
// FUNCTION: STBC 0x006c6250 _$E469
// FUNCTION: STBC 0x006c6260 _$E474
// FUNCTION: STBC 0x006c6270 _$E473
// FUNCTION: STBC 0x006c6280 _$E479
// FUNCTION: STBC 0x006c6290 _$E478
// FUNCTION: STBC 0x006c62a0 _$E484
// FUNCTION: STBC 0x006c62b0 _$E483
// FUNCTION: STBC 0x006c62c0 _$E505
// FUNCTION: STBC 0x006c62d0 _$E504
// FUNCTION: STBC 0x006c62e0 _$E509
// FUNCTION: STBC 0x006c62f0 _$E508
// FUNCTION: STBC 0x006c6300 _$E513
// FUNCTION: STBC 0x006c6310 _$E512

// The object's initialiser and exit-time destructor.
// FUNCTION: STBC 0x006c48f0 _$E519
// FUNCTION: STBC 0x006c4900 _$E515
// FUNCTION: STBC 0x006c4920 _$E518
// FUNCTION: STBC 0x006c4930 _$E516
// DATA: STBC 0x9977B8 ?rtti@TGAnimNode@@2VNiRTTI@@B
const NiRTTI TGAnimNode::rtti( "TGAnimNode", &NiNode::rtti );

/*
================
TGAnimNode::FindBlender

Removes the idle blenders that have outlived their time on the way.
================
*/
// FUNCTION: STBC 0x006c4950
TGAnimBlender *TGAnimNode::FindBlender( bool exclusive ) {
	TGAnimBlender *found = NULL;
	NiTimeController *controller = GetControllers();
	while ( controller ) {
		NiTimeController *next = controller->GetNext();
		TGAnimBlender *blender = NiDynamicCast( TGAnimBlender, controller );
		if ( blender && ( !blender->playing || exclusive ) ) {
			if ( found == NULL ) {
				found = blender;
				blender->startTime = g_kUtopiaModule.GetGameTime();
			} else {
				if ( exclusive ) {
					blender->Stop();
				}
				if ( g_kUtopiaModule.GetGameTime() - blender->startTime > blender->GetMaxIdleTime() ) {
					RemoveController( controller );
				}
			}
		}
		controller = next;
	}
	if ( found == NULL ) {
		found = new TGAnimBlender;
		found->SetTarget( this );
	}
	return found;
}

/*
================
TGAnimNode::TGAnimNode
================
*/
// FUNCTION: STBC 0x006c4a70
TGAnimNode::TGAnimNode( void ) {
	rootNode = NULL;
	rootTranslate = NiPoint3::ZERO;
	rootRotate = NiMatrix3::IDENTITY;
	parentTranslate = NiPoint3::ZERO;
	parentRotate = NiMatrix3::IDENTITY;
	blendTime = 0.34f;
}

/*
================
TGAnimNode::~TGAnimNode
================
*/
// FUNCTION: STBC 0x006c4b30
TGAnimNode::~TGAnimNode() {
}

/*
================
TGAnimNode::CreateClone
================
*/
// FUNCTION: STBC 0x006c4b40
NiObject *TGAnimNode::CreateClone() {
	TGAnimNode *clone = new TGAnimNode;
	CopyMembers( clone );
	return clone;
}

/*
================
TGAnimNode::CopyMembers
================
*/
// FUNCTION: STBC 0x006c4b90
void TGAnimNode::CopyMembers( TGAnimNode *dest ) {
	NiNode::CopyMembers( dest );
	dest->Copy( this );
}

/*
================
TGAnimNode::Copy

Takes the source's rest transforms and finds the node of the source's
root node's name under this one.
================
*/
// FUNCTION: STBC 0x006c4bb0 ?Copy@TGAnimNode@@QAEXPAV1@@Z
void TGAnimNode::Copy( TGAnimNode *source ) {
	rootTranslate = source->rootTranslate;
	rootRotate = source->rootRotate;
	parentTranslate = source->parentTranslate;
	parentRotate = source->parentRotate;
	if ( source->rootNode ) {
		const char *name = source->rootNode->GetName();
		rootNode = NiDynamicCast( NiNode, GetObjectByName( name ) );
		if ( rootNode ) {
			rootNode->Update( 0.0f );
			rootTranslate = rootNode->GetTranslate();
			rootRotate = rootNode->GetRotate();
			parentTranslate = rootNode->GetParent()->GetTranslate();
			parentRotate = rootNode->GetParent()->GetRotate();
		}
	} else {
		rootNode = NULL;
	}
}

/*
================
TGAnimNode::UseAnimation
================
*/
// FUNCTION: STBC 0x006c4d20 ?UseAnimation@TGAnimNode@@QAEXPAD_NMMP6AXJ@ZJ@Z
void TGAnimNode::UseAnimation( char *animation, bool exclusive, float start, float end, TGAnimCallbackPtr callback, long id ) {
	TGAnimBlender *blender = FindBlender( exclusive );
	if ( blender ) {
		blender->Init();
		blender->SetBlendTime( blendTime );
		blender->SetAnimationName( animation );
		// BUG: the end time is not kept; the blender's Start plays to the end
		blender->blend = false;
		blender->SetExclusive( exclusive );
		blender->rootNode = rootNode;
		blender->SetCallback( callback, id );
		blender->Start( start );
	}
}

/*
================
TGAnimNode::SetExclusiveAnimation

An animation that moves the root node starts from the parent's place: the
root's offset from its rest transform is folded into the parent first.
Otherwise the parent's transform is folded into the root, and the parent
reset.
================
*/
// FUNCTION: STBC 0x006c4d90 ?SetExclusiveAnimation@TGAnimNode@@QAEXPADM_NP6AXJ@ZJ@Z
void TGAnimNode::SetExclusiveAnimation( char *animation, float time, bool looping, TGAnimCallbackPtr callback, long id ) {
	// MATCH-PENDING: R17, exact only through the invented TGAnimBlender::SetLooping (TGAnimBlender.h): one more inline site after root->SetTranslate( NiPoint3::ZERO ), which keeps its operator= (0x414560) out of line as retail calls it; only the inline budget shows it
	NiNode *root = rootNode;
	if ( root ) {
		if ( g_kAnimationManager.GetAnimationType( animation ) ) {
			NiPoint3 translate = root->GetTranslate();
			NiNode *parent = root->GetParent();
			NiMatrix3 rotate = root->GetRotate();
			rotate = rootRotate.TransposeTimes( rotate );
			NiPoint3 parentTranslate = parent->GetTranslate();
			NiMatrix3 parentRotate = parent->GetRotate();
			translate = parentTranslate + parentRotate * translate;
			rotate = parentRotate * rotate;
			parent->SetRotate( rotate );
			parent->SetTranslate( translate );
			root->SetRotate( rootRotate );
			root->SetTranslate( NiPoint3::ZERO );
		} else {
			NiNode *parent = root->GetParent();
			NiPoint3 parentTranslate = parent->GetTranslate();
			NiMatrix3 parentRotate = parent->GetRotate();
			NiPoint3 translate = root->GetTranslate();
			NiMatrix3 rotate = root->GetRotate();
			translate = parentTranslate + translate * parentRotate;
			rotate = parentRotate * rotate;
			root->SetRotate( rotate );
			root->SetTranslate( translate );
			parent->SetRotate( NiMatrix3::IDENTITY );
			parent->SetTranslate( NiPoint3::ZERO );
		}
	}

	TGAnimBlender *blender = FindBlender( true );
	if ( blender ) {
		blender->Init();
		blender->SetBlendTime( blendTime );
		blender->SetAnimationName( animation );
		blender->SetLooping( looping );
		blender->rootNode = GetRootNode();
		blender->SetCallback( callback, id );
		blender->Start( time );
	}
}

/*
================
TGAnimNode::SetNonExclusiveAnimation
================
*/
// FUNCTION: STBC 0x006c5070 ?SetNonExclusiveAnimation@TGAnimNode@@QAEXPADM_NP6AXJ@ZJ@Z
void TGAnimNode::SetNonExclusiveAnimation( char *animation, float time, bool looping, TGAnimCallbackPtr callback, long id ) {
	// MATCH-PENDING: R17, exact only through the invented TGAnimBlender::SetLooping/SetExclusive (TGAnimBlender.h): two more inline sites after root->SetTranslate( NiPoint3::ZERO ), which keep NiPoint3's constructor (0x414540) and operator= (0x414560) out of line as retail calls them; only the inline budget shows them
	NiNode *root = rootNode;
	if ( root ) {
		int type = g_kAnimationManager.GetAnimationType( animation );
		if ( type == TGAnimationManagerClass::SAT_SPECIAL ) {
			NiPoint3 translate = root->GetTranslate();
			NiNode *parent = root->GetParent();
			NiMatrix3 rotate = root->GetRotate();
			rotate = rootRotate.TransposeTimes( rotate );
			NiPoint3 parentTranslate = parent->GetTranslate();
			NiMatrix3 parentRotate = parent->GetRotate();
			translate = parentTranslate + parentRotate * translate;
			rotate = parentRotate * rotate;
			parent->SetRotate( rotate );
			parent->SetTranslate( translate );
			root->SetRotate( rootRotate );
			root->SetTranslate( NiPoint3::ZERO );
		} else if ( type == TGAnimationManagerClass::SAT_MOVES_PELVIS ) {
			NiNode *parent = root->GetParent();
			NiPoint3 parentTranslate = parent->GetTranslate();
			NiMatrix3 parentRotate = parent->GetRotate();
			NiPoint3 translate = root->GetTranslate();
			NiMatrix3 rotate = root->GetRotate();
			translate = parentTranslate + translate * parentRotate;
			rotate = parentRotate * rotate;
			root->SetRotate( rotate );
			root->SetTranslate( translate );
			parent->SetRotate( NiMatrix3::IDENTITY );
			parent->SetTranslate( NiPoint3::ZERO );
		}
	}

	TGAnimBlender *blender = FindBlender( false );
	if ( blender ) {
		blender->Init();
		blender->SetBlendTime( blendTime );
		blender->SetAnimationName( animation );
		blender->SetLooping( looping );
		blender->SetExclusive( false );
		blender->rootNode = GetRootNode();
		blender->SetCallback( callback, id );
		blender->Start( time );
	}
}

/*
================
TGAnimNode::StopNonExclusiveAnimation

Stops the first playing blender of the animation.
================
*/
// FUNCTION: STBC 0x006c5350 ?StopNonExclusiveAnimation@TGAnimNode@@QAEXPAD@Z
void TGAnimNode::StopNonExclusiveAnimation( char *animation ) {
	for ( NiTimeController *controller = GetControllers(); controller; controller = controller->GetNext() ) {
		TGAnimBlender *blender = NiDynamicCast( TGAnimBlender, controller );
		if ( blender && blender->playing && strcmp( blender->animationName, animation ) == 0 ) {
			blender->Stop();
			return;
		}
	}
}

/*
================
TGAnimNode::SetExclusiveAnimationUseDefault
================
*/
// FUNCTION: STBC 0x006c53f0 ?SetExclusiveAnimationUseDefault@TGAnimNode@@QAEXPADM_NP6AXJ@ZJ@Z
void TGAnimNode::SetExclusiveAnimationUseDefault( char *animation, float time, bool looping, TGAnimCallbackPtr callback, long id ) {
	TGAnimBlender *blender = FindBlender( true );
	if ( blender ) {
		blender->Init();
		blender->SetBlendTime( blendTime );
		blender->SetAnimationName( animation );
		blender->SetLooping( looping );
		blender->useDefault = true;
		blender->rootNode = rootNode;
		blender->SetCallback( callback, id );
		blender->Start( time );
	}
}

/*
================
TGAnimNode::UseAnimationPosition

Poses the node at the animation's position: the root's parent is reset,
the animation applied, and the root's resulting transform kept as its rest
transform.
================
*/
// FUNCTION: STBC 0x006c5460 ?UseAnimationPosition@TGAnimNode@@QAEXPAD@Z
void TGAnimNode::UseAnimationPosition( char *animation ) {
	TGAnimBlender *blender = FindBlender( true );
	if ( blender ) {
		blender->SetAnimationName( animation );
		blender->rootNode = rootNode;
		if ( rootNode ) {
			NiNode *parent = rootNode->GetParent();
			parent->SetRotate( NiMatrix3::IDENTITY );
			parent->SetTranslate( NiPoint3::ZERO );
		}
		g_kAnimationManager.PositionUsingAnimation( blender, animation );
		blender->Stop();
		Update( 0.0f );
		if ( rootNode ) {
			rootRotate = rootNode->GetRotate();
			rootTranslate = rootNode->GetTranslate();
		}
	}
}

/*
================
TGAnimNode::UseWhiteMaterial

Gives the node its own vertex colour property (no vertex colours, lit
emissive-ambient-diffuse) and a white material in place of the ones its
model came with; ShipClass::Restore calls it on the animated node
under each child of the ship's node.
================
*/
// FUNCTION: STBC 0x006c5520
void TGAnimNode::UseWhiteMaterial( void ) {
	RemovePropertyFromTree( this, NiVertexColorProperty::VERTEX_COLOR );
	NiVertexColorProperty *vertexColor = new NiVertexColorProperty;
	vertexColor->SetSourceMode( NiVertexColorProperty::SOURCE_IGNORE );
	vertexColor->SetLightingMode( NiVertexColorProperty::LIGHTING_E_A_D );
	AttachProperty( vertexColor );

	RemovePropertyFromTree( this, NiMaterialProperty::MATERIAL );
	NiMaterialProperty *material = new NiMaterialProperty;
	material->SetAmbientColor( NiColor::WHITE );
	material->SetDiffuseColor( NiColor::WHITE );
	material->SetEmittance( NiColor::BLACK );
	material->SetSpecularColor( NiColor::WHITE );
	AttachProperty( material );
}

/*
================
TGAnimNode::ClearKeyframes
================
*/
// FUNCTION: STBC 0x006c5680
void TGAnimNode::ClearKeyframes( void ) {
	ClearKeyframesUnder( this );
}

/*
================
TGAnimNode::ClearKeyframesUnder

Drops the keys of the keyframe controllers of the object and of the
objects under it.
================
*/
// FUNCTION: STBC 0x006c5690
void TGAnimNode::ClearKeyframesUnder( NiAVObject *object ) {
	NiKeyframeController *keyframeController = FindKeyframeController( object );
	if ( keyframeController ) {
		keyframeController->SetData( NULL );
	}
	// BUG: the visibility controller is looked up and never used
	FindVisController( object );

	if ( NiIsKindOf( NiNode, object ) ) {
		NiNode *node = (NiNode *)object;
		for ( unsigned int i = 0; i < node->GetArrayCount(); i++ ) {
			NiAVObject *child = node->GetAt( i );
			if ( NiIsKindOf( NiAVObject, child ) ) {
				ClearKeyframesUnder( child );
			}
		}
	}
}

/*
================
TGAnimNode::IsAnimate

True while one of the node's blenders is playing.
================
*/
// FUNCTION: STBC 0x006c5760 ?IsAnimate@TGAnimNode@@QAE_NXZ
bool TGAnimNode::IsAnimate( void ) {
	for ( NiTimeController *controller = GetControllers(); controller; controller = controller->GetNext() ) {
		TGAnimBlender *blender = NiDynamicCast( TGAnimBlender, controller );
		if ( blender && blender->playing ) {
			return true;
		}
	}
	return false;
}

/*
================
TGAnimNode::Stop

Stops every blender of the node's.
================
*/
// FUNCTION: STBC 0x006c57b0 ?Stop@TGAnimNode@@QAEXXZ
void TGAnimNode::Stop( void ) {
	for ( NiTimeController *controller = GetControllers(); controller; controller = controller->GetNext() ) {
		TGAnimBlender *blender = NiDynamicCast( TGAnimBlender, controller );
		if ( blender ) {
			blender->Stop();
		}
	}
}

/*
================
TGAnimNode::StopAnimation

Stops every blender of the animation, playing or not (invented name;
nothing in retail calls it).
================
*/
// FUNCTION: STBC 0x006c5800
void TGAnimNode::StopAnimation( char *animation ) {
	for ( NiTimeController *controller = GetControllers(); controller; controller = controller->GetNext() ) {
		TGAnimBlender *blender = NiDynamicCast( TGAnimBlender, controller );
		if ( blender && strcmp( blender->animationName, animation ) == 0 ) {
			blender->Stop();
		}
	}
}
