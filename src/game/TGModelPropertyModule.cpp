/*
===============================================================================

	TGModelPropertyModule.cpp

	The model property module. The unit's name is invented, after its
	invented class: retail's unit runs from the module's static quad at
	0x6E8910 through the module, its <iostream> quads (0x6E8B40) and
	NetImmerse registrations (0x6E8BC0-0x6E94AF) to the creators. Its .bss
	holds the module (0x999CC0), the registrations' stores and the filter's
	guard (0x999DC4).

===============================================================================
*/

#include <iostream>

#include "TGModelPropertyModule.h"
#include "TGModelPropertyManager.h"
#include "TGModelProperty.h"
#include "TGModelPropertySet.h"
#include "TGObject.h"
#include "NiMain.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006e8bc0 _$E85
// FUNCTION: STBC 0x006e8bd0 _$E84
// FUNCTION: STBC 0x006e8be0 _$E89
// FUNCTION: STBC 0x006e8bf0 _$E88
// FUNCTION: STBC 0x006e8c00 _$E138
// FUNCTION: STBC 0x006e8c10 _$E137
// FUNCTION: STBC 0x006e8c20 _$E152
// FUNCTION: STBC 0x006e8c30 _$E151
// FUNCTION: STBC 0x006e8c40 _$E109
// FUNCTION: STBC 0x006e8c50 _$E108
// FUNCTION: STBC 0x006e8c60 _$E113
// FUNCTION: STBC 0x006e8c70 _$E112
// FUNCTION: STBC 0x006e8cb0 _$E117
// FUNCTION: STBC 0x006e8cc0 _$E116
// FUNCTION: STBC 0x006e8cd0 _$E121
// FUNCTION: STBC 0x006e8ce0 _$E120
// FUNCTION: STBC 0x006e8cf0 _$E127
// FUNCTION: STBC 0x006e8d00 _$E126
// FUNCTION: STBC 0x006e8d10 _$E157
// FUNCTION: STBC 0x006e8d20 _$E156
// FUNCTION: STBC 0x006e8d30 _$E166
// FUNCTION: STBC 0x006e8d40 _$E165
// FUNCTION: STBC 0x006e8d50 _$E170
// FUNCTION: STBC 0x006e8d60 _$E169
// FUNCTION: STBC 0x006e8d70 _$E177
// FUNCTION: STBC 0x006e8d80 _$E176
// FUNCTION: STBC 0x006e8d90 _$E184
// FUNCTION: STBC 0x006e8da0 _$E183
// FUNCTION: STBC 0x006e8db0 _$E194
// FUNCTION: STBC 0x006e8dc0 _$E193
// FUNCTION: STBC 0x006e8dd0 _$E198
// FUNCTION: STBC 0x006e8de0 _$E197
// FUNCTION: STBC 0x006e8df0 _$E203
// FUNCTION: STBC 0x006e8e00 _$E202
// FUNCTION: STBC 0x006e8e10 _$E208
// FUNCTION: STBC 0x006e8e20 _$E207
// FUNCTION: STBC 0x006e8e30 _$E217
// FUNCTION: STBC 0x006e8e40 _$E216
// FUNCTION: STBC 0x006e8e50 _$E221
// FUNCTION: STBC 0x006e8e60 _$E220
// FUNCTION: STBC 0x006e8e70 _$E228
// FUNCTION: STBC 0x006e8e80 _$E227
// FUNCTION: STBC 0x006e8e90 _$E232
// FUNCTION: STBC 0x006e8ea0 _$E231
// FUNCTION: STBC 0x006e8eb0 _$E238
// FUNCTION: STBC 0x006e8ec0 _$E237
// FUNCTION: STBC 0x006e8ed0 _$E242
// FUNCTION: STBC 0x006e8ee0 _$E241
// FUNCTION: STBC 0x006e8ef0 _$E246
// FUNCTION: STBC 0x006e8f00 _$E245
// FUNCTION: STBC 0x006e8f10 _$E250
// FUNCTION: STBC 0x006e8f20 _$E249
// FUNCTION: STBC 0x006e8f30 _$E254
// FUNCTION: STBC 0x006e8f40 _$E253
// FUNCTION: STBC 0x006e8f50 _$E258
// FUNCTION: STBC 0x006e8f60 _$E257
// FUNCTION: STBC 0x006e8f70 _$E262
// FUNCTION: STBC 0x006e8f80 _$E261
// FUNCTION: STBC 0x006e8f90 _$E266
// FUNCTION: STBC 0x006e8fa0 _$E265
// FUNCTION: STBC 0x006e8fb0 _$E270
// FUNCTION: STBC 0x006e8fc0 _$E269
// FUNCTION: STBC 0x006e8fd0 _$E274
// FUNCTION: STBC 0x006e8fe0 _$E273
// FUNCTION: STBC 0x006e8ff0 _$E279
// FUNCTION: STBC 0x006e9000 _$E278
// FUNCTION: STBC 0x006e9010 _$E284
// FUNCTION: STBC 0x006e9020 _$E283
// FUNCTION: STBC 0x006e9030 _$E288
// FUNCTION: STBC 0x006e9040 _$E287
// FUNCTION: STBC 0x006e9050 _$E293
// FUNCTION: STBC 0x006e9060 _$E292
// FUNCTION: STBC 0x006e9070 _$E297
// FUNCTION: STBC 0x006e9080 _$E296
// FUNCTION: STBC 0x006e9090 _$E301
// FUNCTION: STBC 0x006e90a0 _$E300
// FUNCTION: STBC 0x006e90b0 _$E305
// FUNCTION: STBC 0x006e90c0 _$E304
// FUNCTION: STBC 0x006e90d0 _$E309
// FUNCTION: STBC 0x006e90e0 _$E308
// FUNCTION: STBC 0x006e90f0 _$E314
// FUNCTION: STBC 0x006e9100 _$E313
// FUNCTION: STBC 0x006e9110 _$E318
// FUNCTION: STBC 0x006e9120 _$E317
// FUNCTION: STBC 0x006e9130 _$E322
// FUNCTION: STBC 0x006e9140 _$E321
// FUNCTION: STBC 0x006e9150 _$E326
// FUNCTION: STBC 0x006e9160 _$E325
// FUNCTION: STBC 0x006e9170 _$E332
// FUNCTION: STBC 0x006e9180 _$E331
// FUNCTION: STBC 0x006e9190 _$E337
// FUNCTION: STBC 0x006e91a0 _$E336
// FUNCTION: STBC 0x006e91b0 _$E342
// FUNCTION: STBC 0x006e91c0 _$E341
// FUNCTION: STBC 0x006e91d0 _$E346
// FUNCTION: STBC 0x006e91e0 _$E345
// FUNCTION: STBC 0x006e91f0 _$E351
// FUNCTION: STBC 0x006e9200 _$E350
// FUNCTION: STBC 0x006e9210 _$E355
// FUNCTION: STBC 0x006e9220 _$E354
// FUNCTION: STBC 0x006e9230 _$E359
// FUNCTION: STBC 0x006e9240 _$E358
// FUNCTION: STBC 0x006e9250 _$E364
// FUNCTION: STBC 0x006e9260 _$E363
// FUNCTION: STBC 0x006e9270 _$E368
// FUNCTION: STBC 0x006e9280 _$E367
// FUNCTION: STBC 0x006e9290 _$E373
// FUNCTION: STBC 0x006e92a0 _$E372
// FUNCTION: STBC 0x006e92b0 _$E377
// FUNCTION: STBC 0x006e92c0 _$E376
// FUNCTION: STBC 0x006e92d0 _$E381
// FUNCTION: STBC 0x006e92e0 _$E380
// FUNCTION: STBC 0x006e92f0 _$E386
// FUNCTION: STBC 0x006e9300 _$E385
// FUNCTION: STBC 0x006e9310 _$E391
// FUNCTION: STBC 0x006e9320 _$E390
// FUNCTION: STBC 0x006e9330 _$E395
// FUNCTION: STBC 0x006e9340 _$E394
// FUNCTION: STBC 0x006e9350 _$E399
// FUNCTION: STBC 0x006e9360 _$E398
// FUNCTION: STBC 0x006e9370 _$E404
// FUNCTION: STBC 0x006e9380 _$E403
// FUNCTION: STBC 0x006e9390 _$E408
// FUNCTION: STBC 0x006e93a0 _$E407
// FUNCTION: STBC 0x006e93b0 _$E412
// FUNCTION: STBC 0x006e93c0 _$E411
// FUNCTION: STBC 0x006e93d0 _$E416
// FUNCTION: STBC 0x006e93e0 _$E415
// FUNCTION: STBC 0x006e93f0 _$E420
// FUNCTION: STBC 0x006e9400 _$E419
// FUNCTION: STBC 0x006e9410 _$E429
// FUNCTION: STBC 0x006e9420 _$E428
// FUNCTION: STBC 0x006e9430 _$E434
// FUNCTION: STBC 0x006e9440 _$E433
// FUNCTION: STBC 0x006e9450 _$E438
// FUNCTION: STBC 0x006e9460 _$E437
// FUNCTION: STBC 0x006e9470 _$E443
// FUNCTION: STBC 0x006e9480 _$E442
// FUNCTION: STBC 0x006e9490 _$E448
// FUNCTION: STBC 0x006e94a0 _$E447

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006e8c80 _$E463
// FUNCTION: STBC 0x006e8ca0 _$E462

