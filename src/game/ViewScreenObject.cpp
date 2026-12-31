/*
===============================================================================

	ViewScreenObject.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ViewScreenObject.h"
#include "ViewScreenNode.h"
#include "SetClass.h"
#include "SetManager.h"
#include "Game.h"
#include "TopWindow.h"
#include "TacticalControlWindow.h"
#include "CharacterClass.h"
#include "CameraObjectClass.h"
#include "STTopLevelMenu.h"
#include "PyEmbed.h"
#include "UtopiaModule.h"
#include "ZoomCameraObjectClass.h"
#include "ReticleManagerWindow.h"
#include <string.h>

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00679b20 _$E619
// FUNCTION: STBC 0x00679b40 _$E618

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00678250 _$E87
// FUNCTION: STBC 0x00678260 _$E86
// FUNCTION: STBC 0x00678270 _$E91
// FUNCTION: STBC 0x00678280 _$E90
// FUNCTION: STBC 0x00678290 _$E111
// FUNCTION: STBC 0x006782a0 _$E110
// FUNCTION: STBC 0x006782b0 _$E115
// FUNCTION: STBC 0x006782c0 _$E114
// FUNCTION: STBC 0x006782d0 _$E119
// FUNCTION: STBC 0x006782e0 _$E118
// FUNCTION: STBC 0x00678460 _$E123
// FUNCTION: STBC 0x00678470 _$E122
// FUNCTION: STBC 0x00678970 _$E129
// FUNCTION: STBC 0x00678980 _$E128
// FUNCTION: STBC 0x00679340 _$E140
// FUNCTION: STBC 0x00679350 _$E139
// FUNCTION: STBC 0x00679360 _$E154
// FUNCTION: STBC 0x00679370 _$E153
// FUNCTION: STBC 0x00679380 _$E159
// FUNCTION: STBC 0x00679390 _$E158
// FUNCTION: STBC 0x006793a0 _$E168
// FUNCTION: STBC 0x006793b0 _$E167
// FUNCTION: STBC 0x006793c0 _$E172
// FUNCTION: STBC 0x006793d0 _$E171
// FUNCTION: STBC 0x006793e0 _$E179
// FUNCTION: STBC 0x006793f0 _$E178
// FUNCTION: STBC 0x00679400 _$E186
// FUNCTION: STBC 0x00679410 _$E185
// FUNCTION: STBC 0x00679420 _$E196
// FUNCTION: STBC 0x00679430 _$E195
// FUNCTION: STBC 0x00679440 _$E200
// FUNCTION: STBC 0x00679450 _$E199
// FUNCTION: STBC 0x00679460 _$E205
// FUNCTION: STBC 0x00679470 _$E204
// FUNCTION: STBC 0x00679480 _$E210
// FUNCTION: STBC 0x00679490 _$E209
// FUNCTION: STBC 0x006794a0 _$E219
// FUNCTION: STBC 0x006794b0 _$E218
// FUNCTION: STBC 0x006794c0 _$E223
// FUNCTION: STBC 0x006794d0 _$E222
// FUNCTION: STBC 0x006794e0 _$E230
// FUNCTION: STBC 0x006794f0 _$E229
// FUNCTION: STBC 0x00679500 _$E234
// FUNCTION: STBC 0x00679510 _$E233
// FUNCTION: STBC 0x00679520 _$E240
// FUNCTION: STBC 0x00679530 _$E239
// FUNCTION: STBC 0x00679540 _$E244
// FUNCTION: STBC 0x00679550 _$E243
// FUNCTION: STBC 0x00679560 _$E248
// FUNCTION: STBC 0x00679570 _$E247
// FUNCTION: STBC 0x00679580 _$E252
// FUNCTION: STBC 0x00679590 _$E251
// FUNCTION: STBC 0x006795a0 _$E256
// FUNCTION: STBC 0x006795b0 _$E255
// FUNCTION: STBC 0x006795c0 _$E260
// FUNCTION: STBC 0x006795d0 _$E259
// FUNCTION: STBC 0x006795e0 _$E264
// FUNCTION: STBC 0x006795f0 _$E263
// FUNCTION: STBC 0x00679600 _$E268
// FUNCTION: STBC 0x00679610 _$E267
// FUNCTION: STBC 0x00679620 _$E272
// FUNCTION: STBC 0x00679630 _$E271
// FUNCTION: STBC 0x00679640 _$E276
// FUNCTION: STBC 0x00679650 _$E275
// FUNCTION: STBC 0x00679660 _$E281
// FUNCTION: STBC 0x00679670 _$E280
// FUNCTION: STBC 0x00679680 _$E286
// FUNCTION: STBC 0x00679690 _$E285
// FUNCTION: STBC 0x006796a0 _$E290
// FUNCTION: STBC 0x006796b0 _$E289
// FUNCTION: STBC 0x006796c0 _$E295
// FUNCTION: STBC 0x006796d0 _$E294
// FUNCTION: STBC 0x006796e0 _$E299
// FUNCTION: STBC 0x006796f0 _$E298
// FUNCTION: STBC 0x00679700 _$E303
// FUNCTION: STBC 0x00679710 _$E302
// FUNCTION: STBC 0x00679720 _$E307
// FUNCTION: STBC 0x00679730 _$E306
// FUNCTION: STBC 0x00679740 _$E311
// FUNCTION: STBC 0x00679750 _$E310
// FUNCTION: STBC 0x00679760 _$E316
// FUNCTION: STBC 0x00679770 _$E315
// FUNCTION: STBC 0x00679780 _$E320
// FUNCTION: STBC 0x00679790 _$E319
// FUNCTION: STBC 0x006797a0 _$E324
// FUNCTION: STBC 0x006797b0 _$E323
// FUNCTION: STBC 0x006797c0 _$E328
// FUNCTION: STBC 0x006797d0 _$E327
// FUNCTION: STBC 0x006797e0 _$E334
// FUNCTION: STBC 0x006797f0 _$E333
// FUNCTION: STBC 0x00679800 _$E339
// FUNCTION: STBC 0x00679810 _$E338
// FUNCTION: STBC 0x00679820 _$E344
// FUNCTION: STBC 0x00679830 _$E343
// FUNCTION: STBC 0x00679840 _$E348
// FUNCTION: STBC 0x00679850 _$E347
// FUNCTION: STBC 0x00679860 _$E353
// FUNCTION: STBC 0x00679870 _$E352
// FUNCTION: STBC 0x00679880 _$E357
// FUNCTION: STBC 0x00679890 _$E356
// FUNCTION: STBC 0x006798a0 _$E361
// FUNCTION: STBC 0x006798b0 _$E360
// FUNCTION: STBC 0x006798c0 _$E366
// FUNCTION: STBC 0x006798d0 _$E365
// FUNCTION: STBC 0x006798e0 _$E370
// FUNCTION: STBC 0x006798f0 _$E369
// FUNCTION: STBC 0x00679900 _$E375
// FUNCTION: STBC 0x00679910 _$E374
// FUNCTION: STBC 0x00679920 _$E379
// FUNCTION: STBC 0x00679930 _$E378
// FUNCTION: STBC 0x00679940 _$E383
// FUNCTION: STBC 0x00679950 _$E382
// FUNCTION: STBC 0x00679960 _$E388
// FUNCTION: STBC 0x00679970 _$E387
// FUNCTION: STBC 0x00679980 _$E393
// FUNCTION: STBC 0x00679990 _$E392
// FUNCTION: STBC 0x006799a0 _$E397
// FUNCTION: STBC 0x006799b0 _$E396
// FUNCTION: STBC 0x006799c0 _$E401
// FUNCTION: STBC 0x006799d0 _$E400
// FUNCTION: STBC 0x006799e0 _$E406
// FUNCTION: STBC 0x006799f0 _$E405
// FUNCTION: STBC 0x00679a00 _$E410
// FUNCTION: STBC 0x00679a10 _$E409
// FUNCTION: STBC 0x00679a20 _$E414
// FUNCTION: STBC 0x00679a30 _$E413
// FUNCTION: STBC 0x00679a40 _$E418
// FUNCTION: STBC 0x00679a50 _$E417
// FUNCTION: STBC 0x00679a60 _$E422
// FUNCTION: STBC 0x00679a70 _$E421
// FUNCTION: STBC 0x00679a80 _$E431
// FUNCTION: STBC 0x00679a90 _$E430
// FUNCTION: STBC 0x00679aa0 _$E436
// FUNCTION: STBC 0x00679ab0 _$E435
// FUNCTION: STBC 0x00679ac0 _$E440
// FUNCTION: STBC 0x00679ad0 _$E439
// FUNCTION: STBC 0x00679ae0 _$E445
// FUNCTION: STBC 0x00679af0 _$E444
// FUNCTION: STBC 0x00679b00 _$E450
// FUNCTION: STBC 0x00679b10 _$E449
// FUNCTION: STBC 0x00679b50 _$E520
// FUNCTION: STBC 0x00679b60 _$E519
// FUNCTION: STBC 0x00679b70 _$E525
// FUNCTION: STBC 0x00679b80 _$E524
// FUNCTION: STBC 0x00679b90 _$E529
// FUNCTION: STBC 0x00679ba0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006781d0 _$E36
// FUNCTION: STBC 0x006781e0 _$E33
// FUNCTION: STBC 0x006781f0 _$E35
// FUNCTION: STBC 0x00678200 _$E34
// FUNCTION: STBC 0x00678210 _$E42
// FUNCTION: STBC 0x00678220 _$E39
// FUNCTION: STBC 0x00678230 _$E41
// FUNCTION: STBC 0x00678240 _$E40

// The handler table's dynamic initialiser and its exit-time destructor.
// FUNCTION: STBC 0x006782f0 _$E608
// FUNCTION: STBC 0x00678300 _$E604
// FUNCTION: STBC 0x00678310 _$E607
// FUNCTION: STBC 0x00678320 _$E605
// DATA: STBC 0x009922e0
TGEventHandlerTable ViewScreenObject::classHandlers;

/*
================
ViewScreenObject::AddToSet

Adds the object to the set's list of its class type, and to those of its
base classes.
================
*/
// FUNCTION: STBC 0x00678340
void ViewScreenObject::AddToSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Add( this, CT_VIEWSCREEN );
		ObjectClass::AddToSet( set );
	}
}

