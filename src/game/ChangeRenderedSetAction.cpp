/*
===============================================================================

	ChangeRenderedSetAction.cpp

	The unit lays out its code, then its <iostream> quads and NetImmerse
	registrations (0x401450-0x40276F, with the template copies it emits
	among them), then TGAction's inline virtuals (0x402770): the first
	object of the link emits those copies, and LoadEpisodeAction's run
	follows LoadEpisodeAction's code (0x402920), as LoadMissionAction's
	follows its own ahead of Episode's quad (0x403FE0).

===============================================================================
*/

#include <string.h>

#include "ChangeRenderedSetAction.h"
#include "PyEmbed.h"
#include "SetManager.h"
#include "TGProfilingInfo.h"
#include "TGStream.h"
#include "TGPlayerList.h"
#include <iostream>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// <iostream>'s statics: the ios_base::Init and _Winit quads and the locale id pair.
// FUNCTION: STBC 0x00401450 _$E157
// FUNCTION: STBC 0x00401460 _$E154
// FUNCTION: STBC 0x00401470 _$E156
// FUNCTION: STBC 0x00401480 _$E155
// FUNCTION: STBC 0x00401490 _$E163
// FUNCTION: STBC 0x004014a0 _$E160
// FUNCTION: STBC 0x004014b0 _$E162
// FUNCTION: STBC 0x004014c0 _$E161
// FUNCTION: STBC 0x00402300 _$E468
// FUNCTION: STBC 0x00402320 _$E467

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004014d0 _$E82
// FUNCTION: STBC 0x004014e0 _$E81
// FUNCTION: STBC 0x004014f0 _$E167
// FUNCTION: STBC 0x00401500 _$E166
// FUNCTION: STBC 0x00401510 _$E86
// FUNCTION: STBC 0x00401520 _$E85
// FUNCTION: STBC 0x00401530 _$E90
// FUNCTION: STBC 0x00401540 _$E89
// FUNCTION: STBC 0x00401550 _$E94
// FUNCTION: STBC 0x00401560 _$E93
// FUNCTION: STBC 0x00401570 _$E98
// FUNCTION: STBC 0x00401580 _$E97
// FUNCTION: STBC 0x00401590 _$E113
// FUNCTION: STBC 0x004015a0 _$E112
// FUNCTION: STBC 0x004015b0 _$E174
// FUNCTION: STBC 0x004015c0 _$E173
// FUNCTION: STBC 0x004015d0 _$E187
// FUNCTION: STBC 0x004015e0 _$E186
// FUNCTION: STBC 0x004015f0 _$E118
// FUNCTION: STBC 0x00401600 _$E117
// FUNCTION: STBC 0x00401610 _$E260
// FUNCTION: STBC 0x00401620 _$E259
// FUNCTION: STBC 0x00401760 _$E122
// FUNCTION: STBC 0x00401770 _$E121
// FUNCTION: STBC 0x00401d50 _$E264
// FUNCTION: STBC 0x00401d60 _$E263
// FUNCTION: STBC 0x00401df0 _$E271
// FUNCTION: STBC 0x00401e00 _$E270
// FUNCTION: STBC 0x00401e10 _$E290
// FUNCTION: STBC 0x00401e20 _$E289
// FUNCTION: STBC 0x00401f50 _$E294
// FUNCTION: STBC 0x00401f60 _$E293
// FUNCTION: STBC 0x00401f70 _$E192
// FUNCTION: STBC 0x00401f80 _$E191
// FUNCTION: STBC 0x00401f90 _$E279
// FUNCTION: STBC 0x00401fa0 _$E278
// FUNCTION: STBC 0x00402040 _$E283
// FUNCTION: STBC 0x00402050 _$E282
// FUNCTION: STBC 0x00402060 _$E306
// FUNCTION: STBC 0x00402070 _$E305
// FUNCTION: STBC 0x00402080 _$E313
// FUNCTION: STBC 0x00402090 _$E312
// FUNCTION: STBC 0x004020a0 _$E353
// FUNCTION: STBC 0x004020b0 _$E352
// FUNCTION: STBC 0x004020c0 _$E359
// FUNCTION: STBC 0x004020d0 _$E358
// FUNCTION: STBC 0x004020e0 _$E298
// FUNCTION: STBC 0x004020f0 _$E297
// FUNCTION: STBC 0x00402100 _$E302
// FUNCTION: STBC 0x00402110 _$E301
// FUNCTION: STBC 0x00402120 _$E317
// FUNCTION: STBC 0x00402130 _$E316
// FUNCTION: STBC 0x00402140 _$E321
// FUNCTION: STBC 0x00402150 _$E320
// FUNCTION: STBC 0x00402160 _$E325
// FUNCTION: STBC 0x00402170 _$E324
// FUNCTION: STBC 0x00402180 _$E329
// FUNCTION: STBC 0x00402190 _$E328
// FUNCTION: STBC 0x004021a0 _$E333
// FUNCTION: STBC 0x004021b0 _$E332
// FUNCTION: STBC 0x004021c0 _$E337
// FUNCTION: STBC 0x004021d0 _$E336
// FUNCTION: STBC 0x004021e0 _$E341
// FUNCTION: STBC 0x004021f0 _$E340
// FUNCTION: STBC 0x00402200 _$E345
// FUNCTION: STBC 0x00402210 _$E344
// FUNCTION: STBC 0x00402220 _$E197
// FUNCTION: STBC 0x00402230 _$E196
// FUNCTION: STBC 0x00402240 _$E349
// FUNCTION: STBC 0x00402250 _$E348
// FUNCTION: STBC 0x00402260 _$E202
// FUNCTION: STBC 0x00402270 _$E201
// FUNCTION: STBC 0x00402280 _$E363
// FUNCTION: STBC 0x00402290 _$E362
// FUNCTION: STBC 0x004022a0 _$E367
// FUNCTION: STBC 0x004022b0 _$E366
// FUNCTION: STBC 0x004022c0 _$E371
// FUNCTION: STBC 0x004022d0 _$E370
// FUNCTION: STBC 0x004022e0 _$E375
// FUNCTION: STBC 0x004022f0 _$E374
// FUNCTION: STBC 0x00402340 _$E138
// FUNCTION: STBC 0x00402350 _$E137
// FUNCTION: STBC 0x00402360 _$E379
// FUNCTION: STBC 0x00402370 _$E378
// FUNCTION: STBC 0x00402380 _$E383
// FUNCTION: STBC 0x00402390 _$E382
// FUNCTION: STBC 0x004023a0 _$E387
// FUNCTION: STBC 0x004023b0 _$E386
// FUNCTION: STBC 0x004023c0 _$E208
// FUNCTION: STBC 0x004023d0 _$E207
// FUNCTION: STBC 0x004023e0 _$E213
// FUNCTION: STBC 0x004023f0 _$E212
// FUNCTION: STBC 0x00402400 _$E223
// FUNCTION: STBC 0x00402410 _$E222
// FUNCTION: STBC 0x00402420 _$E391
// FUNCTION: STBC 0x00402430 _$E390
// FUNCTION: STBC 0x00402440 _$E228
// FUNCTION: STBC 0x00402450 _$E227
// FUNCTION: STBC 0x00402460 _$E395
// FUNCTION: STBC 0x00402470 _$E394
// FUNCTION: STBC 0x00402480 _$E399
// FUNCTION: STBC 0x00402490 _$E398
// FUNCTION: STBC 0x004024a0 _$E233
// FUNCTION: STBC 0x004024b0 _$E232
// FUNCTION: STBC 0x004024c0 _$E403
// FUNCTION: STBC 0x004024d0 _$E402
// FUNCTION: STBC 0x004024e0 _$E218
// FUNCTION: STBC 0x004024f0 _$E217
// FUNCTION: STBC 0x00402500 _$E407
// FUNCTION: STBC 0x00402510 _$E406
// FUNCTION: STBC 0x00402520 _$E411
// FUNCTION: STBC 0x00402530 _$E410
// FUNCTION: STBC 0x00402540 _$E238
// FUNCTION: STBC 0x00402550 _$E237
// FUNCTION: STBC 0x00402560 _$E243
// FUNCTION: STBC 0x00402570 _$E242
// FUNCTION: STBC 0x00402580 _$E415
// FUNCTION: STBC 0x00402590 _$E414
// FUNCTION: STBC 0x004025a0 _$E419
// FUNCTION: STBC 0x004025b0 _$E418
// FUNCTION: STBC 0x004025c0 _$E423
// FUNCTION: STBC 0x004025d0 _$E422
// FUNCTION: STBC 0x004025e0 _$E427
// FUNCTION: STBC 0x004025f0 _$E426
// FUNCTION: STBC 0x00402600 _$E431
// FUNCTION: STBC 0x00402610 _$E430
// FUNCTION: STBC 0x00402620 _$E435
// FUNCTION: STBC 0x00402630 _$E434
// FUNCTION: STBC 0x00402640 _$E439
// FUNCTION: STBC 0x00402650 _$E438
// FUNCTION: STBC 0x00402660 _$E443
// FUNCTION: STBC 0x00402670 _$E442
// FUNCTION: STBC 0x00402680 _$E248
// FUNCTION: STBC 0x00402690 _$E247
// FUNCTION: STBC 0x004026a0 _$E447
// FUNCTION: STBC 0x004026b0 _$E446
// FUNCTION: STBC 0x004026c0 _$E129
// FUNCTION: STBC 0x004026d0 _$E128
// FUNCTION: STBC 0x004026e0 _$E253
// FUNCTION: STBC 0x004026f0 _$E252
// FUNCTION: STBC 0x00402710 _$E451
// FUNCTION: STBC 0x00402720 _$E450
// FUNCTION: STBC 0x00402730 _$E456
// FUNCTION: STBC 0x00402740 _$E455
// FUNCTION: STBC 0x00402750 _$E460
// FUNCTION: STBC 0x00402760 _$E459

