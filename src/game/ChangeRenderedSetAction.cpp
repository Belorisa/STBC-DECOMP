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

#include "GameHeaders.h"
#pragma hdrstop

#include <string.h>

#include "ChangeRenderedSetAction.h"
#include "PyEmbed.h"
#include "SetManager.h"

// <iostream>'s statics: the ios_base::Init and _Winit quads and the locale id pair.
// FUNCTION: STBC 0x00401450 _$E36
// FUNCTION: STBC 0x00401460 _$E33
// FUNCTION: STBC 0x00401470 _$E35
// FUNCTION: STBC 0x00401480 _$E34
// FUNCTION: STBC 0x00401490 _$E42
// FUNCTION: STBC 0x004014a0 _$E39
// FUNCTION: STBC 0x004014b0 _$E41
// FUNCTION: STBC 0x004014c0 _$E40
// FUNCTION: STBC 0x00402300 _$E577
// FUNCTION: STBC 0x00402320 _$E576
// FUNCTION: STBC 0x00402330 ?id@?$ctype@G@std@@$E

// The `vector constructor iterator' (compiler-generated), which an inline
// function of an included header has emitted here: this object is the link's
// first, so retail keeps its copy for every unit.
// FUNCTION: STBC 0x00401dc0 ??_H@YGXPAXIHP6EX0@Z@Z

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004014d0 _$E87
// FUNCTION: STBC 0x004014e0 _$E86
// FUNCTION: STBC 0x004014f0 _$E91
// FUNCTION: STBC 0x00401500 _$E90
// FUNCTION: STBC 0x00401510 _$E111
// FUNCTION: STBC 0x00401520 _$E110
// FUNCTION: STBC 0x00401530 _$E115
// FUNCTION: STBC 0x00401540 _$E114
// FUNCTION: STBC 0x00401550 _$E119
// FUNCTION: STBC 0x00401560 _$E118
// FUNCTION: STBC 0x00401570 _$E123
// FUNCTION: STBC 0x00401580 _$E122
// FUNCTION: STBC 0x00401590 _$E129
// FUNCTION: STBC 0x004015a0 _$E128
// FUNCTION: STBC 0x004015b0 _$E140
// FUNCTION: STBC 0x004015c0 _$E139
// FUNCTION: STBC 0x004015d0 _$E154
// FUNCTION: STBC 0x004015e0 _$E153
// FUNCTION: STBC 0x004015f0 _$E159
// FUNCTION: STBC 0x00401600 _$E158
// FUNCTION: STBC 0x00401610 _$E168
// FUNCTION: STBC 0x00401620 _$E167
// FUNCTION: STBC 0x00401760 _$E172
// FUNCTION: STBC 0x00401770 _$E171
// FUNCTION: STBC 0x00401d50 _$E179
// FUNCTION: STBC 0x00401d60 _$E178
// FUNCTION: STBC 0x00401df0 _$E186
// FUNCTION: STBC 0x00401e00 _$E185
// FUNCTION: STBC 0x00401e10 _$E196
// FUNCTION: STBC 0x00401e20 _$E195
// FUNCTION: STBC 0x00401f50 _$E200
// FUNCTION: STBC 0x00401f60 _$E199
// FUNCTION: STBC 0x00401f70 _$E205
// FUNCTION: STBC 0x00401f80 _$E204
// FUNCTION: STBC 0x00401f90 _$E210
// FUNCTION: STBC 0x00401fa0 _$E209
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
// FUNCTION: STBC 0x00402200 _$E281
// FUNCTION: STBC 0x00402210 _$E280
// FUNCTION: STBC 0x00402220 _$E286
// FUNCTION: STBC 0x00402230 _$E285
// FUNCTION: STBC 0x00402240 _$E290
// FUNCTION: STBC 0x00402250 _$E289
// FUNCTION: STBC 0x00402260 _$E295
// FUNCTION: STBC 0x00402270 _$E294
// FUNCTION: STBC 0x00402280 _$E299
// FUNCTION: STBC 0x00402290 _$E298
// FUNCTION: STBC 0x004022a0 _$E303
// FUNCTION: STBC 0x004022b0 _$E302
// FUNCTION: STBC 0x004022c0 _$E307
// FUNCTION: STBC 0x004022d0 _$E306
// FUNCTION: STBC 0x004022e0 _$E311
// FUNCTION: STBC 0x004022f0 _$E310
// FUNCTION: STBC 0x00402340 _$E316
// FUNCTION: STBC 0x00402350 _$E315
// FUNCTION: STBC 0x00402360 _$E320
// FUNCTION: STBC 0x00402370 _$E319
// FUNCTION: STBC 0x00402380 _$E324
// FUNCTION: STBC 0x00402390 _$E323
// FUNCTION: STBC 0x004023a0 _$E328
// FUNCTION: STBC 0x004023b0 _$E327
// FUNCTION: STBC 0x004023c0 _$E334
// FUNCTION: STBC 0x004023d0 _$E333
// FUNCTION: STBC 0x004023e0 _$E339
// FUNCTION: STBC 0x004023f0 _$E338
// FUNCTION: STBC 0x00402400 _$E344
// FUNCTION: STBC 0x00402410 _$E343
// FUNCTION: STBC 0x00402420 _$E348
// FUNCTION: STBC 0x00402430 _$E347
// FUNCTION: STBC 0x00402440 _$E353
// FUNCTION: STBC 0x00402450 _$E352
// FUNCTION: STBC 0x00402460 _$E357
// FUNCTION: STBC 0x00402470 _$E356
// FUNCTION: STBC 0x00402480 _$E361
// FUNCTION: STBC 0x00402490 _$E360
// FUNCTION: STBC 0x004024a0 _$E366
// FUNCTION: STBC 0x004024b0 _$E365
// FUNCTION: STBC 0x004024c0 _$E370
// FUNCTION: STBC 0x004024d0 _$E369
// FUNCTION: STBC 0x004024e0 _$E375
// FUNCTION: STBC 0x004024f0 _$E374
// FUNCTION: STBC 0x00402500 _$E379
// FUNCTION: STBC 0x00402510 _$E378
// FUNCTION: STBC 0x00402520 _$E383
// FUNCTION: STBC 0x00402530 _$E382
// FUNCTION: STBC 0x00402540 _$E388
// FUNCTION: STBC 0x00402550 _$E387
// FUNCTION: STBC 0x00402560 _$E393
// FUNCTION: STBC 0x00402570 _$E392
// FUNCTION: STBC 0x00402580 _$E397
// FUNCTION: STBC 0x00402590 _$E396
// FUNCTION: STBC 0x004025a0 _$E401
// FUNCTION: STBC 0x004025b0 _$E400
// FUNCTION: STBC 0x004025c0 _$E406
// FUNCTION: STBC 0x004025d0 _$E405
// FUNCTION: STBC 0x004025e0 _$E410
// FUNCTION: STBC 0x004025f0 _$E409
// FUNCTION: STBC 0x00402600 _$E414
// FUNCTION: STBC 0x00402610 _$E413
// FUNCTION: STBC 0x00402620 _$E418
// FUNCTION: STBC 0x00402630 _$E417
// FUNCTION: STBC 0x00402640 _$E422
// FUNCTION: STBC 0x00402650 _$E421
// FUNCTION: STBC 0x00402660 _$E431
// FUNCTION: STBC 0x00402670 _$E430
// FUNCTION: STBC 0x00402680 _$E436
// FUNCTION: STBC 0x00402690 _$E435
// FUNCTION: STBC 0x004026a0 _$E440
// FUNCTION: STBC 0x004026b0 _$E439
// FUNCTION: STBC 0x004026c0 _$E445
// FUNCTION: STBC 0x004026d0 _$E444
// FUNCTION: STBC 0x004026e0 _$E450
// FUNCTION: STBC 0x004026f0 _$E449
// FUNCTION: STBC 0x00402710 _$E520
// FUNCTION: STBC 0x00402720 _$E519
// FUNCTION: STBC 0x00402730 _$E525
// FUNCTION: STBC 0x00402740 _$E524
// FUNCTION: STBC 0x00402750 _$E529
// FUNCTION: STBC 0x00402760 _$E528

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
