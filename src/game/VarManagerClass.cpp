/*
===============================================================================

	VarManagerClass.cpp

===============================================================================
*/

#include "GameHeaders.h"
#pragma hdrstop

#include "VarManagerClass.h"
#include "ScriptVariables.h"
#include "SetFloatVarEvent.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0044b780 _$E36
// FUNCTION: STBC 0x0044b790 _$E33
// FUNCTION: STBC 0x0044b7a0 _$E35
// FUNCTION: STBC 0x0044b7b0 _$E34
// FUNCTION: STBC 0x0044b7c0 _$E42
// FUNCTION: STBC 0x0044b7d0 _$E39
// FUNCTION: STBC 0x0044b7e0 _$E41
// FUNCTION: STBC 0x0044b7f0 _$E40

// The standard streams' initialisers and exit-time destructors (<iostream>).

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0044b800 _$E87
// FUNCTION: STBC 0x0044b810 _$E86
// FUNCTION: STBC 0x0044b820 _$E91
// FUNCTION: STBC 0x0044b830 _$E90
// FUNCTION: STBC 0x0044b840 _$E111
// FUNCTION: STBC 0x0044b850 _$E110
// FUNCTION: STBC 0x0044b860 _$E115
// FUNCTION: STBC 0x0044b870 _$E114
// FUNCTION: STBC 0x0044b880 _$E119
// FUNCTION: STBC 0x0044b890 _$E118
// FUNCTION: STBC 0x0044b8a0 _$E123
// FUNCTION: STBC 0x0044b8b0 _$E122
// FUNCTION: STBC 0x0044b8c0 _$E129
// FUNCTION: STBC 0x0044b8d0 _$E128
// FUNCTION: STBC 0x0044b8e0 _$E140
// FUNCTION: STBC 0x0044b8f0 _$E139
// FUNCTION: STBC 0x0044b900 _$E154
// FUNCTION: STBC 0x0044b910 _$E153
// FUNCTION: STBC 0x0044b920 _$E159
// FUNCTION: STBC 0x0044b930 _$E158
// FUNCTION: STBC 0x0044b940 _$E168
// FUNCTION: STBC 0x0044b950 _$E167
// FUNCTION: STBC 0x0044b960 _$E172
// FUNCTION: STBC 0x0044b970 _$E171
// FUNCTION: STBC 0x0044b9d0 _$E179
// FUNCTION: STBC 0x0044b9e0 _$E178
// FUNCTION: STBC 0x0044b9f0 _$E186
// FUNCTION: STBC 0x0044ba00 _$E185
// FUNCTION: STBC 0x0044ba10 _$E196
// FUNCTION: STBC 0x0044ba20 _$E195
// FUNCTION: STBC 0x0044ba30 _$E200
// FUNCTION: STBC 0x0044ba40 _$E199
// FUNCTION: STBC 0x0044ba50 _$E205
// FUNCTION: STBC 0x0044ba60 _$E204
// FUNCTION: STBC 0x0044ba70 _$E210
// FUNCTION: STBC 0x0044ba80 _$E209
// FUNCTION: STBC 0x0044ba90 _$E219
// FUNCTION: STBC 0x0044baa0 _$E218
// FUNCTION: STBC 0x0044bab0 _$E223
// FUNCTION: STBC 0x0044bac0 _$E222
// FUNCTION: STBC 0x0044bad0 _$E230
// FUNCTION: STBC 0x0044bae0 _$E229
// FUNCTION: STBC 0x0044baf0 _$E234
// FUNCTION: STBC 0x0044bb00 _$E233
// FUNCTION: STBC 0x0044bb10 _$E240
// FUNCTION: STBC 0x0044bb20 _$E239
// FUNCTION: STBC 0x0044bb30 _$E244
// FUNCTION: STBC 0x0044bb40 _$E243
// FUNCTION: STBC 0x0044bb50 _$E248
// FUNCTION: STBC 0x0044bb60 _$E247
// FUNCTION: STBC 0x0044bb70 _$E252
// FUNCTION: STBC 0x0044bb80 _$E251
// FUNCTION: STBC 0x0044bb90 _$E256
// FUNCTION: STBC 0x0044bba0 _$E255
// FUNCTION: STBC 0x0044bbb0 _$E260
// FUNCTION: STBC 0x0044bbc0 _$E259
// FUNCTION: STBC 0x0044bbd0 _$E264
// FUNCTION: STBC 0x0044bbe0 _$E263
// FUNCTION: STBC 0x0044bbf0 _$E268
// FUNCTION: STBC 0x0044bc00 _$E267
// FUNCTION: STBC 0x0044bc10 _$E272
// FUNCTION: STBC 0x0044bc20 _$E271
// FUNCTION: STBC 0x0044bc30 _$E276
// FUNCTION: STBC 0x0044bc40 _$E275
// FUNCTION: STBC 0x0044bc80 _$E281
// FUNCTION: STBC 0x0044bc90 _$E280
// FUNCTION: STBC 0x0044bca0 _$E286
// FUNCTION: STBC 0x0044bcb0 _$E285
// FUNCTION: STBC 0x0044bcc0 _$E290
// FUNCTION: STBC 0x0044bcd0 _$E289
// FUNCTION: STBC 0x0044bce0 _$E295
// FUNCTION: STBC 0x0044bcf0 _$E294
// FUNCTION: STBC 0x0044bd00 _$E299
// FUNCTION: STBC 0x0044bd10 _$E298
// FUNCTION: STBC 0x0044bd20 _$E303
// FUNCTION: STBC 0x0044bd30 _$E302
// FUNCTION: STBC 0x0044bd40 _$E307
// FUNCTION: STBC 0x0044bd50 _$E306
// FUNCTION: STBC 0x0044bd60 _$E311
// FUNCTION: STBC 0x0044bd70 _$E310
// FUNCTION: STBC 0x0044bd80 _$E316
// FUNCTION: STBC 0x0044bd90 _$E315
// FUNCTION: STBC 0x0044bda0 _$E320
// FUNCTION: STBC 0x0044bdb0 _$E319
// FUNCTION: STBC 0x0044bdc0 _$E324
// FUNCTION: STBC 0x0044bdd0 _$E323
// FUNCTION: STBC 0x0044bde0 _$E328
// FUNCTION: STBC 0x0044bdf0 _$E327
// FUNCTION: STBC 0x0044be00 _$E334
// FUNCTION: STBC 0x0044be10 _$E333
// FUNCTION: STBC 0x0044be20 _$E339
// FUNCTION: STBC 0x0044be30 _$E338
// FUNCTION: STBC 0x0044be40 _$E344
// FUNCTION: STBC 0x0044be50 _$E343
// FUNCTION: STBC 0x0044be60 _$E348
// FUNCTION: STBC 0x0044be70 _$E347
// FUNCTION: STBC 0x0044be80 _$E353
// FUNCTION: STBC 0x0044be90 _$E352
// FUNCTION: STBC 0x0044bea0 _$E357
// FUNCTION: STBC 0x0044beb0 _$E356
// FUNCTION: STBC 0x0044bec0 _$E361
// FUNCTION: STBC 0x0044bed0 _$E360
// FUNCTION: STBC 0x0044bee0 _$E366
// FUNCTION: STBC 0x0044bef0 _$E365
// FUNCTION: STBC 0x0044bf00 _$E370
// FUNCTION: STBC 0x0044bf10 _$E369
// FUNCTION: STBC 0x0044bf20 _$E375
// FUNCTION: STBC 0x0044bf30 _$E374
// FUNCTION: STBC 0x0044bf40 _$E379
// FUNCTION: STBC 0x0044bf50 _$E378
// FUNCTION: STBC 0x0044bf60 _$E383
// FUNCTION: STBC 0x0044bf70 _$E382
// FUNCTION: STBC 0x0044bf80 _$E388
// FUNCTION: STBC 0x0044bf90 _$E387
// FUNCTION: STBC 0x0044bfa0 _$E393
// FUNCTION: STBC 0x0044bfb0 _$E392
// FUNCTION: STBC 0x0044bfc0 _$E397
// FUNCTION: STBC 0x0044bfd0 _$E396
// FUNCTION: STBC 0x0044bfe0 _$E401
// FUNCTION: STBC 0x0044bff0 _$E400
// FUNCTION: STBC 0x0044c000 _$E406
// FUNCTION: STBC 0x0044c010 _$E405
// FUNCTION: STBC 0x0044c020 _$E410
// FUNCTION: STBC 0x0044c030 _$E409
// FUNCTION: STBC 0x0044c040 _$E414
// FUNCTION: STBC 0x0044c050 _$E413
// FUNCTION: STBC 0x0044c060 _$E418
// FUNCTION: STBC 0x0044c070 _$E417
// FUNCTION: STBC 0x0044c080 _$E422
// FUNCTION: STBC 0x0044c090 _$E421
// FUNCTION: STBC 0x0044c0a0 _$E431
// FUNCTION: STBC 0x0044c0b0 _$E430
// FUNCTION: STBC 0x0044c0c0 _$E436
// FUNCTION: STBC 0x0044c0d0 _$E435
// FUNCTION: STBC 0x0044c0e0 _$E440
// FUNCTION: STBC 0x0044c0f0 _$E439
// FUNCTION: STBC 0x0044c100 _$E445
// FUNCTION: STBC 0x0044c110 _$E444
// FUNCTION: STBC 0x0044c120 _$E450
// FUNCTION: STBC 0x0044c130 _$E449
// FUNCTION: STBC 0x0044c140 _$E520
// FUNCTION: STBC 0x0044c150 _$E519
// FUNCTION: STBC 0x0044c160 _$E525
// FUNCTION: STBC 0x0044c170 _$E524
// FUNCTION: STBC 0x0044c180 _$E529
// FUNCTION: STBC 0x0044c190 _$E528