/*
================
ChangeRenderedSetAction::ChangeRenderedSetAction

Renders the set given: keeps its name.
================
*/
// FUNCTION: STBC 0x00401000 ??0ChangeRenderedSetAction@@QAE@PAVSetClass@@@Z
ChangeRenderedSetAction::ChangeRenderedSetAction( SetClass *set ) {
	setName = NULL;
	SetName( set->GetName() );
	moduleName = NULL;
}

/*
================
ChangeRenderedSetAction::GetObjType
================
*/
// FUNCTION: STBC 0x00401070
int ChangeRenderedSetAction::GetObjType( void ) {
	return CT_CHANGE_RENDERED_SET_ACTION;
}

/*
================
ChangeRenderedSetAction::IsTypeOf
================
*/
// FUNCTION: STBC 0x00401080
bool ChangeRenderedSetAction::IsTypeOf( int type ) {
	if ( type == CT_CHANGE_RENDERED_SET_ACTION ) {
		return true;
	}
	return TGAction::IsTypeOf( type );
}

/*
================
ChangeRenderedSetAction::GetClassName
================
*/
// FUNCTION: STBC 0x004010b0
char *ChangeRenderedSetAction::GetClassName( void ) {
	return "ChangeRenderedSetAction";
}

/*
================
ChangeRenderedSetAction::GetSwigTypeName
================
*/
// FUNCTION: STBC 0x004010c0
char *ChangeRenderedSetAction::GetSwigTypeName( void ) {
	return "_p_ChangeRenderedSetAction";
}