/*
================
ViewScreenObject::RemoveFromSet
================
*/
// FUNCTION: STBC 0x00678370
void ViewScreenObject::RemoveFromSet( SetClass *set ) {
	if ( set != NULL ) {
		set->objectTable.Remove( this, CT_VIEWSCREEN );
		ObjectClass::RemoveFromSet( set );
	}
}

/*
================
ViewScreenObject::GetClassObjects

The set's view screens and their number; NULL and 0 when there are none.
================
*/
// FUNCTION: STBC 0x006783a0
ViewScreenObject **ViewScreenObject::GetClassObjects( SetClass *set, int *count ) {
	if ( set != NULL ) {
		return (ViewScreenObject **)set->objectTable.GetObjects( CT_VIEWSCREEN, count );
	}
	*count = 0;
	return NULL;
}

/*
================
ViewScreenObject::GetNumClassObjects

The number of the set's objects of the class.
================
*/
// FUNCTION: STBC 0x006783d0
int ViewScreenObject::GetNumClassObjects( SetClass *set ) {
	if ( set != NULL ) {
		return set->objectTable.GetNumObjects( CT_VIEWSCREEN );
	}
	return 0;
}

/*
================
ViewScreenObject::GetObjectByID

The object of the class with the given ID in the set, or among every
object when the set is NULL; NULL when it is none or of another class.
================
*/
// FUNCTION: STBC 0x006783f0
ViewScreenObject *ViewScreenObject::GetObjectByID( SetClass *set, long id ) {
	if ( set == NULL ) {
		TGObject *object;
		if ( TGObject::objectTable->GetAt( id, object ) && object->IsTypeOf( CT_VIEWSCREEN ) ) {
			return (ViewScreenObject *)object;
		}
		return NULL;
	}
	return (ViewScreenObject *)set->GetClassObject( CT_VIEWSCREEN, id );
}