// The locale-id pair.
// FUNCTION: STBC 0x0044bc50 _$E564
// FUNCTION: STBC 0x0044bc70 _$E563

// The handler table's initialiser and exit-time destructor.
// FUNCTION: STBC 0x0044b130 _$E548
// FUNCTION: STBC 0x0044b140 _$E544
// FUNCTION: STBC 0x0044b150 _$E547
// FUNCTION: STBC 0x0044b160 _$E545
// DATA: STBC 0x00980120
TGEventHandlerTable VarManagerClass::classHandlers;

// The variable manager's dynamic initialiser and exit-time destructor.
// FUNCTION: STBC 0x0044b180 _$E553
// FUNCTION: STBC 0x0044b190 _$E550
// FUNCTION: STBC 0x0044b1a0 _$E552
// FUNCTION: STBC 0x0044b1b0 _$E551
// DATA: STBC 0x00980228
VarManagerClass	g_kVarManager;

/*
================
VarManagerClass::VarManagerClass
================
*/
// FUNCTION: STBC 0x0044b1c0
VarManagerClass::VarManagerClass( void ) {
}

/*
================
VarManagerClass::~VarManagerClass
================
*/
// FUNCTION: STBC 0x0044b1f0
VarManagerClass::~VarManagerClass( void ) {
}

