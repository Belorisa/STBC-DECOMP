/*
===============================================================================

	TGEventModule.cpp

===============================================================================
*/

#include <iostream>
#include "TGEventModule.h"
#include "NiMain.h"
#include "PyEmbed.h"
#include "TGBoolEvent.h"
#include "TGCharEvent.h"
#include "TGEvent.h"
#include "TGEventHandlerObject.h"
#include "TGEventManager.h"
#include "TGFloatEvent.h"
#include "TGIntEvent.h"
#include "TGObjPtrEvent.h"
#include "TGPythonInstanceWrapper.h"
#include "TGShortEvent.h"
#include "TGStringEvent.h"
#include "TGTimer.h"
#include "TGTimerManager.h"
#include "TGVoidPtrEvent.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x006d4d60 _$E492
// FUNCTION: STBC 0x006d4d80 _$E491
// FUNCTION: STBC 0x006d3bb0 _$E36
// FUNCTION: STBC 0x006d3bc0 _$E33
// FUNCTION: STBC 0x006d3bd0 _$E35
// FUNCTION: STBC 0x006d3be0 _$E34
// FUNCTION: STBC 0x006d3bf0 _$E42
// FUNCTION: STBC 0x006d3c00 _$E39
// FUNCTION: STBC 0x006d3c10 _$E41
// FUNCTION: STBC 0x006d3c20 _$E40

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006d3c30 _$E77
// FUNCTION: STBC 0x006d3c40 _$E76
// FUNCTION: STBC 0x006d3c50 _$E81
// FUNCTION: STBC 0x006d3c60 _$E80
// FUNCTION: STBC 0x006d3c70 _$E101
// FUNCTION: STBC 0x006d3c80 _$E100
// FUNCTION: STBC 0x006d3c90 _$E105
// FUNCTION: STBC 0x006d3ca0 _$E104
// FUNCTION: STBC 0x006d3cb0 _$E109
// FUNCTION: STBC 0x006d3cc0 _$E108
// FUNCTION: STBC 0x006d3cd0 _$E113
// FUNCTION: STBC 0x006d3ce0 _$E112
// FUNCTION: STBC 0x006d3cf0 _$E119
// FUNCTION: STBC 0x006d3d00 _$E118
// FUNCTION: STBC 0x006d3d10 _$E130
// FUNCTION: STBC 0x006d3d20 _$E129
// FUNCTION: STBC 0x006d3d30 _$E144
// FUNCTION: STBC 0x006d3d40 _$E143
// FUNCTION: STBC 0x006d3d50 _$E149
// FUNCTION: STBC 0x006d3d60 _$E148
// FUNCTION: STBC 0x006d3d70 _$E158
// FUNCTION: STBC 0x006d3d80 _$E157
// FUNCTION: STBC 0x006d3d90 _$E162
// FUNCTION: STBC 0x006d3da0 _$E161
// FUNCTION: STBC 0x006d3db0 _$E169
// FUNCTION: STBC 0x006d3dc0 _$E168
// FUNCTION: STBC 0x006d3dd0 _$E176
// FUNCTION: STBC 0x006d3de0 _$E175
// FUNCTION: STBC 0x006d3df0 _$E186
// FUNCTION: STBC 0x006d3e00 _$E185
// FUNCTION: STBC 0x006d3e10 _$E190
// FUNCTION: STBC 0x006d3e20 _$E189
// FUNCTION: STBC 0x006d3e30 _$E195
// FUNCTION: STBC 0x006d3e40 _$E194
// FUNCTION: STBC 0x006d3e50 _$E200
// FUNCTION: STBC 0x006d3e60 _$E199
// FUNCTION: STBC 0x006d3e70 _$E209
// FUNCTION: STBC 0x006d3e80 _$E208
// FUNCTION: STBC 0x006d3e90 _$E213
// FUNCTION: STBC 0x006d3ea0 _$E212
// FUNCTION: STBC 0x006d3eb0 _$E220
// FUNCTION: STBC 0x006d3ec0 _$E219
// FUNCTION: STBC 0x006d3ed0 _$E224
// FUNCTION: STBC 0x006d3ee0 _$E223
// FUNCTION: STBC 0x006d3ef0 _$E230
// FUNCTION: STBC 0x006d3f00 _$E229
// FUNCTION: STBC 0x006d3f10 _$E234
// FUNCTION: STBC 0x006d3f20 _$E233
// FUNCTION: STBC 0x006d3f30 _$E238
// FUNCTION: STBC 0x006d3f40 _$E237
// FUNCTION: STBC 0x006d3f50 _$E242
// FUNCTION: STBC 0x006d3f60 _$E241
// FUNCTION: STBC 0x006d3f70 _$E246
// FUNCTION: STBC 0x006d3f80 _$E245
// FUNCTION: STBC 0x006d3f90 _$E250
// FUNCTION: STBC 0x006d3fa0 _$E249
// FUNCTION: STBC 0x006d3fb0 _$E254
// FUNCTION: STBC 0x006d3fc0 _$E253
// FUNCTION: STBC 0x006d3fd0 _$E258
// FUNCTION: STBC 0x006d3fe0 _$E257
// FUNCTION: STBC 0x006d3ff0 _$E262
// FUNCTION: STBC 0x006d4000 _$E261
// FUNCTION: STBC 0x006d4010 _$E266
// FUNCTION: STBC 0x006d4020 _$E265
// FUNCTION: STBC 0x006d4030 _$E271
// FUNCTION: STBC 0x006d4040 _$E270
// FUNCTION: STBC 0x006d4050 _$E276
// FUNCTION: STBC 0x006d4060 _$E275
// FUNCTION: STBC 0x006d4070 _$E280
// FUNCTION: STBC 0x006d4080 _$E279
// FUNCTION: STBC 0x006d4090 _$E285
// FUNCTION: STBC 0x006d40a0 _$E284
// FUNCTION: STBC 0x006d40b0 _$E289
// FUNCTION: STBC 0x006d40c0 _$E288
// FUNCTION: STBC 0x006d40d0 _$E293
// FUNCTION: STBC 0x006d40e0 _$E292
// FUNCTION: STBC 0x006d40f0 _$E297
// FUNCTION: STBC 0x006d4100 _$E296
// FUNCTION: STBC 0x006d4110 _$E301
// FUNCTION: STBC 0x006d4120 _$E300
// FUNCTION: STBC 0x006d4130 _$E306
// FUNCTION: STBC 0x006d4140 _$E305
// FUNCTION: STBC 0x006d4150 _$E310
// FUNCTION: STBC 0x006d4160 _$E309
// FUNCTION: STBC 0x006d4170 _$E314
// FUNCTION: STBC 0x006d4180 _$E313
// FUNCTION: STBC 0x006d4190 _$E318
// FUNCTION: STBC 0x006d41a0 _$E317
// FUNCTION: STBC 0x006d41b0 _$E324
// FUNCTION: STBC 0x006d41c0 _$E323
// FUNCTION: STBC 0x006d41d0 _$E329
// FUNCTION: STBC 0x006d41e0 _$E328
// FUNCTION: STBC 0x006d41f0 _$E334
// FUNCTION: STBC 0x006d4200 _$E333
// FUNCTION: STBC 0x006d4210 _$E338
// FUNCTION: STBC 0x006d4220 _$E337
// FUNCTION: STBC 0x006d4230 _$E343
// FUNCTION: STBC 0x006d4240 _$E342
// FUNCTION: STBC 0x006d4250 _$E347
// FUNCTION: STBC 0x006d4260 _$E346
// FUNCTION: STBC 0x006d4270 _$E351
// FUNCTION: STBC 0x006d4280 _$E350
// FUNCTION: STBC 0x006d4290 _$E356
// FUNCTION: STBC 0x006d42a0 _$E355
// FUNCTION: STBC 0x006d42b0 _$E360
// FUNCTION: STBC 0x006d42c0 _$E359
// FUNCTION: STBC 0x006d42d0 _$E365
// FUNCTION: STBC 0x006d42e0 _$E364
// FUNCTION: STBC 0x006d42f0 _$E369
// FUNCTION: STBC 0x006d4300 _$E368
// FUNCTION: STBC 0x006d4310 _$E373
// FUNCTION: STBC 0x006d4320 _$E372
// FUNCTION: STBC 0x006d4330 _$E378
// FUNCTION: STBC 0x006d4340 _$E377
// FUNCTION: STBC 0x006d4350 _$E383
// FUNCTION: STBC 0x006d4360 _$E382
// FUNCTION: STBC 0x006d4370 _$E387
// FUNCTION: STBC 0x006d4380 _$E386
// FUNCTION: STBC 0x006d4390 _$E391
// FUNCTION: STBC 0x006d43a0 _$E390
// FUNCTION: STBC 0x006d43b0 _$E396
// FUNCTION: STBC 0x006d43c0 _$E395
// FUNCTION: STBC 0x006d43d0 _$E400
// FUNCTION: STBC 0x006d43e0 _$E399
// FUNCTION: STBC 0x006d43f0 _$E404
// FUNCTION: STBC 0x006d4400 _$E403
// FUNCTION: STBC 0x006d4410 _$E408
// FUNCTION: STBC 0x006d4420 _$E407
// FUNCTION: STBC 0x006d4430 _$E412
// FUNCTION: STBC 0x006d4440 _$E411
// FUNCTION: STBC 0x006d4450 _$E421
// FUNCTION: STBC 0x006d4460 _$E420
// FUNCTION: STBC 0x006d4470 _$E426
// FUNCTION: STBC 0x006d4480 _$E425
// FUNCTION: STBC 0x006d4490 _$E430
// FUNCTION: STBC 0x006d44a0 _$E429
// FUNCTION: STBC 0x006d44b0 _$E435
// FUNCTION: STBC 0x006d44c0 _$E434
// FUNCTION: STBC 0x006d44d0 _$E440
// FUNCTION: STBC 0x006d44e0 _$E439