/*
================
ViewScreenObject::GetObject

The object of the class and name in the set, or in any set when the set
is NULL, the last set first.
================
*/
// FUNCTION: STBC 0x00678480 ?GetObjectA@ViewScreenObject@@SAPAV1@PAVSetClass@@PAD@Z
ViewScreenObject *ViewScreenObject::GetObject( SetClass *set, char *name ) {
	if ( set == NULL ) {
		int count = g_kSetManager.GetNumSets();
		SetClass **sets = g_kSetManager.GetSets();
		BaseObjectClass *object = NULL;
		for ( int i = count - 1; i >= 0 && object == NULL; i-- ) {
			object = sets[i]->GetClassObject( CT_VIEWSCREEN, name );
		}
		return (ViewScreenObject *)object;
	}
	return (ViewScreenObject *)set->GetClassObject( CT_VIEWSCREEN, name );
}

/*
================
ViewScreenObject::Cast

The object as a ViewScreenObject; NULL when it is none.
================
*/
// FUNCTION: STBC 0x006784e0
ViewScreenObject *ViewScreenObject::Cast( TGObject *object ) {
	if ( object != NULL && object->IsTypeOf( CT_VIEWSCREEN ) ) {
		return (ViewScreenObject *)object;
	}
	return NULL;
}