// The standard streams' initialisers and exit-time destructors (<iostream>):
// retail lays them out after the module's code.
// FUNCTION: STBC 0x006e8b40 _$E36
// FUNCTION: STBC 0x006e8b50 _$E33
// FUNCTION: STBC 0x006e8b60 _$E35
// FUNCTION: STBC 0x006e8b70 _$E34
// FUNCTION: STBC 0x006e8b80 _$E42
// FUNCTION: STBC 0x006e8b90 _$E39
// FUNCTION: STBC 0x006e8ba0 _$E41
// FUNCTION: STBC 0x006e8bb0 _$E40

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x006e8910 _$E453
// FUNCTION: STBC 0x006e8920 _$E450
// FUNCTION: STBC 0x006e8930 _$E452
// FUNCTION: STBC 0x006e8940 _$E451
// DATA: STBC 0x00999cc0
TGModelPropertyModule g_kTGModelPropertyModule;		// g_k and the class's name, which fits retail's .bss order

/*
================
TGModelPropertyModule::TGModelPropertyModule
================
*/
// FUNCTION: STBC 0x006e8960
TGModelPropertyModule::TGModelPropertyModule( void ) : TGModule( 0x20000000 ) {
}

/*
================
TGModelPropertyModule::Initialize

The startup: the creators of the property classes, and the generic filter
the first time.
================
*/
// FUNCTION: STBC 0x006e8980
void TGModelPropertyModule::Initialize( void ) {
	TGObject::RegisterCreator( TGMODELPROPERTY_TYPE, CreateTGModelProperty );
	TGObject::RegisterCreator( TGMODELPROPERTYSET_TYPE, CreateTGModelPropertySet );

	static bool filterRegistered = false;		// invented name
	if ( !filterRegistered ) {
		filterRegistered = true;
		g_kModelPropertyManager.RegisterFilter( GenericPropertyFilter, "Generic Property" );
	}
}