// Further static initialisers and exit-time registrations, as retail's .CRT$XCU table names them.
// FUNCTION: STBC 0x006d44f0 _$E482
// FUNCTION: STBC 0x006d4530 _$E481
// FUNCTION: STBC 0x006d4540 _$E480
// FUNCTION: STBC 0x006d4500 _$E479

// DATA: STBC 0x00998260
TGEventModule g_kTGEventModule;		// g_k and the class's name, which fits retail's .bss order

/*
================
TGEventModule::Initialize

The startup: the creators of the event classes, the class handler tables,
the handler names, the wrapper's state functions and two Python methods.
================
*/
// FUNCTION: STBC 0x006d4560
void TGEventModule::Initialize( void ) {
	TGObject::RegisterCreator( CT_TGEVENT, CreateTGEvent );
	TGObject::RegisterCreator( CT_TGEVENTHANDLEROBJECT, CreateTGEventHandlerObject );
	TGObject::RegisterCreator( CT_TGTIMER, CreateTGTimer );
	TGObject::RegisterCreator( CT_TG_BOOL_EVENT, CreateTGBoolEvent );
	TGObject::RegisterCreator( CT_TG_CHAR_EVENT, CreateTGCharEvent );
	TGObject::RegisterCreator( CT_TG_SHORT_EVENT, CreateTGShortEvent );
	TGObject::RegisterCreator( CT_TG_INT_EVENT, CreateTGIntEvent );
	TGObject::RegisterCreator( CT_TG_FLOAT_EVENT, CreateTGFloatEvent );
	TGObject::RegisterCreator( CT_TG_STRING_EVENT, CreateTGStringEvent );
	TGObject::RegisterCreator( CT_TG_VOID_PTR_EVENT, CreateTGVoidPtrEvent );
	TGObject::RegisterCreator( CT_TG_PYTHON_INSTANCE_WRAPPER, CreateTGPythonInstanceWrapper );
	TGObject::RegisterCreator( CT_TG_OBJ_PTR_EVENT, CreateTGObjPtrEvent );

	TGEventHandlerObject::classTables.Add( TGEventHandlerObject::GetClassTable() );
	TGPythonInstanceWrapper::GetClassTable()->SetParent( TGEventHandlerObject::GetClassTable() );
	TGEventHandlerObject::classTables.Add( TGPythonInstanceWrapper::GetClassTable() );

	TGEventHandlerObject::RegisterHandlerNames();
	RegisterStateFunctions();

	PyEmbed::AddClassMethod( TGStringEvent_GetCString, "TGStringEvent", "GetCString" );
	PyEmbed::AddClassMethod( TGPythonInstanceWrapper_SetPyWrapper, "TGPythonInstanceWrapper", "SetPyWrapper" );
}

