/*
===============================================================================

	ReticleManagerWindow.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "ReticleManagerWindow.h"
#include "TopWindow.h"
#include "MainWindow.h"
#include "ReticleWindow.h"
#include "ObjectClass.h"
#include "ShipClass.h"
#include "PhysicsObjectClass.h"
#include "UtopiaModule.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x00514d60 _$E585
// FUNCTION: STBC 0x00514d80 _$E584

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x00513d90 _$E87
// FUNCTION: STBC 0x00513da0 _$E86
// FUNCTION: STBC 0x00513db0 _$E91
// FUNCTION: STBC 0x00513dc0 _$E90
// FUNCTION: STBC 0x005144e0 _$E111
// FUNCTION: STBC 0x005144f0 _$E110
// FUNCTION: STBC 0x00514500 _$E115
// FUNCTION: STBC 0x00514510 _$E114
// FUNCTION: STBC 0x00514520 _$E119
// FUNCTION: STBC 0x00514530 _$E118
// FUNCTION: STBC 0x00514540 _$E123
// FUNCTION: STBC 0x00514550 _$E122
// FUNCTION: STBC 0x00514560 _$E129
// FUNCTION: STBC 0x00514570 _$E128
// FUNCTION: STBC 0x00514580 _$E140
// FUNCTION: STBC 0x00514590 _$E139
// FUNCTION: STBC 0x005145a0 _$E154
// FUNCTION: STBC 0x005145b0 _$E153
// FUNCTION: STBC 0x005145c0 _$E159
// FUNCTION: STBC 0x005145d0 _$E158
// FUNCTION: STBC 0x005145e0 _$E168
// FUNCTION: STBC 0x005145f0 _$E167
// FUNCTION: STBC 0x00514600 _$E172
// FUNCTION: STBC 0x00514610 _$E171
// FUNCTION: STBC 0x00514620 _$E179
// FUNCTION: STBC 0x00514630 _$E178
// FUNCTION: STBC 0x00514640 _$E186
// FUNCTION: STBC 0x00514650 _$E185
// FUNCTION: STBC 0x00514660 _$E196
// FUNCTION: STBC 0x00514670 _$E195
// FUNCTION: STBC 0x00514680 _$E200
// FUNCTION: STBC 0x00514690 _$E199
// FUNCTION: STBC 0x005146a0 _$E205
// FUNCTION: STBC 0x005146b0 _$E204
// FUNCTION: STBC 0x005146c0 _$E210
// FUNCTION: STBC 0x005146d0 _$E209
// FUNCTION: STBC 0x005146e0 _$E219
// FUNCTION: STBC 0x005146f0 _$E218
// FUNCTION: STBC 0x00514700 _$E223
// FUNCTION: STBC 0x00514710 _$E222
// FUNCTION: STBC 0x00514720 _$E230
// FUNCTION: STBC 0x00514730 _$E229
// FUNCTION: STBC 0x00514740 _$E234
// FUNCTION: STBC 0x00514750 _$E233
// FUNCTION: STBC 0x00514760 _$E240
// FUNCTION: STBC 0x00514770 _$E239
// FUNCTION: STBC 0x00514780 _$E244
// FUNCTION: STBC 0x00514790 _$E243
// FUNCTION: STBC 0x005147a0 _$E248
// FUNCTION: STBC 0x005147b0 _$E247
// FUNCTION: STBC 0x005147c0 _$E252
// FUNCTION: STBC 0x005147d0 _$E251
// FUNCTION: STBC 0x005147e0 _$E256
// FUNCTION: STBC 0x005147f0 _$E255
// FUNCTION: STBC 0x00514800 _$E260
// FUNCTION: STBC 0x00514810 _$E259
// FUNCTION: STBC 0x00514820 _$E264
// FUNCTION: STBC 0x00514830 _$E263
// FUNCTION: STBC 0x00514840 _$E268
// FUNCTION: STBC 0x00514850 _$E267
// FUNCTION: STBC 0x00514860 _$E272
// FUNCTION: STBC 0x00514870 _$E271
// FUNCTION: STBC 0x00514880 _$E276
// FUNCTION: STBC 0x00514890 _$E275
// FUNCTION: STBC 0x005148a0 _$E281
// FUNCTION: STBC 0x005148b0 _$E280
// FUNCTION: STBC 0x005148c0 _$E286
// FUNCTION: STBC 0x005148d0 _$E285
// FUNCTION: STBC 0x005148e0 _$E290
// FUNCTION: STBC 0x005148f0 _$E289
// FUNCTION: STBC 0x00514900 _$E295
// FUNCTION: STBC 0x00514910 _$E294
// FUNCTION: STBC 0x00514920 _$E299
// FUNCTION: STBC 0x00514930 _$E298
// FUNCTION: STBC 0x00514940 _$E303
// FUNCTION: STBC 0x00514950 _$E302
// FUNCTION: STBC 0x00514960 _$E307
// FUNCTION: STBC 0x00514970 _$E306
// FUNCTION: STBC 0x00514980 _$E311
// FUNCTION: STBC 0x00514990 _$E310
// FUNCTION: STBC 0x005149a0 _$E316
// FUNCTION: STBC 0x005149b0 _$E315
// FUNCTION: STBC 0x005149c0 _$E320
// FUNCTION: STBC 0x005149d0 _$E319
// FUNCTION: STBC 0x005149e0 _$E324
// FUNCTION: STBC 0x005149f0 _$E323
// FUNCTION: STBC 0x00514a00 _$E328
// FUNCTION: STBC 0x00514a10 _$E327
// FUNCTION: STBC 0x00514a20 _$E334
// FUNCTION: STBC 0x00514a30 _$E333
// FUNCTION: STBC 0x00514a40 _$E339
// FUNCTION: STBC 0x00514a50 _$E338
// FUNCTION: STBC 0x00514a60 _$E344
// FUNCTION: STBC 0x00514a70 _$E343
// FUNCTION: STBC 0x00514a80 _$E348
// FUNCTION: STBC 0x00514a90 _$E347
// FUNCTION: STBC 0x00514aa0 _$E353
// FUNCTION: STBC 0x00514ab0 _$E352
// FUNCTION: STBC 0x00514ac0 _$E357
// FUNCTION: STBC 0x00514ad0 _$E356
// FUNCTION: STBC 0x00514ae0 _$E361
// FUNCTION: STBC 0x00514af0 _$E360
// FUNCTION: STBC 0x00514b00 _$E366
// FUNCTION: STBC 0x00514b10 _$E365
// FUNCTION: STBC 0x00514b20 _$E370
// FUNCTION: STBC 0x00514b30 _$E369
// FUNCTION: STBC 0x00514b40 _$E375
// FUNCTION: STBC 0x00514b50 _$E374
// FUNCTION: STBC 0x00514b60 _$E379
// FUNCTION: STBC 0x00514b70 _$E378
// FUNCTION: STBC 0x00514b80 _$E383
// FUNCTION: STBC 0x00514b90 _$E382
// FUNCTION: STBC 0x00514ba0 _$E388
// FUNCTION: STBC 0x00514bb0 _$E387
// FUNCTION: STBC 0x00514bc0 _$E393
// FUNCTION: STBC 0x00514bd0 _$E392
// FUNCTION: STBC 0x00514be0 _$E397
// FUNCTION: STBC 0x00514bf0 _$E396
// FUNCTION: STBC 0x00514c00 _$E401
// FUNCTION: STBC 0x00514c10 _$E400
// FUNCTION: STBC 0x00514c20 _$E406
// FUNCTION: STBC 0x00514c30 _$E405
// FUNCTION: STBC 0x00514c40 _$E410
// FUNCTION: STBC 0x00514c50 _$E409
// FUNCTION: STBC 0x00514c60 _$E414
// FUNCTION: STBC 0x00514c70 _$E413
// FUNCTION: STBC 0x00514c80 _$E418
// FUNCTION: STBC 0x00514c90 _$E417
// FUNCTION: STBC 0x00514ca0 _$E422
// FUNCTION: STBC 0x00514cb0 _$E421
// FUNCTION: STBC 0x00514cc0 _$E431
// FUNCTION: STBC 0x00514cd0 _$E430
// FUNCTION: STBC 0x00514ce0 _$E436
// FUNCTION: STBC 0x00514cf0 _$E435
// FUNCTION: STBC 0x00514d00 _$E440
// FUNCTION: STBC 0x00514d10 _$E439
// FUNCTION: STBC 0x00514d20 _$E445
// FUNCTION: STBC 0x00514d30 _$E444
// FUNCTION: STBC 0x00514d40 _$E450
// FUNCTION: STBC 0x00514d50 _$E449
// FUNCTION: STBC 0x00514d90 _$E520
// FUNCTION: STBC 0x00514da0 _$E519
// FUNCTION: STBC 0x00514db0 _$E525
// FUNCTION: STBC 0x00514dc0 _$E524
// FUNCTION: STBC 0x00514dd0 _$E529
// FUNCTION: STBC 0x00514de0 _$E528

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x00513d10 _$E36
// FUNCTION: STBC 0x00513d20 _$E33
// FUNCTION: STBC 0x00513d30 _$E35
// FUNCTION: STBC 0x00513d40 _$E34
// FUNCTION: STBC 0x00513d50 _$E42
// FUNCTION: STBC 0x00513d60 _$E39
// FUNCTION: STBC 0x00513d70 _$E41
// FUNCTION: STBC 0x00513d80 _$E40

// The handler table's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x00513dd0 _$E572
// FUNCTION: STBC 0x00513de0 _$E568
// FUNCTION: STBC 0x00513df0 _$E571
// FUNCTION: STBC 0x00513e00 _$E569
// DATA: STBC 0x00987c80
TGEventHandlerTable ReticleManagerWindow::classHandlers;

// DATA: STBC 0x00987cac
ReticleManagerWindow *ReticleManagerWindow::reticleManagerWindow;

/*
================
ReticleManagerWindow::ReticleManagerWindow

The one reticle manager: not zoomed, deleting the reticles of the ships
that are destroyed, and never given the focus.
================
*/
// FUNCTION: STBC 0x00513e20
ReticleManagerWindow::ReticleManagerWindow( void ) : TGPane( 1.0f, 1.0f ) {
	reticleManagerWindow = this;
	zoomed = false;
	frustumLeft = 0.0f;
	frustumRight = 0.0f;
	frustumTop = 0.0f;
	frustumBottom = 0.0f;
	viewportWidth = 1.0f;
	viewportHeight = 1.0f;
	savedCamera = NULL;
	g_kEventManager.AddBroadcastMethodHandler( ET_OBJECT_DESTROYED, this, "ReticleManagerWindow::ShipDestroyedHandler" );
	SetNoFocus();
	Unknown513F30();
}