/*
================
VarManagerClass::RegisterHandlerNames
================
*/
// FUNCTION: STBC 0x0044b2d0
void VarManagerClass::RegisterHandlerNames( void ) {
	g_kEventManager.RegisterHandlerMethod( (TGHandlerMethod)&VarManagerClass::SetFloatVarHandler, "VarManagerClass :: SetFloatVarHandler" );
}

/*
================
VarManagerClass::RegisterHandlers
================
*/
// FUNCTION: STBC 0x0044b2f0
void VarManagerClass::RegisterHandlers( void ) {
	TGEventHandlerObject::AddMethodHandlerForClass( &classHandlers, ET_SET_FLOAT_VAR, "VarManagerClass :: SetFloatVarHandler" );
}

/*
================
VarManagerClass::SetFloatVariable

Sets the float variable, creating its scope when there is none of the name.
================
*/
// FUNCTION: STBC 0x0044b310
void VarManagerClass::SetFloatVariable( char *scopeName, char *name, float value ) {
	FloatVariableScope *scope = floatScopes.GetItem( scopeName );
	if ( scope == NULL ) {
		scope = new FloatVariableScope;
		scope->SetName( scopeName );
		floatScopes.Insert( scope );
	}
	scope->SetVariable( name, value );
}

/*
================
VarManagerClass::GetFloatVariable

The float variable's value; 0 when there is no such scope or variable.
================
*/
// FUNCTION: STBC 0x0044b490
float VarManagerClass::GetFloatVariable( char *scopeName, char *name ) {
	FloatVariableScope *scope = floatScopes.GetItem( scopeName );
	if ( scope != NULL ) {
		return scope->GetVariable( name );
	}
	return 0.0f;
}

/*
================
VarManagerClass::SetStringVariable

Sets the string variable, creating its scope when there is none of the name.
================
*/
// FUNCTION: STBC 0x0044b500
void VarManagerClass::SetStringVariable( char *scopeName, char *name, char *value ) {
	StringVariableScope *scope = stringScopes.GetItem( scopeName );
	if ( scope == NULL ) {
		scope = new StringVariableScope;
		scope->SetName( scopeName );
		stringScopes.Insert( scope );
	}
	scope->SetVariable( name, value );
}

/*
================
VarManagerClass::GetStringVariable

The string variable's value; NULL when there is no such scope or variable.
================
*/
// FUNCTION: STBC 0x0044b680
char *VarManagerClass::GetStringVariable( char *scopeName, char *name ) {
	StringVariableScope *scope = stringScopes.GetItem( scopeName );
	if ( scope != NULL ) {
		return scope->GetVariable( name );
	}
	return NULL;
}

/*
================
VarManagerClass::DeleteAllVariables

Deletes the float scopes with their variables.
================
*/
// FUNCTION: STBC 0x0044b6f0
void VarManagerClass::DeleteAllVariables( void ) {
	floatScopes.DeleteAll();
}

/*
================
VarManagerClass::DeleteAllScopedVariables

Does nothing.
================
*/
// FUNCTION: STBC 0x0044b750
void VarManagerClass::DeleteAllScopedVariables( char *scope ) {
}

/*
================
VarManagerClass::SetFloatVarHandler

A SetFloatVarEvent sets the float variable it names.
================
*/
// FUNCTION: STBC 0x0044b760
void VarManagerClass::SetFloatVarHandler( SetFloatVarEvent *event ) {
	SetFloatVariable( event->GetScope(), event->GetName(), event->GetValue() );
}