/*
================
TGEventModule::CreateTGEventHandlerObject
================
*/
// FUNCTION: STBC 0x006d47e0
TGObject *TGEventModule::CreateTGEventHandlerObject( long id ) {
	return new TGEventHandlerObject( id );
}

/*
================
TGEventModule::CreateTGEvent
================
*/
// FUNCTION: STBC 0x006d4810
TGObject *TGEventModule::CreateTGEvent( long id ) {
	return new TGEvent( id );
}

/*
================
TGEventModule::CreateTGBoolEvent
================
*/
// FUNCTION: STBC 0x006d4840
TGObject *TGEventModule::CreateTGBoolEvent( long id ) {
	return new TGBoolEvent( id );
}

/*
================
TGEventModule::CreateTGCharEvent
================
*/
// FUNCTION: STBC 0x006d4870
TGObject *TGEventModule::CreateTGCharEvent( long id ) {
	return new TGCharEvent( id );
}

/*
================
TGEventModule::CreateTGShortEvent
================
*/
// FUNCTION: STBC 0x006d48a0
TGObject *TGEventModule::CreateTGShortEvent( long id ) {
	return new TGShortEvent( id );
}

/*
================
TGEventModule::CreateTGIntEvent
================
*/
// FUNCTION: STBC 0x006d48d0
TGObject *TGEventModule::CreateTGIntEvent( long id ) {
	return new TGIntEvent( id );
}