/*
================
TGModelPropertyModule::Unload

The end: the local and global templates go.
================
*/
// FUNCTION: STBC 0x006e8b10
void TGModelPropertyModule::Unload( void ) {
	g_kModelPropertyManager.ClearLocalTemplates();
	g_kModelPropertyManager.ClearGlobalTemplates();
}

/*
================
TGModelPropertyModule::Terminate

The shutdown: the registered filters go.
================
*/
// FUNCTION: STBC 0x006e8b30
void TGModelPropertyModule::Terminate( void ) {
	g_kModelPropertyManager.ClearRegisteredFilters();
}

/*
================
TGModelPropertyModule::CreateTGModelProperty
================
*/
// FUNCTION: STBC 0x006e94b0
TGObject *TGModelPropertyModule::CreateTGModelProperty( long id ) {
	return new TGModelProperty( id );
}

/*
================
TGModelPropertyModule::GenericPropertyFilter
================
*/
// FUNCTION: STBC 0x006e94e0
bool TGModelPropertyModule::GenericPropertyFilter( TGModelProperty *property ) {
	if ( property != NULL && property->IsTypeOf( TGMODELPROPERTY_TYPE ) ) {
		return true;
	}
	return false;
}

/*
================
TGModelPropertyModule::CreateTGModelPropertySet
================
*/
// FUNCTION: STBC 0x006e9500
TGObject *TGModelPropertyModule::CreateTGModelPropertySet( long id ) {
	return new TGModelPropertySet( id );
}
