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

#include <iostream>
#include <string.h>

#include "ChangeRenderedSetAction.h"
#include "PyEmbed.h"
#include "NiMain.h"
#include "SetManager.h"
#include "TGProfilingInfo.h"
#include "TGStream.h"
#include "TGPlayerList.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"
// Retail's first object keeps NiPointer<NiTextureProperty>'s vector deleting
// destructor and destructor (0x401FB0, 0x402020) after the node children's and
// the camera's screen polygons' (0x401E30, 0x401EC0). TGIconGroup.h's inline
// constructor, which TGIconManager::UnSerialize expands (0x72AB4E), emits the
// pair in every unit that includes it: only the icon and font groups hold an
// array of texture properties (its vtable 0x897BEC has no other user). The
// order puts it after NiMain.h. Which header brought it in is not known.
#include "TGIconGroup.h"

// <iostream>'s statics: the ios_base::Init and _Winit quads and the locale id pair.
// FUNCTION: STBC 0x00401450 _$E32
// FUNCTION: STBC 0x00401460 _$E29
// FUNCTION: STBC 0x00401470 _$E31
// FUNCTION: STBC 0x00401480 _$E30
// FUNCTION: STBC 0x00401490 _$E38
// FUNCTION: STBC 0x004014a0 _$E35
// FUNCTION: STBC 0x004014b0 _$E37
// FUNCTION: STBC 0x004014c0 _$E36
// FUNCTION: STBC 0x00402300 _$E486
// FUNCTION: STBC 0x00402320 _$E485

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004014d0 _$E95
// FUNCTION: STBC 0x004014e0 _$E94
// FUNCTION: STBC 0x004014f0 _$E99
// FUNCTION: STBC 0x00401500 _$E98
// FUNCTION: STBC 0x00401510 _$E103
// FUNCTION: STBC 0x00401520 _$E102
// FUNCTION: STBC 0x00401530 _$E107
// FUNCTION: STBC 0x00401540 _$E106
// FUNCTION: STBC 0x00401550 _$E111
// FUNCTION: STBC 0x00401560 _$E110
// FUNCTION: STBC 0x00401570 _$E115
// FUNCTION: STBC 0x00401580 _$E114
// FUNCTION: STBC 0x00401590 _$E137
// FUNCTION: STBC 0x004015a0 _$E136
// FUNCTION: STBC 0x004015b0 _$E144
// FUNCTION: STBC 0x004015c0 _$E143
// FUNCTION: STBC 0x004015d0 _$E157
// FUNCTION: STBC 0x004015e0 _$E156
// FUNCTION: STBC 0x004015f0 _$E162
// FUNCTION: STBC 0x00401600 _$E161
// FUNCTION: STBC 0x00401610 _$E169
// FUNCTION: STBC 0x00401620 _$E168
// FUNCTION: STBC 0x00401760 _$E173
// FUNCTION: STBC 0x00401770 _$E172
// FUNCTION: STBC 0x00401d50 _$E177
// FUNCTION: STBC 0x00401d60 _$E176
// FUNCTION: STBC 0x00401df0 _$E184
// FUNCTION: STBC 0x00401e00 _$E183
// FUNCTION: STBC 0x00401e10 _$E194
// FUNCTION: STBC 0x00401e20 _$E193
// FUNCTION: STBC 0x00401f50 _$E198
// FUNCTION: STBC 0x00401f60 _$E197
// FUNCTION: STBC 0x00401f70 _$E203
// FUNCTION: STBC 0x00401f80 _$E202
// FUNCTION: STBC 0x00401f90 _$E215
// FUNCTION: STBC 0x00401fa0 _$E214
// FUNCTION: STBC 0x00402040 _$E219
// FUNCTION: STBC 0x00402050 _$E218
// FUNCTION: STBC 0x00402060 _$E223
// FUNCTION: STBC 0x00402070 _$E222
// FUNCTION: STBC 0x00402080 _$E230
// FUNCTION: STBC 0x00402090 _$E229
// FUNCTION: STBC 0x004020a0 _$E234
// FUNCTION: STBC 0x004020b0 _$E233
// FUNCTION: STBC 0x004020c0 _$E240
// FUNCTION: STBC 0x004020d0 _$E239
// FUNCTION: STBC 0x004020e0 _$E244
// FUNCTION: STBC 0x004020f0 _$E243
// FUNCTION: STBC 0x00402100 _$E248
// FUNCTION: STBC 0x00402110 _$E247
// FUNCTION: STBC 0x00402120 _$E252
// FUNCTION: STBC 0x00402130 _$E251
// FUNCTION: STBC 0x00402140 _$E256
// FUNCTION: STBC 0x00402150 _$E255
// FUNCTION: STBC 0x00402160 _$E260
// FUNCTION: STBC 0x00402170 _$E259
// FUNCTION: STBC 0x00402180 _$E264
// FUNCTION: STBC 0x00402190 _$E263
// FUNCTION: STBC 0x004021a0 _$E268
// FUNCTION: STBC 0x004021b0 _$E267
// FUNCTION: STBC 0x004021c0 _$E272
// FUNCTION: STBC 0x004021d0 _$E271
// FUNCTION: STBC 0x004021e0 _$E276
// FUNCTION: STBC 0x004021f0 _$E275
// FUNCTION: STBC 0x00402200 _$E280
// FUNCTION: STBC 0x00402210 _$E279
// FUNCTION: STBC 0x00402220 _$E285
// FUNCTION: STBC 0x00402230 _$E284
// FUNCTION: STBC 0x00402240 _$E289
// FUNCTION: STBC 0x00402250 _$E288
// FUNCTION: STBC 0x00402260 _$E294
// FUNCTION: STBC 0x00402270 _$E293
// FUNCTION: STBC 0x00402280 _$E298
// FUNCTION: STBC 0x00402290 _$E297
// FUNCTION: STBC 0x004022a0 _$E302
// FUNCTION: STBC 0x004022b0 _$E301
// FUNCTION: STBC 0x004022c0 _$E306
// FUNCTION: STBC 0x004022d0 _$E305
// FUNCTION: STBC 0x004022e0 _$E310
// FUNCTION: STBC 0x004022f0 _$E309
// FUNCTION: STBC 0x00402340 _$E315
// FUNCTION: STBC 0x00402350 _$E314
// FUNCTION: STBC 0x00402360 _$E319
// FUNCTION: STBC 0x00402370 _$E318
// FUNCTION: STBC 0x00402380 _$E323
// FUNCTION: STBC 0x00402390 _$E322
// FUNCTION: STBC 0x004023a0 _$E327
// FUNCTION: STBC 0x004023b0 _$E326
// FUNCTION: STBC 0x004023c0 _$E333
// FUNCTION: STBC 0x004023d0 _$E332
// FUNCTION: STBC 0x004023e0 _$E338
// FUNCTION: STBC 0x004023f0 _$E337
// FUNCTION: STBC 0x00402400 _$E343
// FUNCTION: STBC 0x00402410 _$E342
// FUNCTION: STBC 0x00402420 _$E347
// FUNCTION: STBC 0x00402430 _$E346
// FUNCTION: STBC 0x00402440 _$E352
// FUNCTION: STBC 0x00402450 _$E351
// FUNCTION: STBC 0x00402460 _$E356
// FUNCTION: STBC 0x00402470 _$E355
// FUNCTION: STBC 0x00402480 _$E360
// FUNCTION: STBC 0x00402490 _$E359
// FUNCTION: STBC 0x004024a0 _$E365
// FUNCTION: STBC 0x004024b0 _$E364
// FUNCTION: STBC 0x004024c0 _$E369
// FUNCTION: STBC 0x004024d0 _$E368
// FUNCTION: STBC 0x004024e0 _$E374
// FUNCTION: STBC 0x004024f0 _$E373
// FUNCTION: STBC 0x00402500 _$E378
// FUNCTION: STBC 0x00402510 _$E377
// FUNCTION: STBC 0x00402520 _$E382
// FUNCTION: STBC 0x00402530 _$E381
// FUNCTION: STBC 0x00402540 _$E387
// FUNCTION: STBC 0x00402550 _$E386
// FUNCTION: STBC 0x00402560 _$E392
// FUNCTION: STBC 0x00402570 _$E391
// FUNCTION: STBC 0x00402580 _$E396
// FUNCTION: STBC 0x00402590 _$E395
// FUNCTION: STBC 0x004025a0 _$E400
// FUNCTION: STBC 0x004025b0 _$E399
// FUNCTION: STBC 0x004025c0 _$E404
// FUNCTION: STBC 0x004025d0 _$E403
// FUNCTION: STBC 0x004025e0 _$E408
// FUNCTION: STBC 0x004025f0 _$E407
// FUNCTION: STBC 0x00402600 _$E412
// FUNCTION: STBC 0x00402610 _$E411
// FUNCTION: STBC 0x00402620 _$E416
// FUNCTION: STBC 0x00402630 _$E415
// FUNCTION: STBC 0x00402640 _$E420
// FUNCTION: STBC 0x00402650 _$E419
// FUNCTION: STBC 0x00402660 _$E424
// FUNCTION: STBC 0x00402670 _$E423
// FUNCTION: STBC 0x00402680 _$E429
// FUNCTION: STBC 0x00402690 _$E428
// FUNCTION: STBC 0x004026a0 _$E433
// FUNCTION: STBC 0x004026b0 _$E432
// FUNCTION: STBC 0x004026c0 _$E438
// FUNCTION: STBC 0x004026d0 _$E437
// FUNCTION: STBC 0x004026e0 _$E443
// FUNCTION: STBC 0x004026f0 _$E442
// FUNCTION: STBC 0x00402710 _$E467
// FUNCTION: STBC 0x00402720 _$E466
// FUNCTION: STBC 0x00402730 _$E472
// FUNCTION: STBC 0x00402740 _$E471
// FUNCTION: STBC 0x00402750 _$E476
// FUNCTION: STBC 0x00402760 _$E475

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