/*
================
ChangeRenderedSetAction::GetPythonClassName
================
*/
// FUNCTION: STBC 0x004010d0
char *ChangeRenderedSetAction::GetPythonClassName( void ) {
	return "ChangeRenderedSetActionPtr";
}

/*
================
ChangeRenderedSetAction::ChangeRenderedSetAction

Renders the set the module's GetSet returns: keeps the module's name.
================
*/
// FUNCTION: STBC 0x00401110 ??0ChangeRenderedSetAction@@QAE@PAD@Z
ChangeRenderedSetAction::ChangeRenderedSetAction( char *module ) : setName( NULL ) {
	moduleName = new char[strlen( module ) + 1];
	strcpy( moduleName, module );
}

/*
================
ChangeRenderedSetAction::ChangeRenderedSetAction

The action the loader makes before reading it from the stream.
================
*/
// FUNCTION: STBC 0x004011a0 ??0ChangeRenderedSetAction@@QAE@J@Z
ChangeRenderedSetAction::ChangeRenderedSetAction( long id ) : TGAction( id ) {
	setName = NULL;
	moduleName = NULL;
}

/*
================
ChangeRenderedSetAction::~ChangeRenderedSetAction
================
*/
// FUNCTION: STBC 0x004011d0
ChangeRenderedSetAction::~ChangeRenderedSetAction( void ) {
	delete moduleName;
	delete setName;
}