/*
================
ViewScreenObject::Create

A new view screen showing the named model.
================
*/
// FUNCTION: STBC 0x00678510
ViewScreenObject *ViewScreenObject::Create( char *name ) {
	return new ViewScreenObject( name );
}

/*
================
ViewScreenObject::ViewScreenObject
================
*/
// FUNCTION: STBC 0x00678540 ??0ViewScreenObject@@QAE@PAD@Z
ViewScreenObject::ViewScreenObject( char *name ) {
	Init( name );
}

/*
================
ViewScreenObject::ViewScreenObject

The load's constructor: the model comes with the stream.
================
*/
// FUNCTION: STBC 0x00678680 ??0ViewScreenObject@@QAE@J@Z
ViewScreenObject::ViewScreenObject( long id ) : ObjectClass( id ) {
	Init( NULL );
}

/*
================
ViewScreenObject::~ViewScreenObject
================
*/
// FUNCTION: STBC 0x006786e0
ViewScreenObject::~ViewScreenObject( void ) {
	if ( modelName != NULL ) {
		g_kModelManager.Unrefer( modelName );
		delete [] modelName;
	}
}

/*
================
ViewScreenObject::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x00678750
void ViewScreenObject::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ViewScreenObject::MenuEventHandler, "ViewScreenObject::MenuEventHandler" );
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ViewScreenObject::CameraDeletedHandler, "ViewScreenObject::CameraDeletedHandler" );
}

/*
================
ViewScreenObject::RegisterHandlers
================
*/
// FUNCTION: STBC 0x00678780
void ViewScreenObject::RegisterHandlers( void ) {
	AddMethodHandlerForClass( &classHandlers, ET_CHARACTER_MENU, "ViewScreenObject::MenuEventHandler" );
}

/*
================
ViewScreenObject::Init

Makes the view screen node and shows the named model on it.
================
*/
// FUNCTION: STBC 0x006787a0
void ViewScreenObject::Init( char *name ) {
	modelName = NULL;
	remoteCam = NULL;
	node = new ViewScreenNode;
	if ( name != NULL ) {
		SetModel( name );
	}
	menu = NULL;
	useRemoteCam = true;
}