/*
================
ReticleManagerWindow::RegisterHandlerNames

Files the name of ShipDestroyedHandler.
================
*/
// FUNCTION: STBC 0x00513f00
void ReticleManagerWindow::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&ReticleManagerWindow::ShipDestroyedHandler, "ReticleManagerWindow::ShipDestroyedHandler" );
}

/*
================
ReticleManagerWindow::RegisterHandlers

Nothing: the handler is a broadcast one, added by the constructor.
================
*/
// FUNCTION: STBC 0x00513f20
void ReticleManagerWindow::RegisterHandlers( void ) {
}

/*
================
ReticleManagerWindow::Unknown513F30

Calls each reticle's Unknown5152A0, which is empty in this release.
================
*/
// FUNCTION: STBC 0x00513f30
void ReticleManagerWindow::Unknown513F30( void ) {
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) ) {
			((ReticleWindow *)child)->Unknown5152A0();
		}
	}
}

/*
================
ReticleManagerWindow::UpdateReticles

Each reticle places itself for the time.
================
*/
// FUNCTION: STBC 0x00513f70
void ReticleManagerWindow::UpdateReticles( float time ) {
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) ) {
			((ReticleWindow *)child)->UpdateReticle( time );
		}
	}
}

/*
================
ReticleManagerWindow::RemoveReticles

Deletes the reticles following the object with the ID, the player's
excepted.
================
*/
// FUNCTION: STBC 0x00513fb0
void ReticleManagerWindow::RemoveReticles( long id ) {
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) && !child->IsTypeOf( CT_PLAYER_RETICLE_WINDOW ) && ((ReticleWindow *)child)->GetTargetID() == id ) {
			DeleteChild( child );
		}
	}
}