/*
================
TGEventModule::CreateTGFloatEvent
================
*/
// FUNCTION: STBC 0x006d4900
TGObject *TGEventModule::CreateTGFloatEvent( long id ) {
	return new TGFloatEvent( id );
}

/*
================
TGEventModule::CreateTGStringEvent
================
*/
// FUNCTION: STBC 0x006d4930
TGObject *TGEventModule::CreateTGStringEvent( long id ) {
	return new TGStringEvent( id );
}

/*
================
TGEventModule::CreateTGVoidPtrEvent
================
*/
// FUNCTION: STBC 0x006d4960
TGObject *TGEventModule::CreateTGVoidPtrEvent( long id ) {
	return new TGVoidPtrEvent( id );
}

/*
================
TGEventModule::CreateTGObjPtrEvent
================
*/
// FUNCTION: STBC 0x006d4990
TGObject *TGEventModule::CreateTGObjPtrEvent( long id ) {
	return new TGObjPtrEvent( id );
}

/*
================
TGEventModule::CreateTGTimer
================
*/
// FUNCTION: STBC 0x006d49c0
TGObject *TGEventModule::CreateTGTimer( long id ) {
	return new TGTimer( id );
}

/*
================
TGEventModule::CreateTGPythonInstanceWrapper
================
*/
// FUNCTION: STBC 0x006d49f0
TGObject *TGEventModule::CreateTGPythonInstanceWrapper( long id ) {
	return new TGPythonInstanceWrapper( id );
}

/*
================
TGEventModule::Load

The handlers of the event handler class, and both timer managers start over.
================
*/
// FUNCTION: STBC 0x006d4b20
void TGEventModule::Load( void ) {
	TGEventHandlerObject::RegisterHandlers();
	g_kTimerManager.ResetTime();
	g_kRealtimeTimerManager.ResetTime();
}

/*
================
TGEventModule::PreUnload

Before Unload: the queued events, until none is left.
================
*/
// FUNCTION: STBC 0x006d4b40
void TGEventModule::PreUnload( void ) {
	while ( g_kEventManager.GetNumQueuedEvents() != 0 ) {
		g_kEventManager.ProcessEvents();
	}
}

/*
================
TGEventModule::Unload

Drops every timer, queued event and handler of the classes and broadcasts.
================
*/
// FUNCTION: STBC 0x006d4b60
void TGEventModule::Unload( void ) {
	g_kTimerManager.DeleteAllTimers();
	g_kRealtimeTimerManager.DeleteAllTimers();
	g_kEventManager.ClearLoggedEvents();
	g_kEventManager.ClearEvents();
	g_kEventManager.RemoveAllClassHandlers();
	g_kEventManager.RemoveAllBroadcastHandlers();
}

/*
================
TGEventModule::Terminate

The end: slot 4's work, then the handler registry and the event and timer
tables go.
================
*/
// FUNCTION: STBC 0x006d4ba0
void TGEventModule::Terminate( void ) {
	g_kTimerManager.DeleteAllTimers();
	g_kRealtimeTimerManager.DeleteAllTimers();
	g_kEventManager.ClearLoggedEvents();
	g_kEventManager.ClearEvents();
	g_kEventManager.RemoveAllClassHandlers();
	g_kEventManager.RemoveAllBroadcastHandlers();
	handlerRegistry.Clear();
	TGEvent::ReleaseEventTable();
	TGTimer::ReleaseTimerTable();
}

/*
================
TGEventModule::RegisterStateFunctions
================
*/
// FUNCTION: STBC 0x006d4bf0
void TGEventModule::RegisterStateFunctions( void ) {
	PyEmbed::AddGetStateFunction( TGPythonInstanceWrapper::GetState, "TGPythonInstanceWrapper" );
	PyEmbed::AddSetStateFunction( TGPythonInstanceWrapper::SetState, "TGPythonInstanceWrapper" );
}