/*
================
ViewScreenObject::SetModel

Releases the old model and shows a clone of the named one, loading it first
when it is not loaded.
================
*/
// FUNCTION: STBC 0x00678850
void ViewScreenObject::SetModel( char *modelName_ ) {
	if ( modelName != NULL ) {
		g_kModelManager.Unrefer( modelName );
		delete [] modelName;
		modelName = NULL;
	}
	if ( modelName_ != NULL ) {
		modelName = new char[strlen( modelName_ ) + 1];
		strcpy( modelName, modelName_ );
		if ( !g_kModelManager.IsModelLoaded( modelName ) ) {
			g_kModelManager.LoadModel( modelName, NULL, NULL );
		}
		SetNiObject( g_kModelManager.CloneModel( modelName ) );
	}
}

/*
================
ViewScreenObject::GetViewScreenNode
================
*/
// FUNCTION: STBC 0x00678900
ViewScreenNode *ViewScreenObject::GetViewScreenNode( void ) {
	return (ViewScreenNode *)GetNode();
}

/*
================
ViewScreenObject::SetRemoteCam

Watches the new camera for its deletion instead of the old one. Without a
camera the screen goes off.
================
*/
// FUNCTION: STBC 0x00678910
void ViewScreenObject::SetRemoteCam( CameraObjectClass *camera ) {
	if ( remoteCam != NULL ) {
		g_kEventManager.RemoveBroadcastHandler( ET_DELETE_OBJECT_PUBLIC, this, "ViewScreenObject::CameraDeletedHandler", remoteCam );
	}
	remoteCam = camera;
	if ( camera == NULL ) {
		SetIsOn( false );
		return;
	}
	useRemoteCam = true;
	g_kEventManager.AddBroadcastMethodHandler( ET_DELETE_OBJECT_PUBLIC, this, "ViewScreenObject::CameraDeletedHandler", camera );
}

/*
================
ViewScreenObject::GetRemoteCam

The remote camera when it is in use, else the player's camera.
================
*/
// FUNCTION: STBC 0x00678990
CameraObjectClass *ViewScreenObject::GetRemoteCam( void ) {
	Game *game = Game::GetCurrentGame();
	CameraObjectClass *camera = remoteCam;
	if ( !useRemoteCam ) {
		camera = game->GetPlayerCamera();
	}
	return camera;
}

/*
================
ViewScreenObject::ToggleRemoteCam
================
*/
// FUNCTION: STBC 0x006789b0
void ViewScreenObject::ToggleRemoteCam( bool on ) {
	useRemoteCam = on;
}

/*
================
ViewScreenObject::SetIsOn
================
*/
// FUNCTION: STBC 0x006789c0
void ViewScreenObject::SetIsOn( bool on ) {
	GetViewScreenNode()->SetIsOn( on );
}

/*
================
ViewScreenObject::IsOn
================
*/
// FUNCTION: STBC 0x006789e0
bool ViewScreenObject::IsOn( void ) {
	return GetViewScreenNode()->IsOn();
}

/*
================
ViewScreenObject::SetStaticIsOn
================
*/
// FUNCTION: STBC 0x006789f0
void ViewScreenObject::SetStaticIsOn( bool on ) {
	GetViewScreenNode()->SetStaticIsOn( on );
}

/*
================
ViewScreenObject::SetStaticVariation
================
*/
// FUNCTION: STBC 0x00678a10
void ViewScreenObject::SetStaticVariation( float low, float high ) {
	GetViewScreenNode()->SetStaticVariation( low, high );
}

/*
================
ViewScreenObject::IsStaticOn
================
*/
// FUNCTION: STBC 0x00678a30
bool ViewScreenObject::IsStaticOn( void ) {
	// BUG: answers whether the screen is on, not whether its static is
	return GetViewScreenNode()->IsOn();
}