/*
================
ReticleManagerWindow::RemoveAllReticles

Deletes every reticle but the player's.
================
*/
// FUNCTION: STBC 0x00514010
void ReticleManagerWindow::RemoveAllReticles( void ) {
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) && !child->IsTypeOf( CT_PLAYER_RETICLE_WINDOW ) ) {
			DeleteChild( child );
		}
	}
}

/*
================
ReticleManagerWindow::ShipDestroyedHandler

ET_OBJECT_DESTROYED: the destroyed ship's reticles go, the player's
excepted.
================
*/
// FUNCTION: STBC 0x00514060
void ReticleManagerWindow::ShipDestroyedHandler( TGEvent *event ) {
	// BUG: the destination is tested for NULL only after its IsTypeOf call
	if ( !event->GetDestination()->IsTypeOf( CT_SHIP ) || event->GetDestination() == NULL ) {
		return;
	}
	long id = event->GetDestination()->GetObjID();
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) && !child->IsTypeOf( CT_PLAYER_RETICLE_WINDOW ) && ((ReticleWindow *)child)->GetTargetID() == id ) {
			DeleteChild( child );
		}
	}
}

/*
================
ReticleManagerWindow::SetZoom

Lays the reticles out for the view screen's camera: the icon manager draws
through that camera with the screen size scaled to the camera's port, and
RestoreZoom gives the saved camera and size back. The view screen's camera
object's own NiCamera is passed but not used.
================
*/
// FUNCTION: STBC 0x005140e0
void ReticleManagerWindow::SetZoom( NiCamera *sourceCamera, NiCamera *camera, float left, float right, float top, float bottom, const NiRect<float> &port ) {
	ReleasePolys();
	savedCamera = g_kIconManager.GetCamera();
	g_kIconManager.SetCamera( camera );
	viewportWidth = port.right - port.left;
	viewportHeight = port.top - port.bottom;
	savedScreenWidth = g_kIconManager.GetScreenWidth();
	savedScreenHeight = g_kIconManager.GetScreenHeight();
	g_kIconManager.SetScreenSize( savedScreenWidth * viewportWidth, savedScreenHeight * viewportHeight );
	frustumLeft = left;
	frustumRight = right;
	frustumTop = top;
	frustumBottom = bottom;
	viewport = port;
	zoomed = true;
	UpdateReticles( g_kUtopiaModule.GetGameTime() );
	Layout();
}