/*
================
ChangeRenderedSetAction::SetName

Keeps a copy of the name of the set to render.
================
*/
// FUNCTION: STBC 0x00401200
void ChangeRenderedSetAction::SetName( char *name ) {
	delete setName;
	if ( name != NULL ) {
		setName = new char[strlen( name ) + 1];
		strcpy( setName, name );
	} else {
		setName = NULL;
	}
}

/*
================
ChangeRenderedSetAction::Play

Renders the set of the name, else the set the module's GetSet returns,
and completes.
================
*/
// FUNCTION: STBC 0x00401270
void ChangeRenderedSetAction::Play( void ) {
	TGProfilingInfo profile( "ChangeRenderedSetAction::Play()" );

	SetClass *set = NULL;
	if ( setName != NULL ) {
		set = g_kSetManager.GetSet( setName );
	}
	if ( set == NULL && moduleName != NULL ) {
		PyObject *result;
		PyEmbed::CallFunction( moduleName, "GetSet", "O", &result, "" );
		set = (SetClass *)PyEmbed::GetObjectPointer( result );
		Py_DECREF( result );
	}
	if ( set != NULL ) {
		g_kSetManager.MakeRenderedSet( set );
	}

	TGAction::Play();
	Completed();
}

/*
================
ChangeRenderedSetAction::Serialize
================
*/
// FUNCTION: STBC 0x004013b0
bool ChangeRenderedSetAction::Serialize( TGStream *stream ) {
	if ( !TGAction::Serialize( stream ) ) {
		return false;
	}
	stream->WriteAllocatedString( setName );
	stream->WriteAllocatedString( moduleName );
	return true;
}

/*
================
ChangeRenderedSetAction::UnSerialize
================
*/
// FUNCTION: STBC 0x004013f0
bool ChangeRenderedSetAction::UnSerialize( TGStream *stream ) {
	if ( !TGAction::UnSerialize( stream ) ) {
		return false;
	}
	setName = stream->ReadAllocatedString( -1 );
	moduleName = stream->ReadAllocatedString( -1 );
	return true;
}

/*
	TGSortedList<TGNetPlayer, int>'s explicit instantiation. Retail keeps every
	member of it out of line, unreferenced ones included, among this object's
	static initialisers (0x401630-0x401DB2), which only an explicit
	instantiation emits; that retail kept this unit's copies (the link's first
	object) is the evidence for placing it here. Which file of the original held
	it is not known (user's ruling, 2026-11-22: written here with this comment).
*/
template class TGSortedList<TGNetPlayer, int>;