/*
================
ViewScreenObject::SetOffTexture
================
*/
// FUNCTION: STBC 0x00678a40
void ViewScreenObject::SetOffTexture( char *name ) {
	GetViewScreenNode()->SetOffTexture( name );
}

/*
================
ViewScreenObject::SetStaticTextureIconGroup
================
*/
// FUNCTION: STBC 0x00678a60
void ViewScreenObject::SetStaticTextureIconGroup( char *name ) {
	GetViewScreenNode()->SetStaticTextureIconGroup( name );
}

/*
================
ViewScreenObject::RenderScreen

Draws what the remote camera sees into the screen's rect of the camera's
view, the reticles laid out for it, and returns true; false while the
screen is off or out of view.
================
*/
// FUNCTION: STBC 0x00678a80
bool ViewScreenObject::RenderScreen( CameraObjectClass *camera ) {
	NiPointer<NiCamera> screenCamera = CreateScreenCamera( camera );
	if ( screenCamera == NULL ) {
		return false;
	}
	// MATCH-PENDING: R17, GetRemoteCam's body (0x678990, defined earlier in the unit) written out by hand where the original most likely called GetRemoteCam() and VC6 expanded it; reviewer's verdict at merge, open for helper recovery
	Game *game = Game::GetCurrentGame();
	CameraObjectClass *remote = remoteCam;
	if ( !useRemoteCam ) {
		remote = game->GetPlayerCamera();
	}
	ViewScreenNode *node = GetViewScreenNode();
	float left, right, top, bottom;
	NiRect<float> port;
	node->GetScreenRect( left, right, top, bottom, port );
	NiCamera *viewCamera = camera->GetNiCamera();
	ReticleManagerWindow *reticles = ReticleManagerWindow::GetReticleManagerWindow();
	reticles->SetZoom( viewCamera, screenCamera, left, right, top, bottom, port );
	node->FitScreenCamera( viewCamera, screenCamera );
	SetClass *set = remote->GetContainingSet();
	if ( set != NULL ) {
		set->Render( screenCamera, true, false, false );
		NiRender *renderer = screenCamera->GetRenderer();
		renderer->BeginPaint( screenCamera );
		renderer->PushScreenPolyTransform( true );
		reticles->RenderBatches( renderer );
		renderer->PopScreenPolyTransform();
		renderer->EndPaint();
		reticles->RestoreZoom();
	}
	return true;
}

/*
================
ViewScreenObject::CreateScreenCamera

The remote camera's copy: its scene, place and frustum, with the camera's
renderer, its port the screen's rect in the camera's view.
================
*/
// FUNCTION: STBC 0x00678c30
NiCamera *ViewScreenObject::CreateScreenCamera( CameraObjectClass *camera ) {
	if ( !IsOn() || camera == NULL || GetRemoteCam() == NULL ) {
		return NULL;
	}
	ViewScreenNode *node = GetViewScreenNode();
	if ( !node->IsInView( camera ) ) {
		return NULL;
	}
	// MATCH-PENDING: R17, GetRemoteCam's body (0x678990, defined earlier in the unit) written out by hand after a real GetRemoteCam() call above; the original most likely called it both times and VC6 expanded this one; reviewer's verdict at merge, open for helper recovery
	Game *game = Game::GetCurrentGame();
	CameraObjectClass *remote = remoteCam;
	if ( !useRemoteCam ) {
		remote = game->GetPlayerCamera();
	}
	NiCamera *viewCamera = camera->GetNiCamera();
	NiCamera *remoteCamera = remote->GetNiCamera();
	NiCamera *screenCamera = new NiCamera;
	screenCamera->SetRenderer( viewCamera->GetRenderer() );
	screenCamera->SetScene( remoteCamera->GetScene() );
	screenCamera->SetTranslate( remoteCamera->GetTranslate() );
	screenCamera->SetRotate( remoteCamera->GetRotate() );
	screenCamera->SetViewFrustum( remoteCamera->GetViewFrustum() );
	if ( !node->FindScreenPort( viewCamera, screenCamera ) ) {
		delete screenCamera;
		return NULL;
	}
	screenCamera->Update( 0.0f );
	return screenCamera;
}