/*
================
ReticleManagerWindow::RestoreZoom

Gives the icon manager back the camera and screen size SetZoom saved,
and lays the reticles out unzoomed.
================
*/
// FUNCTION: STBC 0x00514260
void ReticleManagerWindow::RestoreZoom( void ) {
	ReleasePolys();
	g_kIconManager.SetCamera( savedCamera );
	savedCamera = NULL;
	g_kIconManager.SetScreenWidth( savedScreenWidth );
	g_kIconManager.SetScreenHeight( savedScreenHeight );
	frustumLeft = 0.0f;
	frustumRight = 0.0f;
	frustumTop = 0.0f;
	frustumBottom = 0.0f;
	viewportWidth = 1.0f;
	viewportHeight = 1.0f;
	zoomed = false;
	RecalcTextBounds();
	UpdateReticles( 0.0f );
}

/*
================
ReticleManagerWindow::RecalcTextBounds

Each reticle measures its text again.
================
*/
// FUNCTION: STBC 0x00514310
void ReticleManagerWindow::RecalcTextBounds( void ) {
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) ) {
			((ReticleWindow *)child)->RecalcTextBounds();
		}
	}
}

/*
================
ReticleManagerWindow::FitArrowPanes

Each reticle fits its arrow pane.
================
*/
// FUNCTION: STBC 0x00514350
void ReticleManagerWindow::FitArrowPanes( void ) {
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) ) {
			((ReticleWindow *)child)->FitArrowPane();
		}
	}
}

/*
================
ReticleManagerWindow::FindReticle

The reticle following the object, the player's excepted; NULL for none.
================
*/
// FUNCTION: STBC 0x00514390
ReticleWindow *ReticleManagerWindow::FindReticle( ObjectClass *object ) {
	if ( object == NULL ) {
		return NULL;
	}
	NiTListIterator pos = children.GetHeadPos();
	while ( pos != NULL ) {
		TGUIObject *child = children.GetNext( pos );
		if ( child->IsTypeOf( CT_RETICLE_WINDOW ) && !child->IsTypeOf( CT_PLAYER_RETICLE_WINDOW ) && ((ReticleWindow *)child)->GetTargetID() == object->GetObjID() ) {
			return (ReticleWindow *)child;
		}
	}
	return NULL;
}

/*
================
ReticleManagerWindow::UpdateVisibility

Hidden in a cutscene, while the options window is shown, and while the
cinematic window has the focus; shown otherwise.
================
*/
// FUNCTION: STBC 0x005143f0
void ReticleManagerWindow::UpdateVisibility( void ) {
	TopWindow *topWindow = TopWindow::GetTopWindow();
	if ( topWindow != NULL ) {
		if ( topWindow->IsCutsceneMode() ) {
			SetNotVisible( true );
			return;
		}
		MainWindow *options = topWindow->FindMainWindow( MWT_OPTIONS );
		if ( options != NULL && options->IsVisible() ) {
			SetNotVisible( true );
			return;
		}
		MainWindow *cinematic = topWindow->FindMainWindow( MWT_CINEMATIC );
		if ( cinematic != NULL && cinematic == (MainWindow *)topWindow->GetFocus() ) {
			SetNotVisible( true );
			return;
		}
		SetVisible( true );
	}
}

/*
================
ReticleManagerWindow::Serialize

Saves whether the reticles are zoomed.
================
*/
// FUNCTION: STBC 0x00514480
bool ReticleManagerWindow::Serialize( TGStream *stream ) {
	if ( !TGPane::Serialize( stream ) ) {
		return false;
	}
	stream->WriteBool( zoomed );
	return true;
}

/*
================
ReticleManagerWindow::UnSerialize

The loaded manager is the one.
================
*/
// FUNCTION: STBC 0x005144b0
bool ReticleManagerWindow::UnSerialize( TGStream *stream ) {
	if ( !TGPane::UnSerialize( stream ) ) {
		return false;
	}
	zoomed = stream->ReadBool();
	reticleManagerWindow = this;
	return true;
}
