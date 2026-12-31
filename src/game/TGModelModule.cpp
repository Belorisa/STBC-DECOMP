/*
===============================================================================

	TGModelModule.cpp

	The model module: the model manager's purge and the managers' cleanup.
	The unit's name is invented, after its invented class: retail's unit
	runs from the module's static quad at 0x6C2F40 through the module and
	the locale-id pair to its <iostream> quads (0x6C3020) and NetImmerse
	registrations (0x6C30A0-0x6C31FF), whose stores (0x997638-0x99767C)
	surround the module (0x997648) and the unit's <iostream> bytes; the
	model manager's unit follows at 0x6C3200.

===============================================================================
*/

#include <iostream>

#include "TGModelModule.h"
#include "TGModelManager.h"
#include "TGAnimationManagerClass.h"
#include "renderer/NiRender.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x006c30a0 _$E77
// FUNCTION: STBC 0x006c30b0 _$E76
// FUNCTION: STBC 0x006c30c0 _$E81
// FUNCTION: STBC 0x006c30d0 _$E80
// FUNCTION: STBC 0x006c30e0 _$E92
// FUNCTION: STBC 0x006c30f0 _$E91
// FUNCTION: STBC 0x006c3100 _$E106
// FUNCTION: STBC 0x006c3110 _$E105
// FUNCTION: STBC 0x006c3120 _$E126
// FUNCTION: STBC 0x006c3130 _$E125
// FUNCTION: STBC 0x006c3140 _$E130
// FUNCTION: STBC 0x006c3150 _$E129
// FUNCTION: STBC 0x006c3160 _$E134
// FUNCTION: STBC 0x006c3170 _$E133
// FUNCTION: STBC 0x006c3180 _$E138
// FUNCTION: STBC 0x006c3190 _$E137
// FUNCTION: STBC 0x006c31a0 _$E144
// FUNCTION: STBC 0x006c31b0 _$E143
// FUNCTION: STBC 0x006c31c0 _$E149
// FUNCTION: STBC 0x006c31d0 _$E148
// FUNCTION: STBC 0x006c31e0 _$E158
// FUNCTION: STBC 0x006c31f0 _$E157

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x006c2ff0 _$E170
// FUNCTION: STBC 0x006c3010 _$E169

// The standard streams' initialisers and exit-time destructors (<iostream>):
// retail lays them out after the module's code.
// FUNCTION: STBC 0x006c3020 _$E36
// FUNCTION: STBC 0x006c3030 _$E33
// FUNCTION: STBC 0x006c3040 _$E35
// FUNCTION: STBC 0x006c3050 _$E34
// FUNCTION: STBC 0x006c3060 _$E42
// FUNCTION: STBC 0x006c3070 _$E39
// FUNCTION: STBC 0x006c3080 _$E41
// FUNCTION: STBC 0x006c3090 _$E40

// Its construction and exit-time destruction.
// FUNCTION: STBC 0x006c2f40 _$E163
// FUNCTION: STBC 0x006c2f50 _$E160
// FUNCTION: STBC 0x006c2f60 _$E162
// FUNCTION: STBC 0x006c2f70 _$E161
// DATA: STBC 0x00997648
TGModelModule modelModule;		// invented name

/*
================
TGModelModule::TGModelModule
================
*/
// FUNCTION: STBC 0x006c2f90
TGModelModule::TGModelModule( void ) : TGModule( 0x80000000 ) {
}

/*
================
TGModelModule::Initialize
================
*/
// FUNCTION: STBC 0x006c2fb0
void TGModelModule::Initialize( void ) {
}

/*
================
TGModelModule::Unload

The models no one uses any more are freed.
================
*/
// FUNCTION: STBC 0x006c2fc0
void TGModelModule::Unload( void ) {
	g_kModelManager.Purge();
}

/*
================
TGModelModule::Terminate

The animations and every model go.
================
*/
// FUNCTION: STBC 0x006c2fd0
void TGModelModule::Terminate( void ) {
	g_kAnimationManager.ClearAnimations();
	g_kModelManager.FreeAllModels();
}