/*
================
ViewScreenObject::MenuUp

Asks the screen's menu to open, through an event to itself.
================
*/
// FUNCTION: STBC 0x00678e20
void ViewScreenObject::MenuUp( void ) {
	TGBoolEvent *event = new TGBoolEvent;
	event->SetDestination( this );
	event->SetBool( true );
	event->SetEventType( ET_CHARACTER_MENU );
	g_kEventManager.AddEvent( event );
}

/*
================
ViewScreenObject::MenuDown

Asks the screen's menu to close.
================
*/
// FUNCTION: STBC 0x00678e80
void ViewScreenObject::MenuDown( void ) {
	TGBoolEvent *event = new TGBoolEvent;
	event->SetDestination( this );
	event->SetBool( false );
	event->SetEventType( ET_CHARACTER_MENU );
	g_kEventManager.AddEvent( event );
}

/*
================
ViewScreenObject::MenuEventHandler

The menu comes up or goes down (ET_CHARACTER_MENU, as MenuUp and MenuDown send
it). Coming up, the bridge's camera looks at the screen's menu pane and
zooms in on it. Going down, the zoom ends, the screen switches off with its
sound, shows space again and lets go of the menu.
================
*/
// FUNCTION: STBC 0x00678ee0
void ViewScreenObject::MenuEventHandler( TGEvent *event ) {
	if ( menu == NULL ) {
		return;
	}
	SetClass *bridge = g_kSetManager.GetSet( "bridge" );
	TacticalControlWindow *window = TacticalControlWindow::GetTacticalControlWindow();
	TGString name( "" );
	// the menu is a character menu (STTopLevelMenu), whose owner is this screen
	( (STTopLevelMenu *)menu )->GetName( &name );
	window->GetMenuParentPane( &name );
	if ( ( (TGBoolEvent *)event )->GetBool() ) {
		PyEmbed::CallFunction( "BridgeHandlers", "DropMenusTurnBack", NULL, NULL, NULL );
		STTopLevelMenu *characterMenu = (STTopLevelMenu *)menu;
		characterMenu->SetVisible( true );
		characterMenu->SetOwner( this );
		bridge->GetActiveCamera()->LookToward( &NiPoint3( 0.0f, -1.0f, 0.0f ), &NiPoint3( 0.0f, 0.0f, 1.0f ), 1.0f );
		ZoomCameraObjectClass *camera = ZoomCameraObjectClass::GetObject( bridge, "maincamera" );
		if ( camera == NULL ) {
			return;
		}
		if ( camera->IsZoomed() ) {
			camera->ToggleZoom( g_kUtopiaModule.GetGameTime() );
		}
		camera->SetZoom( 0.7f );
		camera->UpdateViewFrustum();
		camera->ToggleZoom( g_kUtopiaModule.GetGameTime() );
	} else {
		( (STTopLevelMenu *)menu )->SetNotVisible( true );
		ZoomCameraObjectClass *camera = ZoomCameraObjectClass::GetObject( bridge, "maincamera" );
		if ( camera != NULL && camera->IsZoomed() ) {
			camera->ToggleZoom( g_kUtopiaModule.GetGameTime() );
		}
		TGSoundAction *sound = new TGSoundAction( "ViewOff", 3, NULL, 1.0f );
		sound->Play();
		LookTowardsSpace();
		ClearMenu();
		if ( PyEmbed::CallFunction( "MissionLib", "ResetViewscreen", NULL, NULL, NULL ) == -1 ) {
			PyErr_Print();
		}
	}
}

/*
================
ViewScreenObject::CameraDeletedHandler

Lets go of the remote camera when it is the one being deleted.
================
*/
// FUNCTION: STBC 0x00679120
void ViewScreenObject::CameraDeletedHandler( TGEvent *event ) {
	if ( remoteCam == event->GetDestination() ) {
		SetRemoteCam( NULL );
	}
}

/*
================
ViewScreenObject::IsMenuUp

Whether the menu's top-level pane is visible: the pane just below the
tactical control window, or the one below the top window's own child.
================
*/
// FUNCTION: STBC 0x00679140
int ViewScreenObject::IsMenuUp( void ) {
	if ( menu == NULL ) {
		return 0;
	}
	TGPane *pane = menu->GetParent();
	TGPane *child = NULL;
	TGPane *tacticalControl = (TGPane *)TacticalControlWindow::GetTacticalControlWindow();
	TGPane *top = (TGPane *)TopWindow::GetTopWindow();
	while ( pane->GetParent() != NULL && pane->GetParent() != tacticalControl && pane->GetParent() != top ) {
		child = pane;
		pane = pane->GetParent();
	}
	if ( pane->GetParent() == top ) {
		pane = child;
	}
	return pane->IsVisible();
}

/*
================
ViewScreenObject::LookTowardsSpace

Switches the screen on and shows the player's camera.
================
*/
// FUNCTION: STBC 0x00679190
void ViewScreenObject::LookTowardsSpace( void ) {
	SetIsOn( true );
	Game *game = Game::GetCurrentGame();
	if ( game != NULL ) {
		SetRemoteCam( game->GetPlayerCamera() );
	}
}

/*
================
ViewScreenObject::Serialize

The remote camera's ID, the model's name, the menu's ID, and whether the
screen and the remote camera are on.
================
*/
// FUNCTION: STBC 0x006791c0
bool ViewScreenObject::Serialize( TGStream *stream ) {
	if ( !ObjectClass::Serialize( stream ) ) {
		return false;
	}

	stream->WriteID( TGObject::GetSavedID( remoteCam ) );
	stream->WriteAllocatedString( modelName );
	stream->WriteID( TGObject::GetSavedID( menu ) );
	bool on = GetViewScreenNode()->IsOn();
	stream->WriteBool( on );
	stream->WriteBool( useRemoteCam );
	return true;
}

/*
================
ViewScreenObject::UnSerialize

Reads what Serialize wrote; the camera and the menu stay IDs until
FixUpPointers.
================
*/
// FUNCTION: STBC 0x00679240
bool ViewScreenObject::UnSerialize( TGStream *stream ) {
	if ( !ObjectClass::UnSerialize( stream ) ) {
		return false;
	}

	remoteCam = (CameraObjectClass *)stream->ReadID();
	char *name = stream->ReadAllocatedString( -1 );
	SetModel( name );
	delete [] name;
	menu = (TGPane *)stream->ReadID();
	if ( stream->ReadBool() ) {
		GetViewScreenNode()->SetIsOn( true );
	}
	useRemoteCam = stream->ReadBool();
	return true;
}

/*
================
ViewScreenObject::FixUpPointers

False while the remote camera or the menu is not loaded yet.
================
*/
// FUNCTION: STBC 0x006792c0
bool ViewScreenObject::FixUpPointers( void ) {
	if ( !ObjectClass::FixUpPointers() ) {
		return false;
	}

	if ( remoteCam != NULL && GetTGObjectPtr( (long)remoteCam ) == NULL ) {
		return false;
	}
	if ( menu != NULL && GetTGObjectPtr( (long)menu ) == NULL ) {
		return false;
	}
	return true;
}

/*
================
ViewScreenObject::PostFixUp

Turns the saved IDs back into pointers.
================
*/
// FUNCTION: STBC 0x00679310
void ViewScreenObject::PostFixUp( void ) {
	ObjectClass::PostFixUp();

	remoteCam = (CameraObjectClass *)GetTGObjectPtr( (long)remoteCam );
	menu = (TGPane *)GetTGObjectPtr( (long)menu );
}
